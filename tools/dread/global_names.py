"""The global name map, data/global_names.csv: names for the original's globals (its .data, .rodata and .bss).

Functions get readable names through data/names.csv; globals have no function list to carry a name, so a global
named in the source used to be bound to its address by an asm label on its declaration
(`extern T g_name asm("g_unk_<addr>")`), which the readability rule counts as a placeholder. This map replaces
the label: one row per global, and every tool that resolves a symbol to an original address looks a name up here
the way it looks up `g_unk_<addr>` (tools/asmdiff.py's target_resolver, and through it tools/check.py,
tools/ref_check.py and tools/name_check.py; tools/port_link.py, tools/port_lift.py, tools/equiv_test.py's
address_of; tools/data_map.py --address). tools/rename_global.py writes it and rewrites the code. Columns:

  address      the global, as the original addresses it (0x7101d47108)
  name         its qualified name as the declaration demangles to it (g_string_pool, or base::g_foo in a
               namespace): a namespace-scope variable or a class's static data member, never a
               function-local static
  name_source  inferred (worked out from what the code does with it), or string|rtti|reflection when the
               binary's own metadata names it; the reason cites the evidence
  reason       one line: what the name is based on

A name here is never a name of data/functions/ (a lookup by name has to find one address). Digests
(tools/equiv_test.py, tools/drafts.py) spell a mapped global's symbol as its placeholder `g_unk_<addr>` would be
spelled (normalise), so naming a global changes no verdict.

Standard library only (CI's policy job reads it).
"""

from __future__ import annotations

import csv
import hashlib
import json
import re
from pathlib import Path

from dread import names
from dread.paths import DATA

PATH = DATA / "global_names.csv"
COLUMNS = names.COLUMNS
SOURCES = ("inferred", "string", "rtti", "reflection")
# The placeholder spellings of a global: g_unk_<addr>, and the older unk_<addr>.
PLACEHOLDER = re.compile(r"(?<![\w$])(?:g_unk|unk)_([0-9a-f]{10})(?![\w$])")


def placeholder(address: int) -> str:
    return f"g_unk_{address:x}"


def read(path: Path = PATH) -> list[dict]:
    """The map's rows in file order (an absent file is an empty map)."""
    if not path.is_file():
        return []
    with path.open(newline="", encoding="utf-8") as fh:
        return list(csv.DictReader(fh))


def write(rows: list[dict], path: Path = PATH) -> None:
    """Write the map sorted by address."""
    with path.open("w", newline="", encoding="utf-8") as fh:
        w = csv.DictWriter(fh, fieldnames=COLUMNS, lineterminator="\n")
        w.writeheader()
        for r in sorted(rows, key=lambda r: int(r["address"], 16)):
            w.writerow({k: r[k] for k in COLUMNS})


def name_problem(name: str) -> str | None:
    """Why `name` cannot name a global, or None: data/names.csv's rules (tools/dread/names.py)."""
    return names.name_problem(name)


def row_problems(rows: list[dict], function_names: set[str] | frozenset[str] = frozenset()) -> list[str]:
    """What is wrong with the map on its own: columns, values, duplicates, and a name `function_names` (the
    function list's) has too."""
    out = []
    seen_addr: dict[str, int] = {}
    seen_name: dict[str, str] = {}
    for i, r in enumerate(rows, 2):
        where = f"data/global_names.csv:{i}"
        if set(r) != set(COLUMNS) or any(r[k] is None for k in COLUMNS):
            out.append(f"{where}: columns must be {','.join(COLUMNS)}")
            continue
        if not re.fullmatch(r"0x[0-9a-f]{10}", r["address"]):
            out.append(f"{where}: address {r['address']!r} is not lower-case 0x hex of 10 digits")
            continue
        if r["address"] in seen_addr:
            out.append(f"{where}: {r['address']} is named again (line {seen_addr[r['address']]})")
        seen_addr[r["address"]] = i
        why = name_problem(r["name"])
        if why:
            out.append(f"{where}: {r['name']!r}: {why}")
        if r["name"] in seen_name:
            out.append(f"{where}: {r['name']} names {seen_name[r['name']]} too")
        seen_name[r["name"]] = r["address"]
        if r["name"] in function_names:
            out.append(f"{where}: {r['name']} is a function's name in data/functions/ too")
        if r["name_source"] not in SOURCES:
            out.append(f"{where}: name_source {r['name_source']!r} is not one of {'|'.join(SOURCES)}")
        if not r["reason"].strip():
            out.append(f"{where}: a name needs its reason")
    return out


class GlobalNames:
    """{name: address} and {address: name} over a map's rows."""

    def __init__(self, rows: list[dict]):
        self.by_name = {r["name"]: int(r["address"], 16) for r in rows}
        self.by_address = {a: n for n, a in self.by_name.items()}

    def digest(self) -> str:
        """sha256 of the names and addresses as loaded (tools/check.py's diff key, which reads no file again)."""
        return hashlib.sha256(json.dumps(sorted(self.by_name.items())).encode()).hexdigest()

    def address(self, name: str) -> int | None:
        """The address a qualified name (a demangled symbol, parameters already left out) stands for."""
        return self.by_name.get(name.removeprefix("::"))

    def label(self, address: int) -> str:
        """The name the source spells the global at `address` with: the map's, else its placeholder."""
        return self.by_address.get(address) or placeholder(address)

    def normalise(self, symbol: str) -> str:
        """`symbol` spelled as it was before its global was named: `g_unk_<addr>` for a mapped global's symbol
        (the plain name at global scope; _ZN...E, a nested name of source-names only, in a namespace)."""
        if not self.by_name:
            return symbol
        a = self.by_name.get(symbol)
        if a is None and symbol.startswith("_ZN") and symbol.endswith("E"):
            parts = names.source_names(symbol[3:-1])
            if parts and parts[0][0] == 0 and parts[-1][1] == len(symbol) - 4 and all(
                    parts[k][1] == parts[k + 1][0] for k in range(len(parts) - 1)):
                a = self.by_name.get("::".join(p[2] for p in parts))
        return placeholder(a) if a is not None else symbol


_map: GlobalNames | None = None


def mapped() -> GlobalNames:
    """GlobalNames over data/global_names.csv, read once per process."""
    global _map
    if _map is None:
        _map = GlobalNames(read())
    return _map


def address(name: str) -> int | None:
    return mapped().address(name)


def label(address_: int) -> str:
    return mapped().label(address_)


def normalise_symbol(symbol: str) -> str:
    return mapped().normalise(symbol)
