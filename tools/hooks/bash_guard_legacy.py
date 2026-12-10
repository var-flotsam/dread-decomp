#!/usr/bin/env python3
"""PreToolUse hook for the Bash and PowerShell tools: refuses the git and gh commands CLAUDE.md forbids.

The permission rules in .claude/settings.json match a command's text with wildcards, so a flag in an
unexpected place or form slips past them. This hook reads the whole command, splits it into simple
commands (after &&, ||, ;, |, &, newlines, inside parentheses, $(...), backticks, bash -c and the like),
tokenizes each with shlex and looks at git's and gh's own arguments:

  deny  gh ... --admin                                  (skips the ruleset's required checks)
  deny  git commit --no-verify / -n (also in -an, -nm)  (skips tools/hooks/pre-commit)
  deny  git <any subcommand> --no-verify
  deny  git -c core.hooksPath=... (any subcommand)      (same, by another route)
  deny  git push --force / -f / --mirror / +refspec     (--force-with-lease stays allowed)
  deny  git push to main (claude/x:main, :main, HEAD on main, --delete main)
  deny  git push to the archive remote or repository, or to var-flotsam/MPT-Decomp
  ask   git push of any other branch or tag that is not claude/*, --all, --tags, or to a remote
        other than origin (CLAUDE.md: needs the owner's OK, which a person can give at the prompt)

It is a guard against mistakes, not a security boundary: a command can always be written in a form no
text check sees (a script file, an alias). When the command cannot be parsed, ordinary commands pass and
the dangerous flags next to git or gh are refused on the raw text.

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
SEPARATOR_CHARS = set(";&|()\n")
# Programs that run their arguments as a command; the wrapped command is the one checked.
WRAPPERS = {"timeout", "time", "nice", "nohup", "stdbuf", "command", "builtin", "noglob", "exec",
            "sudo", "xargs", "env"}
SHELLS = {"bash", "sh", "zsh", "dash", "pwsh", "powershell", "cmd"}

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


def _decision(kind, reason):
    return (kind, reason)


def _worst(decisions):
    """deny over ask over nothing."""
    for kind in (DENY, ASK):
        for d in decisions:
            if d and d[0] == kind:
                return d
    return None


# ---- splitting ---------------------------------------------------------------------------------

def _strip_heredocs(text):
    """Drops here-document bodies (a commit message in a heredoc is data, not commands)."""
    out = []
    lines = text.split("\n")
    i = 0
    while i < len(lines):
        line = lines[i]
        out.append(line)
        i += 1
        for m in re.finditer(r"(?<!<)<<(?!<)-?\s*(['\"]?)([A-Za-z_][A-Za-z0-9_]*)\1", line):
            delim = m.group(2)
            while i < len(lines) and lines[i].strip() != delim:
                i += 1
            if i < len(lines):
                out.append(lines[i].strip() if lines[i].strip() == delim else "")
                i += 1
    return "\n".join(out)


def _tokens(text):
    lex = shlex.shlex(text, posix=True, punctuation_chars=";&|()<>\n")
    lex.whitespace = " \t\r"
    lex.whitespace_split = True
    lex.commenters = ""
    return list(lex)


def _inner_commands(token):
    """Command texts inside $(...) and backticks in one token."""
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


def simple_commands(text, depth=0):
    """Splits a command line into argument lists, one per simple command, including nested ones.
    Raises ValueError when the text cannot be tokenized (an unclosed quote)."""
    if depth > 8:
        return []
    text = _strip_heredocs(text)
    commands, current = [], []
    # Backticks span several tokens, so they are found on the text (quoted or not).
    for inner in re.findall(r"`([^`]*)`", text):
        commands.extend(simple_commands(inner, depth + 1))
    tokens = _tokens(text)
    i = 0
    while i < len(tokens):
        tok = tokens[i]
        if tok and set(tok) <= SEPARATOR_CHARS:
            if current:
                commands.append(current)
            current = []
        elif tok and set(tok) <= set("<>&|") and ("<" in tok or ">" in tok):
            # A redirection: drop it, its target, and a file descriptor number before it.
            if current and current[-1].isdigit():
                current.pop()
            i += 1
        else:
            current.append(tok)
            for inner in _inner_commands(tok):
                commands.extend(simple_commands(inner, depth + 1))
        i += 1
    if current:
        commands.append(current)
    # Shells and eval run a string argument as a command line of its own.
    nested = []
    for argv in commands:
        argv = _unwrap(argv)
        if not argv:
            continue
        prog = _program(argv[0])
        if prog in ("eval", "invoke-expression", "iex"):
            nested.extend(simple_commands(" ".join(argv[1:]), depth + 1))
        elif prog in SHELLS:
            for k, a in enumerate(argv[1:-1], 1):
                if a.lower() in ("-c", "/c", "/k", "-command", "-commandwithargs") or (
                        prog in ("bash", "sh", "zsh", "dash") and re.fullmatch(r"-[a-z]*c", a)):
                    nested.extend(simple_commands(" ".join(argv[k + 1:]), depth + 1))
                    break
    return commands + nested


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
    """Splits a subcommand's arguments into option letters/names and positionals."""
    shorts, longs, positionals = [], [], []
    i = 0
    while i < len(args):
        a = args[i]
        if a == "--":
            positionals += args[i + 1:]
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
    return shorts, longs, positionals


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
    shorts, longs, _ = _options(args, COMMIT_SHORT_WITH_VALUE, COMMIT_LONG_WITH_VALUE)
    if "n" in shorts or any(_abbrev(l, "--no-verify", "--no-veri") for l in longs):
        return _decision(DENY, "git commit --no-verify / -n skips tools/hooks/pre-commit; "
                               "CLAUDE.md: never bypass it. Fix what the hook reports instead.")
    return None


def check_push(args, globals_, cwd):
    shorts, longs, positionals = _options(args, PUSH_SHORT_WITH_VALUE, PUSH_LONG_WITH_VALUE)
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
    asks = []
    if "--all" in longs or "--tags" in longs or "--branches" in longs:
        asks.append("--all/--tags pushes more than one claude/* branch")
    if remote is not None and remote != "origin":
        asks.append(f"the remote is '{remote}', not origin")
    if not refspecs:
        branch = _current_branch(cwd, globals_)
        refspecs = [branch] if branch else []
    for spec in refspecs:
        if spec.startswith("+"):
            return _decision(DENY, f"'{spec}' is a forced refspec (CLAUDE.md: never force-push).")
        src, _, dst = spec.partition(":")
        if not dst:
            dst = src
            if src == "HEAD":
                dst = _current_branch(cwd, globals_) or "HEAD"
        dst = _branch_of(dst)
        if dst == "main" or dst == "master":
            what = "deleting" if (deleting or (not src and ":" in spec)) else "pushing to"
            return _decision(DENY, f"{what} main is refused: main changes only through a merged "
                                   "pull request (CLAUDE.md, 'Pushing and merging').")
        if dst.startswith("refs/tags/") or not dst.startswith("claude/"):
            asks.append(f"'{dst}' is not a claude/* branch")
    if asks:
        return _decision(ASK, "CLAUDE.md: pushing anything but a claude/* branch to origin needs the "
                              "owner's OK (" + "; ".join(asks) + ").")
    return None


def check_argv(argv, cwd=None):
    argv = _unwrap(argv)
    if not argv:
        return None
    prog = _program(argv[0])
    if prog == "gh":
        if any(a == "--admin" or a.startswith("--admin=") for a in argv[1:]):
            return _decision(DENY, "gh --admin bypasses the ruleset's required checks; CLAUDE.md: never "
                                   "--admin. A pull request GitHub will not merge without it is not ready.")
        return None
    if prog != "git":
        return None
    globals_, rest = _git_split(argv)
    if _hookspath_override(globals_):
        return _decision(DENY, "git -c core.hooksPath=... replaces the project's hooks for this command; "
                               "CLAUDE.md: never bypass the pre-commit hook.")
    if not rest:
        return None
    sub, args = rest[0], rest[1:]
    if sub == "commit":
        return check_commit(args)
    if any(a == "--no-verify" for a in args):
        return _decision(DENY, f"git {sub} --no-verify skips the project's hooks; CLAUDE.md: never --no-verify.")
    if sub == "push":
        return check_push(args, globals_, cwd)
    return None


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
    return None


def decide(command, cwd=None):
    """The decision for one command line: None (no opinion) or (kind, reason), kind "deny" or "ask"."""
    if not isinstance(command, str) or not command.strip():
        return None
    try:
        commands = simple_commands(command)
    except ValueError:
        return check_raw(command)
    return _worst([check_argv(argv, cwd) for argv in commands])


def hook_output(payload):
    """The hook's stdout for one PreToolUse payload (a dict), or None to print nothing."""
    if payload.get("tool_name") not in ("Bash", "PowerShell"):
        return None
    tool_input = payload.get("tool_input") or {}
    result = decide(tool_input.get("command"), payload.get("cwd"))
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
        out = {"hookSpecificOutput": {"hookEventName": "PreToolUse", "permissionDecision": DENY,
                                      "permissionDecisionReason": f"bash_guard: {result[1]} (hook error: {e})"}}
    if out is not None:
        sys.stdout.write(json.dumps(out) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
