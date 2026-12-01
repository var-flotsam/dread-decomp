#!/usr/bin/env python3
"""Derive virtual table addresses by agreement and write data/vtable_addresses.csv (tools/dread/vtable_addresses.py).

For every class whose vtable the tree's matching functions refer to by name (`vtable for X`), collect the address the
original's own instructions encode at each reference (tools/name_check.py's collection, with these names taken out
of check.py's resolution). A class is recorded only when every reference agrees, no other class's references reach
that address, the references come from at least vtable_addresses.MIN_FILES source files, and the address holds a
virtual table (and agrees with data/class_methods.csv where that knows the table or a slot). check.py then resolves
`vtable for X` to it, so a reference that names the wrong class's table is a RELOC mismatch.

Every class left out is listed with why: `disagree` (references reach different addresses: each is a finding, a
reference to the wrong table or one name used for two classes), `shared` (another class's references reach the
same address), `few` (too few source files to rule out one mistaken source), `table` (the address does not look like
the class's table).

Usage:
  python tools/gen_vtable_addresses.py --version 2.1.0           # derive and report; writes nothing
  python tools/gen_vtable_addresses.py --version 2.1.0 --write   # also write data/vtable_addresses.csv
Reads the objects tools/check.py built (run it first) and the user's own dump.
"""

from __future__ import annotations

import argparse
import csv
import sys
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from dread import vtable_addresses  # noqa: E402
from dread.paths import DATA  # noqa: E402

GENERATED_PREFIXES = tuple(f"src/{d}/" for d in ("reflection", "reflection_types", "reflection_statics", "clones",
                                                 "tables", "lifted"))


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--version", required=True)
    ap.add_argument("--write", action="store_true", help="write data/vtable_addresses.csv")
    args = ap.parse_args()

    import asmdiff
    import check
    import name_check

    uses, names, _ = name_check.collect(args.version, only=lambda n: n.startswith(vtable_addresses.PREFIX))
    refs: dict[str, list[tuple[int, str, int]]] = defaultdict(list)
    for (_scope, symbol), rs in uses.items():
        refs[names.get(symbol, symbol)[len(vtable_addresses.PREFIX):]].extend(rs)
    original = asmdiff.Original(args.version)
    rows, _ = check.load_csv()
    with (DATA / "class_methods.csv").open(encoding="utf-8", newline="") as f:
        known, slots = vtable_addresses.class_knowledge(list(csv.DictReader(f)), check.csv_by_name(rows))
    table = vtable_addresses.table_test(original, original.sizes, known, slots)
    found, rejected = vtable_addresses.derive(refs, table)

    def generated(cls: str) -> int:
        return sum(1 for _a, s, _f in refs[cls] if s.startswith(GENERATED_PREFIXES))
    total = sum(len(v) for v in refs.values())
    agreed = sum(r["references"] for r in found)
    print(f"gen_vtable_addresses: {total} references to {len(refs)} classes' vtables; {len(found)} classes recorded "
          f"({agreed} references, {sum(generated(r['class']) for r in found)} in generated sources), "
          f"{len(rejected)} left out")
    for r in found:
        print(f"  {r['address']}  {r['class']}  {r['references']} references, {r['functions']} functions, "
              f"{r['files']} files, {r['slots']} slots, checked: {r['checked']}")
    for cls, why, detail in rejected:
        n = len(refs[cls])
        if why == "disagree":
            print(f"DISAGREE  {cls}  ({n} references)")
            for a, where in sorted(detail.items()):
                fns = sorted({f"{fn:#x} {src}" for src, fn in where})
                print(f"    {a:#x}: {len(where)} references, " + "; ".join(fns[:4])
                      + (f" and {len(fns) - 4} more" if len(fns) > 4 else ""))
        elif why == "shared":
            print(f"SHARED  {cls}  ({n} references): the same address as {', '.join(detail)}")
        elif why == "few":
            print(f"few  {cls}  ({n} references in {len(detail)} files: {', '.join(detail)})")
        else:
            print(f"TABLE  {cls}  ({n} references): {detail}")
    if args.write:
        vtable_addresses.write(found)
        print(f"wrote {vtable_addresses.PATH.relative_to(DATA.parent).as_posix()}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
