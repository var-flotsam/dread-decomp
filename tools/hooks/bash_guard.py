#!/usr/bin/env python3
"""PreToolUse hook for the Bash and PowerShell tools: refuses the git and gh commands CLAUDE.md forbids.

The permission rules in .claude/settings.json match a command's text with wildcards, so a flag in an
unexpected place or form slips past them. This hook parses the command line into the simple commands it
runs and looks at git's and gh's own arguments:

  deny  gh ... --admin                                  (skips the ruleset's required checks)
  deny  gh repo delete
  deny  git commit --no-verify / -n (also in -an, -nm)  (skips tools/hooks/pre-commit)
  deny  git <any subcommand> --no-verify
  deny  git -c core.hooksPath=... (any subcommand)      (same, by another route)
  deny  git push --force / -f / --mirror / +refspec     (--force-with-lease stays allowed)
  deny  git push to main (claude/x:main, :main, HEAD on main, --delete main)
  deny  git push to the archive remote or repository, or to var-flotsam/MPT-Decomp
  deny  git reset --hard, git clean                     (the settings' deny rules, in any word order)
  ask   git push of any other branch or tag that is not claude/*, --all, --tags, or to a remote
        other than origin (CLAUDE.md: needs the owner's OK, which a person can give at the prompt)

How a line is read (review finding R2-7, 2026-12-10). Line continuations are joined first. The line is split
into simple commands at every operator (`;`, `&&`, `||`, `|`, `&`, newlines) and every grouping (parentheses,
braces, `$(...)`, backticks, process substitution), and the reserved words that open or close a compound command
(`!`, `if`, `then`, `elif`, `else`, `while`, `until`, `do`, `for`, `case`, `function` and the rest; PowerShell's
`if`, `foreach`, `try` and the like) are taken off the front of each piece, so a command inside braces, an `if`,
a loop, a `case` arm or a function body is checked like any other. A string a shell runs (`bash -c`, also in a
cluster of flags such as `-xc` or `-cx`; `sh -c`, `pwsh -Command`, `cmd /c`, `eval`, `Invoke-Expression`) is
parsed the same way.

What it cannot read, it asks about ("ask", not "allow"): a pipe, a here-document or a here-string into a shell or
an interpreter; inline code given to an interpreter (`python -c`, `node -e`, `perl -e`, ...) or an encoded
PowerShell command; a command word that is a variable this line does not set; a git or gh argument that is a
variable or a substitution where it could be a flag or a refspec; a redirection into a path inside the
repository that git does not ignore (a tracked file, or one that would be); and a line whose text names a
refused command (`git push`, `git commit`, `git reset`, `git clean`, `gh ... --admin`, `gh repo delete`) more
often than the parse found it (an alias, `find -exec`, `awk`'s system(), `env -S`).

It is a guard against mistakes, not a security boundary: a script file, an alias defined earlier in the
session or code that builds a command's words at run time passes it. When the command cannot be tokenized (an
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

DENY = "deny"
ASK = "ask"

PROTECTED_REPOS = ("dread-decomp-archive", "mpt-decomp")
# Programs that run their arguments as a command; the wrapped command is the one checked.
WRAPPERS = {"timeout", "time", "nice", "nohup", "stdbuf", "command", "builtin", "noglob", "exec",
            "sudo", "xargs", "env"}
POSIX_SHELLS = {"bash", "sh", "zsh", "dash", "ksh", "fish"}
PS_SHELLS = {"pwsh", "powershell"}
SHELLS = POSIX_SHELLS | PS_SHELLS | {"cmd"}
# Programs that run code given inline (`-c`, `-e`, ...) or on standard input.
INTERPRETERS = {"python", "python3", "py", "pypy", "pypy3", "node", "nodejs", "deno", "bun", "perl", "ruby",
                "php", "lua", "luajit", "rscript", "osascript", "tclsh", "wish"}
INLINE_FLAGS = {"-c", "-e", "-E", "--eval", "--print", "--command", "--exec", "-"}
INLINE_FLAGS_OF = {"php": {"-r"}, "node": {"-p"}, "nodejs": {"-p"}}
EVALS = {"eval", "invoke-expression", "iex"}
# Runners whose arguments name a command the hook cannot follow.
OPAQUE_RUNNERS = {"start-process", "saps", "start", "invoke-command", "icm"}

BASH_RESERVED_LEAD = {"!", "if", "then", "elif", "else", "while", "until", "do", "time", "{", "}", "fi", "done",
                      "esac", "[[", "]]"}
BASH_HEADERS = {"for", "select", "case", "function", "in", "coproc"}
PS_RESERVED_LEAD = {"if", "elseif", "else", "while", "until", "do", "try", "catch", "finally", "foreach", "for",
                    "switch", "function", "filter", "trap", "begin", "process", "end", "param", "return", "throw",
                    "{", "}", "!", "-not"}

# git global options that take the next word as their value.
GIT_GLOBAL_WITH_VALUE = {"-C", "-c", "--git-dir", "--work-tree", "--namespace", "--exec-path",
                         "--config-env", "--super-prefix", "--list-cmds", "--attr-source"}
# git commit options that take the next word as their value (long forms also accept "=value").
COMMIT_SHORT_WITH_VALUE = set("mFcCt")
COMMIT_LONG_WITH_VALUE = {"--message", "--file", "--reuse-message", "--reedit-message", "--fixup",
                          "--squash", "--author", "--date", "--template", "--trailer", "--cleanup",
                          "--pathspec-from-file"}
PUSH_SHORT_WITH_VALUE = set("o")
PUSH_LONG_WITH_VALUE = {"--repo", "--receive-pack", "--exec", "--push-option"}
# gh flags that take the next word as their value: a variable there is text, not a flag.
GH_WITH_VALUE = {"--body", "-b", "--title", "-t", "--body-file", "-F", "--base", "-B", "--head", "-H", "--repo",
                 "-R", "--jq", "-q", "--json", "--match-head-commit", "--subject", "--label", "-l", "--assignee",
                 "-a", "--reviewer", "-r", "--milestone", "-m", "--template", "--limit", "-L", "--state", "-s",
                 "--search", "--author", "--comment", "--branch", "--workflow", "-w", "--field", "-f",
                 "--raw-field", "--input", "--method", "-X", "--header", "--hostname", "--commit", "--ref"}


def _decision(kind, reason):
    return (kind, reason)


def _worst(decisions):
    """deny over ask over nothing."""
    for kind in (DENY, ASK):
        for d in decisions:
            if d and d[0] == kind:
                return d
    return None


def _literal(word):
    """Whether a word is the same text when the shell runs it (no variable, substitution or glob)."""
    return not re.search(r"[$`]|^~|[*?]|\{[^}]*,[^}]*\}", word)


# ---- parsing -----------------------------------------------------------------------------------

def join_continuations(text, shell="bash"):
    """A backslash (PowerShell: a backtick) ending a line joins it to the next, as the shell reads it."""
    if shell == "powershell":
        return re.sub(r"`\r?\n", "", text)
    return re.sub(r"\\\r?\n", "", text)


HEREDOC = re.compile(r"(?<!<)<<(?!<)-?\s*(['\"]?)([A-Za-z_][A-Za-z0-9_]*)\1")


def _strip_heredocs(text):
    """Drops here-document bodies: what reads one decides whether it is data (a commit message) or code (a
    shell), and the command that reads it keeps its `<<` operator."""
    out = []
    lines = text.split("\n")
    i = 0
    while i < len(lines):
        line = lines[i]
        out.append(line)
        i += 1
        for m in HEREDOC.finditer(line):
            delim = m.group(2)
            while i < len(lines) and lines[i].strip() != delim:
                i += 1
            if i < len(lines):
                out.append(lines[i].strip())
                i += 1
    return "\n".join(out)


PS_HERESTRING = re.compile(r"@(['\"])\r?\n(.*?)\r?\n\1@", re.S)


def _strip_herestrings(text):
    """PowerShell here-strings (@'...'@, @"..."@) as one word: their text is data (a commit message), except the
    $(...) subexpressions of an expandable one, which run and are returned to be parsed."""
    inner = []

    def sub(m):
        if m.group(1) == '"':
            inner.extend(_inner_commands(m.group(2)))
        return " HERESTRING "
    return PS_HERESTRING.sub(sub, text), inner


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
    """Command texts inside $(...) in one token (a quoted substitution stays inside its word)."""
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
    """What a command line runs: its simple commands (nested ones included), the redirection targets, and the
    reasons it could not be read all the way."""

    def __init__(self):
        self.commands = []   # argv lists
        self.targets = []    # paths written by a redirection
        self.asks = []       # reasons to ask

    def extend(self, other):
        self.commands += other.commands
        self.targets += other.targets
        self.asks += other.asks


class _Segment:
    def __init__(self, piped=False, called=False):
        self.words = []
        self.piped = piped        # its standard input is the previous command's output
        self.called = called      # PowerShell: after the call operator `&`
        self.heredoc = False      # reads a here-document or a here-string


def _is_redirect(tok):
    return bool(tok) and set(tok) <= set("<>&|") and ("<" in tok or ">" in tok)


def parse(text, shell="bash", depth=0):
    """Reads a command line (module docstring). Raises ValueError when the text cannot be tokenized."""
    result = Parse()
    if depth > 8:
        result.asks.append("commands nested more than 8 deep")
        return result
    text = _strip_heredocs(join_continuations(text, shell))
    if shell == "powershell":
        text, inner = _strip_herestrings(text)
        for code in inner:
            result.extend(parse(code, shell, depth + 1))
    if shell == "bash":
        # Backticks span several tokens, so they are found on the text (quoted or not).
        for inner in re.findall(r"`([^`]*)`", text):
            result.extend(parse(inner, shell, depth + 1))
    tokens = _tokens(text)
    segments = [_Segment()]
    i = 0
    while i < len(tokens):
        tok = tokens[i]
        nxt = tokens[i + 1] if i + 1 < len(tokens) else None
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
            for inner in _inner_commands(tok):
                result.extend(parse(inner, shell, depth + 1))
        i += 1

    variables = {}
    for seg in segments:
        words = _drop_reserved(seg.words, shell)
        if not words:
            continue
        # Assignments this line makes are remembered for a later `$NAME` command word.
        while words and re.fullmatch(r"[A-Za-z_][A-Za-z0-9_]*=.*", words[0], re.S):
            name, _, value = words.pop(0).partition("=")
            variables[name] = value
        if not words:
            continue
        words = [_expand(words[0], variables)] + words[1:]
        if shell == "powershell" and words[0].startswith(("$", "(", "@", "[")) and not seg.called:
            continue                             # an expression, not a call
        argv = _unwrap(words)
        if not argv:
            continue
        if _program(argv[0]) in ("git", "gh") and any(_program(w) == "xargs" for w in words[:len(words) - len(argv)]):
            result.asks.append(f"xargs {_program(argv[0])}: the arguments xargs adds cannot be read")
        if not _literal(argv[0]):
            result.asks.append(f"the command word '{argv[0]}' is not literal: what it runs cannot be read")
            continue
        prog = _program(argv[0])
        if seg.piped and _reads_stdin_code(prog, argv):
            result.asks.append(f"a pipe into {prog}: the code it runs cannot be read")
        if seg.heredoc and (prog in SHELLS or prog in INTERPRETERS or prog in EVALS):
            result.asks.append(f"a here-document or here-string into {prog}: the code it runs cannot be read")
        result.commands.append(argv)
        result.extend(_nested(prog, argv, shell, depth))
    return result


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


def _expand(word, variables):
    def sub(m):
        name = m.group(1) or m.group(2)
        return variables.get(name, m.group(0))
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
        out.extend(parse(" ".join(argv[1:]), "powershell" if prog != "eval" else shell, depth + 1))
    elif prog in POSIX_SHELLS:
        for k, a in enumerate(argv[1:], 1):
            if re.fullmatch(r"-[A-Za-z]*c[A-Za-z]*", a) or a == "--command":
                rest = [w for w in argv[k + 1:]]
                while rest and rest[0].startswith("-") and rest[0] not in ("-", "--"):
                    rest.pop(0)
                if rest and rest[0] == "--":
                    rest.pop(0)
                if rest:
                    out.extend(parse(rest[0], "bash", depth + 1))
                break
    elif prog in PS_SHELLS:
        for k, a in enumerate(argv[1:], 1):
            low = a.lower()
            if low.startswith(("-e", "/e")) and len(low) > 2 and "-encodedcommand".startswith(low.replace("/", "-")):
                out.asks.append(f"{prog} {a}: an encoded command cannot be read")
                break
            if low in ("-c", "/c") or (len(low) > 2 and "-command".startswith(low.replace("/", "-"))) \
                    or low == "-commandwithargs":
                out.extend(parse(" ".join(argv[k + 1:]), "powershell", depth + 1))
                break
    elif prog == "cmd":
        for k, a in enumerate(argv[1:], 1):
            if a.lower() in ("/c", "/k", "/r"):
                out.extend(parse(" ".join(argv[k + 1:]), "bash", depth + 1))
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
    """Drops leading variable assignments and wrapper programs."""
    argv = list(argv)
    while argv:
        if re.fullmatch(r"[A-Za-z_][A-Za-z0-9_]*=.*", argv[0], re.S):
            argv.pop(0)
            continue
        prog = _program(argv[0])
        if prog not in WRAPPERS:
            break
        argv.pop(0)
        # The wrapper's own options and, for timeout, its duration.
        while argv and (argv[0].startswith("-") or re.fullmatch(r"[0-9.]+[smhd]?", argv[0])
                        or (prog == "env" and "=" in argv[0])):
            argv.pop(0)
    return argv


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


def _hookspath_override(globals_):
    for k, a in enumerate(globals_):
        value = None
        if a == "-c" and k + 1 < len(globals_):
            value = globals_[k + 1]
        elif a.startswith("-c") and len(a) > 2:
            value = a[2:]
        elif a == "--config-env" and k + 1 < len(globals_):
            value = globals_[k + 1]
        elif a.startswith("--config-env="):
            value = a.split("=", 1)[1]
        if value is not None and value.lower().startswith("core.hookspath"):
            return True
    return False


def _options(args, short_with_value, long_with_value):
    """Splits a subcommand's arguments into option letters/names, positionals, and the words that are neither
    an option's value nor literal (a variable or substitution where a flag could be)."""
    shorts, longs, positionals, unread = [], [], [], []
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
            name = a.split("=", 1)[0]
            longs.append(name)
            if "=" not in a and name in long_with_value:
                i += 1
        elif a.startswith("-") and len(a) > 1:
            for j, ch in enumerate(a[1:], 1):
                shorts.append(ch)
                if ch in short_with_value:
                    if j == len(a) - 1:
                        i += 1
                    break
        else:
            positionals.append(a)
        i += 1
    return shorts, longs, positionals, unread


def _abbrev(name, full, shortest):
    """git accepts any unambiguous prefix of a long option."""
    return len(name) >= len(shortest) and full.startswith(name)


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


def check_commit(args):
    shorts, longs, _, unread = _options(args, COMMIT_SHORT_WITH_VALUE, COMMIT_LONG_WITH_VALUE)
    if "n" in shorts or any(_abbrev(l, "--no-verify", "--no-veri") for l in longs):
        return _decision(DENY, "git commit --no-verify / -n skips tools/hooks/pre-commit; "
                               "CLAUDE.md: never bypass it. Fix what the hook reports instead.")
    if unread:
        return _decision(ASK, f"git commit with '{unread[0]}' where a flag could be: the hook cannot read it.")
    return None


def check_push(args, globals_, cwd):
    shorts, longs, positionals, unread = _options(args, PUSH_SHORT_WITH_VALUE, PUSH_LONG_WITH_VALUE)
    if "f" in shorts or "--force" in longs or "--mirror" in longs:
        return _decision(DENY, "git push --force / -f / --mirror is refused (CLAUDE.md: never "
                               "force-push). --force-with-lease to a claude/* branch is allowed.")
    deleting = "d" in shorts or any(_abbrev(l, "--delete", "--del") for l in longs)
    remote = positionals[0] if positionals else None
    refspecs = positionals[1:]
    if remote is not None:
        lowered = remote.lower().rstrip("/")
        if lowered == "archive" or any(r in lowered for r in PROTECTED_REPOS):
            return _decision(DENY, f"pushing to '{remote}' is refused: the archive repository is "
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
    if "--all" in longs or "--tags" in longs or "--branches" in longs:
        asks.append("--all/--tags pushes more than one claude/* branch")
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


def check_gh(argv):
    args = argv[1:]
    if any(a == "--admin" or a.startswith("--admin=") for a in args):
        return _decision(DENY, "gh --admin bypasses the ruleset's required checks; CLAUDE.md: never "
                               "--admin. A pull request GitHub will not merge without it is not ready.")
    if _gh_words(args)[:2] == ["repo", "delete"]:
        return _decision(DENY, "gh repo delete is refused (the settings' deny rule, in any word order).")
    for k, a in enumerate(args):
        if not _literal(a) and not (k > 0 and args[k - 1] in GH_WITH_VALUE) and not re.match(r"--?[\w-]+=", a):
            return _decision(ASK, f"gh with '{a}' where a flag could be: the hook cannot read it.")
    return None


def check_argv(argv, cwd=None):
    argv = _unwrap(argv)
    if not argv:
        return None
    prog = _program(argv[0])
    if prog == "gh":
        return check_gh(argv)
    if prog != "git":
        return None
    globals_, rest = _git_split(argv)
    if _hookspath_override(globals_):
        return _decision(DENY, "git -c core.hooksPath=... replaces the project's hooks for this command; "
                               "CLAUDE.md: never bypass the pre-commit hook.")
    if not rest:
        return None
    sub, args = rest[0], rest[1:]
    if not _literal(sub) or not all(_literal(g) for g in globals_):
        return _decision(ASK, f"git with '{sub if not _literal(sub) else next(g for g in globals_ if not _literal(g))}'"
                              " where a subcommand or option could be: the hook cannot read it.")
    if sub == "commit":
        return check_commit(args)
    if any(a == "--no-verify" for a in args):
        return _decision(DENY, f"git {sub} --no-verify skips the project's hooks; CLAUDE.md: never --no-verify.")
    if sub == "push":
        return check_push(args, globals_, cwd)
    if sub == "clean":
        return _decision(DENY, "git clean deletes untracked files (the settings' deny rule, in any word order).")
    if sub == "reset":
        _, longs, _, unread = _options(args, set(), set())
        if any(_abbrev(l, "--hard", "--ha") for l in longs):
            return _decision(DENY, "git reset --hard discards work (the settings' deny rule, in any word order).")
        if unread:
            return _decision(ASK, f"git reset with '{unread[0]}': the hook cannot read it.")
    return None


# ---- what the parse did not read ---------------------------------------------------------------

_GIT_LEAD = r"(?<![\w.-])git(?:\.exe)?(?:\s+(?:-C|-c|--git-dir|--work-tree|--namespace)\s+\S+|\s+-\S+)*\s+"
PHRASES = {
    "git push": re.compile(_GIT_LEAD + r"push\b", re.I),
    "git commit": re.compile(_GIT_LEAD + r"commit\b", re.I),
    "git reset": re.compile(_GIT_LEAD + r"reset\b", re.I),
    "git clean": re.compile(_GIT_LEAD + r"clean\b", re.I),
    "gh --admin": re.compile(r"(?<![\w.-])gh(?:\.exe)?\s[^\n;&|]*--admin\b", re.I),
    "gh repo delete": re.compile(r"(?<![\w.-])gh(?:\.exe)?\s+repo\s+delete\b", re.I),
}


def _phrase_of(argv):
    argv = _unwrap(argv)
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
        if rest and f"git {rest[0]}" in PHRASES:
            return f"git {rest[0]}"
    return None


def unread_phrases(text, parsed, shell="bash"):
    """The refused commands the text names more often than the parse found them."""
    raw = _strip_heredocs(join_continuations(text, shell))
    if shell == "powershell":
        raw = _strip_herestrings(raw)[0]
    raw = raw.replace('"', " ").replace("'", " ")
    found = {}
    for argv in parsed.commands:
        p = _phrase_of(argv)
        if p:
            found[p] = found.get(p, 0) + 1
    out = []
    for name, rx in PHRASES.items():
        n = len(rx.findall(raw))
        if n > found.get(name, 0):
            out.append(f"the text names {name} {n} time(s) and the parse read {found.get(name, 0)}")
    return out


SAFE_TARGETS = {"/dev/null", "nul", "$null", "/dev/stdout", "/dev/stderr", "/dev/tty", "con"}


def _git_out(args, cwd):
    try:
        r = subprocess.run(["git", *args], cwd=cwd or None, capture_output=True, text=True, timeout=5)
    except (OSError, subprocess.SubprocessError, ValueError):
        return None
    return r


def tracked_target(target, cwd):
    """Why a redirection into `target` is asked about, or None: a path inside the repository that git does not
    ignore (a tracked file, or one that would be tracked). Unknown (a variable, no repository to ask) is asked."""
    if target.lower() in SAFE_TARGETS:
        return None
    if not _literal(target):
        return f"a redirection into '{target}', a path the hook cannot read"
    top = _git_out(["rev-parse", "--show-toplevel"], cwd)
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
RAW_FORCE = re.compile(r"--force(?![-\w])|--mirror\b|(?<![\w-])-[a-zA-Z]*f(?![\w-])|\s\+\S|:main\b")


def check_raw(text):
    """Used only when the command cannot be tokenized."""
    if RAW_GH.search(text) and "--admin" in text:
        return _decision(DENY, "unparsable command naming gh and --admin; refused (CLAUDE.md: never --admin).")
    if RAW_GIT.search(text):
        if "--no-verify" in text or re.search(r"core\.hookspath", text, re.I):
            return _decision(DENY, "unparsable command naming git and --no-verify/core.hooksPath; refused.")
        if re.search(r"\bpush\b", text) and RAW_FORCE.search(text):
            return _decision(DENY, "unparsable git push with a force flag, +refspec or :main; refused.")
        if re.search(r"\bclean\b", text) or re.search(r"\breset\b[^\n]*--hard", text):
            return _decision(DENY, "unparsable git clean or git reset --hard; refused.")
    if RAW_GH.search(text) and re.search(r"\brepo\s+delete\b", text):
        return _decision(DENY, "unparsable gh repo delete; refused.")
    if RAW_GIT.search(text) or RAW_GH.search(text):
        return _decision(ASK, "a command naming git or gh that cannot be tokenized (an unclosed quote?).")
    return None


def decide(command, cwd=None, shell="bash"):
    """The decision for one command line: None (no opinion) or (kind, reason), kind "deny" or "ask"."""
    if not isinstance(command, str) or not command.strip():
        return None
    try:
        parsed = parse(command, shell)
    except ValueError:
        return check_raw(join_continuations(command, shell))
    decisions = [check_argv(argv, cwd) for argv in parsed.commands]
    decisions += [_decision(ASK, a + ".") for a in parsed.asks]
    decisions += [_decision(ASK, a + ".") for a in unread_phrases(command, parsed, shell)]
    worst = _worst(decisions)
    if worst and worst[0] == DENY:
        return worst
    for target in parsed.targets:
        why = tracked_target(target, cwd)
        if why:
            decisions.append(_decision(ASK, why + "."))
    return _worst(decisions)


def hook_output(payload):
    """The hook's stdout for one PreToolUse payload (a dict), or None to print nothing."""
    tool = payload.get("tool_name")
    if tool not in ("Bash", "PowerShell"):
        return None
    tool_input = payload.get("tool_input") or {}
    result = decide(tool_input.get("command"), payload.get("cwd"), "powershell" if tool == "PowerShell" else "bash")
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
        command = ((payload.get("tool_input") or {}).get("command")) if isinstance(payload, dict) else None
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
