#!/usr/bin/env python3
"""PreToolUse hook for the Bash and PowerShell tools: refuses the git and gh commands CLAUDE.md forbids.

The permission rules in .claude/settings.json match a command's text with wildcards, so a flag in an
unexpected place or form slips past them. This hook reads the command line and decides deny, ask or nothing
(no opinion: the permission rules decide).

Two readers, the stricter wins (review of #1177, 2026-12-10). The first is main's reader as it stood before
this design (`bash_guard_legacy.py`, kept unchanged); its decision is a floor. The second, below, only adds:
for every input the hook returns the stricter of the two (deny over ask over nothing), so no command the old
reader refused or asked about is let through. Main's hook runs first on the same input, to its end as on main
(_legacy_hook: odd input included), and the stricter of the two is returned on every path, the new reader's
timeout and errors included. The hook process has one deadline, DEADLINE seconds from its creation (Claude
Code allows the hook 20): the new reader gets BUDGET seconds or what is left of them, none when nothing is; the
process ends with os._exit once it has printed its decision, so a reader still running cannot delay it.

Who may refuse (third review of #1177): a line is refused only when main's reader refuses it or when the second
reader parsed, as a command the shell runs (on the line or inside a command substitution), a command it
refuses. Text the second reader does not run as a command (a here-document body, a comment, quoted text, a
form it does not read, a line it did not finish) makes it ask at most.

The second reader refuses, as parsed commands:

  deny  gh ... --admin; gh repo delete
  deny  git commit --no-verify / -n (also in -an, -nm); git <any subcommand> --no-verify
  deny  git -c core.hooksPath=... (also --config-env, or through GIT_CONFIG_* variables)
  deny  git push --force / -f / --mirror / +refspec     (--force-with-lease stays allowed)
  deny  git push to main (claude/x:main, :main, HEAD on main, --delete main)
  deny  git push to the archive remote or repository, or to var-flotsam/MPT-Decomp
  deny  git send-pack with --force, --mirror, a +refspec or main
  deny  git reset --hard, git clean                     (the settings' deny rules, in any word order)

git accepts any unambiguous prefix of a subcommand's long option (`--mirr`, `--no-veri`, `--har`), so those
are matched by their prefixes. git's own options before the subcommand and gh's flags take no abbreviation.

It asks about:

  - git push of anything but a claude/* branch to origin, --all, --tags, --branches, --prune, a wildcard
    refspec, --receive-pack or --exec, or --repo; git send-pack; git remote set-url, add or rename; git
    update-ref; git branch deleting, moving or forcing main;
  - git config with two or more words that are not options, with --add, --replace-all, --unset*, --edit,
    --file, --global or --system (or -e, -f), or naming an alias., remote., url., core., include, push. or
    credential. key in any other shape than these, which have no opinion whatever the key:
    `git config core.hooksPath tools/hooks` (that value only) and the pure reads `--get <key>`,
    `--get-regexp <pattern>`, `--list`/`-l` (with optional --local, --show-origin);
  - git configuration on the command line (`-c`, `--config-env`, `--exec-path`) or through GIT_CONFIG*,
    GIT_SSH* or GIT_EXEC_PATH variables; 200 or more git options before the subcommand;
  - gh api with -X/--method other than GET, any -f/-F/--field/--raw-field/--input, or `graphql` (pflag
    clusters such as `-iXDELETE` are read letter by letter);
  - a variable (any name, PowerShell's `$1` too), parameter expansion, substitution, tilde expansion (an
    unquoted word starting with `~`), PowerShell parenthesised expression, glob or brace expansion: as the
    command word, anywhere in
    a git argument list, in a gh argument list (except gh's read-only commands: pr view/checks/diff/list/status,
    run view/list/watch, issue view/list), in the words a wrapper (`timeout`, `env`, `sudo`, ...) reads, in
    `find`'s arguments, or where a shell or an interpreter reads its options;
  - what it cannot read: a comment, a here-document or a `case` inside a command substitution, an escape inside
    a backtick substitution, an unclosed one, parentheses nested deeper than MAX_NESTING in one, `<( )` or
    `>( )`, `$'...'` with a backslash, `find -exec` (and -execdir, -ok,
    `fd -x`), `xargs`, awk, inline code given to an interpreter (`python -c`, `node -e`, `perl -e`, ...) or a
    shell (`bash -c`, `pwsh -Command`, `cmd /c`), a shell or interpreter reading code from standard input
    (no script, or `-` or a path under /dev/ or /proc/ as its script, normalised: _device_script),
    `eval`, `source` and `.`, PowerShell's `$( )`, `@( )`, `Invoke-Expression`, `Start-Process`,
    `Invoke-Command` and `&` of an expression or a script block, `env -S`; an unclosed quote;
  - a command run through a wrapper whose options it does not read (`strace`, `watch`, `flock`, ...);
  - a line whose raw text names a refused command or flag more often than the parse found it in real git and
    gh commands (below);
  - a redirection into a path inside the repository that git does not ignore, into a path that is a variable,
    and more than 8 redirections on one line;
  - a line it has not finished reading in its time (above), an error in the reader, and input that is not in
    the expected form;
  - a command read from a here-document body or a comment that would be refused as a real command;
  - forms it reads and asks about all the same: `$'...'` with no backslash (read as its literal, so a refused
    command spelled with it is refused) and a command substitution in an unquoted here-document body (its
    commands are judged as real ones).

What it cannot read asks; the raw text (quote characters and backslashes removed, read both with line
continuations joined and as it stands) is scanned for the denied phrases (`check_raw`) only to say why, and
that scan yields ask, never deny (`raw_ask`). Main's reader may still refuse such a line on its own.

The raw phrase count. The refused phrases are `git push`, `git commit`, `git reset`, `git clean`, `git config`,
`git remote`, `git send-pack`, `gh pr merge`, `gh repo delete`, `gh api`, and the words `--admin`,
`--no-verify` (and its prefixes) and `hooksPath`. The raw text is counted word by word; the parse is counted
over the real git and gh commands it found. When the text names a phrase more often than the parse found it (a
message that mentions one, an alias, `find -exec`, a line the reader skipped), the line is asked about. Nothing
is subtracted: a commit message or a pull request body naming a refused phrase is asked about too.

How a line is read. A small lexer reads quotes, escapes, `$name`, `${...}`, `$((...))`, comments, here-
documents and redirections as bash does (PowerShell's quotes, here-strings, backtick escapes and `--%` for
PowerShell), splits simple commands at every operator, grouping and reserved word, and records each word's
text and whether it is dynamic (a variable or other expansion, a glob or a brace expansion). A digit word is a
file descriptor only when it touches the redirection operator (`2>`). Nothing the lexer sets aside is dropped:
each line of a here-document body, each comment and the inside of `(( ))` are also read as command lines (best
effort: a line that does not tokenize there is left to the raw phrase count); a refusal there is an ask. A
command substitution (`$( )` or backticks, also inside double quotes, nested or in an unquoted here-document
body) and a PowerShell argument in parentheses are read strictly: its body is read as a command list and every
command in it is judged as a top-level one, so a refusal or an ask inside decides for the whole line; the word
that holds it is dynamic and follows the rules above for where it stands (fine as an assignment's value or an
echo argument, an ask in a git argument list). No variable is expanded.

The allow invariant: the hook has no opinion on a line only when (1) main's reader has none, (2) the line and
every command substitution in it were read with no form the reader cannot read (a set-aside line that does not
tokenize is skipped and left to the raw phrase count), (3) no check on any command it found asked or denied, (4)
no redirection target asked, and (5) the raw phrase count agrees with the parse. It is a guard against mistakes, not a security boundary. Out of scope: a script file's
contents (`bash x.sh`, `python x.py`), an alias or function defined in an earlier command or in git's
configuration files, a variable set in an earlier command, a program that runs a command named in its own option
(`tar --to-command`, `rsync -e`) when the text does not name a refused phrase, and words a program builds at run
time.

Input: the hook's JSON on stdin. Output: nothing (no opinion) or a hookSpecificOutput JSON with
permissionDecision "deny" or "ask"; the exit status is always 0.
"""

import importlib.util
import json
import os
import re
import subprocess
import sys
import threading
import time

_IMPORTED = time.monotonic()   # before main's reader is loaded: the fallback for the process's start
_START = None                  # where DEADLINE counts from: set by main(), so only the hook process has one


def _process_start():
    """The monotonic time at which this process was created, from the system where that is cheap (Windows'
    GetProcessTimes, Linux's /proc/self/stat), else the time this module was first read (fifth check of #1177,
    item 1). Never later than _IMPORTED."""
    try:
        if os.name == "nt":
            import ctypes
            from ctypes import wintypes
            k32 = ctypes.windll.kernel32
            created, ignored, now = wintypes.FILETIME(), wintypes.FILETIME(), wintypes.FILETIME()
            this = wintypes.HANDLE(-1)                    # GetCurrentProcess()'s pseudo-handle
            if k32.GetProcessTimes(this, ctypes.byref(created), ctypes.byref(ignored),
                                   ctypes.byref(ignored), ctypes.byref(ignored)):
                k32.GetSystemTimeAsFileTime(ctypes.byref(now))
                ticks = lambda t: (t.dwHighDateTime << 32) | t.dwLowDateTime  # noqa: E731 -- 100 ns units
                age = (ticks(now) - ticks(created)) / 1e7
                return min(_IMPORTED, time.monotonic() - age) if 0 <= age < 3600 else _IMPORTED
        else:
            with open("/proc/self/stat") as f:
                started = int(f.read().rsplit(")", 1)[1].split()[19]) / os.sysconf("SC_CLK_TCK")
            with open("/proc/uptime") as f:
                age = float(f.read().split()[0]) - started
            return min(_IMPORTED, time.monotonic() - age) if 0 <= age < 3600 else _IMPORTED
    except Exception:  # noqa: BLE001 -- the fallback below
        pass
    return _IMPORTED


DENY = "deny"
ASK = "ask"

BUDGET = 5.0        # seconds the new reader may take at most; past it the hook asks (or denies, below)
DEADLINE = 16.0     # seconds from the process's start after which the new reader is not started or is given up
MAX_NESTING = 64    # parentheses nested inside a command substitution that the reader reads; past it the hook asks
MAX_TARGETS = 8    # redirection targets looked up in git (about 60 ms each); past it the hook asks
MAX_GIT_LEAD = 200  # git options before a subcommand that the phrase count reads; past it every phrase counts
GH_WINDOW = 40      # words after `gh` the phrase count reads for its subcommand


def _load_legacy():
    path = os.path.join(os.path.dirname(os.path.abspath(__file__)), "bash_guard_legacy.py")
    spec = importlib.util.spec_from_file_location("bash_guard_legacy", path)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


_LEGACY = _load_legacy()


def _legacy_decide(command, cwd=None):
    """main's decision, unchanged (the floor). An error in it is what main's hook did then: its raw check."""
    try:
        return _LEGACY.decide(command, cwd)
    except Exception:  # noqa: BLE001 -- main's hook fell back the same way
        return _LEGACY.check_raw(command) if isinstance(command, str) else None


def _legacy_hook(payload):
    """What main's hook process decided for one payload (a dict), as main() ran it: its hook_output, and when that
    raised, its raw check as a deny; None where it printed nothing (or failed with nothing printed). The floor
    for every payload, odd input included (fourth review of #1177, item 8)."""
    try:
        out = _LEGACY.hook_output(payload)
    except Exception:  # noqa: BLE001 -- main's main() fell back the same way
        try:
            command = (payload.get("tool_input") or {}).get("command")
        except Exception:  # noqa: BLE001 -- main's hook then exited with an error and printed nothing
            return None
        result = _LEGACY.check_raw(command) if isinstance(command, str) else None
        return _decision(DENY, result[1]) if result else None
    if out is None:
        return None
    spec = out["hookSpecificOutput"]
    reason = spec["permissionDecisionReason"]
    return _decision(spec["permissionDecision"], reason[len("bash_guard: "):] if reason.startswith("bash_guard: ")
                     else reason)


PROTECTED_REPOS = ("dread-decomp-archive", "mpt-decomp")
# Programs that run their arguments as a command; the wrapped command is the one checked.
WRAPPERS = {"timeout", "time", "nice", "nohup", "stdbuf", "command", "builtin", "noglob", "exec",
            "sudo", "env", "winpty", "busybox"}
# A wrapper's own options that take the next word as their value.
WRAPPER_VALUES = {
    "timeout": {"-s", "--signal", "-k", "--kill-after"},
    "nice": {"-n", "--adjustment"},
    "stdbuf": {"-i", "-o", "-e", "--input", "--output", "--error"},
    "sudo": {"-u", "--user", "-g", "--group", "-C", "--close-from", "-h", "--host", "-p", "--prompt", "-U",
             "--other-user", "-r", "--role", "-t", "--type", "-D", "--chdir", "-R", "--chroot", "-T",
             "--command-timeout"},
    "env": {"-u", "--unset", "-C", "--chdir"},
    "exec": {"-a"},
}
# Programs that run a command after options the hook does not read: asked about.
ASK_WRAPPERS = {"strace", "ltrace", "valgrind", "gdb", "lldb", "watch", "script", "unbuffer", "flock", "ionice",
                "taskset", "chroot", "setsid", "doas", "runuser", "su", "chronic", "faketime", "firejail",
                "parallel", "nsenter", "unshare", "chrt", "prlimit", "systemd-run", "cpulimit", "entr",
                "hyperfine", "dbus-run-session", "catchsegv", "rr"}
POSIX_SHELLS = {"bash", "sh", "zsh", "dash", "ksh", "fish"}
PS_SHELLS = {"pwsh", "powershell"}
# Programs that run code given inline (`-c`, `-e`, ...) or on standard input.
INTERPRETERS = {"python", "python3", "py", "pypy", "pypy3", "node", "nodejs", "deno", "bun", "perl", "ruby",
                "php", "lua", "luajit", "rscript", "osascript", "tclsh", "wish"}
INLINE_FLAGS = {"-c", "-e", "-E", "--eval", "--print", "--command", "--exec", "-"}
INLINE_FLAGS_OF = {"php": {"-r"}, "node": {"-p"}, "nodejs": {"-p"}, "deno": {"eval"}}
# A script path that is standard input (fourth review of #1177, item 6).
STDIN_SCRIPTS = {"-", "/dev/stdin", "/dev/fd/0", "/proc/self/fd/0"}
VERSION_FLAGS = {"--version", "-V", "--help", "-h", "-v", "-version"}
AWKS = {"awk", "gawk", "mawk", "nawk"}
UNREADABLE_PROGRAMS = {"eval": "eval", "invoke-expression": "Invoke-Expression", "iex": "Invoke-Expression",
                       "source": "source", ".": "a script read with `.`", "xargs": "xargs",
                       "start-process": "Start-Process", "saps": "Start-Process", "start": "start",
                       "invoke-command": "Invoke-Command", "icm": "Invoke-Command"}
FIND_EXEC = {"-exec", "-execdir", "-ok", "-okdir"}
FD_EXEC = {"-x", "-X", "--exec", "--exec-batch"}

BASH_RESERVED_LEAD = {"!", "if", "then", "elif", "else", "while", "until", "do", "time", "{", "}", "fi", "done",
                      "esac", "[[", "]]", "coproc"}
BASH_HEADERS = {"for", "select", "case", "function", "in"}
BASH_DECLARERS = {"export", "declare", "typeset", "local", "readonly"}
PS_RESERVED_LEAD = {"if", "elseif", "else", "while", "until", "do", "try", "catch", "finally", "foreach", "for",
                    "switch", "function", "filter", "trap", "begin", "process", "end", "param", "return", "throw",
                    "!", "-not"}

# git global options that take the next word as their value. git reads these by their exact names (git.c,
# handle_options): no abbreviation.
GIT_GLOBAL_WITH_VALUE = {"-C", "-c", "--git-dir", "--work-tree", "--namespace", "--exec-path",
                         "--config-env", "--super-prefix", "--list-cmds", "--attr-source"}
# git commit options that take the next word as their value (long forms also accept "=value").
COMMIT_SHORT_WITH_VALUE = set("mFcCtu")
COMMIT_LONG_WITH_VALUE = {"--message", "--file", "--reuse-message", "--reedit-message", "--fixup",
                          "--squash", "--author", "--date", "--template", "--trailer", "--cleanup",
                          "--pathspec-from-file", "--local-user"}
PUSH_SHORT_WITH_VALUE = set("o")
PUSH_LONG_WITH_VALUE = {"--repo", "--receive-pack", "--exec", "--push-option"}
SEND_PACK_LONG_WITH_VALUE = {"--receive-pack", "--exec", "--push-option"}
# git config: keys and options that change what a later git command runs or where it pushes.
RISKY_CONFIG_KEYS = ("alias.", "remote.", "url.", "core.", "include", "push.", "credential.")
RISKY_CONFIG_FLAGS = ("--add", "--replace-all", "--unset", "--unset-all", "--edit", "--file", "--global",
                      "--system", "--rename-section", "--remove-section")
CONFIG_WRITE_WORDS = {"set", "unset", "edit", "rename-section", "remove-section"}
GIT_ENV = re.compile(r"^(?:\$env:)?GIT_(?:CONFIG\w*|SSH\w*|EXEC_PATH)\b", re.I)
GIT_REFUSED = ("push", "commit", "reset", "clean", "config", "remote", "send-pack")

# gh flags that take the next word as their value.
GH_WITH_VALUE = {"--body", "-b", "--title", "-t", "--body-file", "-F", "--base", "-B", "--head", "-H", "--repo",
                 "-R", "--jq", "-q", "--json", "--match-head-commit", "--subject", "--label", "-l", "--assignee",
                 "-a", "--reviewer", "-r", "--milestone", "-m", "--template", "--limit", "-L", "--state", "-s",
                 "--search", "--author", "--comment", "--branch", "--workflow", "-w", "--field", "-f",
                 "--raw-field", "--input", "--method", "-X", "--header", "--hostname", "--commit", "--ref",
                 "--interval", "-i", "--notes"}
# gh commands that only read: any argument may be a variable or a substitution.
GH_READ_ONLY = {("pr", "view"), ("pr", "checks"), ("pr", "diff"), ("pr", "list"), ("pr", "status"),
                ("run", "view"), ("run", "list"), ("run", "watch"), ("issue", "view"), ("issue", "list")}
# gh api's own flags (pflag): the short ones that take a value, and the long ones.
GH_API_SHORT_VALUE = set("XfFHpqt")
GH_API_LONG_VALUE = {"--method", "--field", "--raw-field", "--input", "--header", "--jq", "--template",
                     "--preview", "--cache", "--hostname"}


def _decision(kind, reason):
    return (kind, reason)


def _worst(decisions):
    """deny over ask over nothing."""
    for kind in (DENY, ASK):
        for d in decisions:
            if d and d[0] == kind:
                return d
    return None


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


def _brace_expansion(text):
    """Whether a word's source holds a brace expansion, `{a,b}` or `{1..3}` (read in one pass)."""
    open_, hit = False, False
    for k, ch in enumerate(text):
        if ch == "{":
            open_, hit = True, False
        elif open_ and (ch == "," or (ch == "." and text[k + 1:k + 2] == ".")):
            hit = True
        elif ch == "}":
            if open_ and hit:
                return True
            open_ = False
    return False


# ---- the lexer ---------------------------------------------------------------------------------

class Unreadable(Exception):
    """A form the hook does not read (module docstring): the line is asked about, or denied on its raw text."""


class Word:
    """One shell word: its text after quote removal (an expansion keeps its source text) and whether the shell
    could make it something else (a variable or other expansion, a glob, a brace expansion)."""
    __slots__ = ("text", "dynamic")

    def __init__(self, text, dynamic=False):
        self.text, self.dynamic = text, dynamic

    def __repr__(self):
        return f"Word({self.text!r}{', dynamic' if self.dynamic else ''})"


class Lexed:
    def __init__(self):
        self.commands = []   # (words, called): called is PowerShell's `&` before the command
        self.targets = []    # words redirected into
        self.extra = []      # (text, literal): lines set aside, also read as command lines; literal "ask": a
        #                      form read and asked about all the same (text is its name)


_BASH_OPS = ("<<<", "<<-", "&>>", ";;&", "<<", ">>", "&&", "||", ";;", ";&", "|&", "&>", ">&", "<&", "<>", ">|",
             ";", "&", "|", "(", ")", "<", ">")
_BASH_REDIRS = {"<<<", "<<-", "<<", ">>", "&>>", "&>", ">&", "<&", "<>", ">|", "<", ">"}
_BASH_BREAK = set(" \t\r\n;&|()<>")


def _skip_quoted(text, j, closer):
    """The index after the quote that closes a quoted run starting at j (bash rules, used inside `${...}` and
    `$((...))`); ValueError when it does not close."""
    n = len(text)
    while j < n:
        c = text[j]
        if c == closer:
            return j + 1
        if c == "\\" and closer == '"':
            j += 2
            continue
        j += 1
    raise ValueError("unclosed quote")


def _group_end(text, j, opener, closer):
    """The index after the `closer` that matches an `opener` at j - 1, skipping quotes; ValueError if none."""
    depth, n = 1, len(text)
    while j < n:
        c = text[j]
        if c in "'\"":
            j = _skip_quoted(text, j + 1, c)
            continue
        if c == "\\":
            j += 2
            continue
        if c == opener:
            depth += 1
        elif c == closer:
            depth -= 1
            if depth == 0:
                return j + 1
        j += 1
    raise ValueError(f"unclosed {opener}")


def _dq_end(text, j):
    """The index after the `"` closing a double-quoted run whose body starts at j, reading `$( )` and backticks
    inside it whole; ValueError if none."""
    n = len(text)
    while j < n:
        c = text[j]
        if c == "\\":
            j += 2
        elif c == '"':
            return j + 1
        elif text.startswith("$(", j):
            j = _subst_end(text, j + 2)
        elif c == "`":
            j = _bq_end(text, j + 1)
        else:
            j += 1
    raise ValueError('unclosed "')


def _bq_end(text, j):
    """The index after the backtick closing one whose body starts at j; ValueError if none."""
    n = len(text)
    while j < n:
        if text[j] == "\\":
            j += 2
        elif text[j] == "`":
            return j + 1
        else:
            j += 1
    raise ValueError("unclosed `")


_CASE_WORD = re.compile(r"(?:^|[\s;&|(])case\s")


def _subst_end(text, j):
    """The index after the `)` closing a `$(` whose body starts at j, read as bash reads it: quotes, escapes,
    nested substitutions and parentheses. A comment, a here-document or a `case` inside, where a `)` need not close
    anything, is not read (Unreadable); an unclosed one is a ValueError."""
    depth, n, start = 1, len(text), j
    word_start = True
    while j < n:
        c = text[j]
        if c == "\\":
            j, word_start = j + 2, False
            continue
        if c == "'":
            j, word_start = _skip_quoted(text, j + 1, "'"), False
            continue
        if c == '"':
            j, word_start = _dq_end(text, j + 1), False
            continue
        if c == "`":
            j, word_start = _bq_end(text, j + 1), False
            continue
        if c == "#" and word_start:
            raise Unreadable("a comment inside a command substitution")
        if text.startswith("<<", j) and not text.startswith("<<<", j):
            raise Unreadable("a here-document inside a command substitution")
        if c == "(":
            depth += 1
            if depth > MAX_NESTING:                       # each level is read again inside: quadratic past this
                raise Unreadable(f"parentheses nested more than {MAX_NESTING} deep in a command substitution")
        elif c == ")":
            depth -= 1
            if depth == 0:
                if _CASE_WORD.search(text[start:j]):
                    raise Unreadable("a case statement inside a command substitution")
                return j + 1
        word_start = c in " \t\r\n;&|()<>"
        j += 1
    raise ValueError("unclosed $(")


def _substitution(text, i, extra):
    """Reads a command substitution at text[i] (`$(` or a backtick): its body is set aside to be read strictly, as
    command lines of their own (read(): every command in it is judged as a top-level one). Returns (next index,
    source text)."""
    if text[i] == "`":
        end = _bq_end(text, i + 1)
        body = text[i + 1:end - 1]
        if "\\" in body:
            raise Unreadable("an escape inside a backtick substitution")
        if _subst_end(body + ")", 0) != len(body) + 1:
            raise Unreadable("a backtick substitution whose parentheses do not balance")
    else:
        end = _subst_end(text, i + 2)
        body = text[i + 2:end - 1]
    extra.append((body, None))
    return end, text[i:end]


def _dollar(text, i, literal, in_dq, extra):
    """Reads an expansion at text[i] == "$". Returns (next index, dynamic, source text)."""
    nxt = text[i + 1:i + 2]
    if literal and nxt in ("(", "'"):
        return i + 1, False, "$"                          # text in a line set aside
    if nxt == "'" and not in_dq:
        j = text.find("'", i + 2)
        if j < 0:
            raise ValueError("unclosed $'")
        if "\\" in text[i + 2:j]:
            raise Unreadable("$'...' quoting with an escape (its escapes can spell any word)")
        # no escape: the literal it is (fourth review, item 7), so a refused command spelled so is refused; the
        # line is asked about all the same, as it was before the form was read
        extra.append(("$'...' quoting", "ask"))
        return j + 1, False, text[i + 2:j]
    if nxt == '"' and not in_dq:
        return i + 1, False, ""
    if text.startswith("$((", i):
        j = _group_end(text, i + 2, "(", ")")
        body = text[i + 3:j - 1]
        if "$(" in body or "`" in body:
            raise Unreadable("a substitution inside $(( ))")
        extra.append((body.rstrip(")"), True))
        return j, True, text[i:j]
    if nxt == "(":
        j, source = _substitution(text, i, extra)
        return j, True, source
    if nxt == "{":
        j = _group_end(text, i + 2, "{", "}")
        body = text[i:j]
        if not literal and ("$(" in body or "`" in body or "<(" in body or ">(" in body):
            raise Unreadable("a substitution inside ${ }")
        return j, True, body
    m = re.match(r"[A-Za-z_][A-Za-z0-9_]*|[0-9@*#?$!-]", text[i + 1:i + 65])
    if m:
        return i + 1 + len(m.group(0)), True, "$" + m.group(0)
    return i + 1, False, "$"


def _dq_bash(text, i, buf, literal, extra):
    """Reads a double-quoted run whose opening quote is at i - 1. Returns (next index, dynamic)."""
    dyn, n = False, len(text)
    while i < n:
        c = text[i]
        if c == '"':
            return i + 1, dyn
        if c == "\\" and i + 1 < n and text[i + 1] in '$`"\\\n':
            if text[i + 1] != "\n":
                buf.append(text[i + 1])
            i += 2
            continue
        if c == "`":
            if not literal:
                i, source = _substitution(text, i, extra)
                buf.append(source)
                dyn = True
                continue
            buf.append(c)
            i += 1
            continue
        if c == "$":
            i, d, piece = _dollar(text, i, literal, True, extra)
            buf.append(piece)
            dyn |= d
            continue
        buf.append(c)
        i += 1
    raise ValueError('unclosed "')


def _word_bash(text, i, literal, extra):
    """Reads one bash word at i. Returns (Word, next index, whether it is a bare number)."""
    n = len(text)
    # `shape` is the word with each quoted run and expansion as "x": globs and braces count only unquoted.
    buf, dyn, quoted, shape = [], False, False, []
    while i < n:
        c = text[i]
        if c in _BASH_BREAK:
            if c in "<>" and text[i + 1:i + 2] == "(":
                raise Unreadable("a <( ) or >( ) process substitution")
            break
        if c == "\\":
            if text[i + 1:i + 2] == "\n":
                i += 2
                continue
            if text[i + 1:i + 3] == "\r\n":
                i += 3
                continue
            buf.append(text[i + 1:i + 2])
            shape.append("x")
            quoted, i = True, i + 2
            continue
        if c == "'":
            j = text.find("'", i + 1)
            if j < 0:
                raise ValueError("unclosed '")
            buf.append(text[i + 1:j])
            shape.append("x")
            quoted, i = True, j + 1
            continue
        if c == '"':
            i, d = _dq_bash(text, i + 1, buf, literal, extra)
            shape.append("x")
            quoted, dyn = True, dyn or d
            continue
        if c == "`":
            if not literal:
                i, source = _substitution(text, i, extra)
                buf.append(source)
                shape.append("x")
                dyn = True
                continue
            buf.append(c)
            shape.append("x")
            i += 1
            continue
        if c == "$":
            i, d, piece = _dollar(text, i, literal, False, extra)
            buf.append(piece)
            shape.append("x")
            dyn |= d
            continue
        buf.append(c)
        shape.append(c)
        i += 1
    uq = "".join(shape)
    if "*" in uq or "?" in uq or ("[" in uq and "]" in uq[uq.index("["):]) or _brace_expansion(uq):
        dyn = True
    if uq.startswith("~"):
        dyn = True                                        # a tilde expansion: $HOME, $PWD, $OLDPWD, a user's home
    word = Word("".join(buf), dyn)
    return word, i, (not quoted and not dyn and word.text.isdigit())


def _op_at(text, i, ops):
    for op in ops:
        if text.startswith(op, i):
            return op
    return None


def _skip_blanks(text, i):
    while i < len(text) and text[i] in " \t\r":
        i += 1
    return i


def _heredoc_substitutions(line, extra):
    """Sets aside each command substitution of a line of an unquoted here-document body: the shell runs it when
    it reads the body, so it is read strictly as commands that run (fourth review of #1177, item 7), and the line
    is asked about all the same (lex_bash), as it was before it was read. Quotes are
    text there; a backslash escapes `$` and a backtick. Inside `$(( ))` or `${ }` it is not read: Unreadable."""
    i, n = 0, len(line)
    while i < n:
        c = line[i]
        if c == "\\":
            i += 2
            continue
        if line.startswith("$((", i) or line.startswith("${", i):
            raise Unreadable("a substitution inside $(( )) or ${ } in a here-document body")
        if c == "`" or line.startswith("$(", i):
            i, _ = _substitution(line, i, extra)
            continue
        i += 1


def lex_bash(text, literal=False):
    """Reads bash text into simple commands (Lexed). `literal` reads a line set aside (a quoted here-document
    body, a comment): backticks, `$(` and `$'` in it are text. Raises Unreadable or ValueError (unclosed)."""
    out = Lexed()
    cur, heredocs = [], []
    i, n = 0, len(text)

    def end():
        nonlocal cur
        if cur:
            out.commands.append((cur, False))
        cur = []

    while i < n:
        c = text[i]
        if c in " \t\r":
            i += 1
            continue
        if c == "\\" and text[i + 1:i + 2] == "\n":
            i += 2
            continue
        if c == "\n":
            end()
            i += 1
            for delim, quoted, strip in heredocs:
                while i < n:
                    j = text.find("\n", i)
                    stop = n if j < 0 else j
                    line = text[i:stop]
                    i = n if j < 0 else j + 1
                    if (line.lstrip("\t") if strip else line) == delim:
                        break
                    if not quoted and not literal and ("`" in line or "$(" in line):
                        _heredoc_substitutions(line, out.extra)
                        out.extra.append(("a command substitution in a here-document body", "ask"))
                    out.extra.append((line, True))
            heredocs = []
            continue
        if c == "#":
            j = text.find("\n", i)
            stop = n if j < 0 else j
            out.extra.append((text[i + 1:stop], True))
            i = stop
            continue
        if c == "(" and text[i + 1:i + 2] == "(" and (not cur or [w.text for w in cur] == ["for"]):
            j = _group_end(text, i + 1, "(", ")")
            body = text[i + 2:j - 1]
            if not literal and ("$(" in body or "`" in body):
                raise Unreadable("a substitution inside (( ))")
            out.extra.append((body.rstrip(")"), True))
            cur = []
            i = j
            continue
        if c in "<>" and text[i + 1:i + 2] == "(":
            raise Unreadable("a <( ) or >( ) process substitution")
        op = _op_at(text, i, _BASH_OPS)
        if op:
            i += len(op)
            if op not in _BASH_REDIRS:
                end()
                continue
            i = _skip_blanks(text, i)
            if i >= n or text[i] in "\n;&|()<>":
                raise ValueError(f"{op} without a word")
            src = i
            word, i, _ = _word_bash(text, i, True if op in ("<<", "<<-") else literal, out.extra)
            if op in ("<<", "<<-"):
                quoted = any(q in text[src:i] for q in "'\"\\")
                heredocs.append((word.text, quoted, op == "<<-"))
            elif op in (">&", "<&") and (word.text.isdigit() or word.text == "-") and not word.dynamic:
                pass                                      # a duplicated descriptor
            elif op not in ("<", "<<<"):
                out.targets.append(word)
            continue
        word, i, number = _word_bash(text, i, literal, out.extra)
        if number and i < n and text[i] in "<>":
            continue                                      # a file descriptor touching its operator: 2>
        cur.append(word)
    end()
    return out


_PS_SINGLE = "'‘’‚‛"
_PS_DOUBLE = '"“”„'
_PS_BREAK = set(" \t\r\n;&|(){}<>")


def _ps_dollar(text, i, literal):
    nxt = text[i + 1:i + 2]
    if nxt == "(" and not literal:
        raise Unreadable("a PowerShell $( ) subexpression")
    if nxt == "{":
        j = text.find("}", i)
        if j < 0:
            raise ValueError("unclosed ${")
        return j + 1, True, text[i:j + 1]
    m = re.match(r"[A-Za-z0-9_?^$][A-Za-z0-9_:]*", text[i + 1:i + 129])     # any name: $1 too
    if m:
        return i + 1 + len(m.group(0)), True, "$" + m.group(0)
    return i + 1, False, "$"


def _word_ps(text, i, literal, out):
    """Reads one PowerShell word at i. Returns (Word, next index, whether it is a stream number)."""
    n = len(text)
    buf, dyn, quoted = [], False, False
    while i < n:
        c = text[i]
        if c in _PS_BREAK:
            break
        if c == "`":
            if text[i + 1:i + 2] == "\n":
                i += 2
                continue
            if text[i + 1:i + 3] == "\r\n":
                i += 3
                continue
            buf.append(text[i + 1:i + 2])
            quoted, i = True, i + 2
            continue
        if c == "@" and text[i + 1:i + 2] in ("'", '"') and text[i + 2:i + 4].lstrip("\r")[:1] == "\n":
            closer = "\n" + text[i + 1] + "@"
            j = text.find(closer, i + 2)
            if j < 0:
                raise ValueError("unclosed here-string")
            body = text[i + 2:j]
            if text[i + 1] == '"' and not literal and "$(" in body:
                raise Unreadable("a $( ) subexpression in a here-string")
            out.extra.extend((line, True) for line in body.split("\n"))
            buf.append(body)
            quoted, dyn = True, dyn or (text[i + 1] == '"' and "$" in body)
            i = j + len(closer)
            continue
        if c == "@" and text[i + 1:i + 2] == "(" and not literal:
            raise Unreadable("a PowerShell @( ) subexpression")
        if c in _PS_SINGLE:
            j = i + 1
            while True:
                if j >= n:
                    raise ValueError("unclosed '")
                if text[j] in _PS_SINGLE:
                    if text[j + 1:j + 2] in _PS_SINGLE and text[j + 1:j + 2]:
                        buf.append("'")
                        j += 2
                        continue
                    break
                buf.append(text[j])
                j += 1
            quoted, i = True, j + 1
            continue
        if c in _PS_DOUBLE:
            j = i + 1
            while True:
                if j >= n:
                    raise ValueError('unclosed "')
                d = text[j]
                if d == "`":
                    buf.append(text[j + 1:j + 2])
                    j += 2
                    continue
                if d in _PS_DOUBLE:
                    if text[j + 1:j + 2] in _PS_DOUBLE and text[j + 1:j + 2]:
                        buf.append('"')
                        j += 2
                        continue
                    break
                if d == "$":
                    j, dd, piece = _ps_dollar(text, j, literal)
                    buf.append(piece)
                    dyn |= dd
                    continue
                buf.append(d)
                j += 1
            quoted, i = True, j + 1
            continue
        if c == "$":
            i, d, piece = _ps_dollar(text, i, literal)
            buf.append(piece)
            dyn |= d
            continue
        if c == "@" and re.match(r"[A-Za-z_]", text[i + 1:i + 2]):
            dyn = True                                    # splatting
        if c == "~" and not buf and not quoted:
            dyn = True                                    # a home directory the shell fills in
        if c in ",*?[":
            dyn = True                                    # an array, or a wildcard a cmdlet expands
        buf.append(c)
        i += 1
    word = Word("".join(buf), dyn)
    return word, i, (not quoted and (word.text == "*" or (not dyn and word.text.isdigit())))


def lex_ps(text, literal=False):
    """Reads PowerShell text into simple commands (Lexed)."""
    out = Lexed()
    cur, called = [], False
    i, n = 0, len(text)

    def end():
        nonlocal cur, called
        if cur:
            out.commands.append((cur, called))
        cur, called = [], False

    while i < n:
        c = text[i]
        if c in " \t\r":
            i += 1
            continue
        if c == "`" and text[i + 1:i + 2] == "\n":
            i += 2
            continue
        if c == "\n":
            end()
            i += 1
            continue
        if c == "<" and text[i + 1:i + 2] == "#":
            j = text.find("#>", i + 2)
            stop = n if j < 0 else j
            out.extra.extend((line, True) for line in text[i + 2:stop].split("\n"))
            i = n if j < 0 else j + 2
            continue
        if c == "#":
            j = text.find("\n", i)
            stop = n if j < 0 else j
            out.extra.append((text[i + 1:stop], True))
            i = stop
            continue
        if text.startswith("--%", i) and (i + 3 >= n or text[i + 3] in " \t\r\n"):
            j = text.find("\n", i)
            stop = n if j < 0 else j
            for piece in text[i + 3:stop].split():
                cur.append(Word(piece.strip('"'), "%" in piece))
            i = stop
            continue
        if c == "&" and text[i + 1:i + 2] != "&":
            if not cur:
                called = True
                if text[_skip_blanks(text, i + 1):][:1] in ("(", "{"):
                    raise Unreadable("PowerShell's & of an expression or a script block")
            else:
                end()
            i += 1
            continue
        if c in ">" or (c == "<"):
            op = ">>" if text.startswith(">>", i) else c
            i += len(op)
            if text[i:i + 1] == "&":
                i += 1
                _, i, _ = _word_ps(text, i, literal, out)
                continue
            i = _skip_blanks(text, i)
            if i >= n or text[i] in "\n;|(){}":
                raise ValueError("redirection without a word")
            word, i, _ = _word_ps(text, i, literal, out)
            if op != "<":
                out.targets.append(word)
            continue
        if c == "(" and cur and cur[0].text.lower() not in PS_RESERVED_LEAD:
            # an argument that is a parenthesised expression: its value is computed, so the word is dynamic, and
            # its inside is read strictly as commands that run (fourth review of #1177, item 5)
            j = _group_end(text, i + 1, "(", ")")
            out.extra.append((text[i + 1:j - 1], None))
            cur.append(Word(text[i:j], True))
            i = j
            continue
        op = _op_at(text, i, ("&&", "||", ";", "|", "(", ")", "{", "}"))
        if op:
            end()
            i += len(op)
            continue
        word, i, number = _word_ps(text, i, literal, out)
        if number and i < n and text[i] == ">":
            continue                                      # a stream number touching its operator: 2>
        cur.append(word)
    end()
    return out


# ---- commands ----------------------------------------------------------------------------------

def _program(word):
    name = re.split(r"[\\/]", word)[-1].lower()
    return name[:-4] if name.endswith(".exe") else name


NAME_VALUE = re.compile(r"([A-Za-z_][A-Za-z0-9_]*)\+?=(.*)", re.S)
PS_ASSIGN = re.compile(r"\$[\w:{}?]+(?:\[.*\])?(?:\.\w+)*$")


class Command:
    """A simple command after reserved words, assignments and wrappers: its words and why to ask about it."""
    __slots__ = ("words", "asks", "unreadable")

    def __init__(self, words, asks, unreadable):
        self.words, self.asks, self.unreadable = words, asks, unreadable

    @property
    def texts(self):
        return [w.text for w in self.words]


def _unwrap(words, shell):
    """Drops reserved words, assignments and wrapper programs. Returns (words, asks, unreadable)."""
    words, asks = list(words), []
    reserved = PS_RESERVED_LEAD if shell == "powershell" else BASH_RESERVED_LEAD
    while words:
        w = words[0]
        low = w.text.lower()
        if not w.dynamic and low in reserved:
            words.pop(0)
            continue
        if shell != "powershell" and not w.dynamic and low in BASH_HEADERS:
            # `function f {`, `for x in a; do`: what follows an opening word in the same piece is a command.
            opener = next((k for k, x in enumerate(words) if not x.dynamic and x.text in ("{", "do", "then")), None)
            if opener is None:
                return [], asks, None
            words = words[opener + 1:]
            continue
        if shell != "powershell" and not w.dynamic and low in BASH_DECLARERS:
            for a in words[1:]:
                if GIT_ENV.match(a.text):
                    asks.append(f"{low} {a.text}: a GIT_CONFIG*, GIT_SSH* or GIT_EXEC_PATH variable changes what "
                                "git runs")
            return [], asks, None
        if shell != "powershell":
            m = NAME_VALUE.fullmatch(w.text)
            if m and not w.text.startswith("="):
                if GIT_ENV.match(m.group(1)):
                    asks.append(f"{m.group(1)}=...: a GIT_CONFIG*, GIT_SSH* or GIT_EXEC_PATH variable changes "
                                "what git runs")
                words.pop(0)
                continue
        else:
            head = w.text
            if PS_ASSIGN.match(head) and len(words) > 1 and words[1].text in ("=", "+=", "-=", "*=", "/=", "??="):
                if GIT_ENV.match(head):
                    asks.append(f"{head}: a GIT_CONFIG*, GIT_SSH* or GIT_EXEC_PATH variable changes what git runs")
                words = words[2:]
                continue
            m = re.match(r"(\$[\w:]+)=(.*)", head, re.S)
            if m:
                if GIT_ENV.match(m.group(1)):
                    asks.append(f"{m.group(1)}: a GIT_CONFIG*, GIT_SSH* or GIT_EXEC_PATH variable changes what "
                                "git runs")
                rest = m.group(2)
                words = ([Word(rest, w.dynamic)] if rest else []) + words[1:]
                continue
        prog = _program(w.text)
        if w.dynamic:
            return words, asks, None
        if prog in ASK_WRAPPERS and len(words) > 1:
            asks.append(f"{prog} runs a command after options the hook does not read")
            return words, asks, None
        if prog not in WRAPPERS:
            break
        words.pop(0)
        values = WRAPPER_VALUES.get(prog, set())
        while words:
            a = words[0]
            if a.dynamic:
                asks.append(f"'{a.text}' in {prog}'s words could be an option or the command")
                return words, asks, None
            if a.text == "--":
                words.pop(0)
                break
            if prog == "env" and (a.text.startswith("-S") or a.text.startswith("--split-string")):
                return [], asks, "env -S, which splits a string into a command"
            if a.text.startswith("-") and len(a.text) > 1:
                words.pop(0)
                if a.text in values and words:
                    if words[0].dynamic:
                        asks.append(f"'{words[0].text}' in {prog}'s words could be an option or the command")
                        return words, asks, None
                    words.pop(0)
                continue
            if prog == "env" and NAME_VALUE.fullmatch(a.text):
                if GIT_ENV.match(a.text):
                    asks.append(f"env {a.text}: a GIT_CONFIG*, GIT_SSH* or GIT_EXEC_PATH variable changes what "
                                "git runs")
                words.pop(0)
                continue
            break
        if prog == "timeout" and words:
            words.pop(0)                                  # the duration
    return words, asks, None


def _device_script(path):
    """Whether a script path may be standard input or another device: `-`, or a path that, normalised (`//`,
    `/./` and `..` collapsed, leading zeros of a number dropped), is under /dev/ or /proc/: an absolute one, or a
    relative one whose `..` climb above where it starts (fifth check of #1177, item 2)."""
    if path in STDIN_SCRIPTS:
        return True
    rooted = path[:1] in ("/", "\\")
    parts = []
    for part in re.split(r"[\\/]+", path.lower()):
        if part in ("", "."):
            continue
        if part == "..":
            if parts:
                parts.pop()
            else:
                rooted = True                                 # climbed out of the starting directory
            continue
        parts.append((part.lstrip("0") or "0") if part.isdigit() else part)
    return rooted and bool(parts) and parts[0] in ("dev", "proc")


def _code_reader(prog, texts, dyn):
    """Why a shell or an interpreter command runs code the hook does not read (inline, on standard input, or
    after an option that is a variable), or None when it runs a script file."""
    args = texts[1:]
    if any(a in VERSION_FLAGS for a in args) and len(args) == 1:
        return None
    skip = False
    for k, a in enumerate(args, 1):
        if dyn[k]:
            return f"{prog} with '{a}' where it reads its options"
        if skip:
            skip = False
            continue
        low = a.lower()
        if _device_script(low) and prog not in PS_SHELLS:
            return f"{prog} {a}: a script under /dev or /proc may be standard input"   # #1177, item 6
        if prog in POSIX_SHELLS:
            if a in ("-s", "-") or (a.startswith("-") and not a.startswith("--") and "c" in a[1:]) \
                    or (a.startswith("+") and "c" in a[1:]):
                return f"{prog} {a} runs code given inline or on standard input"
            if a in ("-o", "+o", "-O", "+O", "--rcfile", "--init-file"):
                skip = True
                continue
            if a.startswith("-") or a.startswith("+"):
                continue
            return None
        if prog in PS_SHELLS:
            if low in ("-file", "-f"):
                if k < len(args) and _device_script(args[k].lower()):
                    return f"{prog} {a} {args[k]} reads code from standard input"
                return None
            if low in ("-executionpolicy", "-ep", "-ex", "-workingdirectory", "-wd", "-configurationname",
                       "-windowstyle", "-w", "-outputformat", "-of", "-inputformat", "-if"):
                skip = True
                continue
            if low.startswith("-c") or low.startswith("-e") or low == "-":
                return f"{prog} {a} runs code given inline"
            if a.startswith("-"):
                continue
            return f"{prog} {a}: a command, not a script file"
        if prog == "cmd":
            if low.lstrip("/") in ("c", "k", "r") or low.startswith(("/c", "/k", "//c", "//k")):
                return "cmd /c"
            continue
        # an interpreter
        if a in INLINE_FLAGS or a in INLINE_FLAGS_OF.get(prog, ()) or a.startswith(("--eval=", "--print=")):
            return f"{prog} {a} runs code given inline or on standard input"
        if prog in ("python", "python3", "py", "pypy", "pypy3") and a.startswith("-") and not a.startswith("--"):
            letters = a[1:]
            if "c" in letters.split("m", 1)[0]:
                return f"{prog} {a} runs code given inline"
            if "m" in letters:
                return None
            continue
        if prog in ("perl", "ruby") and a.startswith("-") and not a.startswith("--") and \
                ("e" in a[1:] or "E" in a[1:]):
            return f"{prog} {a} runs code given inline"
        if a.startswith("-"):
            continue
        return None
    if prog == "cmd":
        return None if len(args) else "cmd reading commands from standard input"
    return f"{prog} reads code from standard input"


def command_of(words, called, shell):
    """The Command a simple command runs, or None when it runs nothing the hook checks. An entry of its asks
    that starts with "deny: " is a refusal."""
    hooks = [w.text for w in words if GIT_ENV.match(w.text.split("=", 1)[0])] and \
        any("core.hookspath" in w.text.lower() for w in words)
    words, asks, unreadable = _unwrap(words, shell)
    if hooks:
        asks.insert(0, "deny: GIT_CONFIG_* naming core.hooksPath replaces the project's hooks; CLAUDE.md: never "
                       "bypass the pre-commit hook")
    if unreadable:
        return Command(words, asks, unreadable)
    if not words:
        return Command([], asks, None) if asks else None
    head = words[0]
    if head.dynamic:
        if shell == "powershell" and not called:
            return Command([], asks, None) if asks else None     # an expression, not a command
        return Command([], asks + [f"the command word '{head.text}' is a variable or other expansion"], None)
    prog = _program(head.text)
    texts = [w.text for w in words]
    dyn = [w.dynamic for w in words]
    if prog in UNREADABLE_PROGRAMS:
        return Command(words, asks, UNREADABLE_PROGRAMS[prog])
    if prog in AWKS and "-f" not in texts[1:]:
        return Command(words, asks, f"{prog}, whose program can run commands (system())")
    if prog == "find":
        if any(t in FIND_EXEC for t in texts[1:]):
            return Command(words, asks, "find -exec (or -execdir, -ok)")
        if any(dyn[1:]):
            asks.append("find with a variable or other expansion where -exec could be")
    if prog == "fd" and any(t in FD_EXEC or t.startswith(("--exec=", "--exec-batch=")) for t in texts[1:]):
        return Command(words, asks, "fd -x/--exec")
    if prog in POSIX_SHELLS | PS_SHELLS | {"cmd"} | INTERPRETERS:
        why = _code_reader(prog, texts, dyn)
        if why == "cmd /c":
            # A plain command line (no operator, escape, variable or quote of cmd's own) is read as one command.
            k = next(k for k, t in enumerate(texts)
                     if k and t.startswith("/") and t.lower().lstrip("/")[:1] in ("c", "k", "r"))
            payload = " ".join(texts[k + 1:]) if texts[k].lower().lstrip("/") in ("c", "k", "r") \
                else texts[k].lstrip("/")[1:] + " " + " ".join(texts[k + 1:])
            if any(ch in payload for ch in '&|^%<>()"!') or any(dyn[k + 1:]):
                return Command(words, asks, "cmd /c with a command line the hook does not read")
            inner = command_of([Word(t) for t in payload.split()], False, "cmd")
            if inner is not None:
                inner.asks[:0] = asks
            return inner
        if why:
            return Command(words, asks, why)
    return Command(words, asks, None)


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
    """Splits a subcommand's arguments into option letters, long option words, positionals, and the values of
    the options that take one (keyed `-x` or the long option's full name)."""
    shorts, longs, positionals, values = [], [], [], {}
    i = 0
    while i < len(args):
        a = args[i]
        if a == "--":
            positionals += args[i + 1:]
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
    return shorts, longs, positionals, values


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
    # `--f` and `--force-` are ambiguous to git (it refuses them); they are refused here as the force they spell.
    return "f" in shorts or any(_abbrev(l, "--force-", "--f") or _abbrev(l, "--mirror", "--m") for l in longs)


def check_commit(args):
    shorts, longs, _, _ = _options(args, COMMIT_SHORT_WITH_VALUE, COMMIT_LONG_WITH_VALUE)
    if "n" in shorts or any(_abbrev(l, "--no-verify", "--no-v") for l in longs):
        return _decision(DENY, "git commit --no-verify / -n skips tools/hooks/pre-commit; "
                               "CLAUDE.md: never bypass it. Fix what the hook reports instead.")
    return None


def check_push(args, globals_, cwd):
    shorts, longs, positionals, values = _options(args, PUSH_SHORT_WITH_VALUE, PUSH_LONG_WITH_VALUE)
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
    asks = []
    if any(_abbrev(l, "--all", "--al") or _abbrev(l, "--tags", "--ta") or _abbrev(l, "--branches", "--br")
           for l in longs):
        asks.append("--all/--tags/--branches pushes more than one claude/* branch")
    if any(_abbrev(l, "--prune", "--pru") for l in longs):
        asks.append("--prune deletes remote branches")
    if any(_abbrev(l, "--receive-pack", "--rec") or _abbrev(l, "--exec", "--exe") for l in longs):
        asks.append("--receive-pack/--exec names the program the remote runs")
    if values.get("--repo"):
        asks.append("--repo names the remote")
    if any("*" in s for s in refspecs):
        asks.append("a wildcard refspec pushes more than one branch")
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
    shorts, longs, positionals, _ = _options(args, set(), SEND_PACK_LONG_WITH_VALUE)
    specs = positionals[1:]
    if _forcing(shorts, longs) or any(s.startswith("+") for s in specs) \
            or any(_branch_of(s.partition(":")[2] or s) in ("main", "master") for s in specs):
        return _decision(DENY, "git send-pack with --force, --mirror, a +refspec or main is a forced push "
                               "(CLAUDE.md: never force-push; main changes only through a merged pull request).")
    return _decision(ASK, "git send-pack writes refs on a remote below git push's checks.")


def check_config(args):
    """git config that writes, or that names a key changing what a later command runs or where it pushes. Exactly
    these shapes have no opinion: the documented once-per-clone `git config core.hooksPath tools/hooks` (that
    value only), and the pure reads `--get <key>`, `--get-regexp <pattern>` and `--list`/`-l`, each with optional
    `--local` and `--show-origin` and nothing else."""
    if len(args) == 2 and args[0].lower() == "core.hookspath" and args[1] == "tools/hooks":
        return None
    rest = [a for a in args if a not in ("--local", "--show-origin")]
    if rest in (["--list"], ["-l"]) or (len(rest) == 2 and rest[0] in ("--get", "--get-regexp")
                                         and not rest[1].startswith("-")):
        return None
    words = [a for a in args if not a.startswith("-")]
    flags = [a.split("=", 1)[0] for a in args if a.startswith("--")]
    shorts = "".join(a[1:] for a in args if a.startswith("-") and not a.startswith("--"))
    why = None
    if len(words) >= 2:
        why = "two or more words (a key and a value) write the configuration"
    elif words and words[0].lower() in CONFIG_WRITE_WORDS:
        why = f"'{words[0]}' writes the configuration"
    elif any(len(f) >= 3 and full.startswith(f) for f in flags for full in RISKY_CONFIG_FLAGS) or \
            "e" in shorts or "f" in shorts:
        why = "an option that writes, edits or reads another configuration file"
    else:
        risky = [w for w in words if w.lower().startswith(RISKY_CONFIG_KEYS)]
        if risky:
            why = f"'{risky[0]}' is an alias, remote, url, core, include, push or credential key"
    if why:
        return _decision(ASK, f"git config: {why}; such settings change what later git commands run.")
    return None


def _gh_words(args):
    """gh's command words with their indices: its arguments that are neither a flag nor a flag's value."""
    out, skip = [], False
    for k, a in enumerate(args):
        if skip:
            skip = False
        elif a.startswith("-"):
            skip = a in GH_WITH_VALUE
        else:
            out.append((k, a))
    return out


def check_gh_api(args):
    """gh api that can write: any method but GET, any field or input (they imply POST), any GraphQL call."""
    methods, fields, positionals = [], [], []
    i = 0
    while i < len(args):
        a = args[i]
        nxt = args[i + 1] if i + 1 < len(args) else ""
        if a.startswith("--"):
            name, eq, value = a.partition("=")
            if name in GH_API_LONG_VALUE:
                v = value if eq else nxt
                if name == "--method":
                    methods.append(v)
                elif name in ("--field", "--raw-field", "--input"):
                    fields.append(name)
                i += 1 if eq else 2
                continue
        elif a.startswith("-") and len(a) > 1:
            for j, ch in enumerate(a[1:], 1):
                if ch in GH_API_SHORT_VALUE:
                    rest = a[j + 1:]
                    v = rest if rest else nxt
                    if ch == "X":
                        methods.append(v[1:] if v.startswith("=") else v)
                    elif ch in "fF":
                        fields.append("-" + ch)
                    if not rest:
                        i += 1
                    break
        else:
            positionals.append(a)
        i += 1
    if any(m.upper() != "GET" for m in methods):
        return _decision(ASK, f"gh api -X {next(m for m in methods if m.upper() != 'GET')} writes through the API.")
    if fields:
        return _decision(ASK, f"gh api {fields[0]}: a field or an input body is sent with POST unless -X GET says "
                              "otherwise, and the hook asks about either.")
    if "graphql" in [p.lower() for p in positionals]:
        return _decision(ASK, "gh api graphql can run a mutation; the hook asks about every GraphQL call.")
    return None


def check_gh(cmd):
    texts, dyn = cmd.texts, [w.dynamic for w in cmd.words]
    args = texts[1:]
    # gh's flag library takes no abbreviation of a long flag: --admin is matched by its whole name.
    if any(a == "--admin" or a.startswith("--admin=") for a in args):
        return _decision(DENY, "gh --admin bypasses the ruleset's required checks; CLAUDE.md: never "
                               "--admin. A pull request GitHub will not merge without it is not ready.")
    words = _gh_words(args)
    names = [w.lower() for _, w in words[:2]]
    if names == ["repo", "delete"]:
        return _decision(DENY, "gh repo delete is refused (the settings' deny rule, in any word order).")
    read_only = tuple(names) in GH_READ_ONLY and not any(dyn[k + 1] for k, _ in words[:2])
    if not read_only:
        for k, a in enumerate(args, 1):
            if dyn[k]:
                return _decision(ASK, f"gh with '{a}': a variable or other expansion in a gh command that can "
                                      "write (only pr view/checks/diff/list/status, run view/list/watch and issue "
                                      "view/list may hold one).")
    if names[:1] == ["api"]:
        return check_gh_api(args[words[0][0] + 1:])
    return None


def check_git(cmd, cwd):
    texts, dyn = cmd.texts, [w.dynamic for w in cmd.words]
    globals_, rest = _git_split(texts)
    keys = _config_keys(globals_)
    if any(k.lower().startswith("core.hookspath") for k in keys):
        return _decision(DENY, "git -c core.hooksPath=... replaces the project's hooks for this command; "
                               "CLAUDE.md: never bypass the pre-commit hook.")
    result = None
    if rest:
        sub, args = rest[0], rest[1:]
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
            _, longs, _, _ = _options(args, set(), set())
            if any(_abbrev(l, "--hard", "--h") for l in longs):
                return _decision(DENY, "git reset --hard discards work (the settings' deny rule, in any word order).")
        elif sub == "config":
            result = check_config(args)
        elif sub == "remote" and args[:1] and args[0] in ("set-url", "add", "rename"):
            result = _decision(ASK, f"git remote {args[0]} changes where a later git push goes.")
        elif sub == "update-ref":
            result = _decision(ASK, "git update-ref writes or deletes a ref below git's own checks.")
        elif sub == "branch" and any(_branch_of(a) in ("main", "master") for a in args) and \
                any(a in ("-d", "-D", "-m", "-M", "-f") or _abbrev(a, "--delete", "--de") or
                    _abbrev(a, "--move", "--mo") or _abbrev(a, "--force", "--fo") for a in args):
            result = _decision(ASK, "git branch deleting, moving or forcing main.")
    if result and result[0] == DENY:
        return result
    if len(globals_) >= MAX_GIT_LEAD:
        return _decision(ASK, f"git with {len(globals_)} options before its subcommand.")
    for k in range(1, len(texts)):
        if dyn[k]:
            return _decision(ASK, f"git with '{texts[k]}': a variable, substitution, glob or brace expansion in a "
                                  "git command could be a flag, a subcommand or a refspec the hook cannot read.")
    if keys:
        return _decision(ASK, f"git -c {keys[0]}: configuration given on the command line can change what the "
                              "command runs (an alias, a remote's push refspec, a hook path).")
    if any(g == "--exec-path" or g.startswith("--exec-path=") for g in globals_):
        return _decision(ASK, "git --exec-path changes which git programs run.")
    return result


def check_command(cmd, cwd=None):
    if not cmd.words:
        return None
    prog = _program(cmd.words[0].text)
    if prog == "gh":
        return check_gh(cmd)
    if prog == "git":
        return check_git(cmd, cwd)
    return None


# ---- the raw phrase count ----------------------------------------------------------------------

_RAW_STRIP = re.compile(r"[\"'`\\‘’‚‛“”„]")
_RAW_SPLIT = re.compile(r"[\s;&|(){}<>=,]+")
_NO_VERIFY = re.compile(_prefixes("--no-verify", "--no-v"))
FLAG_PHRASES = ("--admin", "--no-verify", "hookspath")


def raw_variants(text):
    """The raw text with quote characters and backslashes removed: as it stands, and with bash's and
    PowerShell's line continuations joined."""
    joined = text.replace("\\\r\n", "").replace("\\\n", "")
    ps_joined = text.replace("`\r\n", "").replace("`\n", "")
    ansi = re.sub(r"\$'([^'\\]*)'", r"\1", joined)        # $'...' with no escape is its literal (item 7)
    return {_RAW_STRIP.sub("", t) for t in (text, joined, ps_joined, ansi)}


def _phrase_of(words, k, counts):
    """Counts the refused command that starts at words[k], if any."""
    prog = _program(words[k])
    if prog == "git":
        j, lead = k + 1, 0
        while j < len(words) and words[j].startswith("-") and lead < MAX_GIT_LEAD:
            j += 2 if words[j] in GIT_GLOBAL_WITH_VALUE else 1
            lead += 1
        if lead >= MAX_GIT_LEAD:
            for sub in GIT_REFUSED:
                counts["git " + sub] = counts.get("git " + sub, 0) + 1
        elif j < len(words) and words[j].lower() in GIT_REFUSED:
            key = "git " + words[j].lower()
            counts[key] = counts.get(key, 0) + 1
    elif prog == "gh":
        rest = [w.lower() for _, w in _gh_words(words[k + 1:k + 1 + GH_WINDOW])][:2]
        key = {("pr", "merge"): "gh pr merge", ("repo", "delete"): "gh repo delete"}.get(tuple(rest))
        if not key and rest[:1] == ["api"]:
            key = "gh api"
        if key:
            counts[key] = counts.get(key, 0) + 1


def _flag_phrases(words, counts):
    for w in words:
        low = w.lower()
        if low == "--admin" or low.startswith("--admin="):
            counts["--admin"] = counts.get("--admin", 0) + 1
        if _NO_VERIFY.search(low):
            counts["--no-verify"] = counts.get("--no-verify", 0) + 1
        n = low.count("hookspath")
        if n:
            counts["hookspath"] = counts.get("hookspath", 0) + n


def raw_counts(text):
    """How often the raw text names each refused phrase (the most of its variants)."""
    best = {}
    for variant in raw_variants(text):
        words = [w for w in _RAW_SPLIT.split(variant) if w]
        counts = {}
        for k, w in enumerate(words):
            low = w.lower()
            if "git" in low or "gh" in low:
                _phrase_of(words, k, counts)
        _flag_phrases(words, counts)
        for key, n in counts.items():
            best[key] = max(best.get(key, 0), n)
    return best


def parsed_counts(commands):
    """How often the parse found each refused phrase in a real git or gh command."""
    counts = {}
    for cmd in commands:
        texts = cmd.texts
        if not texts or _program(texts[0]) not in ("git", "gh"):
            continue
        _phrase_of(texts, 0, counts)
        _flag_phrases(texts, counts)
    return counts


# ---- redirections ------------------------------------------------------------------------------

SAFE_TARGETS = {"/dev/null", "nul", "$null", "/dev/stdout", "/dev/stderr", "/dev/tty", "con"}


def _git_out(args, cwd):
    try:
        r = subprocess.run(["git", *args], cwd=cwd or None, capture_output=True, text=True, timeout=5)
    except (OSError, subprocess.SubprocessError, ValueError):
        return None
    return r


def tracked_target(target, cwd, cache=None):
    """Why a redirection into `target` (a Word) is asked about, or None: a path inside the repository that git
    does not ignore (a tracked file, or one that would be tracked). Unknown (a variable, no repository to ask) is
    asked."""
    text = target.text
    if text.lower() in SAFE_TARGETS:
        return None
    if target.dynamic:
        return f"a redirection into '{text}', a path the hook cannot read"
    cache = {} if cache is None else cache
    if "top" not in cache:
        cache["top"] = _git_out(["rev-parse", "--show-toplevel"], cwd)
    top = cache["top"]
    if top is None or top.returncode != 0:
        if os.path.isabs(text) or re.match(r"[A-Za-z]:[\\/]", text):
            return None
        return f"a redirection into '{text}' from a folder the hook cannot place"
    # abspath, not realpath: build/ and orig/ may be junctions into another checkout, and are ignored here
    root = os.path.normcase(os.path.abspath(top.stdout.strip()))
    path = os.path.normcase(os.path.abspath(os.path.join(cwd or ".", text)))
    try:
        if os.path.commonpath([root, path]) != root:
            return None
    except ValueError:   # another drive
        return None
    ignored = _git_out(["check-ignore", "-q", "--no-index", path], cwd)
    if ignored is not None and ignored.returncode == 0:
        return None
    return f"a redirection into '{text}', a path in the repository that git does not ignore " \
           "(edit tracked files with the editor, not the shell)"


# ---- the raw check (for what the reader cannot read) -------------------------------------------

RAW_GH = re.compile(r"(?<![\w.-])gh(\.exe)?(?![\w.-])", re.I)
RAW_GIT = re.compile(r"(?<![\w.-])git(\.exe)?(?![\w.-])", re.I)
RAW_FORCE = re.compile(_prefixes("--force", "--fo") + "|" + _prefixes("--mirror", "--m")
                       + r"|(?<![\w-])-[a-zA-Z]*f(?![\w-])|\s\+\S|:main\b")
RAW_NO_VERIFY = re.compile(_prefixes("--no-verify", "--no-v"))
RAW_HARD = re.compile(_prefixes("--hard", "--h"))
RAW_PROTECTED = re.compile(r"\barchive\b|dread-decomp-archive|mpt-decomp", re.I)


def _check_raw_one(text):
    if RAW_GH.search(text) and "--admin" in text:
        return _decision(DENY, "a command the hook cannot read naming gh and --admin; refused (CLAUDE.md: never "
                               "--admin).")
    if RAW_GIT.search(text):
        if RAW_NO_VERIFY.search(text) or re.search(r"core\.hookspath", text, re.I):
            return _decision(DENY, "a command the hook cannot read naming git and --no-verify/core.hooksPath; "
                                   "refused.")
        if re.search(r"\bcommit\b", text) and re.search(r"(?<![\w-])-[a-zA-Z]*n(?![\w-])", text):
            return _decision(DENY, "a git commit the hook cannot read with -n (--no-verify); refused.")
        if re.search(r"\bpush\b", text) and (RAW_FORCE.search(text) or RAW_PROTECTED.search(text)):
            return _decision(DENY, "a git push the hook cannot read with a force flag, +refspec, :main or the "
                                   "archive; refused.")
        if re.search(r"\bclean\b", text) or (re.search(r"\breset\b", text) and RAW_HARD.search(text)):
            return _decision(DENY, "a git clean or git reset --hard the hook cannot read; refused.")
    if RAW_GH.search(text) and re.search(r"\brepo\s+delete\b", text):
        return _decision(DENY, "a gh repo delete the hook cannot read; refused.")
    return None


def check_raw(text):
    """The denied phrases on the raw text (each variant, and the text as given): deny or None. Used for what
    the reader cannot read, for a line it does not finish in time, and when it fails."""
    if not isinstance(text, str):
        return None
    return _worst([_check_raw_one(t) for t in {text} | raw_variants(text)])


# ---- the decision ------------------------------------------------------------------------------

def lex(text, shell, literal=False):
    return lex_ps(text, literal) if shell == "powershell" else lex_bash(text, literal)


def read(text, shell):
    """Reads a line: (commands, redirection targets, the set of indices into commands that are real commands).
    A command of the line or of a command substitution in it is real; one read from a line set aside (a
    here-document body, a comment, the inside of `(( ))`) is text the shell does not run as that command, and
    can only ask. Fourth: the forms the lexer read and asks about all the same. Raises Unreadable or ValueError."""
    top = lex(text, shell)
    commands, unreadable, real, asks = [], [], set(), []
    pending = [(words, called, True) for words, called in top.commands]
    extra = [(line, literal, literal is None) for line, literal in top.extra]
    k = 0
    while k < len(extra):                                 # lines set aside, read best effort as command lines
        line, literal, runs = extra[k]
        k += 1
        if literal == "ask":                              # a form read, and asked about all the same
            asks.append(line)
            continue
        if literal is None:
            sub = lex(line, shell)                        # a command substitution's body: read strictly
        else:
            try:
                sub = lex(line, shell, literal)
            except ValueError:
                continue                                  # left to the raw phrase count
        pending += [(words, called, runs) for words, called in sub.commands]
        extra += [(x, lit, runs and lit is None) for x, lit in sub.extra]
    for words, called, runs in pending:
        cmd = command_of(words, called, shell)
        if cmd is None:
            continue
        if cmd.unreadable:
            unreadable.append(cmd.unreadable)
        if runs:
            real.add(len(commands))
        commands.append(cmd)
    if unreadable:
        raise Unreadable(unreadable[0])
    return commands, top.targets, real, asks


def _at_most_ask(decision, where):
    """A decision on text the shell does not run as a command (finding G3 of the third review): a deny becomes an
    ask. Only a command the reader parsed as a real command, or main's reader, may deny."""
    if decision and decision[0] == DENY:
        return _decision(ASK, f"{where}: {decision[1]}")
    return decision


def raw_ask(command):
    """The denied phrases on the raw text, as an ask: for what the reader does not read."""
    return _at_most_ask(check_raw(command), "the raw text, which the hook does not read, names a denied phrase")


def _decide(command, cwd, shell):
    try:
        commands, targets, real, asks = read(command, shell)
    except Unreadable as e:
        return _worst([raw_ask(command), _decision(ASK, f"the hook does not read this form: {e}.")])
    except ValueError as e:
        return _worst([raw_ask(command), _decision(ASK, f"the command cannot be tokenized ({e}).")])
    unrun = "in text the shell does not run as this command (a here-document body, a comment)"
    decisions = [_decision(ASK, f"the hook asks about {a}.") for a in asks]
    for k, cmd in enumerate(commands):
        mine = [check_command(cmd, cwd)]
        mine += [_decision(DENY, a[6:] + ".") if a.startswith("deny: ") else _decision(ASK, a + ".")
                 for a in cmd.asks]
        decisions += mine if k in real else [_at_most_ask(d, unrun) for d in mine]
    named, found = raw_counts(command), parsed_counts(commands)
    unread = [f"{p} {n} time(s), the parse found {found.get(p, 0)}" for p, n in named.items() if n > found.get(p, 0)]
    if unread:
        decisions.append(_decision(ASK, "the text names a refused command or flag more often than the parse found "
                                        "it in a git or gh command (" + "; ".join(unread) + ")."))
    worst = _worst(decisions)
    if worst:
        return worst                                      # a redirection could only ask
    targets = [t for t in targets if t.text.lower() not in SAFE_TARGETS]
    if len(targets) > MAX_TARGETS:
        return _decision(ASK, f"{len(targets)} redirections on one line; the hook looks up at most {MAX_TARGETS}.")
    cache = {}
    for target in targets:
        why = tracked_target(target, cwd, cache)
        if why:
            return _decision(ASK, why + ".")
    return None


_UNSET = object()


def decide(command, cwd=None, shell="bash", legacy=_UNSET):
    """The decision for one command line: None (no opinion) or (kind, reason), kind "deny" or "ask". It is the
    stricter of main's reader (the floor; `legacy` when the caller has it already) and this one, on every path.
    Main's reader runs first and to its end, as it ran on main. The hook process has one deadline, DEADLINE
    seconds from its start (fourth review of #1177, item 3; main() sets _START): the new reader gets BUDGET
    seconds or what is left of them, whichever is less, and when nothing is left it is not started. Past its time,
    or when it fails, the decision is main's raised to at least ask; never silence."""
    if not isinstance(command, str) or not command.strip():
        return legacy if legacy is not _UNSET else None
    if legacy is _UNSET:
        legacy = _legacy_decide(command, cwd)             # the floor, outside the budget
    budget = BUDGET if _START is None else min(BUDGET, DEADLINE - (time.monotonic() - _START))
    if budget <= 0:
        return _worst([legacy, _decision(ASK, f"the hook's {DEADLINE:g} s were spent before the second reader "
                                              f"could start.")])
    box = {}

    def run():
        try:
            box["new"] = _decide(command, cwd, shell)
        except BaseException as e:  # noqa: BLE001 -- handed to the caller
            box["error"] = e
    worker = threading.Thread(target=run, daemon=True)
    worker.start()
    worker.join(budget)
    if worker.is_alive():
        return _worst([legacy, _decision(ASK, f"the hook did not finish reading the command within {budget:.3g} s.")])
    if "error" in box:
        return _worst([legacy, _decision(ASK, f"the hook failed reading the command "
                                              f"({type(box['error']).__name__}).")])
    return _worst([legacy, box["new"]])


def hook_output(payload):
    """The hook's stdout for one PreToolUse payload (a dict), or None to print nothing. Main's hook, run on the
    same payload as main ran it (_legacy_hook), is the floor, odd input included."""
    tool = payload.get("tool_name")
    if tool not in ("Bash", "PowerShell"):
        return None
    legacy = _legacy_hook(payload)
    tool_input = payload.get("tool_input")
    cwd = payload.get("cwd")
    command = tool_input.get("command") if isinstance(tool_input, dict) else tool_input
    shell = "powershell" if tool == "PowerShell" else "bash"
    if isinstance(tool_input, dict) and isinstance(command, str) and (cwd is None or isinstance(cwd, str)):
        result = decide(command, cwd, shell, legacy)
    else:
        # Not in the expected form: read what can be read, and never decide less than "ask".
        odd = _decision(ASK, "the hook's input is not in the expected form (a command string and a cwd string).")
        result = _worst([legacy, decide(command, None, shell, legacy) if isinstance(command, str) else None, odd])
    if result is None:
        return None
    kind, reason = result
    return {"hookSpecificOutput": {"hookEventName": "PreToolUse", "permissionDecision": kind,
                                   "permissionDecisionReason": "bash_guard: " + reason}}


def main():
    global _START
    _START = _process_start()                             # the hook process: one deadline from its start
    raw = sys.stdin.buffer.read().decode("utf-8", "replace").lstrip("﻿")  # PowerShell pipes add a BOM
    try:
        payload = json.loads(raw)
    except ValueError:
        return 0
    if not isinstance(payload, dict):
        return 0
    try:
        out = hook_output(payload)
    except Exception as e:  # noqa: BLE001 -- never less than ask for the commands this hook exists for
        tool_input = payload.get("tool_input")
        command = tool_input.get("command") if isinstance(tool_input, dict) else None
        if payload.get("tool_name") not in ("Bash", "PowerShell"):
            return 0
        legacy = _legacy_hook(payload)
        result = _worst([legacy, _decision(ASK, "the hook failed")])
        out = {"hookSpecificOutput": {"hookEventName": "PreToolUse", "permissionDecision": result[0],
                                      "permissionDecisionReason": f"bash_guard: {result[1]} (hook error: {e})"}}
    if out is not None:
        sys.stdout.write(json.dumps(out) + "\n")
    return 0


if __name__ == "__main__":
    status = main()
    sys.stdout.flush()
    sys.stderr.flush()
    os._exit(status)    # a reader thread still running past its time cannot hold the exit (fifth check, item 1)
