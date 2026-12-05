"""The addresses of guard variables and of the function-local statics of inline functions, data/inline_statics.csv.

Such an object (`_ZGV...`, `_ZZ...`) is emitted, weak, in every unit that inlines its function, and no declaration
can give it an address, so tools/check.py cannot resolve a reference to it as it resolves a named callee or global
(asmdiff.check_relocs counts it as `unresolved`; asmdiff.inline_static says which references are such). What can be
checked is that our sources name these objects consistently with the original. A reference is verified when:

  - the address the original's instruction (its GOT slot, or its adrp + lo12 pair) encodes lies in the module's
    writable data: a guard in .bss (a guard is always zero-initialized), a static in .data or .bss;
  - every reference to the symbol, in every matching function of the tree, encodes the same address: two functions
    naming one guard must agree on its address, and so must the guard and its variable wherever the function is
    inlined; and the address agrees with the one this file recorded for the symbol, if any;
  - when both a guard and its variable are referenced, the guard lies after its variable (Clang emits the variable
    first and the linker keeps that order; true of every pair in the original when this check was written).

A disagreement (two addresses for one symbol, or an address other than the recorded one) is a `STATIC` line that
fails the run: the source names one object where the original has two, or the wrong one. An address outside
writable data, or a guard not after its variable, leaves the symbol's references unverified (still `unresolved`,
under data/reloc_ceiling.csv) with a `STATIC-UNVERIFIED` note, without failing. `check.py --update` records the
address of every verified symbol here, so a later use is checked against it even when no other function names the
symbol any more, and drops the rows of symbols no matching function names.

What this cannot verify, and leaves under the ceiling: a static of local binding (the object's own, most often the
matched function's own static: no other unit names the same object, so there is nothing to agree with), and a
symbol only one function names, beyond its address lying in writable data (the first use is what gets recorded).

Columns: `symbol` (the mangled name), `address` (0x71...). Metadata only: names and addresses, never code bytes.
Standard library only.
"""

from __future__ import annotations

import csv
from dataclasses import dataclass
from pathlib import Path

from dread.paths import DATA

PATH = DATA / "inline_statics.csv"
COLUMNS = ("symbol", "address")


@dataclass(frozen=True)
class Use:
    """One reference: the function (its address, as check.py's scope) that makes it, the symbol, how (`got`,
    `address`) and the address the original's instruction encodes for it."""
    function: str
    symbol: str
    use: str
    address: int


@dataclass(frozen=True)
class Problem:
    """Why a symbol's references are not verified; `fails` when it is a disagreement (a `STATIC` line)."""
    symbol: str
    why: str
    fails: bool


def is_guard(symbol: str) -> bool:
    return symbol.startswith("_ZGV")


def guarded(guard: str) -> str:
    """The variable a guard variable guards: `_ZGVZ...` -> `_ZZ...`, `_ZGVN...` -> `_ZN...`."""
    return "_Z" + guard[len("_ZGV"):]


def read(path: Path | None = None) -> dict[str, int]:
    """The recorded addresses; empty when the file does not exist."""
    path = path or PATH
    if not path.exists():
        return {}
    with path.open(encoding="utf-8", newline="") as f:
        return {r["symbol"]: int(r["address"], 16) for r in csv.DictReader(f)}


def write(addresses: dict[str, int], path: Path | None = None) -> None:
    """One row per symbol, by symbol."""
    path = path or PATH
    with path.open("w", encoding="utf-8", newline="") as f:
        w = csv.writer(f, lineterminator="\n")
        w.writerow(COLUMNS)
        for symbol in sorted(addresses):
            w.writerow([symbol, f"{addresses[symbol]:#x}"])


def verify(uses: list[Use], recorded: dict[str, int], region) -> tuple[dict[str, int], list[Problem]]:
    """(verified symbol -> address, problems) for every symbol `uses` names. `region(address)` says which part of
    the original module an address is in (asmdiff.Original.region: "data", "bss", ...)."""
    by_symbol: dict[str, list[Use]] = {}
    for u in uses:
        by_symbol.setdefault(u.symbol, []).append(u)
    learned: dict[str, int] = {}
    problems: list[Problem] = []
    for symbol, mine in sorted(by_symbol.items()):
        addresses = sorted({u.address for u in mine})
        if len(addresses) > 1:
            where = "; ".join(f"{a:#x} in " + ", ".join(sorted({u.function for u in mine if u.address == a}))
                              for a in addresses)
            problems.append(Problem(symbol, f"the functions that name it disagree on its address: {where}", True))
            continue
        address = addresses[0]
        if symbol in recorded and recorded[symbol] != address:
            problems.append(Problem(symbol, f"data/inline_statics.csv records {recorded[symbol]:#x}; "
                                            f"{', '.join(sorted({u.function for u in mine}))} name {address:#x}",
                                    True))
            continue
        allowed = ("bss",) if is_guard(symbol) else ("data", "bss")
        part = region(address)
        if part not in allowed:
            problems.append(Problem(symbol, f"the original's address {address:#x} is in {part or 'no part of the module'}"
                                            f", not {' or '.join(allowed)}", False))
            continue
        learned[symbol] = address
    for symbol in sorted(learned):
        if is_guard(symbol) and guarded(symbol) in learned and learned[symbol] <= learned[guarded(symbol)]:
            why = (f"the guard ({learned[symbol]:#x}) is not after its variable "
                   f"({learned[guarded(symbol)]:#x})")
            problems += [Problem(symbol, why, False), Problem(guarded(symbol), why, False)]
    unverified = {p.symbol for p in problems}
    return {s: a for s, a in learned.items() if s not in unverified}, problems


def recorded_after(verified: dict[str, int], named: set[str], recorded: dict[str, int]) -> dict[str, int]:
    """What `check.py --update` writes: every verified symbol's address, and the recorded rows of the symbols still
    named but not verified this run (a disagreement keeps the record it disagrees with); a symbol no matching
    function names any more drops out."""
    out = {s: a for s, a in recorded.items() if s in named}
    out.update(verified)
    return out
