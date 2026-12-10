#!/usr/bin/env python3
"""PreToolUse hook for the Bash and PowerShell tools: refuses the git and gh commands CLAUDE.md forbids.

The permission rules in .claude/settings.json match a command's text with wildcards, so a flag in an
unexpected place or form slips past them. This hook parses the command line into the simple commands it
runs and looks at git's and gh's own arguments:

  deny  gh ... --admin                                  (skips the ruleset's required checks)
  deny  gh repo delete
  deny  git commit --no-verify / -n (also in -an, -nm)  (skips tools/hooks/pre-commit)
  deny  git <any subcommand> --no-verify
  deny  git -c core.hooksPath=... (any subcommand), also through GIT_CONFIG_* variables
  deny  git push --force / -f / --mirror / +refspec     (--force-with-lease stays allowed)
  deny  git push to main (claude/x:main, :main, HEAD on main, --delete main)
  deny  git push to the archive remote or repository, or to var-flotsam/MPT-Decomp
  deny  git send-pack with --force, --mirror, a +refspec or main
  deny  git reset --hard, git clean                     (the settings' deny rules, in any word order)
  ask   git push of any other branch or tag that is not claude/*, --all, --tags, or to a remote
        other than origin (CLAUDE.md: needs the owner's OK, which a person can give at the prompt)

git accepts any unambiguous prefix of a subcommand's long option (`--mirr`, `--no-veri`, `--har`), so every
long option is matched by its prefixes; a prefix git would reject as ambiguous is refused too, at no cost. git's
own options before the subcommand (`-c`, `-C`, `--git-dir`) take no abbreviation, nor do gh's flags (gh's flag
library matches whole names), so `--admin` is matched by its full name.

How a line is read (review finding R2-7, 2026-12-10). Line continuations are joined first. For bash, a pre-scan
then reads quotes, comments and substitutions as bash does: each `$(...)` and backtick substitution is taken out
and read on its own, a comment is dropped, and a here-document body is dropped only when its operator is an
unquoted `<<` outside a comment and its delimiter line is found (the delimiter read with bash's quote removal);
when the pre-scan is unsure, nothing is dropped and every line is read as commands. The line is split into
simple commands at every operator (`;`, `&&`, `||`, `|`, `&`, newlines) and every grouping (parentheses,
braces, process substitution), and the reserved words that open or close a compound command (`!`, `if`, `then`,
`elif`, `else`, `while`, `until`, `do`, `for`, `case`, `function` and the rest; PowerShell's `if`, `foreach`,
`try` and the like) are taken off the front of each piece, so a command inside braces, an `if`, a loop, a
`case` arm or a function body is checked like any other. A string a shell runs (`bash -c`, also in a cluster of
flags such as `-xc` or `-cx`; `sh -c`, `pwsh -Command`, `cmd /c`, `eval`, `Invoke-Expression`) is parsed the
same way. A variable this line sets to a literal word (no substitution, no space) earlier on the line
(`N=5; gh pr view $N`, PowerShell's `$n = 5`) is replaced by its value.

What it cannot read, it asks about ("ask", not "allow"):
  - a pipe, a here-document or a here-string into a shell or an interpreter; inline code given to an
    interpreter (`python -c`, `node -e`, `perl -e`, ...) or an encoded PowerShell command;
  - a script file run with `.` or `source`; `eval`/`Invoke-Expression` of anything but literal text;
    PowerShell's call of an expression (`& (...)`, `. (...)`); `env -S`; a command run through a tracer or
    other wrapper whose options it does not read (`strace`, `gdb`, `watch`, `flock`, `su`, ...);
  - a command word that is a variable this line does not set; a git or gh argument that is a variable or a
    substitution where it could be a flag or a refspec (in gh's read-only commands, `pr view/checks/diff/list/
    status`, `run view/list/watch`, `issue view/list`, any argument may be one);
  - git configuration given on the command line (`-c`, `--config-env`, any key) or through the environment
    (`GIT_CONFIG_*`, `GIT_SSH*`, `GIT_EXEC_PATH`); `git config` writing an alias, a remote, a push or url
    setting, an include, a credential helper or a core hook, ssh or fsmonitor setting; `git send-pack`;
  - `gh api` with a method other than GET (`-X`, `--method`, or fields and `--input`, which imply POST),
    except a GraphQL query that is not a mutation;
  - a redirection into a path inside the repository that git does not ignore (a tracked file, or one that would
    be), and more than 8 redirections on one line;
  - a line whose text names a refused command (`git push`, `git commit`, `git reset`, `git clean`,
    `gh ... --admin`, `gh repo delete`) more often than the parse found it (an alias, `find -exec`, `awk`'s
    system()), the text of a commit message or a pull request's title or body (`-m`, `--message`, `-F`,
    `--title`, `--body`, ...) not counted;
  - a line it has not finished reading within 5 seconds, and input that is not in the expected form.

It is a guard against mistakes, not a security boundary. Out of scope: a script file's contents (`bash x.sh`,
`python x.py`), an alias or function defined in an earlier command or in git's configuration files, a variable
set in an earlier command, and words a program builds at run time. When the command cannot be tokenized (an
unclosed quote), the dangerous flags next to git or gh are refused on the raw text and anything else naming git
or gh is asked about.

Input: the hook's JSON on stdin. Output: nothing (no opinion) or a hookSpecificOutput JSON with
permissionDecision "deny" or "ask"; the exit status is always 0, so an error in this script never
blocks a command it has no opinion on.
"""

import json
import os
import re
import shlex
import subprocess
import sys
import threading

DENY = "deny"
ASK = "ask"

BUDGET = 5.0        # seconds a decision may take by its own clock; past it the hook asks
MAX_TARGETS = 8     # redirection targets looked up in git (about 60 ms each); past it the hook asks
MAX_GIT_LEAD = 200  # git options before a subcommand that the phrase count reads; past it the line is asked

PROTECTED_REPOS = ("dread-decomp-archive", "mpt-decomp")
# Programs that run their arguments as a command; the wrapped command is the one checked.
WRAPPERS = {"timeout", "time", "nice", "nohup", "stdbuf", "command", "builtin", "noglob", "exec",
            "sudo", "xargs", "env", "winpty", "busybox"}
# A wrapper's own options that take the next word as their value.
WRAPPER_VALUES = {
    "timeout": {"-s", "--signal", "-k", "--kill-after"},
    "nice": {"-n", "--adjustment"},
    "stdbuf": {"-i", "-o", "-e", "--input", "--output", "--error"},
    "sudo": {"-u", "--user", "-g", "--group", "-C", "--close-from", "-h", "--host", "-p", "--prompt", "-U",
             "--other-user", "-r", "--role", "-t", "--type", "-D", "--chdir", "-R", "--chroot", "-T",
             "--command-timeout"},
    "env": {"-u", "--unset", "-C", "--chdir"},
    "xargs": {"-a", "--arg-file", "-d", "--delimiter", "-E", "-I", "-L", "-n", "--max-args", "-P",
              "--max-procs", "-s", "--max-chars"},
    "exec": {"-a"},
}
# Programs that run a command after options the hook does not read: asked about.
ASK_WRAPPERS = {"strace", "ltrace", "valgrind", "gdb", "lldb", "watch", "script", "unbuffer", "flock", "ionice",
                "taskset", "chroot", "setsid", "doas", "runuser", "su", "chronic", "faketime", "firejail",
                "parallel", "nsenter", "unshare", "chrt", "prlimit", "systemd-run", "cpulimit", "entr",
                "hyperfine", "dbus-run-session", "catchsegv", "rr"}
POSIX_SHELLS = {"bash", "sh", "zsh", "dash", "ksh", "fish"}
PS_SHELLS = {"pwsh", "powershell"}
SHELLS = POSIX_SHELLS | PS_SHELLS | {"cmd"}
# Programs that run code given inline (`-c`, `-e`, ...) or on standard input.
INTERPRETERS = {"python", "python3", "py", "pypy", "pypy3", "node", "nodejs", "deno", "bun", "perl", "ruby",
                "php", "lua", "luajit", "rscript", "osascript", "tclsh", "wish"}
INLINE_FLAGS = {"-c", "-e", "-E", "--eval", "--print", "--command", "--exec", "-"}
INLINE_FLAGS_OF = {"php": {"-r"}, "node": {"-p"}, "nodejs": {"-p"}}
EVALS = {"eval", "invoke-expression", "iex"}
SOURCES = {".", "source"}
# Runners whose arguments name a command the hook cannot follow.
OPAQUE_RUNNERS = {"start-process", "saps", "start", "invoke-command", "icm"}

BASH_RESERVED_LEAD = {"!", "if", "then", "elif", "else", "while", "until", "do", "time", "{", "}", "fi", "done",
                      "esac", "[[", "]]"}
BASH_HEADERS = {"for", "select", "case", "function", "in", "coproc"}
BASH_DECLARERS = {"export", "declare", "typeset", "local", "readonly"}
PS_RESERVED_LEAD = {"if", "elseif", "else", "while", "until", "do", "try", "catch", "finally", "foreach", "for",
                    "switch", "function", "filter", "trap", "begin", "process", "end", "param", "return", "throw",
                    "{", "}", "!", "-not"}

# git global options that take the next word as their value. git reads these by their exact names (git.c,
# handle_options): no abbreviation.
GIT_GLOBAL_WITH_VALUE = {"-C", "-c", "--git-dir", "--work-tree", "--namespace", "--exec-path",
                         "--config-env", "--super-prefix", "--list-cmds", "--attr-source"}
# git commit (and tag) options that take the next word as their value (long forms also accept "=value").
COMMIT_SHORT_WITH_VALUE = set("mFcCtu")
COMMIT_LONG_WITH_VALUE = {"--message", "--file", "--reuse-message", "--reedit-message", "--fixup",
                          "--squash", "--author", "--date", "--template", "--trailer", "--cleanup",
                          "--pathspec-from-file", "--local-user"}
COMMIT_DATA = {"-m", "-F", "--message", "--file"}
PUSH_SHORT_WITH_VALUE = set("o")
PUSH_LONG_WITH_VALUE = {"--repo", "--receive-pack", "--exec", "--push-option"}
SEND_PACK_LONG_WITH_VALUE = {"--receive-pack", "--exec", "--push-option"}
# git config keys whose value changes what a later git command runs or where it pushes.
RISKY_CONFIG = ("alias.", "remote.", "push.", "url.", "include.", "includeif.", "core.hookspath",
                "core.sshcommand", "core.fsmonitor", "credential.")
CONFIG_READS = {"--get", "--get-all", "--get-regexp", "--get-urlmatch", "--list", "-l", "get", "list"}
GIT_ENV = re.compile(r"\bGIT_(?:CONFIG\w*|SSH\w*|EXEC_PATH)\b", re.I)

# gh flags that take the next word as their value: a variable there is text, not a flag.
GH_WITH_VALUE = {"--body", "-b", "--title", "-t", "--body-file", "-F", "--base", "-B", "--head", "-H", "--repo",
                 "-R", "--jq", "-q", "--json", "--match-head-commit", "--subject", "--label", "-l", "--assignee",
                 "-a", "--reviewer", "-r", "--milestone", "-m", "--template", "--limit", "-L", "--state", "-s",
                 "--search", "--author", "--comment", "--branch", "--workflow", "-w", "--field", "-f",
                 "--raw-field", "--input", "--method", "-X", "--header", "--hostname", "--commit", "--ref",
                 "--interval", "-i", "--notes"}
# gh flags whose value is text (a title, a body), not a command: the phrase count skips it.
GH_DATA = {"--title", "-t", "--body", "-b", "--body-file", "-F", "--subject", "--notes"}
# gh commands that only read: any argument may be a variable or a substitution.
GH_READ_ONLY = {("pr", "view"), ("pr", "checks"), ("pr", "diff"), ("pr", "list"), ("pr", "status"),
                ("run", "view"), ("run", "list"), ("run", "watch"), ("issue", "view"), ("issue", "list")}


def _decision(kind, reason):
    return (kind, reason)


def _worst(decisions):
    """deny over ask over nothing."""
    for kind in (DENY, ASK):
        for d in decisions:
            if d and d[0] == kind:
                return d
    return None


def _brace_expansion(word):
    """Whether a word holds a brace expansion `{a,b}` (read in one pass)."""
    open_, comma = False, False
    for ch in word:
        if ch == "{":
            open_, comma = True, False
        elif ch == "," and open_:
            comma = True
        elif ch == "}":
            if open_ and comma:
                return True
            open_ = False
    return False


def _literal(word):
    """Whether a word is the same text when the shell runs it (no variable, substitution or glob)."""
    if "$" in word or "`" in word or "*" in word or "?" in word or word.startswith("~"):
        return False
    return not _brace_expansion(word)


def _abbrev(word, full, shortest):
    """Whether an option word (`--name` or `--name=value`) is `full` or a prefix of it at least as long as
    `shortest`: git accepts any unambiguous prefix of a long option."""
    name = word.split("=", 1)[0]
    return len(name) >= len(shortest) and full.startswith(name)


def _prefixes(full, shortest):
    """A regex for `full` or any of its prefixes at least as long as `shortest`, as a whole option."""
    rx = ""
    for ch in reversed(full[len(shortest):]):
        rx = "(?:" + re.escape(ch) + rx + ")?"
    return r"(?<![\w-])" + re.escape(shortest) + rx + r"(?![-\w])"


# ---- the bash pre-scan -------------------------------------------------------------------------

class _Unsure(Exception):
    """The pre-scan cannot tell how bash reads the text; the text is then read as it stands."""


class _TooDeep(_Unsure):
    pass


SUB = "${SUB:%d}"     # stands for a substitution taken out of the text; not literal, never a variable's name
_META = " \t\n;&|()<>"


def prescan(text):
    """Reads bash text as bash does (module docstring). Returns the text with comments and here-document bodies
    dropped and each substitution replaced by SUB, and the substitutions' own texts (read the same way).
    Raises _Unsure when it cannot tell."""
    subs = []
    out, _ = _scan(text, 0, None, subs, 0)
    return out, subs


def _substitution(text, i, subs, depth):
    if text[i] == "`":
        inner, i = _scan(text, i + 1, "`", subs, depth + 1)
    else:
        inner, i = _scan(text, i + 2, ")", subs, depth + 1)
    subs.append(inner)
    return SUB % (len(subs) - 1), i


def _scan(text, i, closer, subs, depth):
    """From i to `closer` (None: the end of the text; ")": the end of a $(...); "`": a closing backtick)."""
    if depth > 8:
        raise _TooDeep()
    out, pending = [], []
    parens, word_start, n = 0, True, len(text)
    while i < n:
        c = text[i]
        if (closer == "`" and c == "`") or (closer == ")" and c == ")" and parens == 0):
            if pending:
                raise _Unsure()
            return "".join(out), i + 1
        if c == "\\":
            out.append(text[i:i + 2])
            i += 2
            word_start = False
            continue
        if c == "'":
            j = text.find("'", i + 1)
            if j < 0:
                raise _Unsure()
            out.append(text[i:j + 1])
            i, word_start = j + 1, False
            continue
        if text.startswith("$'", i):
            j = i + 2
            while j < n and text[j] != "'":
                j += 2 if text[j] == "\\" else 1
            if j >= n:
                raise _Unsure()
            out.append(text[i:j + 1])
            i, word_start = j + 1, False
            continue
        if c == '"':
            s, i = _scan_dq(text, i + 1, subs, depth)
            out.append('"' + s + '"')
            word_start = False
            continue
        if c == "`" or text.startswith("$(", i):
            s, i = _substitution(text, i, subs, depth)
            out.append(s)
            word_start = False
            continue
        if c == "#" and word_start:
            j = text.find("\n", i)
            i = n if j < 0 else j
            continue
        if text.startswith("<<<", i):
            out.append("<<<")
            i, word_start = i + 3, True
            continue
        if text.startswith("<<", i):
            j = i + 2
            strip = j < n and text[j] == "-"
            delim, j = _heredoc_word(text, j + 1 if strip else j)
            pending.append((delim, strip))
            out.append(text[i:j])
            i, word_start = j, False
            continue
        if c == "\n" and pending:
            out.append("\n")
            i += 1
            for delim, strip in pending:
                i = _skip_body(text, i, delim, strip)
            pending, word_start = [], True
            continue
        if c == "(":
            parens += 1
        elif c == ")":
            parens -= 1
        out.append(c)
        i += 1
        word_start = c in _META
    if closer is not None or pending:
        raise _Unsure()
    return "".join(out), i


def _scan_dq(text, i, subs, depth):
    """Inside double quotes, from i to the closing quote: only substitutions and escapes are read."""
    out, n = [], len(text)
    while i < n:
        c = text[i]
        if c == '"':
            return "".join(out), i + 1
        if c == "\\":
            out.append(text[i:i + 2])
            i += 2
        elif c == "`" or text.startswith("$(", i):
            s, i = _substitution(text, i, subs, depth)
            out.append(s)
        else:
            out.append(c)
            i += 1
    raise _Unsure()


def _heredoc_word(text, j):
    """A here-document's delimiter after `<<`/`<<-`, with bash's quote removal over the whole word."""
    n = len(text)
    while j < n and text[j] in " \t":
        j += 1
    word = []
    while j < n and text[j] not in _META:
        c = text[j]
        if c == "'":
            k = text.find("'", j + 1)
            if k < 0:
                raise _Unsure()
            word.append(text[j + 1:k])
            j = k + 1
        elif c == '"':
            k = j + 1
            while k < n and text[k] != '"':
                if text[k] == "\\" and k + 1 < n and text[k + 1] in '"\\$`':
                    word.append(text[k + 1])
                    k += 2
                else:
                    word.append(text[k])
                    k += 1
            if k >= n:
                raise _Unsure()
            j = k + 1
        elif c == "\\":
            if j + 1 >= n:
                raise _Unsure()
            word.append(text[j + 1])
            j += 2
        elif c in "$`":
            raise _Unsure()          # a delimiter with a substitution in it: too odd to read
        else:
            word.append(c)
            j += 1
    if not word:
        raise _Unsure()
    return "".join(word), j


def _skip_body(text, i, delim, strip):
    """The index after a here-document body that starts at i and ends with the line `delim`."""
    n = len(text)
    while i < n:
        j = text.find("\n", i)
        end = n if j < 0 else j
        line = text[i:end].rstrip("\r")
        if strip:
            line = line.lstrip("\t")
        i = n if j < 0 else j + 1
        if line == delim:
            return i
    raise _Unsure()          # no delimiter line: read every line as commands


# ---- parsing -----------------------------------------------------------------------------------

def join_continuations(text, shell="bash"):
    """A backslash (PowerShell: a backtick) ending a line joins it to the next, as the shell reads it."""
    if shell == "powershell":
        return re.sub(r"`\r?\n", "", text)
    return re.sub(r"\\\r?\n", "", text)


_HERESTRING_OPEN = re.compile(r"@(['\"])\r?\n")


def _strip_herestrings(text):
    """PowerShell here-strings (@'...'@, @"..."@) as one word: their text is data (a commit message), except the
    $(...) subexpressions of an expandable one, which run and are returned to be parsed."""
    out, inner, i = [], [], 0
    while True:
        m = _HERESTRING_OPEN.search(text, i)
        if not m:
            break
        close = text.find("\n" + m.group(1) + "@", m.end() - 1)
        if close < 0:
            break                    # unclosed: the rest is read as it stands
        if m.group(1) == '"':
            inner.extend(_inner_commands(text[m.end():close]))
        out.append(text[i:m.start()] + " HERESTRING ")
        i = close + 3
    out.append(text[i:])
    return "".join(out), inner


def _tokens(text):
    lex = shlex.shlex(text, posix=True, punctuation_chars=";&|()<>\n")
    lex.whitespace = " \t\r"
    lex.whitespace_split = True
    lex.commenters = ""
    out = []
    for tok in lex:
        # shlex joins neighbouring punctuation (`<(`, `);`, `&&(`): split it into the shell's operators.
        if tok and set(tok) <= set(";&|()<>\n") and len(tok) > 1:
            out += OPERATOR.findall(tok)
        else:
            out.append(tok)
    return out


OPERATOR = re.compile(r"<<<|<<-|<<|>>|&>>|&>|>&|<&|>\||<>|;;|&&|\|\||\|&|[;&|()<>\n]")


def _inner_commands(token):
    """Command texts inside $(...) in one token (used where the pre-scan did not run)."""
    found = []
    i = 0
    while True:
        start = token.find("$(", i)
        if start < 0:
            break
        depth, j = 1, start + 2
        while j < len(token) and depth:
            if token[j] == "(":
                depth += 1
            elif token[j] == ")":
                depth -= 1
            j += 1
        found.append(token[start + 2:j - 1 if depth == 0 else j])
        i = j
    return found


class Parse:
    """What a command line runs: its simple commands (nested ones included), the redirection targets, the
    reasons it could not be read all the way, the texts whose phrases are counted and the words that are data
    (a commit message, a pull request's body)."""

    def __init__(self):
        self.commands = []   # argv lists
        self.targets = []    # paths written by a redirection
        self.asks = []       # reasons to ask
        self.texts = []      # texts the phrase count reads (each part of the line once)
        self.data = []       # option values that are text, not commands

    def extend(self, other):
        self.commands += other.commands
        self.targets += other.targets
        self.asks += other.asks
        self.texts += other.texts
        self.data += other.data


class _Segment:
    def __init__(self, piped=False, called=False):
        self.words = []
        self.piped = piped        # its standard input is the previous command's output
        self.called = called      # PowerShell: after the call operator `&`
        self.heredoc = False      # reads a here-document or a here-string


def _is_redirect(tok):
    return bool(tok) and set(tok) <= set("<>&|") and ("<" in tok or ">" in tok)


NAME_VALUE = re.compile(r"([A-Za-z_][A-Za-z0-9_]*)=(.*)", re.S)


def _settable(value):
    """A value a later `$NAME` may be replaced by: literal, one word."""
    return _literal(value) and not re.search(r"\s", value)


def parse(text, shell="bash", depth=0, counted=True):
    """Reads a command line (module docstring). Raises ValueError when the text cannot be tokenized. `counted`
    is False for a text that is part of one already counted (a `bash -c` string)."""
    result = Parse()
    if depth > 8:
        result.asks.append("commands nested more than 8 deep")
        return result
    text = join_continuations(text, shell)
    prescanned = False
    if shell == "powershell":
        text, inner = _strip_herestrings(text)
        for code in inner:
            result.extend(parse(code, shell, depth + 1))
    else:
        try:
            text, subs = prescan(text)
            prescanned = True
        except _TooDeep:
            result.asks.append("substitutions nested more than 8 deep")
            subs = []
        except _Unsure:
            subs = []
        for inner in subs:
            result.extend(parse(inner, shell, depth + 1))
        if not prescanned:
            # Backticks span several tokens, so they are found on the text (quoted or not).
            for inner in re.findall(r"`([^`]*)`", text):
                result.extend(parse(inner, shell, depth + 1, counted=False))
    if counted:
        result.texts.append(text)
    tokens = _tokens(text)
    segments = [_Segment()]
    i = 0
    while i < len(tokens):
        tok = tokens[i]
        nxt = tokens[i + 1] if i + 1 < len(tokens) else None
        if shell == "powershell" and nxt == "(" and (tok == "&" or (tok == "." and not segments[-1].words)):
            result.asks.append(f"PowerShell's {tok} (...) runs the value of an expression: what it runs cannot be read")
        if _is_redirect(tok):
            if nxt == "(":                       # <(...) or >(...): a process substitution, its own command
                segments.append(_Segment())
                i += 2
                continue
            seg = segments[-1]
            if seg.words and seg.words[-1].isdigit():
                seg.words.pop()                  # the file descriptor before the operator
            if tok in ("<<", "<<-", "<<<"):
                seg.heredoc = True
            elif ">" in tok and nxt is not None and not (tok.endswith("&") and re.fullmatch(r"\d+|-", nxt)):
                result.targets.append(nxt)
            i += 2
            continue
        if tok and set(tok) <= set(";&|()\n"):
            piped = tok in ("|", "|&")
            called = shell == "powershell" and tok == "&"
            segments.append(_Segment(piped=piped, called=called))
        elif tok in ("{", "}"):
            segments.append(_Segment())
        else:
            segments[-1].words.append(tok)
            if not prescanned:
                for inner in _inner_commands(tok):
                    result.extend(parse(inner, shell, depth + 1, counted=False))
        i += 1

    variables = {}
    for seg in segments:
        words = _drop_reserved(seg.words, shell)
        if not words:
            continue
        if shell == "powershell":
            assigned = _ps_assignment(words)
            if assigned is not None:
                name, rhs = assigned
                if len(rhs) == 1 and _settable(rhs[0]) and not rhs[0].startswith(("(", "@", "[")):
                    variables[name.lower()] = rhs[0]
                    continue
                variables.pop(name.lower(), None)
                words = rhs                      # `$x = git ...` runs the command on the right
                if not words:
                    continue
        elif _bash_assignments(words, variables):
            continue
        words = [_expand(w, variables, shell) for w in words]
        if shell == "powershell" and words[0].startswith(("$", "(", "@", "[")) and not seg.called:
            continue                             # an expression, not a call
        argv, wrapped = _unwrap(words)
        result.asks += wrapped
        if not argv:
            continue
        if _program(argv[0]) in ("git", "gh") and any(_program(w) == "xargs" for w in words[:len(words) - len(argv)]):
            result.asks.append(f"xargs {_program(argv[0])}: the arguments xargs adds cannot be read")
        if not _literal(argv[0]):
            result.asks.append(f"the command word '{argv[0]}' is not literal: what it runs cannot be read")
            continue
        prog = _program(argv[0])
        if prog in SOURCES and len(argv) > 1:
            result.asks.append(f"'{argv[0]} {argv[1]}' runs a script file the hook does not read")
        if prog in EVALS and (any(not _literal(a) for a in argv[1:]) or (len(argv) == 1 and shell == "powershell")):
            result.asks.append(f"{prog} of text that is not literal: what it runs cannot be read")
        if seg.piped and _reads_stdin_code(prog, argv):
            result.asks.append(f"a pipe into {prog}: the code it runs cannot be read")
        if seg.heredoc and (prog in SHELLS or prog in INTERPRETERS or prog in EVALS):
            result.asks.append(f"a here-document or here-string into {prog}: the code it runs cannot be read")
        result.commands.append(argv)
        result.data += _data_values(argv)
        result.extend(_nested(prog, argv, shell, depth))
    return result


def _bash_assignments(words, variables):
    """Records a statement that only assigns (`N=5`, `export N=5`) and says whether `words` was one. A prefix
    assignment (`N=5 cmd $N`) is not recorded: bash expands `$N` before it applies."""
    rest = words[1:] if words[0] in BASH_DECLARERS else words
    if words[0] not in BASH_DECLARERS and not NAME_VALUE.fullmatch(words[0]):
        return False
    pairs = []
    for w in rest:
        m = NAME_VALUE.fullmatch(w)
        if m:
            pairs.append((m.group(1), m.group(2)))
        elif words[0] in BASH_DECLARERS and (w.startswith("-") or re.fullmatch(r"[A-Za-z_][A-Za-z0-9_]*", w)):
            continue
        else:
            return False
    for name, value in pairs:
        if _settable(value):
            variables[name] = value
        else:
            variables.pop(name, None)
    return True


def _ps_assignment(words):
    """`$name = rest`, `$name=value` or `$name= rest`: (name, rest), else None."""
    m = re.fullmatch(r"\$([A-Za-z_][A-Za-z0-9_]*)=(.*)", words[0], re.S)
    if m:
        return m.group(1), ([m.group(2)] if m.group(2) else []) + words[1:]
    m = re.fullmatch(r"\$([A-Za-z_][A-Za-z0-9_]*)", words[0])
    if m and len(words) > 1 and words[1].startswith("=") and not words[1].startswith("=="):
        return m.group(1), ([words[1][1:]] if len(words[1]) > 1 else []) + words[2:]
    return None


def _drop_reserved(words, shell):
    words = list(words)
    lead = PS_RESERVED_LEAD if shell == "powershell" else BASH_RESERVED_LEAD
    while words and (words[0] in lead or (shell == "powershell" and words[0].lower() in lead)):
        words.pop(0)
    if words and shell != "powershell" and words[0] in BASH_HEADERS:
        return []                                # `for x in a b`, `case $x in`, `function f`: no command here
    if words and shell == "powershell" and words[0].lower() in ("foreach-object", "%", "where-object", "?"):
        return []
    return words


def _expand(word, variables, shell="bash"):
    if "$" not in word:
        return word

    def sub(m):
        name = m.group(1) or m.group(2)
        return variables.get(name.lower() if shell == "powershell" else name, m.group(0))
    return re.sub(r"\$\{([A-Za-z_][A-Za-z0-9_]*)\}|\$([A-Za-z_][A-Za-z0-9_]*)", sub, word)


def _reads_stdin_code(prog, argv):
    """A shell or interpreter that would run what a pipe gives it: no script argument, or `-` / `-s`."""
    if prog in EVALS:
        return True
    if prog not in SHELLS and prog not in INTERPRETERS:
        return False
    rest = argv[1:]
    if any(a in ("-", "-s", "/dev/stdin") for a in rest):
        return True
    return not any(not a.startswith("-") for a in rest)


def _nested(prog, argv, shell, depth):
    """The commands a shell, eval or interpreter would run from its arguments."""
    out = Parse()
    if prog in EVALS:
        out.extend(parse(" ".join(argv[1:]), "powershell" if prog != "eval" else shell, depth + 1, counted=False))
    elif prog in POSIX_SHELLS:
        for k, a in enumerate(argv[1:], 1):
            if re.fullmatch(r"-[A-Za-z]*c[A-Za-z]*", a) or a == "--command":
                rest = [w for w in argv[k + 1:]]
                while rest and rest[0].startswith("-") and rest[0] not in ("-", "--"):
                    rest.pop(0)
                if rest and rest[0] == "--":
                    rest.pop(0)
                if rest:
                    out.extend(parse(rest[0], "bash", depth + 1, counted=False))
                break
    elif prog in PS_SHELLS:
        for k, a in enumerate(argv[1:], 1):
            low = a.lower()
            if low.startswith(("-e", "/e")) and len(low) > 2 and "-encodedcommand".startswith(low.replace("/", "-")):
                out.asks.append(f"{prog} {a}: an encoded command cannot be read")
                break
            if low in ("-c", "/c") or (len(low) > 2 and "-command".startswith(low.replace("/", "-"))) \
                    or low == "-commandwithargs":
                out.extend(parse(" ".join(argv[k + 1:]), "powershell", depth + 1, counted=False))
                break
    elif prog == "cmd":
        for k, a in enumerate(argv[1:], 1):
            if a.lower() in ("/c", "/k", "/r", "//c", "//k", "//r"):    # Git Bash spells /c as //c
                out.extend(parse(" ".join(argv[k + 1:]), "bash", depth + 1, counted=False))
                break
    elif prog in INTERPRETERS:
        # The interpreter's own options come before the script (or `-m module`); what follows is the script's.
        for a in argv[1:]:
            if not a.startswith("-") or a == "-m":
                break
            if a in INLINE_FLAGS or a in INLINE_FLAGS_OF.get(prog, ()) or re.fullmatch(r"-[A-Za-z]*[ce]", a):
                out.asks.append(f"{prog} {a}: inline code an interpreter runs cannot be read")
                break
    elif prog in OPAQUE_RUNNERS:
        if re.search(r"(?<![\w.-])(git|gh)(\.exe)?(?![\w-])", " ".join(argv[1:]), re.I):
            out.asks.append(f"{prog} runs git or gh from arguments the hook cannot follow")
    return out


def simple_commands(text, depth=0):
    """The argument lists of every simple command a line runs (kept for callers of the earlier interface)."""
    return parse(text, "bash", depth).commands


def _program(word):
    name = re.split(r"[\\/]", word)[-1].lower()
    return name[:-4] if name.endswith(".exe") else name


def _unwrap(argv):
    """Drops leading variable assignments and wrapper programs with their own options. Returns the wrapped
    command and the reasons to ask (a wrapper whose options the hook does not read, `env -S`)."""
    argv, asks = list(argv), []
    while argv:
        if NAME_VALUE.fullmatch(argv[0]):
            argv.pop(0)
            continue
        prog = _program(argv[0])
        if prog in ASK_WRAPPERS and len(argv) > 1:
            asks.append(f"{prog} runs a command after options the hook does not read")
            return argv, asks
        if prog not in WRAPPERS:
            break
        argv.pop(0)
        values = WRAPPER_VALUES.get(prog, set())
        while argv:
            a = argv[0]
            if a == "--":
                argv.pop(0)
                break
            if prog == "env" and (a.startswith("-S") or a.startswith("--split-string")):
                asks.append("env -S splits a string into a command the hook does not read")
                return [], asks
            if a.startswith("-") and len(a) > 1:
                argv.pop(0)
                if a in values and argv:
                    argv.pop(0)
                continue
            if prog == "env" and NAME_VALUE.fullmatch(a):
                argv.pop(0)
                continue
            break
        if prog == "timeout" and argv:
            argv.pop(0)                          # the duration
    return argv, asks


# ---- git and gh --------------------------------------------------------------------------------

def _git_split(argv):
    """git's global options and the rest (subcommand first)."""
    globals_, i = [], 1
    while i < len(argv):
        a = argv[i]
        if a in GIT_GLOBAL_WITH_VALUE and i + 1 < len(argv):
            globals_ += [a, argv[i + 1]]
            i += 2
        elif a.startswith("-"):
            globals_.append(a)
            i += 1
        else:
            break
    return globals_, argv[i:]


def _config_keys(globals_):
    """The configuration a command line gives git (`-c key=value`, `--config-env key=ENV`)."""
    keys = []
    for k, a in enumerate(globals_):
        if a in ("-c", "--config-env") and k + 1 < len(globals_):
            keys.append(globals_[k + 1])
        elif a.startswith("-c") and not a.startswith("--") and len(a) > 2:
            keys.append(a[2:])
        elif a.startswith("--config-env="):
            keys.append(a.split("=", 1)[1])
    return keys


def _resolve(name, longs):
    """The long option `name` stands for among `longs` (its full name or the first it is a prefix of)."""
    if name in longs:
        return name
    if len(name) < 4:
        return None
    for full in sorted(longs):
        if full.startswith(name):
            return full
    return None


def _options(args, short_with_value, long_with_value):
    """Splits a subcommand's arguments into option letters, long option words, positionals, the words that are
    neither an option's value nor literal (a variable or substitution where a flag could be), and the values of
    the options that take one (keyed `-x` or the long option's full name)."""
    shorts, longs, positionals, unread, values = [], [], [], [], {}
    i = 0
    while i < len(args):
        a = args[i]
        if not _literal(a):
            unread.append(a)
        if a == "--":
            positionals += args[i + 1:]
            unread += [w for w in args[i + 1:] if not _literal(w)]
            break
        if a.startswith("--"):
            name, eq, value = a.partition("=")
            longs.append(name)
            full = _resolve(name, long_with_value)
            if full:
                if eq:
                    values.setdefault(full, []).append(value)
                elif i + 1 < len(args):
                    values.setdefault(full, []).append(args[i + 1])
                    i += 1
        elif a.startswith("-") and len(a) > 1:
            for j, ch in enumerate(a[1:], 1):
                shorts.append(ch)
                if ch in short_with_value:
                    if j == len(a) - 1:
                        if i + 1 < len(args):
                            values.setdefault("-" + ch, []).append(args[i + 1])
                        i += 1
                    else:
                        values.setdefault("-" + ch, []).append(a[j + 1:])
                    break
        else:
            positionals.append(a)
        i += 1
    return shorts, longs, positionals, unread, values


def _current_branch(cwd, globals_):
    path = cwd or None
    for k, a in enumerate(globals_):
        if a == "-C" and k + 1 < len(globals_):
            path = os.path.join(path or ".", globals_[k + 1])
    try:
        out = subprocess.run(["git", "symbolic-ref", "--short", "-q", "HEAD"], cwd=path,
                             capture_output=True, text=True, timeout=5)
        return out.stdout.strip() or None
    except (OSError, subprocess.SubprocessError, ValueError):
        return None


def _branch_of(ref):
    for prefix in ("refs/heads/", "heads/"):
        if ref.startswith(prefix):
            return ref[len(prefix):]
    return ref


def _forcing(shorts, longs):
    return "f" in shorts or any(_abbrev(l, "--force", "--fo") or _abbrev(l, "--mirror", "--m") for l in longs)


def check_commit(args):
    shorts, longs, _, unread, _ = _options(args, COMMIT_SHORT_WITH_VALUE, COMMIT_LONG_WITH_VALUE)
    if "n" in shorts or any(_abbrev(l, "--no-verify", "--no-v") for l in longs):
        return _decision(DENY, "git commit --no-verify / -n skips tools/hooks/pre-commit; "
                               "CLAUDE.md: never bypass it. Fix what the hook reports instead.")
    if unread:
        return _decision(ASK, f"git commit with '{unread[0]}' where a flag could be: the hook cannot read it.")
    return None


def check_push(args, globals_, cwd):
    shorts, longs, positionals, unread, values = _options(args, PUSH_SHORT_WITH_VALUE, PUSH_LONG_WITH_VALUE)
    if _forcing(shorts, longs):
        return _decision(DENY, "git push --force / -f / --mirror is refused (CLAUDE.md: never "
                               "force-push). --force-with-lease to a claude/* branch is allowed.")
    deleting = "d" in shorts or any(_abbrev(l, "--delete", "--de") for l in longs)
    remote = positionals[0] if positionals else None
    refspecs = positionals[1:]
    for r in [remote] + values.get("--repo", []):
        if r is None:
            continue
        lowered = r.lower().rstrip("/")
        if lowered == "archive" or any(p in lowered for p in PROTECTED_REPOS):
            return _decision(DENY, f"pushing to '{r}' is refused: the archive repository is "
                                   "for rollback only and MPT-Decomp is another project (CLAUDE.md).")
    for spec in refspecs:
        if spec.startswith("+"):
            return _decision(DENY, f"'{spec}' is a forced refspec (CLAUDE.md: never force-push).")
        src, _, dst = spec.partition(":")
        if _branch_of(dst or src) in ("main", "master"):
            what = "deleting" if (deleting or (not src and ":" in spec)) else "pushing to"
            return _decision(DENY, f"{what} main is refused: main changes only through a merged "
                                   "pull request (CLAUDE.md, 'Pushing and merging').")
    if unread:
        return _decision(ASK, f"git push with '{unread[0]}': a variable or substitution could be a flag or a "
                              "refspec the hook cannot read.")
    asks = []
    if any(_abbrev(l, "--all", "--al") or _abbrev(l, "--tags", "--ta") or _abbrev(l, "--branches", "--br")
           for l in longs):
        asks.append("--all/--tags pushes more than one claude/* branch")
    if values.get("--repo"):
        asks.append("--repo names the remote")
    if remote is not None and remote != "origin":
        asks.append(f"the remote is '{remote}', not origin")
    if not refspecs:
        branch = _current_branch(cwd, globals_)
        refspecs = [branch] if branch else []
    for spec in refspecs:
        src, _, dst = spec.partition(":")
        if not dst:
            dst = src
            if src == "HEAD":
                dst = _current_branch(cwd, globals_) or "HEAD"
        dst = _branch_of(dst)
        if dst == "main" or dst == "master":
            return _decision(DENY, "pushing to main is refused: main changes only through a merged "
                                   "pull request (CLAUDE.md, 'Pushing and merging').")
        if dst.startswith("refs/tags/") or not dst.startswith("claude/"):
            asks.append(f"'{dst}' is not a claude/* branch")
    if asks:
        return _decision(ASK, "CLAUDE.md: pushing anything but a claude/* branch to origin needs the "
                              "owner's OK (" + "; ".join(asks) + ").")
    return None


def check_send_pack(args):
    """git send-pack writes refs on a remote as push does, below push's own checks."""
    shorts, longs, positionals, _, _ = _options(args, set(), SEND_PACK_LONG_WITH_VALUE)
    specs = positionals[1:]
    if _forcing(shorts, longs) or any(s.startswith("+") for s in specs) \
            or any(_branch_of(s.partition(":")[2] or s) in ("main", "master") for s in specs):
        return _decision(DENY, "git send-pack with --force, --mirror, a +refspec or main is a forced push "
                               "(CLAUDE.md: never force-push; main changes only through a merged pull request).")
    return _decision(ASK, "git send-pack writes refs on a remote below git push's checks.")


def check_config(args):
    """git config writing a key that changes what a later command runs or where it pushes."""
    if any(a in CONFIG_READS for a in args):
        return None
    words = [a for a in args if not a.startswith("-")]
    for k, w in enumerate(words):
        low = w.lower()
        if any(low.startswith(p) for p in RISKY_CONFIG):
            if low == "core.hookspath" and words[k + 1:k + 2] == ["tools/hooks"]:
                continue                         # the once-per-clone setup (CLAUDE.md, "Commands")
            return _decision(ASK, f"git config {w}: an alias, remote, push, url, include, credential or core hook, "
                                  "ssh or fsmonitor setting changes what later git commands run.")
    return None


def _gh_words(args):
    """gh's command words: its arguments that are neither a flag nor a flag's value."""
    out, skip = [], False
    for a in args:
        if skip:
            skip = False
        elif a.startswith("-"):
            skip = a in GH_WITH_VALUE
        else:
            out.append(a)
    return out


def check_gh_api(args):
    """gh api with a method other than GET writes through the API."""
    method, fields, body = None, [], False
    i = 0
    while i < len(args):
        a = args[i]
        nxt = args[i + 1] if i + 1 < len(args) else ""
        if a in ("-X", "--method"):
            method, i = nxt, i + 2
            continue
        if a in ("-f", "-F", "--field", "--raw-field"):
            fields.append(nxt)
            i += 2
            continue
        if a.startswith("--method="):
            method = a.split("=", 1)[1]
        elif a.startswith("-X"):
            method = a[2:]
        elif a.startswith(("--field=", "--raw-field=")):
            fields.append(a.split("=", 1)[1])
        elif a.startswith(("-f", "-F")) and len(a) > 2:
            fields.append(a[2:])
        elif a == "--input" or a.startswith("--input="):
            body = True
        i += 1
    words = _gh_words(args)
    path = words[1] if len(words) > 1 else ""
    if method is None and not fields and not body:
        return None
    if method is not None and method.upper() in ("GET", "HEAD"):
        return None
    if method is None and not body and path == "graphql" \
            and all("mutation" not in f.lower() and "=@" not in f for f in fields):
        return None                              # a GraphQL query, read only
    return _decision(ASK, f"gh api with method {method or 'POST (implied by fields or --input)'} writes through "
                          "the API.")


def check_gh(argv):
    args = argv[1:]
    # gh's flag library takes no abbreviation of a long flag: --admin is matched by its whole name.
    if any(a == "--admin" or a.startswith("--admin=") for a in args):
        return _decision(DENY, "gh --admin bypasses the ruleset's required checks; CLAUDE.md: never "
                               "--admin. A pull request GitHub will not merge without it is not ready.")
    words = _gh_words(args)
    if [w.lower() for w in words[:2]] == ["repo", "delete"]:
        return _decision(DENY, "gh repo delete is refused (the settings' deny rule, in any word order).")
    if words[:1] == ["api"]:
        api = check_gh_api(args)
        if api:
            return api
    elif tuple(words[:2]) in GH_READ_ONLY:
        return None
    for k, a in enumerate(args):
        if not _literal(a) and not (k > 0 and args[k - 1] in GH_WITH_VALUE) and not re.match(r"--?[\w-]+=", a):
            return _decision(ASK, f"gh with '{a}' where a flag could be: the hook cannot read it.")
    return None


def check_argv(argv, cwd=None):
    argv, _ = _unwrap(argv)
    if not argv:
        return None
    prog = _program(argv[0])
    if prog == "gh":
        return check_gh(argv)
    if prog != "git":
        return None
    globals_, rest = _git_split(argv)
    keys = _config_keys(globals_)
    if any(k.lower().startswith("core.hookspath") for k in keys):
        return _decision(DENY, "git -c core.hooksPath=... replaces the project's hooks for this command; "
                               "CLAUDE.md: never bypass the pre-commit hook.")
    if not rest:
        return None
    sub, args = rest[0], rest[1:]
    if not _literal(sub) or not all(_literal(g) for g in globals_):
        return _decision(ASK, f"git with '{sub if not _literal(sub) else next(g for g in globals_ if not _literal(g))}'"
                              " where a subcommand or option could be: the hook cannot read it.")
    if sub == "commit":
        result = check_commit(args)
    elif any(a.startswith("--") and _abbrev(a, "--no-verify", "--no-v") for a in args):
        return _decision(DENY, f"git {sub} --no-verify skips the project's hooks; CLAUDE.md: never --no-verify.")
    elif sub == "push":
        result = check_push(args, globals_, cwd)
    elif sub in ("send-pack", "http-push"):
        result = check_send_pack(args)
    elif sub == "clean":
        return _decision(DENY, "git clean deletes untracked files (the settings' deny rule, in any word order).")
    elif sub == "reset":
        _, longs, _, unread, _ = _options(args, set(), set())
        if any(_abbrev(l, "--hard", "--h") for l in longs):
            return _decision(DENY, "git reset --hard discards work (the settings' deny rule, in any word order).")
        result = _decision(ASK, f"git reset with '{unread[0]}': the hook cannot read it.") if unread else None
    elif sub == "config":
        result = check_config(args)
    else:
        result = None
    if result and result[0] == DENY:
        return result
    if keys:
        return _decision(ASK, f"git -c {keys[0]}: configuration given on the command line can change what the "
                              "command runs (an alias, a remote's push refspec, a hook path).")
    return result


# ---- what the parse did not read ---------------------------------------------------------------

PHRASES = ("git push", "git commit", "git reset", "git clean", "gh --admin", "gh repo delete")
_PHRASE_PIECES = re.compile(r"[\n;&|]")
_PHRASE_WORDS = re.compile(r"[\s(){}`]+")
_GIT_SUB = re.compile(r"(push|commit|reset|clean)\b", re.I)
_GH_ADMIN = re.compile(r"--admin\b", re.I)


def _phrase_counts(text):
    """How often a text names each refused command, read word by word (linear in the text)."""
    counts = dict.fromkeys(PHRASES, 0)
    text = text.replace('"', " ").replace("'", " ")
    for piece in _PHRASE_PIECES.split(text):
        words = [w for w in _PHRASE_WORDS.split(piece) if w]
        for k, w in enumerate(words):
            prog = _program(w)
            if prog == "git":
                j, lead = k + 1, 0
                while j < len(words) and words[j].startswith("-") and lead < MAX_GIT_LEAD:
                    j += 2 if words[j] in GIT_GLOBAL_WITH_VALUE else 1
                    lead += 1
                if lead >= MAX_GIT_LEAD:
                    for p in PHRASES[:4]:
                        counts[p] += 1
                    continue
                m = _GIT_SUB.match(words[j]) if j < len(words) else None
                if m:
                    counts["git " + m.group(1).lower()] += 1
            elif prog == "gh":
                rest = words[k + 1:]
                if any(_GH_ADMIN.match(r) for r in rest):
                    counts["gh --admin"] += 1
                if len(rest) > 1 and rest[0].lower() == "repo" and re.match(r"delete\b", rest[1], re.I):
                    counts["gh repo delete"] += 1
    return counts


def _phrase_of(argv):
    argv, _ = _unwrap(argv)
    if not argv:
        return None
    prog = _program(argv[0])
    if prog == "gh":
        if any(a.startswith("--admin") for a in argv[1:]):
            return "gh --admin"
        if _gh_words(argv[1:])[:2] == ["repo", "delete"]:
            return "gh repo delete"
    if prog == "git":
        _, rest = _git_split(argv)
        if rest and f"git {rest[0].lower()}" in PHRASES:
            return f"git {rest[0].lower()}"
    return None


def _data_values(argv):
    """The values of a git commit's or tag's message options and a gh command's title and body options: text,
    not commands. A substitution in one was taken out by the pre-scan and is read as commands."""
    argv, _ = _unwrap(argv)
    if not argv:
        return []
    prog = _program(argv[0])
    out = []
    if prog == "git":
        _, rest = _git_split(argv)
        if rest and rest[0] in ("commit", "tag"):
            values = _options(rest[1:], COMMIT_SHORT_WITH_VALUE, COMMIT_LONG_WITH_VALUE)[4]
            for key in COMMIT_DATA:
                out += values.get(key, [])
    elif prog == "gh":
        args = argv[1:]
        for k, a in enumerate(args):
            name, eq, value = a.partition("=")
            if a in GH_DATA and k + 1 < len(args):
                out.append(args[k + 1])
            elif eq and name.startswith("--") and name in GH_DATA:
                out.append(value)
    return out


def unread_phrases(parsed):
    """The refused commands the text names more often than the parse found them (message text not counted)."""
    named = dict.fromkeys(PHRASES, 0)
    for text in parsed.texts:
        for p, n in _phrase_counts(text).items():
            named[p] += n
    for value in parsed.data:
        for p, n in _phrase_counts(value).items():
            named[p] = max(0, named[p] - n)
    found = {}
    for argv in parsed.commands:
        p = _phrase_of(argv)
        if p:
            found[p] = found.get(p, 0) + 1
    return [f"the text names {p} {named[p]} time(s) and the parse read {found.get(p, 0)}"
            for p in PHRASES if named[p] > found.get(p, 0)]


SAFE_TARGETS = {"/dev/null", "nul", "$null", "/dev/stdout", "/dev/stderr", "/dev/tty", "con"}


def _git_out(args, cwd):
    try:
        r = subprocess.run(["git", *args], cwd=cwd or None, capture_output=True, text=True, timeout=5)
    except (OSError, subprocess.SubprocessError, ValueError):
        return None
    return r


def tracked_target(target, cwd, cache=None):
    """Why a redirection into `target` is asked about, or None: a path inside the repository that git does not
    ignore (a tracked file, or one that would be tracked). Unknown (a variable, no repository to ask) is asked."""
    if target.lower() in SAFE_TARGETS:
        return None
    if not _literal(target):
        return f"a redirection into '{target}', a path the hook cannot read"
    cache = {} if cache is None else cache
    if "top" not in cache:
        cache["top"] = _git_out(["rev-parse", "--show-toplevel"], cwd)
    top = cache["top"]
    if top is None or top.returncode != 0:
        if os.path.isabs(target) or re.match(r"[A-Za-z]:[\\/]", target):
            return None
        return f"a redirection into '{target}' from a folder the hook cannot place"
    # abspath, not realpath: build/ and orig/ may be junctions into another checkout, and are ignored here
    root = os.path.normcase(os.path.abspath(top.stdout.strip()))
    path = os.path.normcase(os.path.abspath(os.path.join(cwd or ".", target)))
    try:
        if os.path.commonpath([root, path]) != root:
            return None
    except ValueError:   # another drive
        return None
    ignored = _git_out(["check-ignore", "-q", "--no-index", path], cwd)
    if ignored is not None and ignored.returncode == 0:
        return None
    return f"a redirection into '{target}', a path in the repository that git does not ignore " \
           "(edit tracked files with the editor, not the shell)"


# ---- raw-text fallback -------------------------------------------------------------------------

RAW_GH = re.compile(r"(?<![\w.-])gh(\.exe)?(?![\w.-])", re.I)
RAW_GIT = re.compile(r"(?<![\w.-])git(\.exe)?(?![\w.-])", re.I)
RAW_FORCE = re.compile(_prefixes("--force", "--fo") + "|" + _prefixes("--mirror", "--m")
                       + r"|(?<![\w-])-[a-zA-Z]*f(?![\w-])|\s\+\S|:main\b")
RAW_NO_VERIFY = re.compile(_prefixes("--no-verify", "--no-v"))
RAW_HARD = re.compile(_prefixes("--hard", "--h"))


def check_raw(text):
    """Used only when the command cannot be tokenized."""
    if RAW_GH.search(text) and "--admin" in text:
        return _decision(DENY, "unparsable command naming gh and --admin; refused (CLAUDE.md: never --admin).")
    if RAW_GIT.search(text):
        if RAW_NO_VERIFY.search(text) or re.search(r"core\.hookspath", text, re.I):
            return _decision(DENY, "unparsable command naming git and --no-verify/core.hooksPath; refused.")
        if re.search(r"\bcommit\b", text) and re.search(r"(?<![\w-])-[a-zA-Z]*n(?![\w-])", text):
            return _decision(DENY, "unparsable git commit with -n (--no-verify); refused.")
        if re.search(r"\bpush\b", text) and RAW_FORCE.search(text):
            return _decision(DENY, "unparsable git push with a force flag, +refspec or :main; refused.")
        if re.search(r"\bclean\b", text) or (re.search(r"\breset\b", text) and RAW_HARD.search(text)):
            return _decision(DENY, "unparsable git clean or git reset --hard; refused.")
    if RAW_GH.search(text) and re.search(r"\brepo\s+delete\b", text):
        return _decision(DENY, "unparsable gh repo delete; refused.")
    if RAW_GIT.search(text) or RAW_GH.search(text):
        return _decision(ASK, "a command naming git or gh that cannot be tokenized (an unclosed quote?).")
    return None


def _decide(command, cwd, shell):
    try:
        parsed = parse(command, shell)
    except ValueError:
        return check_raw(join_continuations(command, shell))
    decisions = [check_argv(argv, cwd) for argv in parsed.commands]
    decisions += [_decision(ASK, a + ".") for a in parsed.asks]
    decisions += [_decision(ASK, a + ".") for a in unread_phrases(parsed)]
    if GIT_ENV.search(command) and any(_program(_unwrap(a)[0][0]) == "git" for a in parsed.commands if _unwrap(a)[0]):
        if re.search(r"core\.hookspath", command, re.I):
            decisions.append(_decision(DENY, "GIT_CONFIG_* naming core.hooksPath replaces the project's hooks; "
                                             "CLAUDE.md: never bypass the pre-commit hook."))
        decisions.append(_decision(ASK, "a GIT_CONFIG_*, GIT_SSH* or GIT_EXEC_PATH variable changes what git runs."))
    worst = _worst(decisions)
    if worst:
        return worst                             # a redirection could only ask
    targets = [t for t in parsed.targets if t.lower() not in SAFE_TARGETS]
    if len(targets) > MAX_TARGETS:
        return _decision(ASK, f"{len(targets)} redirections on one line; the hook looks up at most {MAX_TARGETS}.")
    cache = {}
    for target in targets:
        why = tracked_target(target, cwd, cache)
        if why:
            return _decision(ASK, why + ".")
    return None


def decide(command, cwd=None, shell="bash"):
    """The decision for one command line: None (no opinion) or (kind, reason), kind "deny" or "ask". A decision
    not reached within BUDGET seconds is "ask", never silence."""
    if not isinstance(command, str) or not command.strip():
        return None
    box = {}

    def run():
        try:
            box["result"] = _decide(command, cwd, shell)
        except BaseException as e:  # noqa: BLE001 -- handed to the caller
            box["error"] = e
    worker = threading.Thread(target=run, daemon=True)
    worker.start()
    worker.join(BUDGET)
    if worker.is_alive():
        return _decision(ASK, f"the hook did not finish reading the command within {BUDGET:g} s.")
    if "error" in box:
        raise box["error"]
    return box["result"]


def hook_output(payload):
    """The hook's stdout for one PreToolUse payload (a dict), or None to print nothing."""
    tool = payload.get("tool_name")
    if tool not in ("Bash", "PowerShell"):
        return None
    tool_input = payload.get("tool_input")
    cwd = payload.get("cwd")
    command = tool_input.get("command") if isinstance(tool_input, dict) else tool_input
    shell = "powershell" if tool == "PowerShell" else "bash"
    if isinstance(tool_input, dict) and isinstance(command, str) and (cwd is None or isinstance(cwd, str)):
        result = decide(command, cwd, shell)
    else:
        # Not in the expected form: read what can be read, and never decide less than "ask".
        odd = _decision(ASK, "the hook's input is not in the expected form (a command string and a cwd string).")
        result = _worst([decide(command, None, shell) if isinstance(command, str) else None, odd])
    if result is None:
        return None
    kind, reason = result
    return {"hookSpecificOutput": {"hookEventName": "PreToolUse", "permissionDecision": kind,
                                   "permissionDecisionReason": "bash_guard: " + reason}}


def main():
    raw = sys.stdin.buffer.read().decode("utf-8", "replace").lstrip("﻿")  # PowerShell pipes add a BOM
    try:
        payload = json.loads(raw)
    except ValueError:
        return 0
    if not isinstance(payload, dict):
        return 0
    try:
        out = hook_output(payload)
    except Exception as e:  # fail closed only for the commands this hook exists for
        tool_input = payload.get("tool_input")
        command = tool_input.get("command") if isinstance(tool_input, dict) else None
        result = check_raw(command) if isinstance(command, str) else None
        if result is None:
            return 0
        out = {"hookSpecificOutput": {"hookEventName": "PreToolUse", "permissionDecision": result[0],
                                      "permissionDecisionReason": f"bash_guard: {result[1]} (hook error: {e})"}}
    if out is not None:
        sys.stdout.write(json.dumps(out) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
