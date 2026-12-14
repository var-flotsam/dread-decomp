#!/usr/bin/env python3
"""Source debt, reported against a base: placeholder types and address-named files and directories.

The second review's R2-13 (issue #1169). Since the review the tree's placeholder types and address-named files had
grown a little at each pass (+71 types, +3 `fn_` files at the verification pass), and nothing reported it. This counts
three kinds of source debt over src/, include/ and drafts/ and, with --base, reports how each changed against the
base. It reports only: the owner has not decided whether growth blocks (docs/reference.md, "Source debt"), so --base
exits 0 whatever the change; --enforce makes growth of a hand-written kind exit 1, for when a gate is decided.

  placeholder-types  definitions of a type whose name is `Unk` and an upper-case letter, a digit or `_`
                     (`UnkStruct_0x40`, `UnkActor`, `UnkTU12_State`; not `Unknown...`): a `struct`, `class`, `union`
                     or `enum` with a body, a `using Unk... =` alias, a `typedef ... Unk...;` (a function pointer's
                     `typedef R (*Unk...)(...)` too). A specialisation of a template (`template <> struct
                     base::UnkDtorTraits<Tag> {`, partial ones too) is not a new type and does not count. Counted per
                     file and name, so the same placeholder defined again as another file's local view is one more; a
                     forward declaration is not a definition. Comments, strings, character literals and `#if 0`
                     blocks are blanked first; a digit separator (`1'000`) is not a character literal.
  address-files      files whose name is an address: `fn_<addr>.cpp` (any suffix). A file named for its class and
                     function with an address suffix (`CClass_Invoke_l095774.cpp`) is named for its unit, not counted.
  address-dirs       directories named for an address or an address slice (tools/unit_move.py's `game_s<N>`,
                     `game_lo`, `game_hi`, `game_<hex>`), at any depth; a directory counts once however many files it
                     holds, and a directory of drafts/ is the same directory as its folder under src/.

drafts/ is counted with src/ and include/, so promoting a draft (tools/drafts.py promote) changes nothing. Generated
sources (`.gitattributes`: tools/progress.py GENERATED_DIRS, the generated headers) are a figure of their own: the
hand-written figures are what --enforce gates. Each kind is a whole-tree total, so a file or directory moved or
renamed, a placeholder moved from a source into a header, or two views of one placeholder joined changes nothing.
Beside the totals, --base reports the functions newly done (data/functions/: `U` or `W` at the base, or not listed,
and `O`, `m` or `M` now) and, when there are some, each hand-written kind's change in the whole tree divided by them:
a figure a later gate can use without blocking matches. It is a whole-tree change, so a pull request that only joins
or moves types beside its new functions reads as a negative figure. When a hand-written total grew, each file (or
path) whose count of that kind changed is listed, with the names added and removed.

--base REF compares with the merge base of REF and HEAD (or --head's revision; REF itself when git cannot find one, as
in a shallow clone), the way tools/one_definition.py --base does; CI runs it in the policy job against the pull
request's base. The tree at the base is read from git; the side compared is the working tree (tracked and untracked
files git does not ignore), or with --head REV that revision. Paths come NUL-separated from git plumbing, never quoted
(tools/changed_paths.py). Any error (a revision git cannot read, a bad row, the summary file) prints `WARNING
source_debt: <error>` and exits 0, so the report never fails a pull request; with --enforce it exits 2.

Not counted: placeholder-named directories (`UnkTU<N>`, `UnkUnit<N>`): a unit with no name yet has nowhere else to
go, and moving files out of an address slice into one is progress; placeholder members (`field_0x..`, `unk_..`),
`fn_<addr>` and `g_unk_<addr>` names (tools/rename.py and tools/rename_global.py keep those); a `typedef struct
{...} Unk...;` whose name follows the body (none in the tree today).

Usage:
  python tools/source_debt.py                         # today's counts, by kind, hand-written and generated
  python tools/source_debt.py --list placeholder-types   # each counted item of one kind
  python tools/source_debt.py --base origin/main      # how each kind changed against the merge base (CI; exit 0)
  python tools/source_debt.py --base origin/main --enforce   # exit 1 when a hand-written kind grew (not in CI)
  python tools/source_debt.py --base origin/main --head HEAD --summary "$GITHUB_STEP_SUMMARY"
"""

from __future__ import annotations

import argparse
import csv
import io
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
TOPS = ("src", "include", "drafts")
DONE = {"O", "m", "M"}       # data/functions/ statuses of a function decompiled in src/
NOT_DONE = {"U", "W"}

# A placeholder type's name: `Unk`, then an upper-case letter, a digit or `_` (so not `Unknown...`).
NAME = r"(Unk[A-Z0-9_]\w*)\b"
ATTRS = r"(?:(?:alignas\s*\((?:[^()]|\([^()]*\))*\)|__attribute__\s*\(\((?:[^()]|\([^()]*\))*\)\)|\[\[[^\]]*\]\])\s*)*"
TYPE_DEFS = [
    # struct/class/union/enum with a body: `struct alignas(8) UnkFoo final : Base {`; with `<...>` after the name
    # it is a specialisation of a template (`spec`), not a new type
    re.compile(r"\b(?:struct|class|union|enum(?:\s+(?:class|struct))?)\s+" + ATTRS + r"(?:\w+::)*" + NAME
               + r"\s*(?P<spec><[^;{}]*>\s*)?(?:final\s*)?(?::(?!:)[^;{}]*)?\{"),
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


# A number (read whole, so a digit separator, `1'000`, is not a character literal), a comment, a string or a character
# literal (a raw string is read as a plain one: none holds a type definition).
BLANKED = re.compile(r"(?P<number>(?<![\w.])\.?\d(?:[eEpP][+-]|[\w.]|'(?=\w))*)|//[^\n]*|/\*.*?(?:\*/|\Z)"
                     r"|\"(?:\\.|[^\"\\\n])*\"?|'(?:\\.|[^'\\\n])*'?", re.S)
DIRECTIVE = re.compile(r"^\s*#\s*(if|ifdef|ifndef|elif|else|endif)\b\s*(.*)$")


def blank(text: str) -> str:
    """`text` with its comments, strings and character literals replaced by a space each (a number is read whole and
    kept), and the lines of each `#if 0` block (to its `#else`, `#elif` or `#endif`) emptied."""
    return drop_if0(BLANKED.sub(lambda m: m.group() if m.group("number") else " ", text))


def drop_if0(code: str) -> str:
    """`code` with the lines `#if 0` keeps out emptied; an `#else` or `#elif` of that `#if` is kept."""
    out, stack = [], []   # stack: per open #if, whether it is a dead `#if 0` branch
    for line in code.split("\n"):
        m = DIRECTIVE.match(line)
        dead = any(stack)
        if m:
            word, rest = m.group(1), m.group(2).strip()
            if word.startswith("if"):
                stack.append(word == "if" and re.fullmatch(r"0+", rest.split()[0] if rest else "") is not None)
            elif stack and word in ("else", "elif"):
                stack[-1] = False
            elif stack and word == "endif":
                stack.pop()
        out.append("" if dead else line)
    return "\n".join(out)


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
            if m.groupdict().get("spec"):   # a specialisation of a template: not a new type
                seen.add(key)
                continue
            if key not in seen:   # two patterns never count one spelling twice
                seen.add(key)
                found[m.group(1)] += 1
    return found


def address_dirs(path: str) -> list[str]:
    """The address-named directories on a file's path, each as the path to it."""
    parts = PurePosixPath(path).parts[:-1]
    if parts and parts[0] == "drafts":   # a draft's folder is the one it will have under src/ (drafts/README.md)
        parts = ("src",) + parts[1:]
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

    def hand(self, kind: str) -> Counter:
        """A kind's hand-written items (the figures --enforce gates)."""
        return Counter({i: n for i, n in self.items[kind].items() if not item_generated(i)})

    def split(self, kind: str) -> tuple[int, int]:
        """(hand-written, generated) of a kind."""
        h = sum(self.hand(kind).values())
        return h, self.total(kind) - h


def item_generated(item) -> bool:
    return generated(item[0] if isinstance(item, tuple) else item + "/x")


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


def function_statuses(root: Path, rev: str | None) -> dict[str, str]:
    """{address: status} from data/functions/ at a revision, or in the working tree when rev is None."""
    if rev is None:
        texts = [f.read_text(encoding="utf-8") for f in sorted((root / "data" / "functions").glob("*.csv"))]
    else:
        listed = git(root, "ls-tree", "-z", "--full-tree", rev, "--", "data/functions/")
        oids = [rec.partition("\t")[0].split(" ")[2] for rec in listed.stdout.split("\0")
                if rec and rec.endswith(".csv") and " blob " in rec.partition("\t")[0]]
        texts = cat_blobs(root, oids)
    out = {}
    for text in texts:
        for row in csv.DictReader(io.StringIO(text)):
            if row.get("address"):
                out[row["address"]] = row.get("status", "")
    return out


def newly_done(base: dict[str, str], head: dict[str, str]) -> int:
    """Functions done now (`O`, `m`, `M`) that were not at the base (`U`, `W`, or not listed)."""
    return sum(1 for a, st in head.items() if st in DONE and base.get(a, "U") in NOT_DONE)


def change(base: Debt, head: Debt, kind: str, part: int) -> int:
    """A kind's change in hand-written (part 0) or generated (part 1) items."""
    return head.split(kind)[part] - base.split(kind)[part]


def grown(base: Debt, head: Debt) -> list[str]:
    return [k for k in KINDS if change(base, head, k, 0) > 0]


def changes(kind: str, base: Debt, head: Debt) -> list[str]:
    """Where a kind's hand-written count changed, one line per file (types: the names added and removed) or path."""
    b, a = base.hand(kind), head.hand(kind)
    if kind != "placeholder-types":
        return ([f"  + {p}" for p in sorted(set(a) - set(b))] + [f"  - {p}" for p in sorted(set(b) - set(a))])
    files: dict[str, list[str]] = {}
    for key in sorted(set(a) | set(b)):
        d = a.get(key, 0) - b.get(key, 0)
        if d:
            mark = ("+" if d > 0 else "-") + key[1] + (f" x{abs(d)}" if abs(d) > 1 else "")
            files.setdefault(key[0], []).append(mark)
    return [f"  {path}: {' '.join(v)}" for path, v in sorted(files.items())]


def per_function(n: int, done: int | None) -> str:
    """A kind's change in the whole tree divided by the functions newly done, only when there are some (`-`
    otherwise): a whole-tree change, so a pull request that only moves or joins types reads as a negative figure."""
    return f"{n / done:+.2f}" if done else "-"


def table(head: Debt, base: Debt | None, done: int | None = None) -> list[str]:
    """The counts as Markdown: per kind, hand-written (the base's, now, the change, the change divided by the functions
    newly done when there are some) and generated (now, the change)."""
    if base is None:
        rows = ["| Source debt | Hand-written | Generated |", "|---|---:|---:|"]
        for k in KINDS:
            h, g = head.split(k)
            rows.append(f"| {k} | {h} | {g} |")
        return rows
    rows = ["| Source debt | Hand-written at base | Now | Change | Change in the whole tree / new functions "
            "| Generated now | Generated change |", "|---|---:|---:|---:|---:|---:|---:|"]
    for k in KINDS:
        (hb, _), (h, g) = base.split(k), head.split(k)
        rows.append(f"| {k} | {hb} | {h} | {h - hb:+d} | {per_function(h - hb, done)} | {g} "
                    f"| {change(base, head, k, 1):+d} |")
    if done is not None:
        rows.append("\nFunctions newly done (data/functions/: `U`, `W` or not listed at the base; `O`, `m` or `M` "
                    f"now): {done}.")
    return rows


def compare(base: Debt, head: Debt, against: str, done: int, enforce: bool = False) -> tuple[int, list[str]]:
    """(exit status, report lines): 1 only with enforce, when a hand-written kind grew."""
    lines = []
    up = grown(base, head)
    for k in up:
        hb, h = base.split(k)[0], head.split(k)[0]
        lines.append(f"GREW {k}: {hb} hand-written at {against}, {h} now. Where it changed:")
        lines += changes(k, base, head)
    summary = (", ".join(f"{k} {change(base, head, k, 0):+d}" for k in KINDS)
               + f"; generated placeholder-types {change(base, head, 'placeholder-types', 1):+d}"
               + (f"; {done} functions newly done, placeholder-types change in the whole tree / new functions "
                  + per_function(change(base, head, "placeholder-types", 0), done) if done else
                  "; no function newly done"))
    if enforce and up:
        lines.append(f"FAIL source debt: more hand-written {' and '.join(up)} than at {against} ({summary}). Give the "
                     "new placeholder a real name, use the type's existing definition or header, or name the file and "
                     "directory for its class or unit (tools/tu_map.py --function <addr>); a move or rename passes")
        return 1, lines
    if enforce:
        lines.append(f"PASS source debt: no hand-written kind grew against {against} ({summary})")
    else:
        lines.append(f"REPORT source debt against {against}, hand-written ({summary}); a report, not a gate")
    return 0, lines


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--base", default=None, help="report how each kind changed against the merge base of REF and HEAD")
    ap.add_argument("--head", default=None, help="count at this revision instead of the working tree")
    ap.add_argument("--enforce", action="store_true", help="with --base: exit 1 when a hand-written kind grew")
    ap.add_argument("--list", choices=KINDS, default=None, help="print each counted item of a kind")
    ap.add_argument("--summary", default=None, help="append the counts as a Markdown table to this file")
    args = ap.parse_args(argv)
    if args.enforce and not args.base:
        ap.error("--enforce needs --base")
    try:
        return run(args)
    except Exception as e:   # any failure (git, csv, parsing, the report, the summary file): a message, no traceback
        message = f"{type(e).__name__}: {e}" if not isinstance(e, RuntimeError) else str(e)
        if args.enforce:
            print(f"source debt: {message}", file=sys.stderr)
            return 2
        # a report never fails a pull request (the coordinator's re-check of #1239): a warning and exit 0
        print(f"WARNING source_debt: {message}")
        return 0


def run(args: argparse.Namespace) -> int:
    root = ROOT
    head = revision_debt(root, args.head) if args.head else worktree_debt(root)
    fork = fork_point(root, args.base, args.head or "HEAD") if args.base else None
    base = revision_debt(root, fork) if fork else None
    done = newly_done(function_statuses(root, fork), function_statuses(root, args.head)) if fork else None
    if args.list:
        for item, n in sorted(head.items[args.list].items()):
            print(("  ".join(item) if isinstance(item, tuple) else item) + (f"  x{n}" if n > 1 else ""))
    rows = table(head, base, done)
    print("\n".join(rows))
    status = 0
    if base is not None:
        status, lines = compare(base, head, f"{args.base} ({fork[:12]})", done, args.enforce)
        print("\n".join(lines))
    if args.summary:
        with open(args.summary, "a", encoding="utf-8") as f:
            f.write("### Source debt (tools/source_debt.py, a report)\n\n" + "\n".join(rows) + "\n\n")
    return status

if __name__ == "__main__":
    sys.exit(main())
