"""The ceiling on unchecked relocations, data/reloc_ceiling.csv: a ratchet so the count can only fall.

tools/check.py compares every relocation target of a matching function with the original's (asmdiff.check_relocs),
except those it cannot: a symbol that resolves to no original address (`unresolved`), a section-relative reference
other than a string literal or constant (`section`, `string`), a conditional branch, a GOT slot it cannot pair.
Those are counted as unchecked, never as a mismatch, so a matched function could name a wrong callee or global
there (review of 2026-12-01, V1). This file holds the most of each kind a scope may have:

  scope  `generated`: every generated source together (src/reflection/, src/clones/, ...; regenerated in bulk, so
         one total per kind); or a function's address (0x71...): the matching hand-written definitions of that
         function. A hand-written function with no row has a ceiling of 0.
  kind   the unchecked kind: unresolved, section, string, condbr19, tstbr14, got-unpaired, got-unknown, other
  count  the ceiling

check.py fails when a scope's count of a kind rises above its ceiling (an `UNCHECKED` line names the function and
the targets that do not resolve), and `check.py --update` lowers each ceiling to the count when it falls, and drops
rows that fall to 0. It never raises one: `--update --raise-reloc-ceiling <scope>[,...]` does, for the scopes named
(an address, `generated`, or `all` to rebuild the file), so a raise is a reviewed line of a pull request's diff.

Metadata only: addresses and counts, never code bytes. Standard library only.
"""

from __future__ import annotations

import csv
from pathlib import Path

from dread.paths import DATA

PATH = DATA / "reloc_ceiling.csv"
COLUMNS = ("scope", "kind", "count")
GENERATED = "generated"

Key = tuple[str, str]  # (scope, kind)


def read(path: Path | None = None) -> dict[Key, int]:
    """The committed ceiling; empty when the file does not exist."""
    path = path or PATH
    if not path.exists():
        return {}
    with path.open(encoding="utf-8", newline="") as f:
        return {(r["scope"], r["kind"]): int(r["count"]) for r in csv.DictReader(f)}


def _order(key: Key) -> tuple:
    scope, kind = key
    return (scope != GENERATED, int(scope, 16) if scope.startswith("0x") else 0, scope, kind)


def write(ceiling: dict[Key, int], path: Path | None = None) -> None:
    """Rows with a count above 0, `generated` first, then by address and kind."""
    path = path or PATH
    with path.open("w", encoding="utf-8", newline="") as f:
        w = csv.writer(f, lineterminator="\n")
        w.writerow(COLUMNS)
        for key in sorted((k for k, v in ceiling.items() if v > 0), key=_order):
            w.writerow([*key, ceiling[key]])


def rises(current: dict[Key, int], ceiling: dict[Key, int]) -> list[tuple[str, str, int, int]]:
    """(scope, kind, count, ceiling) of every count above its ceiling (a missing row is 0)."""
    return sorted(((s, k, n, ceiling.get((s, k), 0)) for (s, k), n in current.items() if n > ceiling.get((s, k), 0)),
                  key=lambda t: _order(t[:2]))


def falls(current: dict[Key, int], ceiling: dict[Key, int]) -> list[tuple[str, str, int, int]]:
    """(scope, kind, count, ceiling) of every ceiling above its count: what --update would lower."""
    return sorted(((s, k, current.get((s, k), 0), c) for (s, k), c in ceiling.items() if current.get((s, k), 0) < c),
                  key=lambda t: _order(t[:2]))


def lowered(current: dict[Key, int], ceiling: dict[Key, int], raise_scopes: set[str] = frozenset()) -> dict[Key, int]:
    """The ceiling --update writes: each row lowered to its count when that is less (a scope with no count left
    drops out), never raised, except the scopes in raise_scopes (`all` for every scope), which take their counts."""
    out = {key: min(c, current.get(key, 0)) for key, c in ceiling.items()}
    for (s, k), n in current.items():
        if "all" in raise_scopes or s in raise_scopes:
            out[(s, k)] = n
    if "all" in raise_scopes:
        out = {key: n for key, n in out.items() if key in current}
    return {key: n for key, n in out.items() if n > 0}


def scope_of(address: int, generated: bool) -> str:
    """The scope a matching definition counts in."""
    return GENERATED if generated else f"{address:#x}"
