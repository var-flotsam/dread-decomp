#!/usr/bin/env python3
"""Branch outcomes of the original that no input can take: data/unflippable_branches.csv (survey, add, check).

The functional test (tools/equiv_test.py --any-kind) needs every conditional branch of the original to go both
ways over the inputs compared. An outcome that no input can take counts as covered only with a recorded proof
that it cannot happen (owner, 2026-12-12), one branch at a time: a row of the table, proved again by every reader
(tools/dread/unflippable.py has the proof's rules and what it assumes). Needs the dump (orig/<version>).

  prove ADDR [ADDR ...]      every conditional branch of each original function, both outcomes: which each of the
                             two provers shows never happen (a survey; writes nothing; --all: with why not)
  add ADDR BRANCH OUTCOME    prove that the branch at BRANCH of the function at ADDR never has OUTCOME ("taken"
                             or "not-taken") and record the row, with the first prover's argument when it proves
                             it, else `ranges` when the second does; refused, writing nothing, when neither does

Two provers (tools/dread/unflippable.py, "Two provers"): the first follows the paths to the branch backwards; the
second (tools/dread/branch_ranges.py, from #1233) runs forward from the entry over value ranges, through loops and
jump tables. A row's `argument` names the one that proved it, and every reader runs that one.
  --check                    every row: well formed, its digest the original's code, its proof holding with the
                             argument it records; and every verdict of data/equivalence.csv that notes it rests on
                             rows ("unflippable <key>" in its detail) still rests on exactly those (the check job's
                             nightly and manual runs). A report: it lists the problems and exits 0, and exits 1
                             only when the table cannot be read (owner, 2026-12-15, decision 7: the rows serve
                             tier-3 coverage alone, which no done figure counts; tools/equiv_test.py, "Accepted
                             gaps")

A row is never written by hand (the proof is what makes it a row, and --check runs it again). It is deleted when
its function no longer needs it, and should be when its proof stops holding (--check lists it). `add` takes no
lock: two at once in one checkout can lose a row (the later write drops the other's), never add an unproved one;
run them one at a time.

Usage:
  python tools/unflippable.py --version 2.1.0 prove 0x71005571e0 [--all]
  python tools/unflippable.py --version 2.1.0 add 0x71005571e0 0x7100557408 not-taken
  python tools/unflippable.py --version 2.1.0 --check
"""

from __future__ import annotations

import argparse
import csv
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from dread import unflippable as uf  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
EQUIVALENCE = ROOT / "data" / "equivalence.csv"
NOTE = re.compile(r"\bunflippable ([0-9a-f]{8})\b")


def original(version: str):
    import asmdiff
    return asmdiff.Original(version)


def function_code(orig, address: int) -> bytes | None:
    return orig.function(address) if address in orig.sizes else None


def notes(path: Path = EQUIVALENCE) -> dict[int, str]:
    """{address: key} of the verdicts whose detail notes that they rest on rows of the table."""
    out = {}
    if path.is_file():
        with path.open(encoding="utf-8", newline="") as fh:
            for r in csv.DictReader(fh):
                m = NOTE.search(r.get("detail") or "")
                if m:
                    out[int(r["address"], 16)] = m.group(1)
    return out


def check(orig, rows: list, verdicts: dict[int, str]) -> list[str]:
    """Every problem of the table (uf.row_problems) and of the verdicts that rest on it: a noted key that is not
    the key of the function's rows that hold today (a row deleted, changed or no longer proved: the verdict must be
    judged again)."""
    problems = []
    seen = set()
    by_function: dict[int, list] = {}
    for r in rows:
        key = (r.function, r.branch, r.never)
        if key in seen:
            problems.append(f"{r.function:#x} {r.branch:#x} {r.never}: listed twice")
        seen.add(key)
        by_function.setdefault(r.function, []).append(r)
    for a, rs in sorted(by_function.items()):
        code = function_code(orig, a)
        for r in rs:
            problems += uf.row_problems(r, code)
    for a, key in sorted(verdicts.items()):
        code = function_code(orig, a)
        have = uf.exempt(a, code, by_function.get(a, [])).key if code is not None else ""
        if have != key:
            problems.append(f"{a:#x}: its verdict in data/equivalence.csv rests on rows {key}, the table's proved "
                            f"rows are {have or 'none'}: judge it again (tools/equiv_test.py --rejudge --only)")
    return problems


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--version", default="2.1.0")
    ap.add_argument("--check", action="store_true", help="every row proved on the original, every noted verdict current")
    sub = ap.add_subparsers(dest="cmd")
    p = sub.add_parser("prove", help="which outcomes of each function's branches the proof shows never happen")
    p.add_argument("functions", nargs="+")
    p.add_argument("--all", action="store_true", help="also the outcomes it cannot prove, with why")
    a = sub.add_parser("add", help="prove one outcome impossible and record its row")
    a.add_argument("function")
    a.add_argument("branch")
    a.add_argument("outcome", choices=["taken", "not-taken"])
    args = ap.parse_args(argv)
    uf.VERSION = args.version   # (the image the second prover reads jump tables from)
    orig = original(args.version)
    if args.check:
        try:
            rows = uf.read_table()
        except ValueError as e:
            print(f"data/unflippable_branches.csv: {e}")
            return 1
        found = check(orig, rows, notes())
        for f in found:
            print(f)
        print(f"{len(rows)} rows, {len(found)} problems" + (" (a report: tier-3 coverage only, nothing done rests on "
                                                            "them)" if found else ""))
        return 0
    if args.cmd == "prove":
        for text in args.functions:
            fa = int(text, 16)
            code = function_code(orig, fa)
            if code is None:
                print(f"{fa:#x}: no such function in the original")
                continue
            for b, taken, first, second in uf.survey(code, fa):
                word = "taken" if taken else "not-taken"
                said = []
                if isinstance(first, uf.Proof):
                    said.append(f"first proves it ({first.argument}; {first.paths} paths)")
                elif args.all:
                    said.append(f"first: {first}")
                if isinstance(second, uf.Proof):
                    said.append(f"second proves it ({uf.RANGES})")
                elif args.all:
                    said.append(f"second: {second}")
                if isinstance(first, uf.Proof) or isinstance(second, uf.Proof):
                    print(f"{fa:#x} {b:#x} never {word}: " + "; ".join(said))
                elif args.all:
                    print(f"{fa:#x} {b:#x} {word}: " + "; ".join(said))
        return 0
    if args.cmd == "add":
        fa, b = int(args.function, 16), int(args.branch, 16)
        code = function_code(orig, fa)
        if code is None:
            print(f"{fa:#x}: no such function in the original")
            return 1
        taken = args.outcome == "taken"
        try:
            proof = uf.prove(code, fa, b, taken)
        except uf.Refused as e:
            try:
                proof = uf.prove_ranges(code, fa, b, taken)
            except uf.Refused as e2:
                print(f"not recorded: first prover: {e}; second prover: {e2}")
                return 1
        rows = [r for r in uf.read_table() if (r.function, r.branch, r.never) != (fa, b, uf.NEVER[not taken])]
        rows.append(uf.Row(fa, b, uf.NEVER[not taken], proof.argument, uf.code_digest(code, fa)))
        uf.write_table(rows)
        how = proof.argument if proof.argument == uf.RANGES else f"{proof.argument}; {proof.paths} paths"
        print(f"recorded: {fa:#x} {b:#x} never {uf.NEVER[not taken]} ({how})")
        return 0
    ap.print_help()
    return 2


if __name__ == "__main__":
    sys.exit(main())
