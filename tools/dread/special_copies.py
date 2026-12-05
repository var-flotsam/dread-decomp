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
any other symbol, a header other than the columns below, a short or long row, a malformed address, a repeated
symbol, and a second symbol at one address unless the two are the complete/base pair (C1 and C2, or D1 and D2) of
one class (another class's member with the same code is another function of main, so it may not share the row's
address). rows(), what check.py uses, also rejects a row whose name is not the one data/functions/ gives its
address (after tools/rename.py renamed the function, say), with a message saying which name to write. Rows are
written by hand, with the evidence in the pull request that adds them (the copy is the function: its source does
what the inline member does, and the original's references to the address are the member's).

The status condition 1 reads is the one data/functions/ records, as of the last `check.py --update`, not the
result of the run in progress.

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
# The first C1/C2/D1/D2 marker of a mangled special member (as tools/dread/asm_labels.py's is_special): the name
# before it, the kind letter, the variant digit, the rest.
_SPECIAL = re.compile(r"^(?P<head>_ZN.*?)(?P<kind>[CD])(?P<variant>[12])(?P<tail>E.*)$")
_ADDRESS = re.compile(r"0x71[0-9a-f]{8}")

_rows: dict[str, tuple[int, str]] | None = None
_listed: dict[int, tuple[str, str]] | None = None


def pair(a: str, b: str) -> bool:
    """Whether two mangled names are the complete and base variants (C1/C2 or D1/D2) of one class's member."""
    ma, mb = _SPECIAL.match(a), _SPECIAL.match(b)
    return bool(ma and mb and ma["variant"] != mb["variant"]
                and (ma["head"], ma["kind"], ma["tail"]) == (mb["head"], mb["kind"], mb["tail"]))


def read(path: Path | None = None) -> dict[str, tuple[int, str]]:
    """symbol -> (address, name); empty when the file does not exist. Raises ValueError, naming the file's line, on
    a header other than COLUMNS, a short or long row, a symbol that is not a C1/C2/D1/D2 name, a malformed address
    or empty name, a repeated symbol, and a second symbol at an address unless the two are one member's pair."""
    path = path or PATH
    if not path.exists():
        return {}
    out: dict[str, tuple[int, str]] = {}
    with path.open(encoding="utf-8", newline="") as f:
        reader = csv.reader(f)
        header = next(reader, None)
        if tuple(header or ()) != COLUMNS:
            raise ValueError(f"{path.name} line 1: the header must be {','.join(COLUMNS)}, not {header}")
        for fields in reader:
            where = f"{path.name} line {reader.line_num}"
            if not fields:
                continue
            if len(fields) != len(COLUMNS):
                raise ValueError(f"{where}: {len(fields)} fields where {len(COLUMNS)} ({','.join(COLUMNS)}) belong")
            sym, addr, name = (x.strip() for x in fields)
            if not _SPECIAL.match(sym):
                raise ValueError(f"{where}: {sym}: not a complete or base constructor or destructor")
            if not _ADDRESS.fullmatch(addr) or not name:
                raise ValueError(f"{where}: {sym}: malformed address or name")
            if sym in out:
                raise ValueError(f"{where}: {sym}: recorded twice")
            address = int(addr, 16)
            for other, (a, _n) in out.items():
                if a == address and not pair(sym, other):
                    raise ValueError(f"{where}: {sym}: {addr} is already {other}'s, and the two are not one "
                                     "member's complete and base variants")
            out[sym] = (address, name)
    return out


def check_names(recorded: dict[str, tuple[int, str]], listed: dict[int, tuple[str, str]],
                path: Path | None = None) -> None:
    """Raises ValueError when a row's name is not the one `listed` (address -> (name, status), from data/functions/)
    gives its address, saying which name to write."""
    for sym, (addr, name) in sorted(recorded.items()):
        current = listed.get(addr, (None, None))[0]
        if current != name:
            what = f"names it {current}" if current else "has no row for it"
            raise ValueError(f"{(path or PATH).name}: {sym}: the row says {name} at {addr:#x}, but data/functions/ "
                             f"{what}; write that name in the row (after a tools/rename.py rename) or remove the row")


def _listing() -> dict[int, tuple[str, str]]:
    """address -> (name, status) in data/functions/ for the recorded addresses, read once per process."""
    global _listed
    if _listed is None:
        wanted = {a for a, _ in read().values()}
        _listed = {int(r["address"], 16): (r["name"], r["status"]) for r in functions.rows()
                   if int(r["address"], 16) in wanted}
    return _listed


def rows() -> dict[str, tuple[int, str]]:
    """read(), once per process, with each row's name checked against data/functions/ (check_names)."""
    global _rows
    if _rows is None:
        recorded = read()
        check_names(recorded, _listing())
        _rows = recorded
    return _rows


def status(address: int) -> str | None:
    """The status data/functions/ records for the function at `address` (as of the last check.py --update; read once
    per process), None when it has no row."""
    return _listing().get(address, (None, None))[1]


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
