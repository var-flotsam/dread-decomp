"""Out-of-line copies of inline constructors and destructors, data/special_copies.csv.

A constructor or destructor defined inline in a header has no address in the tree: the compiler inlines it, and where
it needs its address (a function-local static's destructor handed to `__cxa_atexit`) or does not inline a call, it
emits a weak copy under the Itanium name (`_ZN...D2Ev`) in that unit. The original was linked from such copies, so
one of them is a function of main, but check.py could not say which: a reference to the name counted as unchecked
(`unresolved`). A declaration that names the address (tools/dread/asm_labels.py) is no answer here, because the
label would also map every unit's weak copy as a definition of that address, one per unit (DUPLICATE).

This file records, per mangled name, the original function its copy is, and the name data/functions/ gives that
function (the tree's own source for it, matched under that name). tools/check.py (verified_copies) resolves a
reference to a recorded name, in one object, only when all of these hold:

  1. data/functions/ gives the recorded name to the recorded address and to no other, and its status there is `O`
     (the tree's source at that address matches);
  2. the object itself defines the name (its weak copy), and that copy, diffed against the original at the
     recorded address, matches byte for byte (relocated fields masked);
  3. every relocation of the copy is checked against the original's targets (none unchecked, none wrong).

Then the name stands for that address in the object, as a function the object defines does, and each reference to
it is compared with what the original encodes there (a call's target, the GOT slot's RELATIVE relocation): a
reference whose original target is another function is a RELOC mismatch. When any condition fails, the name stays
unresolved (unchecked, under data/reloc_ceiling.csv), never verified; a name the file does not record stays
unresolved as before. The copy is not a definition of the address: it does not count as a source of it (no
status, no DUPLICATE).

Only the complete- and base-object constructors and destructors (C1, C2, D1, D2) may be recorded: read() rejects
any other symbol, a malformed address and a repeated symbol. Rows are written by hand, with the evidence in the
pull request that adds them (the copy is the function: its source does what the inline member does, and the
original's references to the address are the member's).

Columns: `symbol` (the mangled name), `address` (0x71...), `name` (the function's name in data/functions/).
Metadata only: names and addresses, never code bytes. Standard library only.
"""

from __future__ import annotations

import csv
import re
from pathlib import Path

from dread import functions
from dread.paths import DATA

PATH = DATA / "special_copies.csv"
COLUMNS = ("symbol", "address", "name")
_SPECIAL = re.compile(r"^_ZN.*?(?:C[12]|D[12])E")   # as tools/dread/asm_labels.py's is_special
_ADDRESS = re.compile(r"0x71[0-9a-f]{8}")

_rows: dict[str, tuple[int, str]] | None = None
_status: dict[int, str] | None = None


def read(path: Path | None = None) -> dict[str, tuple[int, str]]:
    """symbol -> (address, name); empty when the file does not exist. Raises ValueError on a row that is not a
    constructor's or destructor's C1/C2/D1/D2 name, has a malformed address or repeats a symbol."""
    path = path or PATH
    if not path.exists():
        return {}
    out: dict[str, tuple[int, str]] = {}
    with path.open(encoding="utf-8", newline="") as f:
        for r in csv.DictReader(f):
            sym, addr, name = r["symbol"].strip(), r["address"].strip(), r["name"].strip()
            if not _SPECIAL.match(sym):
                raise ValueError(f"{path.name}: {sym}: not a complete or base constructor or destructor")
            if not _ADDRESS.fullmatch(addr) or not name:
                raise ValueError(f"{path.name}: {sym}: malformed address or name")
            if sym in out:
                raise ValueError(f"{path.name}: {sym}: recorded twice")
            out[sym] = (int(addr, 16), name)
    return out


def rows() -> dict[str, tuple[int, str]]:
    """read(), once per process."""
    global _rows
    if _rows is None:
        _rows = read()
    return _rows


def status(address: int) -> str | None:
    """The status data/functions/ gives the function at `address` (read once per process), None when it has no row."""
    global _status
    if _status is None:
        wanted = {a for a, _ in rows().values()}
        _status = {int(r["address"], 16): r["status"] for r in functions.rows() if int(r["address"], 16) in wanted}
    return _status.get(address)


def eligible(by_name: dict[str, list[int]], recorded: dict[str, tuple[int, str]] | None = None,
             status_of=None) -> dict[str, int]:
    """symbol -> address of each recorded copy whose function passes condition 1 (module docstring): `by_name`
    (data/functions/ name -> addresses) gives the recorded name to the recorded address alone, and status_of(address)
    (default: status()) is `O`."""
    recorded = rows() if recorded is None else recorded
    status_of = status if status_of is None else status_of
    return {sym: addr for sym, (addr, name) in recorded.items()
            if by_name.get(name) == [addr] and status_of(addr) == "O"}


def digest_rows(recorded: dict[str, tuple[int, str]] | None = None, status_of=None) -> list:
    """What check.py's diff cache must depend on: every row with its function's current status."""
    recorded = rows() if recorded is None else recorded
    status_of = status if status_of is None else status_of
    return sorted([sym, f"{addr:#x}", name, status_of(addr)] for sym, (addr, name) in recorded.items())
