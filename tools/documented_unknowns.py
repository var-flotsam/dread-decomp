#!/usr/bin/env python3
"""The documented-unknown table, data/documented_unknowns.csv: list it, or check it against the source.

A documented unknown (owner, 2026-12-05: "yes to the documented unknown tier") is a data member or virtual slot the
binary gives no meaning for: it keeps its neutral placeholder name with a comment directly above it recording the
search, it does not make a function placeholder-bearing (tools/progress.py --quality, tools/refl_families.py), and
it is reported as its own figure. The table's columns, the rule that ties a listed name to its class, and the
helper every tool uses are in tools/dread/documented_unknowns.py.

`--check` (CI's policy job) fails when a row is malformed (a column missing; a member that is not a neutral data
member or slot placeholder, `field_0x..`, `unk_0x..`, `vf_0x..` or `vf_<n>`: never a function's own name in the
function list, a type, a global or a `pad_` array; an empty evidence sentence; a `decided_by` that is not the
pull request that added the row, `#<number>`; a row listed twice), or when the
source no longer agrees: the header is gone, does not define the class's block inside its namespaces, the block
does not declare a member of that name directly (renamed, or removed), or the comment directly above the member
does not say "Documented unknown". It also fails when any source under src/, include/, drafts/ or lib/ (its
submodules when checked out) defines another type with a listed class's short name, defines the class outside
its listed header or twice in it, aliases the name or uses it as a template parameter, or declares it ahead in
another namespace: the rule ties names by what a text shows, so the tree must hold one type of that name in
reach of the class's own scope. A class matches its row by its qualified name: another class of the short name
strictly inside the row's scope (a class or namespace there holds it, as `CCutSceneDef::CActorDef` beside
`CActorDef`) is a different class, not a clash, unless a `using` brings it into a scope. It fails, too, on an
override of a listed slot that the rule ties in a derived class when the comment directly above it does not say
"Documented unknown" and name the row as `Class::member`. A row is added by a pull request that records a
whole-binary search for the member's readers and writers, and deleted when a source for a name turns up
(CLAUDE.md, "Names").

A use through a variable ties only in a file the row's `uses` column lists (a person checked the variable's
type there); elsewhere it is not tied, and the name stays a placeholder in that function. `--check` no longer
fails on such a use, nor on a listed file without one (the 2026-12-15 friction audit, package 14, dropped the
pinning): `--uses` lists both, naming the file and line, and exits 0, for a person who wants the tie to check
the type and add the file.

A row of kind `pointee` (owner, 2026-12-11: "recorded unknown pointees count as readable") records instead a pointer
member whose pointee's class nothing in the binary names, after a whole-binary search for the objects stored in it,
recorded in the pull request that adds the row. `--check` holds it to its header (the class declares the member
directly as a non-static data member of type exactly `void*`, and the comment line directly above it opens with
"Pointee's class not known yet") and to no
`uses`; it ties no name, so the passes about the tree and the uses read the `name` rows only. tools/refl_families.py
counts a function whose class reach holds such members as reflection-declared once each has its row. The row is
deleted when the pointee gets a class: typed, the member is no longer `void*`, and `--check` fails the row.

Usage: python tools/documented_unknowns.py            # the rows
       python tools/documented_unknowns.py --check    # the table against the source (CI)
       python tools/documented_unknowns.py --uses     # uses through a variable the `uses` column does not list,
                                                      # and listed files without one (a report; exit 0)
"""

from __future__ import annotations

import argparse
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from dread import documented_unknowns as du  # noqa: E402


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--check", action="store_true", help="fail on a malformed row or one the source contradicts")
    ap.add_argument("--uses", action="store_true", help="list the uses through a variable in files the rows' `uses` "
                    "column does not list (not tied), and listed files without one; exit 0")
    args = ap.parse_args(argv)
    rows = du.read()
    if args.uses:
        found = du.unlisted_uses(du.name_rows(rows))
        for p in found:
            print(p)
        print(f"data/documented_unknowns.csv: {len(found)} use(s) through a variable not listed, or listed and gone "
              "(reported only)")
        return 0
    if args.check:
        found = du.problems(rows)
        for p in found:
            print(p)
        if found:
            print(f"{len(found)} problem(s) in data/documented_unknowns.csv")
            return 1
        print(f"data/documented_unknowns.csv: {len(rows)} row(s), each agreeing with the source")
        return 0
    for r in rows:
        what = "  pointee's class not known" if du.kind(r) == "pointee" else ""
        print(f"{r['class']}::{r['member']}{what}  ({r['header']}, {r['date']}, {r['decided_by']})\n"
              f"    {r['evidence']}")
        if (r.get("uses") or "").strip():
            print(f"    uses through a variable, checked: {', '.join(r['uses'].split())}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
