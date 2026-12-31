"""References check.py compares through our object's own definition or layout, where the symbol resolves to no address.

verified(): a reference to a function or a virtual table our object defines and nothing names in data/functions/ (an
array's destructor, a library template's instance, its tables). Its copy in our object is compared with the original at
the very address the reference encodes there: a function must start there and match byte for byte with every relocation
compared; a table must lie in the module's relocated read-only data with the same bytes and, in each relocated cell, the
same import by name or an address that resolves to our symbol or is compared in turn. Only then does the symbol stand
for that address, for the whole object, so another reference to it with another address is a mismatch. A symbol whose
references give two addresses, or whose copy differs in anything, stays unchecked.

blocks(): a reference to a local variable of the object in the section of a static of the function, which is how Clang
writes the start of a unit's merged statics: the original's address must lie as far from the static's, which the same
function names (RelocReport.owned), as ours does. The guard of a static that carries the name of a global (an asm label)
is compared so too, but only with such statics, whose address their name gives, and counts once it passes the per-site
checks with one user as its only shortcoming (check.with_measured). Any other distance leaves it unchecked.
"""

from __future__ import annotations

import asmdiff


def shifts(rep: asmdiff.RelocReport, layout: asmdiff.ObjLayout) -> dict[int, set[int]]:
    """section of our object -> how far the original's statics that a function names there lie from ours."""
    out: dict[int, set[int]] = {}
    for _off, sym, _use, where in rep.owned:
        if sym in layout.places:
            section, start, _size = layout.places[sym]
            out.setdefault(section, set()).add(where - start)
    return out


def _at_shift(sym: str, address: int, layout: asmdiff.ObjLayout, known: dict[int, set[int]]) -> bool:
    section, start, _size = layout.places.get(sym, (None, 0, 0))
    return known.get(section) == {address - start}


def blocks(res: asmdiff.FunctionResult, rep: asmdiff.RelocReport, targets) -> set[str]:
    """Count as checked (kind `block`) the unresolved references of a function to local variables that blocks() above
    describes. Returns the function's own statics and guards that lie, where the original encodes them, as far from a
    static with a global's name as ours do."""
    if res.layout is None:
        return set()
    named: dict[int, set[int]] = {}
    for r in res.relocs.values():
        if r.symbol in res.layout.places and targets(r.symbol) is not None:
            section, start, _size = res.layout.places[r.symbol]
            named.setdefault(section, set()).add(targets(r.symbol) - start)
    owned = shifts(rep, res.layout)
    known = {section: named.get(section, set()) | owned.get(section, set()) for section in {*named, *owned}}
    for off, sym, addend, use, actual in rep.open:
        r = res.relocs[off]
        if use == "address" and r.bind in ("local", "") and not asmdiff.local_static(r) \
                and _at_shift(sym, actual - addend, res.layout, known):
            rep.unresolved.remove((sym, use))
            rep.unchecked["unresolved"] -= 1
            rep.checked["block"] += 1
    return {sym for _off, sym, _use, _where in rep.owned
            if all(_at_shift(sym, where, res.layout, named) for _off, s, _use, where in rep.owned if s == sym)}


class _Copies:
    def __init__(self, functions: list[asmdiff.ObjFunction], original: asmdiff.Original, targets,
                 known: dict[int, set[int]]):
        self.functions = {f.symbol: f for f in functions}
        self.layout = functions[0].layout
        self.original, self.targets, self.known = original, targets, known

    def same(self, sym: str, address: int, taken: set[tuple[str, int]]) -> bool:
        """Whether our object's `sym` is what the original has at `address`; `taken`: the pairs under comparison,
        which a cycle of references may come back to."""
        target = self.targets(sym)
        if target is not None or (sym, address) in taken:
            return target in (None, address)
        taken.add((sym, address))
        if sym in self.functions:
            return self._function(self.functions[sym], address, taken)
        table = self.layout.tables.get(sym)
        return table is not None and self._table(table, address, taken)

    def _function(self, fn: asmdiff.ObjFunction, address: int, taken) -> bool:
        if address not in self.original.sizes:
            return False
        res, = asmdiff.diff_functions([fn], self.original, lambda _sym: address)
        if res.address != address or not res.bytes_match:
            return False
        rep = asmdiff.check_relocs(res, self.original, self.targets)
        return not rep.mismatches and sum(rep.unchecked.values()) == len(rep.open) and all(
            _at_shift(sym, actual - addend, self.layout, self.known) if sym in self.layout.places
            else self.same(sym, actual - addend, taken) for _off, sym, addend, _use, actual in rep.open)

    def _table(self, table: asmdiff.ObjStatic, address: int, taken) -> bool:
        theirs = self.original.data_at(address, len(table.data))
        if table.kind != "relro" or theirs is None or self.original.region(address, len(theirs)) != "data":
            return False
        for off, r in table.relocs.items():
            to, name = self.original.got_slot(address + off)   # what the module's relocation of that cell gives it
            if r.type != 257 or r.section or not (    # ABS64
                    name == r.symbol and not r.addend if to is None else self.same(r.symbol, to - r.addend, taken)):
                return False
        covered = {i for off in table.relocs for i in range(off, off + 8)}
        return all(table.data[i] == theirs[i] and (i % 8 or self.original.got_slot(address + i) == (None, None))
                   for i in range(len(theirs)) if i not in covered)


def verified(functions: list[asmdiff.ObjFunction], reports: list[asmdiff.RelocReport], original: asmdiff.Original,
             targets) -> dict[str, int]:
    """symbol -> the original's address of each function and table of the object that verified() above describes, from
    the open references of its matching functions (`reports`)."""
    if not functions or functions[0].layout is None:
        return {}
    layout, mine = functions[0].layout, {f.symbol for f in functions}
    wanted: dict[str, set[int]] = {}
    known: dict[int, set[int]] = {}
    for rep in reports:
        for _off, sym, addend, _use, actual in rep.open:
            if sym in mine or sym in layout.tables:
                wanted.setdefault(sym, set()).add(actual - addend)
        for section, found in shifts(rep, layout).items():
            known.setdefault(section, set()).update(found)
    copies = _Copies(functions, original, targets, known)
    return {sym: min(at) for sym, at in sorted(wanted.items()) if len(at) == 1 and copies.same(sym, min(at), set())}
