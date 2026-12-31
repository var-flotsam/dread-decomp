"""References check.py compares through our object's own definition or layout, where the symbol resolves to no address.

verified(): a reference to a function or a virtual table our object defines and nothing names in data/functions/ (an
array's destructor, a library template's instance, its tables). Its copy in our object is compared with the original at
the very address the reference encodes there: a function must start there and match byte for byte with every relocation
compared; a table must lie in the module's relocated read-only data with the same bytes and, in each relocated cell, the
same import by name or an address that resolves to our symbol or is compared in turn. Two places of the original may
hold the same code, so that says what is there, not that the name means it: a name other objects may use too is one
thing in the whole program, and counts only when every matching function of the tree that refers to it, or defines it,
gives it the same address (check.with_copies). A symbol whose references give two addresses, or whose copy differs in
anything, stays unchecked.

blocks(): a reference to a local variable of the object, or to the guard of a function-local static, in the section of a
static that carries the name of a global (an asm label) and that the same function refers to: the original's address must
lie as far from that static's, which its name gives and the function's own reference is compared with, as ours does. That
is how Clang lays out a unit's merged statics. A guard counts once it passes the per-site checks with one user as its
only shortcoming (check.with_measured). Any other distance leaves it unchecked, and so does a static whose own address nothing
verifies.
"""

from __future__ import annotations

import asmdiff


def blocks(res: asmdiff.FunctionResult, rep: asmdiff.RelocReport, targets) -> set[str]:
    """Count as checked (kind `block`) the unresolved references of a function to local variables that blocks() above
    describes. Returns the function's own statics and guards that lie, where the original encodes them, as far from a
    static with a global's name as ours do."""
    if res.layout is None:
        return set()
    known: dict[int, set[int]] = {}   # section -> how far the original's named statics lie from ours
    for off, r in res.relocs.items():
        if r.symbol in res.layout.places and off in rep.checked_at and targets(r.symbol) is not None:
            section, start, _size = res.layout.places[r.symbol]
            known.setdefault(section, set()).add(targets(r.symbol) - start)

    def measured(sym: str, address: int) -> bool:
        section, start, _size = res.layout.places.get(sym, (None, 0, 0))
        return known.get(section) == {address - start}
    for off, sym, addend, use, actual in rep.open:
        r = res.relocs[off]
        if use == "address" and r.bind in ("local", "") and not asmdiff.local_static(r) \
                and measured(sym, actual - addend):
            rep.unresolved.remove((sym, use))
            rep.unchecked["unresolved"] -= 1
            rep.checked["block"] += 1
    return {sym for _off, sym, _use, _where in rep.owned
            if all(measured(sym, where) for _off, s, _use, where in rep.owned if s == sym)}


class _Copies:
    def __init__(self, functions: list[asmdiff.ObjFunction], original: asmdiff.Original, targets):
        self.functions = {f.symbol: f for f in functions}
        self.layout = functions[0].layout
        self.original, self.targets = original, targets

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
            self.same(sym, actual - addend, taken) for _off, sym, addend, _use, actual in rep.open)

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


def shared(functions: list[asmdiff.ObjFunction]) -> set[str]:
    """The symbols the object's functions and tables refer to that name one thing in every object. (One the reader
    turned a section reference back into has no binding: it is local.)"""
    relocs = [r for f in functions for r in f.relocs.values()]
    if functions and functions[0].layout is not None:
        relocs += [r for t in functions[0].layout.tables.values() for r in t.relocs.values()]
    return {r.symbol for r in relocs if not r.section and r.bind not in ("local", "")}


def verified(functions: list[asmdiff.ObjFunction], reports: list[asmdiff.RelocReport], original: asmdiff.Original,
             targets) -> dict[str, tuple[int, list[tuple[str, int]]]]:
    """symbol -> (the original's address of each function and table of the object that verified() above describes, from
    the open references of its matching functions (`reports`); the shared names its comparison rests on, each with the
    address it must then have in the whole tree)."""
    if not functions or functions[0].layout is None:
        return {}
    layout, mine = functions[0].layout, {f.symbol for f in functions}
    wanted: dict[str, set[int]] = {}
    for rep in reports:
        for _off, sym, addend, _use, actual in rep.open:
            if sym in mine or sym in layout.tables:
                wanted.setdefault(sym, set()).add(actual - addend)
    if not wanted:
        return {}
    copies, everywhere, out = _Copies(functions, original, targets), shared(functions), {}
    for sym, at in sorted(wanted.items()):
        taken: set[tuple[str, int]] = set()
        if len(at) == 1 and copies.same(sym, min(at), taken):
            out[sym] = min(at), sorted(t for t in taken if t[0] in everywhere)
    return out
