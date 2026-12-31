"""References check.py compares through our object's own definition or layout (tools/dread/own_copies.py): a function or
virtual table of the object that no name maps, compared whole with the original's at the address the reference encodes;
a variable of the unit's merged statics, by its distance from a static whose address is known. A wrong address, another
body or another table stays unchecked or is a mismatch. Hand-assembled objects and a made-up original; no game data."""

import struct
import unittest
from collections import Counter
from unittest import mock

from tools.tests import _path  # noqa: F401
from dread import inline_statics, special_copies

try:
    import asmdiff
    import capstone  # noqa: F401
    import check
    from dread import own_copies
    from tools.tests.test_exit_registrations import ELSEWHERE, FN, FULL, G, RET, S, NoLabels, Original, add, adrp, bl, mov, ours
except ImportError:  # pyelftools or capstone missing
    asmdiff = check = own_copies = None

CALLER, COPY, TABLE, BLOCK = 0x7100000100, 0x7100000700, 0x7101a80000, 0x7101b00000
HELPER, VTABLE, ANCHOR = "_ZL6helperv", "_ZTV5Local", "_ZN12_GLOBAL__N_16anchorE"
NAMES = {"fn_7100000600": ELSEWHERE, "g_unk_7101b00040": BLOCK + 0x40}
PAGE, LOW, CALL, ABS64 = 275, 277, 283, 257


def words(*ws: int) -> bytes:
    return struct.pack(f"<{len(ws)}I", *ws)


class Module(Original):
    """test_exit_registrations' module, with the original's own function at COPY and a table's bytes and cells at TABLE."""

    def __init__(self, code: bytes, copy: bytes, table: bytes = b"", slots: dict | None = None):
        super().__init__(code)
        self.code[COPY] = copy
        self.sizes[COPY] = len(copy)
        self.table, self.slots = table, slots or {}

    def data_at(self, address: int, size: int):
        return self.table[:size] if address == TABLE and len(self.table) >= size else None

    def got_slot(self, cell: int):
        return self.slots.get(cell, (None, None))


def local(kind: int, symbol: str, addend: int = 0):
    return asmdiff.ObjReloc(kind, symbol, addend, bind="local")


def address(symbol: str, target: int, pc: int, addend: int = 0):
    """(words, relocations by index) of x0 = the address of `symbol` + `addend`, `target` in the original."""
    return [adrp(0, pc, target), add(0, 0, target & 0xFFF)], {0: local(PAGE, symbol, addend), 1: local(LOW, symbol, addend)}


@unittest.skipIf(asmdiff is None, "pyelftools or capstone not installed")
class OwnCopies(unittest.TestCase):
    def verified(self, copy: bytes, targets=(COPY,), theirs: bytes | None = None):
        """What stands for the helper, which FN calls at `targets`; `copy` is ours, `theirs` the original's at COPY."""
        code = words(*(bl(CALLER + 4 * i, t) for i, t in enumerate(targets)), RET)
        relocs = {4 * i: local(CALL, HELPER) for i in range(len(targets))}
        inner = {0: asmdiff.ObjReloc(CALL, "fn_7100000600", 0)}
        layout = asmdiff.ObjLayout()
        functions = [asmdiff.ObjFunction(FN, ours(code, relocs), relocs, layout=layout),
                     asmdiff.ObjFunction(HELPER, ours(copy, inner), inner, layout=layout)]
        return self.of(functions, Module(code, theirs if theirs is not None else copy))

    def of(self, functions, original):
        res, = asmdiff.diff_functions(functions[:1], original, lambda _sym: CALLER)
        self.assertTrue(res.matching)
        rep = asmdiff.check_relocs(res, original, NAMES.get)
        return own_copies.verified(functions, [rep], original, NAMES.get)

    def test_a_function_of_the_object(self):
        good = words(bl(COPY, ELSEWHERE), RET)
        self.assertEqual(self.verified(good), {HELPER: (COPY, [])})   # (a local name: it rests on nothing else)
        # What must fail: another body there, a wrong call in it, no function there, two addresses for one function.
        self.assertEqual(self.verified(good, theirs=words(bl(COPY, ELSEWHERE), mov(1, 2))), {})
        self.assertEqual(self.verified(words(bl(COPY, CALLER), RET)), {})
        self.assertEqual(self.verified(good, targets=(COPY + 4,)), {})
        self.assertEqual(self.verified(good, targets=(COPY, ELSEWHERE)), {})

    def tree(self, *functions):
        """(what counts as checked, what stays unresolved) in each matching function of a tree, given as its (symbol,
        address, shared names it refers to, its references its object's copy speaks for)."""
        entries = [(None, {"symbol": sym, "address": at, "matching": True, "shared": shared,
                           "copies": [[s, "call", s, rests_on] for s, rests_on in copies]})
                   for sym, at, shared, copies in functions]
        addresses, out = check.shared_addresses(entries), []
        for _src, e in entries:
            left = [["call", name] for _s, _u, name, _r in e["copies"]]
            checked, unchecked = Counter(), Counter(unresolved=len(left))
            check.with_copies(e, addresses, checked, unchecked, left)
            self.assertEqual(unchecked["unresolved"], len(left))
            out.append((checked["copy"], len(left)))
        return out

    def test_a_name_that_stands_for_two_addresses_stays_unverified(self):
        """Two objects each hold what the original has where they call `f`, a name every object shares, but at two
        places: it cannot mean both, so neither call counts, and nor does a call of it, or a definition, elsewhere."""
        a, b = ("a", CALLER, [["f", COPY]], [("f", [["f", COPY]])]), ("b", COPY, [["f", ELSEWHERE]], [("f", [["f", ELSEWHERE]])])
        self.assertEqual(self.tree(a), [(1, 0)])
        self.assertEqual(self.tree(a, a), [(1, 0), (1, 0)])
        self.assertEqual(self.tree(a, b), [(0, 1), (0, 1)])
        self.assertEqual(self.tree(a, ("c", COPY, [["f", ELSEWHERE]], [])), [(0, 1), (0, 0)])
        self.assertEqual(self.tree(a, ("f", ELSEWHERE, [], [])), [(0, 1), (0, 0)])
        # A name inside the copy (`g`) counts as the copy's own does; a local one rests on nothing shared.
        inner = ("a", CALLER, [["f", COPY]], [("f", [["f", COPY], ["g", TABLE]])])
        self.assertEqual(self.tree(inner, ("d", COPY, [["g", TABLE + 8]], [])), [(0, 1), (0, 0)])
        self.assertEqual(self.tree(("a", CALLER, [], [(HELPER, [])]), b), [(1, 0), (1, 0)])

    def test_an_objects_entry_says_what_its_copy_rests_on(self):
        """diff_entries of the call of a helper every object shares (weak), and of a local one."""
        copy = words(bl(COPY, ELSEWHERE), RET)
        for bind, rests_on in (("weak", [["_Z6helperv", COPY]]), ("local", [])):
            code = words(bl(CALLER, COPY), RET)
            relocs, inner = {0: asmdiff.ObjReloc(CALL, "_Z6helperv", 0, bind=bind)}, {
                0: asmdiff.ObjReloc(CALL, "fn_7100000600", 0)}
            layout = asmdiff.ObjLayout()
            functions = [asmdiff.ObjFunction(FN, ours(code, relocs), relocs, layout=layout),
                         asmdiff.ObjFunction("_Z6helperv", ours(copy, inner), inner, layout=layout)]
            with mock.patch.object(special_copies, "rows", return_value={}), \
                    mock.patch.object(check, "labels", return_value=NoLabels()):
                e = next(e for e in check.diff_entries(check.ROOT / "src" / "test" / "a.cpp", functions, dict(
                    FULL, _Z6helperv="helper()"), Module(code, copy), {}, False) if e["address"] == CALLER)
            self.assertEqual((e["copies"], e["shared"]), ([["_Z6helperv", "call", "helper", rests_on]], rests_on))
            self.assertEqual(e["unchecked"], {"unresolved": 1})   # until the whole tree agrees

    def table(self, entry: int = ELSEWHERE, head: int = 0, imported: str = "_ZTI5Local"):
        ws, rel = address(VTABLE, TABLE + 0x10, CALLER, 0x10)
        code, relocs = words(*ws, RET), {4 * i: r for i, r in rel.items()}
        layout = asmdiff.ObjLayout(tables={VTABLE: asmdiff.ObjStatic("relro", bytes(24), {
            8: asmdiff.ObjReloc(ABS64, "_ZTI5Local", 0, bind="undefined"), 16: asmdiff.ObjReloc(ABS64, "fn_7100000600", 0)})})
        original = Module(code, words(RET), struct.pack("<3q", head, 0, 0),
                          {TABLE + 8: (None, imported), TABLE + 16: (entry, None)})
        return self.of([asmdiff.ObjFunction(FN, ours(code, relocs), relocs, layout=layout)], original)

    def test_a_virtual_table_of_the_object(self):
        self.assertEqual(self.table(), {VTABLE: (TABLE, [])})
        # What must fail: an entry of another function, another offset to the top, another import.
        for wrong in ({"entry": COPY}, {"head": -8}, {"imported": "_ZTI5Other"}):
            with self.subTest(wrong):
                self.assertEqual(self.table(**wrong), {})

    def block(self, refs, places):
        """(the report, what blocks() returns) of a function that forms the address of each (symbol, address)."""
        ws, relocs = [], {}
        for symbol, target in refs:
            more, rel = address(symbol, target, CALLER + 4 * len(ws))
            relocs.update({4 * (len(ws) + i): r for i, r in rel.items()})
            ws += more
        code = words(*ws, RET)
        res = asmdiff.FunctionResult(FN, CALLER, len(code), len(code), relocs=relocs, layout=asmdiff.ObjLayout(places))
        rep = asmdiff.check_relocs(res, Module(code, b""), NAMES.get)
        return rep, own_copies.blocks(res, rep, NAMES.get)

    PLACES = {ANCHOR: (5, 0, 1), G: (5, 0x18, 8), S: (5, 0x20, 8), "g_unk_7101b00040": (5, 0x40, 8)}

    def test_the_start_of_the_merged_statics(self):
        named = ("g_unk_7101b00040", BLOCK + 0x40)
        rep, measured = self.block([(ANCHOR, BLOCK), named], self.PLACES)
        self.assertEqual((rep.checked["block"], rep.unresolved, measured), (1, [], set()))
        # What must fail: another distance, another section, a static with no name to verify its address, or none.
        for refs, places in (([(ANCHOR, BLOCK + 8), named], self.PLACES),
                             ([(ANCHOR, BLOCK), named], {**self.PLACES, named[0]: (6, 0x40, 8)}),
                             ([(ANCHOR, BLOCK), (S, BLOCK + 0x20)], self.PLACES), ([(ANCHOR, BLOCK)], self.PLACES)):
            rep, _measured = self.block(refs, places)
            self.assertEqual(rep.checked["block"], 0)
            self.assertIn((ANCHOR, "address"), rep.unresolved)

    def test_a_guard_beside_a_named_static(self):
        named = ("g_unk_7101b00040", BLOCK + 0x40)
        self.assertEqual(self.block([(G, BLOCK + 0x18), named], self.PLACES)[1], {G})
        # What must fail: another distance, one of two references; and a static's own address never verifies its guard.
        for refs in ([(G, BLOCK + 0x10), named], [(G, BLOCK + 0x18), (G, BLOCK + 0x10), named],
                     [(G, BLOCK + 0x18), (S, BLOCK + 0x20)]):
            self.assertEqual(self.block(refs, self.PLACES)[1], set())

    def test_a_measured_guard_counts_with_one_user_as_its_only_shortcoming(self):
        key = G + "@0x7100000100"
        e = {"owned": [[key, "address", BLOCK + 0x18, "guard"]], "measured": [key]}
        for reasons, measured, want in (({inline_statics.SINGLE}, [key], 1), ({inline_statics.SHARED}, [key], 0),
                                        ({inline_statics.SINGLE, inline_statics.GLOBAL}, [key], 0),
                                        ({inline_statics.SINGLE}, [], 0)):
            checked, unchecked, left, counted = Counter(), Counter(unresolved=1), [["address", "guard"]], set()
            check.with_measured({**e, "measured": measured}, {}, {key: reasons}, checked, unchecked, left, counted)
            self.assertEqual((checked["block"], unchecked["unresolved"], len(left), len(counted)),
                             (want, 1 - want, 1 - want, want))


if __name__ == "__main__":
    unittest.main()
