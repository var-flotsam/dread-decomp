"""References check.py compares through our object's own definition or layout (tools/dread/own_copies.py): a function or
virtual table of the object that no name maps, compared whole with the original's at the address the reference encodes;
a variable of the unit's merged statics, by its distance from a static whose address is known. A wrong address, another
body or another table stays unchecked or is a mismatch. Hand-assembled objects and a made-up original; no game data."""

import struct
import unittest
from collections import Counter

from tools.tests import _path  # noqa: F401
from dread import inline_statics

try:
    import asmdiff
    import capstone  # noqa: F401
    import check
    from dread import own_copies
    from tools.tests.test_exit_registrations import ELSEWHERE, FN, G, OTHER_IMPORT, RET, S, Original, add, adrp, bl, mov, ours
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
        self.assertEqual(self.verified(good), {HELPER: COPY})
        # What must fail: another body there, a wrong call in it, no function there, two addresses for one function.
        self.assertEqual(self.verified(good, theirs=words(bl(COPY, ELSEWHERE), mov(1, 2))), {})
        self.assertEqual(self.verified(words(bl(COPY, CALLER), RET)), {})
        self.assertEqual(self.verified(good, targets=(COPY + 4,)), {})
        self.assertEqual(self.verified(good, targets=(COPY, ELSEWHERE)), {})

    def test_a_call_of_it_elsewhere_is_then_a_mismatch(self):
        code = words(bl(CALLER, ELSEWHERE), RET)
        relocs = {0: local(CALL, HELPER)}
        res = asmdiff.FunctionResult(FN, CALLER, len(code), len(code), relocs=relocs)
        rep = asmdiff.check_relocs(res, Module(code, b""), {HELPER: COPY}.get)
        self.assertEqual([(m.expected, m.actual) for m in rep.mismatches], [(COPY, ELSEWHERE)])

    def test_an_import_with_the_name_of_a_function(self):
        """`atexit` resolves to a function of the tree by its last component, and our object leaves the symbol undefined:
        a call of that very import agrees; a call of anything but the import or that function does not."""
        for target, want in ((OTHER_IMPORT, []), (ELSEWHERE, []), (COPY, [("call26", COPY)])):
            code, relocs = words(bl(CALLER, target), RET), {0: asmdiff.ObjReloc(CALL, "atexit", 0, bind="undefined")}
            res = asmdiff.FunctionResult(FN, CALLER, len(code), len(code), relocs=relocs)
            rep = asmdiff.check_relocs(res, Module(code, words(RET)), {"atexit": ELSEWHERE}.get)
            self.assertEqual([(m.kind, m.actual) for m in rep.mismatches], want)

    def table(self, entry: int = ELSEWHERE, head: int = 0, imported: str = "_ZTI5Local"):
        ws, rel = address(VTABLE, TABLE + 0x10, CALLER, 0x10)
        code, relocs = words(*ws, RET), {4 * i: r for i, r in rel.items()}
        layout = asmdiff.ObjLayout(tables={VTABLE: asmdiff.ObjStatic("relro", bytes(24), {
            8: asmdiff.ObjReloc(ABS64, "_ZTI5Local", 0, bind="undefined"), 16: asmdiff.ObjReloc(ABS64, "fn_7100000600", 0)})})
        original = Module(code, words(RET), struct.pack("<3q", head, 0, 0),
                          {TABLE + 8: (None, imported), TABLE + 16: (entry, None)})
        return self.of([asmdiff.ObjFunction(FN, ours(code, relocs), relocs, layout=layout)], original)

    def test_a_virtual_table_of_the_object(self):
        self.assertEqual(self.table(), {VTABLE: TABLE})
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
        rep, measured = self.block([(ANCHOR, BLOCK), (S, BLOCK + 0x20)], self.PLACES)
        self.assertEqual((rep.checked["block"], rep.unresolved, measured), (1, [(S, "address")], set()))
        # What must fail: another distance, another section, no static to measure from.
        for refs, places in (([(ANCHOR, BLOCK + 8), (S, BLOCK + 0x20)], self.PLACES),
                             ([(ANCHOR, BLOCK), (S, BLOCK + 0x20)], {**self.PLACES, S: (6, 0x20, 8)}),
                             ([(ANCHOR, BLOCK)], self.PLACES)):
            rep, _measured = self.block(refs, places)
            self.assertEqual((rep.checked["block"], rep.unchecked["unresolved"]), (0, len(refs)))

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
