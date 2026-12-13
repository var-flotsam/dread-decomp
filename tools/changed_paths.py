"""The changed paths and tree contents the workflows decide from, listed without quoting or ignored submodules.

`git diff --name-only` and `git ls-tree` print a path with a non-ASCII byte in quotes and octal escapes under the
default `core.quotePath` (`"src/game/\\303\\234nk.cpp"`), which matches no `^src/` pattern; and a `.gitmodules`
`ignore = all` (or `diff.ignoreSubmodules`) hides a submodule pointer bump from `git diff`. Either one made a pull
request skip the self-hosted check or the compile job. Here the paths come NUL-separated from plumbing
(`git diff-tree -z --no-renames --ignore-submodules=none`, `git ls-tree -z --full-tree`), through
tools/equiv_audit.py's git() (replace refs and grafts ignored, paths never quoted), and the patterns are matched in
Python, so a path is never split or joined by a newline in its name. Python's standard library only (the workflows
run it with the runner's python3).

  python tools/changed_paths.py list --range BASE...HEAD --out FILE   # BASE..HEAD: the two trees as they are
  python tools/changed_paths.py match --list FILE REGEX [--invert]    # grep -E: prints the matches, exit 1 if none
  python tools/changed_paths.py count --list FILE                     # the number of paths
  python tools/changed_paths.py inputs --rev HEAD REGEX               # the hash of the matching tracked entries

Exit status: 0, `match` found a path (or the command succeeded); 1, `match` found none; 2, any error (the
workflows fail the step on 2, so a broken helper never reads as "nothing changed"). A name with a newline always
matches, in either sense (Python's `$` also matches before a final newline).

`list` writes the paths NUL-terminated. `BASE...HEAD` is the diff from the merge base (what `git diff` does with
three dots), `BASE..HEAD` from BASE itself. A rename lists its old path too. `inputs` hashes `<mode> <type>
<object>\\t<path>` lines of the tracked paths REGEX matches (a blob, or a submodule's commit), the path quoted as
`git ls-tree -r` quotes it (core.quotePath=true), so a name cannot forge a line. The hash of a tree is what the
workflow computed before this tool existed, except that a path with a character git quotes (non-ASCII, a control
character, `"` or a backslash) now counts when it matches REGEX: it used to be hidden behind its opening quote.
"""

from __future__ import annotations

import argparse
import hashlib
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from equiv_audit import git_ok, tree_changes  # noqa: E402


def changed(cwd: Path, rng: str) -> list[str]:
    """The paths that differ over `rng` (`A...B` from the merge base, `A..B` directly); RuntimeError when git
    cannot say (the callers fail closed)."""
    if "..." in rng:
        a, _, b = rng.partition("...")
        a = git_ok(cwd, "merge-base", a, b).strip()
    elif ".." in rng:
        a, _, b = rng.partition("..")
    else:
        raise ValueError(f"not a range: {rng}")
    return tree_changes(cwd, a, b)


def tree_lines(cwd: Path, rev: str) -> list[tuple[str, str]]:
    """(`<mode> <type> <object>`, path) of every entry of the tree of `rev`, recursively, submodules as commits."""
    out = git_ok(cwd, "ls-tree", "-r", "-z", "--full-tree", rev)
    entries = []
    for rec in out.split("\0"):
        if rec:
            meta, _, path = rec.partition("\t")
            entries.append((meta, path))
    return entries


C_ESCAPES = {7: "a", 8: "b", 9: "t", 10: "n", 11: "v", 12: "f", 13: "r", 34: '"', 92: "\\"}


def quote_path(path: str) -> str:
    """The path as `git ls-tree` prints it under core.quotePath=true (git's quote_c_style): in double quotes with C
    escapes (and octal for the rest) when a byte is a control character, `"`, `\\` or >= 0x80, else unchanged. So a
    line of the hash input never contains a newline of a name, and a name cannot forge another line."""
    raw = path.encode("utf-8", "surrogateescape")
    if not any(b < 0x20 or b >= 0x7F or b in (34, 92) for b in raw):
        return path
    out = []
    for b in raw:
        if b in C_ESCAPES:
            out.append("\\" + C_ESCAPES[b])
        elif b < 0x20 or b >= 0x7F:
            out.append(f"\\{b:03o}")
        else:
            out.append(chr(b))
    return '"' + "".join(out) + '"'


def hits(path: str, rx: re.Pattern, invert: bool = False) -> bool:
    """Whether `path` is a match of `rx` (grep -E's search, `invert`: grep -v). A name with a newline is always a
    hit, in either sense, so that it is never skipped: Python's `$` also matches before a final newline, which
    grep never sees in a line."""
    return "\n" in path or bool(rx.search(path)) != invert


def inputs_hash(cwd: Path, rev: str, pattern: str) -> str:
    """sha256 of the tracked entries `pattern` matches, one `<mode> <type> <object>`, tab, quoted path, newline
    each: what `git ls-tree -r <rev>` prints for them (quoted names included), without a name's own bytes able
    to forge a line."""
    rx = re.compile(pattern)
    text = "".join(f"{meta}\t{quote_path(path)}\n" for meta, path in tree_lines(cwd, rev) if hits(path, rx))
    return hashlib.sha256(text.encode("utf-8")).hexdigest()


def read_list(path: Path) -> list[str]:
    return [p for p in path.read_bytes().decode("utf-8", "surrogateescape").split("\0") if p]


def emit(text: str) -> None:
    sys.stdout.flush()
    sys.stdout.buffer.write(text.encode("utf-8", "surrogateescape") + b"\n")
    sys.stdout.buffer.flush()


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("list")
    p.add_argument("--range", required=True)
    p.add_argument("--out", type=Path, required=True)
    p = sub.add_parser("match")
    p.add_argument("--list", type=Path, required=True)
    p.add_argument("--invert", action="store_true")
    p.add_argument("pattern")
    p = sub.add_parser("count")
    p.add_argument("--list", type=Path, required=True)
    p = sub.add_parser("inputs")
    p.add_argument("--rev", default="HEAD")
    p.add_argument("pattern")
    args = ap.parse_args(argv)   # a usage error exits 2 as well
    try:
        return run(args)
    except Exception as e:   # any failure is 2, never the 1 of "no match": the workflows fail the step on it
        print(f"changed_paths: {args.cmd}: {type(e).__name__}: {e}", file=sys.stderr)
        return 2


def run(args: argparse.Namespace) -> int:
    cwd = Path.cwd()
    if args.cmd == "list":
        paths = changed(cwd, args.range)
        args.out.write_bytes("".join(f"{x}\0" for x in paths).encode("utf-8", "surrogateescape"))
        return 0
    if args.cmd == "match":
        rx = re.compile(args.pattern)
        found = [x for x in read_list(args.list) if hits(x, rx, args.invert)]
        for x in found:
            emit(quote_path(x))
        return 0 if found else 1
    if args.cmd == "count":
        print(len(read_list(args.list)))
        return 0
    print(inputs_hash(cwd, args.rev, args.pattern))
    return 0


if __name__ == "__main__":
    sys.exit(main())
