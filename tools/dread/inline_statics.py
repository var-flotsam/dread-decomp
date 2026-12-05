"""The addresses of guard variables and of the function-local statics of inline functions, data/inline_statics.csv.

Such an object (`_ZGV...`, `_ZZ...`) is emitted, weak, in every unit that inlines its function, and no declaration
can give it an address, so tools/check.py cannot resolve a reference to it as it resolves a named callee or global
(asmdiff.check_relocs counts it as `unresolved`; asmdiff.inline_static says which references are such). What can be
checked is that our sources name these objects consistently with the original. A symbol's references are verified
(kind `static`) when all of these hold:

  1. every reference to the symbol, in every matching function of the tree, encodes the same address (two
     functions naming one guard agree on its address, and so do a guard and its variable wherever the function is
     inlined), and the address agrees with the row this file records for the symbol, if any;
  2. the address lies in the module's writable data: a guard in .bss (a guard is always zero-initialized), a
     static in .data or .bss;
  3. no other symbol of our tree stands for that address: no other guard or static is referenced at it, and no
     named global or function (a `g_unk_<addr>`/`unk_<addr>`/`fn_<addr>` in src/ or include/, a row of
     data/global_names.csv or data/functions/) has it. Otherwise our link has several objects where the
     original has one;
  4. at least two matching functions name the symbol (one function alone has nothing to agree with);
  5. when both a guard and its variable are referenced, the guard lies after its variable (Clang emits the
     variable first and the linker keeps that order; true of every pair in the original when this was written).

A disagreement in 1 is a `STATIC` line that fails the run: the source names one object where the original has
two, or the wrong one. So is a symbol that satisfies 1 and 2 but has no row here, in a run without --update: each
such address is recorded, a reviewed line of a pull request's diff. Any other failure leaves the symbol unverified
with a `STATIC-UNVERIFIED <name> <reason>` note that does not fail the run; its references stay `unresolved`, under
data/reloc_ceiling.csv, as before this check existed. The reasons: `shared address`, `named global`,
`single user`, `not writable data`, `guard order`.

`check.py --update` records the address of every symbol that satisfies 1 and 2 (a single user's too, so a second
user is checked against it), never changes a row (a use that contradicts a row is a disagreement in 1, reported
as a STATIC line, and the row stays), and drops only the rows of symbols no matching function names any more.

Columns: `symbol` (the mangled name), `address` (0x71...). Metadata only: names and addresses, never code bytes.
Standard library only.
"""

from __future__ import annotations

import csv
import re
from dataclasses import dataclass
from pathlib import Path

from dread.paths import DATA, INCLUDE, SRC

PATH = DATA / "inline_statics.csv"
COLUMNS = ("symbol", "address")

# Why a symbol is not verified. DISAGREE and UNRECORDED fail the run; the others leave it under the ceiling.
DISAGREE, UNRECORDED = "disagrees", "not recorded"
SHARED, GLOBAL, SINGLE, REGION, ORDER = ("shared address", "named global", "single user", "not writable data",
                                         "guard order")
FAILING = (DISAGREE, UNRECORDED)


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
    """Why a symbol's references are not verified: `reason` is one of the constants above, `why` the detail."""
    symbol: str
    reason: str
    why: str

    @property
    def fails(self) -> bool:
        return self.reason in FAILING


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


ADDRESS_NAME = re.compile(r"(?<![\w$])(?:g_unk|unk|fn)_([0-9a-f]{10})(?![\w$])")
SOURCE_SUFFIXES = (".cpp", ".h", ".hpp", ".inc", ".c")


def named_addresses(roots: tuple[Path, ...] = (SRC, INCLUDE), csvs: tuple[Path, ...] | None = None) -> set[int]:
    """Every address a name of the tree stands for: a `g_unk_`/`unk_`/`fn_<addr>` in a source or header under
    `roots` (a declaration, an asm label, a comment that names it), and the addresses of data/global_names.csv and
    data/functions/ (`csvs`, by default those)."""
    out: set[int] = set()
    for root in roots:
        for p in root.rglob("*"):
            if p.suffix in SOURCE_SUFFIXES and p.is_file():
                out.update(int(m, 16) for m in ADDRESS_NAME.findall(p.read_text(encoding="utf-8", errors="replace")))
    if csvs is None:
        csvs = (DATA / "global_names.csv", *sorted((DATA / "functions").glob("*.csv")))
    for path in csvs:
        with path.open(encoding="utf-8", newline="") as f:
            out.update(int(r["address"], 16) for r in csv.DictReader(f))
    return out


def verify(uses: list[Use], recorded: dict[str, int], region, named: set[int] | frozenset[int] = frozenset(),
           update: bool = False) -> tuple[dict[str, int], dict[str, int], list[Problem]]:
    """(verified symbol -> address, recordable symbol -> address, problems) for every symbol `uses` names.
    `region(address)` says which part of the original module an address is in (asmdiff.Original.region: "data",
    "bss", ...); `named` holds the addresses the names of the tree stand for (named_addresses). Recordable: the
    symbols that satisfy the module docstring's 1 and 2, whose rows --update writes. Without `update`, a recordable
    symbol with no row is a failing problem (UNRECORDED)."""
    by_symbol: dict[str, list[Use]] = {}
    for u in uses:
        by_symbol.setdefault(u.symbol, []).append(u)
    problems: list[Problem] = []
    recordable: dict[str, int] = {}
    for symbol, mine in sorted(by_symbol.items()):
        addresses = sorted({u.address for u in mine})
        if len(addresses) > 1:
            where = "; ".join(f"{a:#x} in " + ", ".join(sorted({u.function for u in mine if u.address == a}))
                              for a in addresses)
            problems.append(Problem(symbol, DISAGREE, f"the functions that name it disagree on its address: {where}"))
            continue
        address = addresses[0]
        if symbol in recorded and recorded[symbol] != address:
            problems.append(Problem(symbol, DISAGREE, f"data/inline_statics.csv records {recorded[symbol]:#x}; "
                                                      f"{', '.join(sorted({u.function for u in mine}))} name "
                                                      f"{address:#x}"))
            continue
        allowed = ("bss",) if is_guard(symbol) else ("data", "bss")
        part = region(address)
        if part not in allowed:
            problems.append(Problem(symbol, REGION, f"the original's address {address:#x} is in "
                                                    f"{part or 'no part of the module'}, not {' or '.join(allowed)}"))
            continue
        recordable[symbol] = address
    at: dict[int, set[str]] = {}   # every address any reference encodes -> the symbols referenced at it
    for u in uses:
        at.setdefault(u.address, set()).add(u.symbol)
    for symbol, address in sorted(recordable.items()):
        users = sorted({u.function for u in by_symbol[symbol]})
        others = sorted(at[address] - {symbol})
        if others:
            problems.append(Problem(symbol, SHARED, f"{address:#x} is also referenced as {len(others)} other "
                                                    f"symbol(s), e.g. {others[0]}"))
        elif address in named:
            problems.append(Problem(symbol, GLOBAL, f"{address:#x} is also a named global or function of the tree"))
        elif len(users) < 2:
            problems.append(Problem(symbol, SINGLE, f"only {users[0]} names it (at {address:#x})"))
    unverified = {p.symbol for p in problems}
    for symbol, address in sorted(recordable.items()):
        variable = guarded(symbol)
        if is_guard(symbol) and variable in recordable and address <= recordable[variable]:
            why = f"the guard ({address:#x}) is not after its variable ({recordable[variable]:#x})"
            problems += [Problem(s, ORDER, why) for s in (symbol, variable) if s not in unverified]
    if not update:
        problems += [Problem(s, UNRECORDED, f"{a:#x} has no row in data/inline_statics.csv: run check.py --update "
                                            "and commit the file") for s, a in sorted(recordable.items())
                     if s not in recorded]
    unverified = {p.symbol for p in problems}
    return {s: a for s, a in recordable.items() if s not in unverified}, recordable, problems


def recorded_after(recordable: dict[str, int], named: set[str], recorded: dict[str, int]) -> dict[str, int]:
    """What `check.py --update` writes: every row of a symbol still named, unchanged (verify reports a row a use
    contradicts as a disagreement and it stays, so a wrong new use cannot be fixed by rewriting its row), and the
    recordable symbols that have no row yet; a symbol no matching function names any more drops out."""
    out = {s: a for s, a in recorded.items() if s in named}
    for s, a in recordable.items():
        out.setdefault(s, a)
    return out
