#!/usr/bin/env python3
"""Check tracked files against the content rules in CONTRIBUTING.md.

Rejects (as tools/hooks/pre-commit does for staged files, plus content checks):
  - anything under orig/ or build/ (local-only);
  - console binaries, containers and key files by extension;
  - files over 1 MB;
  - text that looks like an assembly listing (even one line of address, optional encoding
    bytes, AArch64 mnemonic and operands, bare or behind comment markers) or a key file
    (`name = <32+ hex digits>` lines);
  - personal data: a home directory path with a user name in it, or an email address other
    than a GitHub noreply address.

The same rules apply to blobs in history, not only to the tree: --commits checks every blob a range of commits
adds (each commit of a pull request, so content added in one commit and taken out in a later one is still caught;
the hosted `policy` job runs it), and --push does it for a push (tools/hooks/pre-push passes git's pre-push input
on stdin): every blob reachable from the pushed commits and from no remote-tracking ref (nor the remote's old tip),
so an ordinary push reads only its own new blobs and a push that only deletes reads none.

With --base, also: a change set may not touch a verifier file of the lean kit (the code that grades a match:
tools/batch/lean/verifiers.py derives the list) together with anything under src/ or drafts/. Agents in another
project edited the script that checked their work; here a tool change and a content change go in separate pull
requests, so a change to what grades is never reviewed beside the matches it graded. One exemption, and it is
visible: a commit of the range (<ref>..HEAD) whose message has a `Verifier-Change: <reason>` trailer line with a
non-empty reason (a change to a verifier that has to move src/ with it, e.g. equiv_test's rules and the
`NON_MATCHING(functional)` marks they decide). The rule then passes, and the verifier files changed and each
reason are printed, and written to the job summary ($GITHUB_STEP_SUMMARY) when there is one, for the reviewer.

Usage:
  python tools/policy_check.py                 # every tracked file
  python tools/policy_check.py --base <ref>    # files changed since <ref> (CI on pull requests)
  python tools/policy_check.py --commits <base>..<head>  # every blob those commits add
  python tools/policy_check.py --push <remote> < refs    # git's pre-push input: every blob the push adds
  python tools/policy_check.py --tree <tree> [--against <ref>]  # a tree's files changed since the merge base
                                               # (coord.py finish: the commit step 12 would make, untracked files too)
Exit status 1 if anything is rejected. Standard library only, so CI needs no game data.
"""

from __future__ import annotations

import argparse
import os
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools" / "batch" / "lean"))
sys.path.insert(0, str(ROOT / "tools"))
import changed_paths  # noqa: E402  (NUL-separated, unquoted path lists; standard library only)
import verifiers  # noqa: E402  (tools/batch/lean; standard library only)
from equiv_audit import NO_GRAFTS, git_ok  # noqa: E402

MAX_BYTES = 1024 * 1024
LOCAL_DIRS = ("orig/", "build/")
FORBIDDEN_EXT = {".nso", ".nro", ".nca", ".nsp", ".xci", ".nsz", ".xcz", ".keys", ".elf", ".bin",
                 ".pak", ".bmsad", ".bmscc", ".bcmdl", ".bctex", ".gpr"}
# No project file needs a control character in its name; one hides a path from line-based tools.
# (C0 and C1 controls, and the bidirectional marks and embeddings that reorder a name on screen)
CONTROL = re.compile("[\x00-\x1f\x7f-\x9f‎‏‪-‮⁦-⁩]")
INSN = (r"(?:ldr[bhs]?|ldur[bhs]?|ldp|ldar[bh]?|ldaxr|ldxr|str[bh]?|stur[bh]?|stp|stlr[bh]?|stxr|adrp?|adds?|subs?|"
        r"mov[kzn]?|mvn|bl|blr|br|b(?:\.[a-z]{2})?|cbz|cbnz|tbz|tbnz|cmp|cmn|tst|csel|cset|cinc|fmov|fadd|fsub|"
        r"fmul|fdiv|fcmp|fcvt\w*|scvtf|ucvtf|ands?|orr|eor|lsl|lsr|asr|ubfx|sbfx|ubfiz|bfi|bfxil|sxt[bhw]|uxt[bh]|"
        r"mul|madd|msub|sdiv|udiv|neg)")
NO_OPERANDS = r"(?:ret|nop|dmb|dsb|isb)"
# The first operand must look like one (a register, `#imm` or `[`; a branch may name an address or label), so
# prose that wraps after an address ("0x71... and the ...") is not taken for an instruction.
FIRST_OPERAND = r"(?:[xwsdqvhb]\d{1,2}\b|sp\b|[xw]zr\b|#|\[)"
BRANCH = r"(?:bl?|b\.[a-z]{2})"
TARGET = r"(?:(?:0x)?[0-9a-f]{6,}\b|\.|fn_|loc_|lab_)"
# One listing-shaped line: an address in the game's range (or a 0x offset followed by a colon), optional
# encoding bytes, then a known AArch64 mnemonic with operands (`ret`, `nop` and the barriers need none), behind
# optional leading whitespace and comment markers (`//`, `/*`, `*`, `#`, `;`). A listing pasted as comments is
# caught as well as a bare one; a bare hex number, or one instruction quoted in prose, is not a line.
_LISTING_LINE = (r"^[ \t]*(?:[/*#;][ \t]*)*(?:(?:0x)?71[0-9a-f]{8}:?|0x[0-9a-f]{1,8}:)[ \t]+"
                 r"(?:(?:[0-9a-f]{8}|(?:[0-9a-f]{2}[ \t]){3}[0-9a-f]{2})[ \t]+)?"
                 rf"(?:{NO_OPERANDS}\b|{INSN}[ \t]+{FIRST_OPERAND}|{BRANCH}[ \t]+{TARGET})[^\n]*\n")
LISTING = re.compile(_LISTING_LINE.replace(r"[^\n]*\n", r"[^\n]*(?:\n|\Z)"), re.M | re.I)
KEYS = re.compile(r"(?:^[ \t]*[a-z_0-9]+[ \t]*=[ \t]*[0-9a-f]{32,}[ \t]*\n){2,}", re.M | re.I)
# A personal home directory: C:\Users\<name>\..., /c/Users/<name>/..., /home/<name>/..., /Users/<name>/...
# (environment-variable forms like %USERPROFILE% and $HOME, and <placeholders>, are fine).
HOME_PATH = re.compile(r"(?:\b[A-Za-z]:[\\/]+Users[\\/]+|/[a-z]/Users/|(?<![\w.])/home/|(?<![\w.])/Users/)"
                       r"(?!Public\b|Default\b|<|%|\$|\{)[\w.-]+[\\/]", re.I)
# A personal email address (GitHub noreply addresses and placeholder domains are fine).
EMAIL = re.compile(r"\b[\w.+-]+@(?!users\.noreply\.github\.com\b|anthropic\.com\b|example\.(?:com|org)\b)"
                   r"[\w-]+(?:\.[\w-]+)*\.[a-z]{2,}\b", re.I)

# Files that legitimately contain addresses (licenses and vendored code credit their authors).
EMAIL_ALLOWED_PREFIXES = ("lib/",)
EMAIL_ALLOWED: set[str] = {"LICENSE"}


def tracked(base: str | None) -> list[str]:
    """The paths to check, exactly as git stores them: NUL-separated plumbing output (`-z`), never the quoted form
    (`"orig/\\303\\234.nso"`) that `git ls-files` and `git diff --name-only` print for a non-ASCII or control
    character, which matches no `orig/` or extension pattern."""
    if base:
        mb = git_ok(ROOT, "merge-base", base, "HEAD").strip()
        out = git_ok(ROOT, "diff-tree", "-r", "-z", "--no-renames", "--name-only", "--diff-filter=ACMRT",
                     "--ignore-submodules=none", mb, "HEAD")
    else:
        out = git_ok(ROOT, "ls-files", "-z")
    return [p for p in out.split("\0") if p]


def changed_since(base: str) -> list[str]:
    """Every path changed since `base` (deletions included, renames as a deletion and an addition), unquoted."""
    return changed_paths.changed(ROOT, f"{base}...HEAD")


def shown(path: str) -> str:
    """`path` for a message: control characters escaped and anything the console cannot encode backslash-escaped,
    so a hostile name neither breaks the line nor raises."""
    text = CONTROL.sub(lambda m: f"\\x{ord(m.group()):02x}", path)
    encoding = getattr(sys.stdout, "encoding", None) or "utf-8"
    return text.encode(encoding, "backslashreplace").decode(encoding)


VERIFIER_CHANGE = re.compile(r"^Verifier-Change:[ \t]*(.*?)[ \t]*$", re.M)


def commit_messages(base: str) -> list[str]:
    """The full message of every commit in base..HEAD."""
    out = subprocess.run(["git", "log", "--format=%B%x00", f"{base}..HEAD"],
                         cwd=ROOT, capture_output=True, text=True, check=True).stdout
    return [m.strip() for m in out.split("\0") if m.strip()]


def verifier_reasons(messages: list[str]) -> tuple[list[str], int]:
    """(the non-empty reasons of the `Verifier-Change:` trailer lines in these messages, how many were empty)."""
    found = [m.group(1) for text in messages for m in VERIFIER_CHANGE.finditer(text)]
    return [r for r in found if r], sum(1 for r in found if not r)


def verifier_split(base: str, changed: list[str] | None = None) -> int:
    """The verifier/content rule for --base (and --tree, with its own `changed`): the number of problems (0 when the
    change is apart, or exempted by a Verifier-Change trailer, which is then printed for the reviewer)."""
    changed = changed_since(base) if changed is None else changed
    lines = verifiers.mixed(changed, verifiers.files(ROOT))
    if not lines:
        return 0
    reasons, empty = verifier_reasons(commit_messages(base))
    tools = sorted({line.split(":", 1)[0] for line in lines})
    if reasons:
        report = ["policy: verifier files changed together with src/ or drafts/, allowed by a Verifier-Change "
                  "trailer (review these files):", *(f"  {t}" for t in tools),
                  *(f"  reason: {r}" for r in reasons)]
        for line in report:
            print(shown(line))
        summary = os.environ.get("GITHUB_STEP_SUMMARY")
        if summary:
            with open(summary, "a", encoding="utf-8") as fh:
                fh.write("### Verifier change (Verifier-Change trailer)\n\n" + "".join(f"- `{t}`\n" for t in tools)
                         + "".join(f"\nReason: {r}\n" for r in reasons) + "\n")
        return 0
    for line in lines:
        print(shown(f"policy: {line}"))
    print("policy: if the verifier change has to go with these files, say why in a commit trailer "
          "`Verifier-Change: <reason>`" + (f" ({empty} Verifier-Change trailer(s) found with no reason)" if empty
                                           else ""))
    return len(lines)


def path_problems(path: str) -> list[str]:
    out = []
    if CONTROL.search(path):
        out.append("control character (a newline, say) in the file name")
    if any(seg in ("", ".", "..") for seg in path.split("/")):   # `./orig/x.dat` is orig/x.dat to a checkout
        out.append("empty, `.` or `..` segment in the file name")
    if path.lower().startswith(LOCAL_DIRS):
        out.append("orig/ and build/ are local-only")
    if Path(path).suffix.lower() in FORBIDDEN_EXT:
        out.append("console binary, container or key file type")
    return out


def problems(path: str) -> list[str]:
    out = path_problems(path)
    f = ROOT / path
    if not f.is_file():
        return out
    size = f.stat().st_size
    if size > MAX_BYTES:
        out.append(f"{size} bytes > 1 MB limit")
        return out
    return out + content_problems(path, f.read_bytes())


def content_problems(path: str, data: bytes) -> list[str]:
    """The content rules for a file of this path and content (of at most MAX_BYTES)."""
    out: list[str] = []
    if b"\0" in data[:8192]:
        return out  # binary file of an allowed type (an image, say): no text checks
    text = data.decode("utf-8", "replace")
    if LISTING.search(text):
        out.append("looks like an assembly listing")
    if KEYS.search(text):
        out.append("looks like a key file")
    m = HOME_PATH.search(text)
    if m:
        out.append(f"contains a personal home path ({m.group(0)!r}); use %USERPROFILE%, $HOME or a placeholder")
    m = EMAIL.search(text)
    if m and path not in EMAIL_ALLOWED and not path.startswith(EMAIL_ALLOWED_PREFIXES):
        out.append(f"contains an email address ({m.group(0)!r})")
    return out


ZERO = "0" * 40


def _run(cwd: Path, *args: str, stdin: bytes | None = None) -> subprocess.CompletedProcess:
    """git in `cwd` with the environment equiv_audit.git() uses (replace refs and grafts ignored: either could fake
    an ancestry or a tree), bytes in and out."""
    env = {**os.environ, "GIT_LITERAL_PATHSPECS": "1", "GIT_PAGER": "cat", "GIT_TERMINAL_PROMPT": "0",
           "GIT_GRAFT_FILE": str(NO_GRAFTS)}
    return subprocess.run(["git", "--no-replace-objects", *args], cwd=cwd, input=stdin, capture_output=True, env=env)


def _git(cwd: Path, *args: str, stdin: bytes | None = None) -> bytes:
    r = _run(cwd, *args, stdin=stdin)
    if r.returncode:
        raise subprocess.CalledProcessError(r.returncode, ["git", *args], r.stdout, r.stderr)
    return r.stdout


def is_commit(cwd: Path, ref: str) -> bool:
    """Whether `ref` peels to a commit (a commit, or a tag chain ending in one)."""
    return _run(cwd, "rev-parse", "--verify", "--quiet", f"{ref}^{{commit}}").returncode == 0


def exists(cwd: Path, sha: str) -> bool:
    return subprocess.run(["git", "cat-file", "-e", f"{sha}^{{commit}}"], cwd=cwd, capture_output=True).returncode == 0


def added_blobs(cwd: Path, include: list[str], exclude: list[str], all_remotes: bool = False) -> list[tuple[str, str]]:
    """[(blob sha, path)]: every blob the commits reachable from `include` and not from `exclude` (nor, with
    all_remotes, from any remote-tracking ref) add or change, at each path they do."""
    include = [i for i in include if is_commit(cwd, i)]   # (check_blobs refuses the others: nothing to diff)
    if not include:
        return []
    scope = [*include, "--not", *exclude] + (["--remotes"] if all_remotes else [])
    # Not `rev-list --objects`: it prints `<sha> <path>` with the path raw, so a newline in a name splits it, and it
    # lists a blob once, under one name, so a forbidden name for content some other name already carries went
    # unchecked. Each new commit's own changes are listed instead (`diff-tree -z`: a name is never quoted or split),
    # one (blob, path) entry per path a commit adds or changes.
    commits = _git(cwd, "rev-list", *scope).decode().split()
    listed: list[tuple[str, str]] = []
    if not commits:
        return listed
    seen: set[tuple[str, str]] = set()
    # -m: a merge is diffed against each parent, so a conflict resolution's blob is listed too.
    raw = _git(cwd, "-c", "core.quotePath=false", "diff-tree", "--stdin", "-r", "-z", "-m", "--root", "--no-renames",
               "--no-commit-id", "--ignore-submodules=none",
               stdin="".join(c + "\n" for c in commits).encode()).decode("utf-8", "surrogateescape")
    fields = raw.split("\0")
    i = 0
    while i + 1 < len(fields):
        if not fields[i].startswith(":"):   # (no other kind of field is expected)
            i += 1
            continue
        _, new_mode, _, sha, _ = fields[i].split()[:5]
        path = fields[i + 1]
        i += 2
        if new_mode != "160000" and sha.strip("0") and (sha, path) not in seen:   # not a submodule, not a deletion
            seen.add((sha, path))
            listed.append((sha, path))
    return listed


def blob_problems(cwd: Path, blobs: list[tuple[str, str]]) -> list[tuple[str, str, str]]:
    """[(path, blob sha, problem)] for blobs (added_blobs()), their contents read with one `git cat-file --batch`."""
    if not blobs:
        return []
    out = []
    data = _git(cwd, "cat-file", "--batch", stdin="".join(s + "\n" for s, _ in blobs).encode())
    pos = 0
    for sha, path in blobs:
        nl = data.index(b"\n", pos)
        header = data[pos:nl].decode().split()
        if len(header) != 3:   # `<sha> missing`
            pos = nl + 1
            out.append((path, sha, "object is missing"))
            continue
        _, kind, size = header
        body = data[nl + 1:nl + 1 + int(size)]
        pos = nl + 1 + int(size) + 1   # the content, then a newline
        found = path_problems(path)
        if kind != "blob":   # (a tree behind a file entry would hide whatever it holds)
            found.append(f"the entry is a {kind}, not a blob")
        elif int(size) > MAX_BYTES:
            found.append(f"{size} bytes > 1 MB limit")
        else:
            found += content_problems(path, body)
        out += [(path, sha, p) for p in found]
    return out


def push_ranges(lines: list[str]) -> tuple[list[str], list[str]]:
    """(include, exclude) from git's pre-push input, `<local ref> <local sha> <remote ref> <remote sha>` per line: the
    pushed commits, and the remote's old tips this repository has. A deletion (local sha all zeros) adds nothing."""
    include, exclude = [], []
    for ln in lines:
        parts = ln.split()
        if len(parts) != 4:
            continue
        _, local, _, remote = parts
        if local != ZERO:
            include.append(local)
        if remote != ZERO:
            exclude.append(remote)
    return include, exclude


def check_blobs(cwd: Path, include: list[str], exclude: list[str], all_remotes: bool, what: str) -> int:
    # A pushed ref that is not a commit (a tag or ref to a tree or a blob, or a chain ending in one) has no history to
    # read its paths from, and no legitimate use: refused.
    refused = [i for i in include if not is_commit(cwd, i)]
    blobs = added_blobs(cwd, include, exclude, all_remotes)
    bad = blob_problems(cwd, blobs)
    for i in refused:
        print(shown(f"policy: {i}: does not lead to a commit (a tag or ref to a tree or a blob): refused"))
    for path, sha, p in bad:
        print(shown(f"policy: {path} (blob {sha[:12]}): {p}"))
    print(f"policy: {len(blobs)} blobs {what} checked, {len(bad) + len(refused)} problems")
    return 1 if bad or refused else 0


def check_tree(cwd: Path, tree: str, against: str) -> int:
    """--tree: the files of `tree` (a tree or commit, e.g. what `git write-tree` gives for a commit not made yet)
    added or changed since the merge base of `against` and HEAD, read from the tree, not the worktree: the path,
    size and content rules, and the verifier/content rule on every path the tree changes."""
    since = _git(cwd, "merge-base", against, "HEAD").decode().strip()
    names = [p for p in _git(cwd, "diff", "--name-only", "--no-renames", "-z", since, tree)
             .decode("utf-8", "surrogateescape").split("\0") if p]
    kept = set(_git(cwd, "diff", "--name-only", "--no-renames", "--diff-filter=ACMRT", "-z", since, tree)
               .decode("utf-8", "surrogateescape").split("\0"))
    listed = {}
    for entry in _git(cwd, "ls-tree", "-r", "-z", tree).decode("utf-8", "surrogateescape").split("\0"):
        meta, _, path = entry.partition("\t")
        if path and path in kept and meta.split()[1] == "blob":
            listed[path] = meta.split()[2]
    blobs = [(sha, path) for path, sha in listed.items()]
    bad = blob_problems(cwd, blobs)
    for path, sha, p in bad:   # a path the console cannot encode is shown escaped, not lost to an encoding error
        print(shown(f"policy: {path} (blob {sha[:12]}): {p}"))
    split = verifier_split(against, names)
    print(f"policy: {len(blobs)} files of tree {tree[:12]} changed since {against} checked, {len(bad) + split} problems")
    return 1 if bad or split else 0


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    mode = ap.add_mutually_exclusive_group()
    mode.add_argument("--base", help="check only files changed since this ref")
    mode.add_argument("--commits", metavar="BASE..HEAD", help="check every blob these commits add")
    mode.add_argument("--push", metavar="REMOTE", help="read git's pre-push input on stdin; check every blob it adds")
    mode.add_argument("--tree", metavar="TREE", help="check the files TREE adds or changes against --against")
    ap.add_argument("--against", default="origin/main", help="with --tree: the base branch (default origin/main)")
    args = ap.parse_args()
    if args.tree:
        return check_tree(Path.cwd(), args.tree, args.against)
    if args.commits:
        base, sep, head = args.commits.partition("..")
        if not sep or not base or not head:
            ap.error("--commits takes BASE..HEAD")
        return check_blobs(Path.cwd(), [head], [base], False, f"added by {args.commits}")
    if args.push:
        include, exclude = push_ranges(sys.stdin.read().splitlines())
        exclude = [e for e in exclude if exists(Path.cwd(), e)]   # (a remote tip fetched by no one here is unknown)
        return check_blobs(Path.cwd(), include, exclude, True, f"pushed to {args.push}")
    bad = 0
    files = tracked(args.base)
    for path in files:
        for p in problems(path):
            print(shown(f"policy: {path}: {p}"))
            bad += 1
    if args.base:
        bad += verifier_split(args.base)
    print(f"policy: {len(files)} files checked, {bad} problems")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
