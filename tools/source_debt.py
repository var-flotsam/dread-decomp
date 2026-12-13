#!/usr/bin/env python3
"""Source debt may not grow: placeholder types and address-named files and directories in src/ and include/.

The second review's R2-13 (issue #1169). Since the review the tree's placeholder types and address-named files had
grown a little at each pass (+71 types, +3 `fn_` files at the verification pass), and nothing stopped a pull request
from adding more. This counts three kinds of source debt and, with --base, fails when any of them grew against the
base:

  placeholder-types  definitions of a type whose name starts with `Unk` (`UnkStruct_0x40`, `UnkActor`,
                     `UnkTU12_State`): a `struct`, `class`, `union` or `enum` with a body (a template's partial or
                     full specialisation is one more), a `using Unk... =` alias, a `typedef ... Unk...;` (a function
                     pointer's `typedef R (*Unk...)(...)` too). Counted per file and name, so the same placeholder
                     defined again as another file's local view is one more; a forward declaration is not a
                     definition. Comments, strings and character literals are blanked first.
  address-files      files whose name is an address: `fn_<addr>.cpp` (any suffix). A file named for its class and
                     function with an address suffix (`CClass_Invoke_l095774.cpp`) is named for its unit, not counted.
  address-dirs       directories named for an address or an address slice (tools/unit_move.py's `game_s<N>`,
                     `game_lo`, `game_hi`, `game_<hex>`), at any depth; a directory counts once however many files it
                     holds. CLAUDE.md, "Files by unit": no new ones.

Each kind is counted over the whole tree, the generated sources (tools/progress.py GENERATED_DIRS, the generated
headers) included and reported apart, and gated as a whole-tree total: more than at the base fails, the same or fewer
passes. So a file or directory moved or renamed, a placeholder moved from a source into a header, or two views of one
placeholder joined passes, and a placeholder or `fn_` file paid for by another kind's cleanup does not. When a total
grew, each file (or path) whose count of that kind changed is listed, with the names added and removed.

--base REF compares with the merge base of REF and HEAD (or --head's revision; REF itself when git cannot find one, as in a shallow clone),
the way tools/one_definition.py --base does; CI runs it in the policy job against the pull request's base. The tree
at the base is read from git; the side compared is the working tree (tracked and untracked files git does not
ignore), or with --head REV that revision. Paths come NUL-separated from git plumbing, never quoted
(tools/changed_paths.py). A revision git cannot read stops the run (exit 2), so a failure never reads as "no growth".

Not counted: placeholder-named directories (`UnkTU<N>`, `UnkUnit<N>`): a unit with no name yet has nowhere else to
go, and moving files out of an address slice into one is progress; placeholder members (`field_0x..`, `unk_..`),
`fn_<addr>` and `g_unk_<addr>` names (tools/rename.py and tools/rename_global.py keep those); a `typedef struct
{...} Unk...;` whose name follows the body (none in the tree today); drafts/.

Usage:
  python tools/source_debt.py                         # today's counts, by kind, hand-written and generated
  python tools/source_debt.py --list placeholder-types   # each counted item of one kind
  python tools/source_debt.py --base origin/main      # fail when a kind grew against the merge base (CI)
  python tools/source_debt.py --base origin/main --head HEAD --summary "$GITHUB_STEP_SUMMARY"
"""

from __future__ import annotations

import argparse
import os
import subprocess
import re
import sys
from collections import Counter
from pathlib import Path, PurePosixPath

sys.path.insert(0, str(Path(__file__).resolve().parent))
from equiv_audit import git, git_ok  # noqa: E402
from fakematch import GENERATED_HEADERS, SOURCE_SUFFIXES  # noqa: E402
from progress import GENERATED_DIRS  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
KINDS = ("placeholder-types", "address-files", "address-dirs")
TOPS = ("src", "include")

# A placeholder type's name: `Unk` and the rest of an identifier.
NAME = r"(Unk\w*)\b"
ATTRS = r"(?:(?:alignas\s*\((?:[^()]|\([^()]*\))*\)|__attribute__\s*\(\((?:[^()]|\([^()]*\))*\)\)|\[\[[^\]]*\]\])\s*)*"
TYPE_DEFS = [
    # struct/class/union/enum with a body: `struct alignas(8) UnkFoo<int> final : Base {`
    re.compile(r"\b(?:struct|class|union|enum(?:\s+(?:class|struct))?)\s+" + ATTRS + r"(?:\w+::)*" + NAME
               + r"\s*(?:<[^;{}]*>\s*)?(?:final\s*)?(?::(?!:)[^;{}]*)?\{"),
    # `using UnkFoo = ...;` (a template alias too)
    re.compile(r"\busing\s+" + NAME + r"\s*" + ATTRS + r"="),
    # `typedef R (*UnkFn)(...);`
    re.compile(r"\btypedef\b[^;{}]*?\(\s*(?:\w+::)*\*\s*" + NAME + r"\s*\)"),
    # `typedef X UnkFoo;`, `typedef X UnkFoo[4];`
    re.compile(r"\btypedef\b[^;{}()]*?\b" + NAME + r"\s*(?:\[[^\]]*\]\s*)*;"),
    re.compile(r"\btypedef\b[^;{}]*\)\)\s*" + NAME + r"\s*(?:\[[^\]]*\]\s*)*;"),
]
ADDRESS_FILE = re.compile(r"^fn_[0-9a-f]{6,16}(?:\.[^/]*)?$")
# tools/unit_move.py's address slices, and a directory named for an address alone (`fn_<addr>`, `0x<addr>`, `<addr>`).
ADDRESS_DIR = re.compile(r"^(?:game_(?:s\d+|lo|hi|[0-9a-f]{6,16})|(?:fn_|0x)?(?=[0-9a-f]*\d)[0-9a-f]{8,16})$")


# A comment, a string or a character literal (a raw string is read as a plain one: none holds a type definition).
BLANKED = re.compile(r"//[^\n]*|/\*.*?(?:\*/|\Z)|\"(?:\\.|[^\"\\\n])*\"?|'(?:\\.|[^'\\\n])*'?", re.S)


def blank(text: str) -> str:
    """`text` with its comments, strings and character literals replaced by a space each."""
    return BLANKED.sub(" ", text)


def generated(path: str) -> bool:
    """Whether a repository path is a generated source (CLAUDE.md, "Generated sources"; .gitattributes)."""
    parts = path.split("/")
    return path.startswith(GENERATED_HEADERS) or (parts[0] == "src" and len(parts) > 2 and parts[1] in GENERATED_DIRS)


def in_scope(path: str) -> bool:
    return path.split("/", 1)[0] in TOPS and "/" in path


def type_definitions(text: str) -> Counter:
    """The placeholder type names `text` (a file) defines, each as often as it is defined."""
    code = blank(text.replace("\r\n", "\n"))
    found = Counter()
    seen: set[tuple[int, str]] = set()
    for rx in TYPE_DEFS:
        for m in rx.finditer(code):
            key = (m.start(1), m.group(1))
            if key not in seen:   # two patterns never count one spelling twice
                seen.add(key)
                found[m.group(1)] += 1
    return found


def address_dirs(path: str) -> list[str]:
    """The address-named directories on a file's path, each as the path to it."""
    parts = PurePosixPath(path).parts[:-1]
    return ["/".join(parts[:i + 1]) for i, p in enumerate(parts) if i > 0 and ADDRESS_DIR.match(p)]


class Debt:
    """One tree's source debt: per kind, {item: count} (types: (file, name); files and directories: path), each
    item also tagged hand or generated."""

    def __init__(self) -> None:
        self.items: dict[str, Counter] = {k: Counter() for k in KINDS}

    def add_file(self, path: str, text: str | None) -> None:
        if ADDRESS_FILE.match(PurePosixPath(path).name):
            self.items["address-files"][path] += 1
        for d in address_dirs(path):
            self.items["address-dirs"][d] = 1
        if text is not None:
            for name, n in type_definitions(text).items():
                self.items["placeholder-types"][(path, name)] += n

    def total(self, kind: str) -> int:
        return sum(self.items[kind].values())

    def split(self, kind: str) -> tuple[int, int]:
        """(hand-written, generated) of a kind."""
        gen = sum(n for item, n in self.items[kind].items() if generated(item[0] if isinstance(item, tuple) else item + "/x"))
        return self.total(kind) - gen, gen


def reads_types(path: str) -> bool:
    return path.endswith(SOURCE_SUFFIXES)


def worktree_debt(root: Path) -> Debt:
    """The working tree's debt: tracked files still on disk and untracked ones git does not ignore."""
    out = git_ok(root, "ls-files", "-z", "--cached", "--others", "--exclude-standard", "--", *TOPS)
    debt = Debt()
    for path in sorted({p for p in out.split("\0") if p}):
        full = root / path
        if not in_scope(path) or not full.is_file():
            continue
        text = full.read_bytes().decode("utf-8", "replace") if reads_types(path) else None
        debt.add_file(path, text)
    return debt


def revision_debt(root: Path, rev: str) -> Debt:
    """The debt of the tree at a git revision (blobs by object id, so no path is quoted or split)."""
    out = git_ok(root, "ls-tree", "-r", "-z", "--full-tree", rev, "--", *TOPS)
    entries = []
    for rec in out.split("\0"):
        if not rec:
            continue
        meta, _, path = rec.partition("\t")
        _mode, kind, oid = meta.split(" ")
        if kind == "blob" and in_scope(path):
            entries.append((path, oid))
    wanted = [(p, oid) for p, oid in entries if reads_types(p)]
    texts = cat_blobs(root, [oid for _, oid in wanted])
    debt = Debt()
    by_path = dict(zip((p for p, _ in wanted), texts))
    for path, _oid in entries:
        debt.add_file(path, by_path.get(path))
    return debt


def cat_blobs(root: Path, oids: list[str]) -> list[str]:
    """The texts of blobs by object id (`git cat-file --batch`); RuntimeError when one is missing."""
    if not oids:
        return []
    env = {**os.environ, "GIT_GRAFT_FILE": os.devnull}
    r = subprocess.run(["git", "--no-replace-objects", "cat-file", "--batch"], cwd=root, env=env,
                       input="".join(f"{o}\n" for o in oids).encode(), capture_output=True)
    if r.returncode:
        raise RuntimeError(f"git cat-file failed: {r.stderr.decode('utf-8', 'replace').strip()[:200]}")
    blob, pos, out = r.stdout, 0, []
    for oid in oids:
        nl = blob.index(b"\n", pos)
        header = blob[pos:nl].decode().split()
        if len(header) < 3 or header[1] != "blob":
            raise RuntimeError(f"git cat-file: {oid} is not a readable blob ({' '.join(header)})")
        size = int(header[2])
        out.append(blob[nl + 1:nl + 1 + size].decode("utf-8", "replace"))
        pos = nl + 1 + size + 1
    return out


def fork_point(root: Path, ref: str, head: str = "HEAD") -> str:
    """The merge base of `ref` and `head`, or `ref` itself when git finds none (a shallow clone)."""
    for r in (ref, head):
        if git(root, "rev-parse", "--verify", "--quiet", f"{r}^{{commit}}").returncode != 0:
            raise RuntimeError(f"no commit {r}")
    mb = git(root, "merge-base", ref, head)
    return mb.stdout.strip() if mb.returncode == 0 and mb.stdout.strip() else git_ok(root, "rev-parse", ref).strip()


def grown(base: Debt, head: Debt) -> list[str]:
    return [k for k in KINDS if head.total(k) > base.total(k)]


def changes(kind: str, base: Debt, head: Debt) -> list[str]:
    """Where a kind's count changed, one line per file (types: the names added and removed) or per path."""
    b, a = base.items[kind], head.items[kind]
    if kind != "placeholder-types":
        return ([f"  + {p}" for p in sorted(set(a) - set(b))] + [f"  - {p}" for p in sorted(set(b) - set(a))])
    files: dict[str, list[str]] = {}
    for key in sorted(set(a) | set(b)):
        d = a.get(key, 0) - b.get(key, 0)
        if d:
            files.setdefault(key[0], []).append(("+" if d > 0 else "-") + key[1] + (f" x{abs(d)}" if abs(d) > 1 else ""))
    return [f"  {path}: {' '.join(v)}" for path, v in sorted(files.items())]


def table(head: Debt, base: Debt | None) -> list[str]:
    """The counts as Markdown: per kind, the base's total, now (hand-written / generated), the change."""
    if base is None:
        rows = ["| Source debt | Now | Hand-written | Generated |", "|---|---:|---:|---:|"]
        for k in KINDS:
            h, g = head.split(k)
            rows.append(f"| {k} | {head.total(k)} | {h} | {g} |")
        return rows
    rows = ["| Source debt | Base | Now | Change | Hand-written now | Generated now |", "|---|---:|---:|---:|---:|---:|"]
    for k in KINDS:
        h, g = head.split(k)
        rows.append(f"| {k} | {base.total(k)} | {head.total(k)} | {head.total(k) - base.total(k):+d} | {h} | {g} |")
    return rows


def compare(base: Debt, head: Debt, against: str) -> tuple[int, list[str]]:
    """(exit status, report lines) of the ratchet: 1 when a kind grew."""
    lines = []
    up = grown(base, head)
    for k in up:
        lines.append(f"GREW {k}: {base.total(k)} at {against}, {head.total(k)} now. Where it changed:")
        lines += changes(k, base, head)
    summary = ", ".join(f"{k} {head.total(k) - base.total(k):+d}" for k in KINDS)
    if up:
        lines.append(f"FAIL source debt: more {' and '.join(up)} than at {against} ({summary}). Give the new placeholder "
                     "a real name, use the type's existing definition or header, or name the file and directory for "
                     "its class or unit (tools/tu_map.py --function <addr>); a move or rename passes")
        return 1, lines
    lines.append(f"PASS source debt: no kind grew against {against} ({summary})")
    return 0, lines


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--base", default=None, help="fail when a kind grew against the merge base of REF and HEAD")
    ap.add_argument("--head", default=None, help="count at this revision instead of the working tree")
    ap.add_argument("--list", choices=KINDS, default=None, help="print each counted item of a kind")
    ap.add_argument("--summary", default=None, help="append the counts as a Markdown table to this file")
    args = ap.parse_args(argv)
    root = ROOT
    try:
        head = revision_debt(root, args.head) if args.head else worktree_debt(root)
        fork = fork_point(root, args.base, args.head or "HEAD") if args.base else None
        base = revision_debt(root, fork) if fork else None
    except RuntimeError as e:
        print(f"source debt: {e}", file=sys.stderr)
        return 2
    if args.list:
        for item, n in sorted(head.items[args.list].items()):
            print(("  ".join(item) if isinstance(item, tuple) else item) + (f"  x{n}" if n > 1 else ""))
    rows = table(head, base)
    print("\n".join(rows))
    status = 0
    if base is not None:
        status, lines = compare(base, head, f"{args.base} ({fork[:12]})")
        print("\n".join(lines))
    if args.summary:
        with open(args.summary, "a", encoding="utf-8") as f:
            f.write("### Source debt (tools/source_debt.py)\n\n" + "\n".join(rows) + "\n\n")
    return status


if __name__ == "__main__":
    sys.exit(main())
