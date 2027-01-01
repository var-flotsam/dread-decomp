"""The addresses a function's registers hold (tools/dread/shared_page.py). A page load whose later low halves name the
same static: the reference is compared with the function's others when every path to it carries the one page load, and
stays unchecked otherwise. A static no relocation names, formed from another's address, is compared too.

The function of most tests is an assignment to a counted member of a static registered at exit: the old value read through the page
register, released, and the new one stored through it. Hand-assembled code and a made-up original; no game data."""

import struct
import unittest

from tools.tests import _path  # noqa: F401

try:
    import asmdiff
    import capstone  # noqa: F401
    import check
    from tools.tests.test_exit_registrations import (ATEXIT, CALLER, ELSEWHERE, FN, FULL, G, RET, S, STATIC, Original,
                                                     add, adrp, bl, cbz, ldr, mov)
except ImportError:  # pyelftools or capstone missing
    asmdiff = check = None

FIELD = 0x20                          # the member's offset in the static
OTHER_FN_S = "_ZZ13fn_7100000900vE1s"  # a static of another function
TARGETS = {"__cxa_atexit": ATEXIT, "fn_7100000600": ELSEWHERE}
PAGE_REG = 21                         # callee-saved
PAGE, LOW, LDST = 275, 277, 286


def str_(rt: int, rn: int, offset: int) -> int:
    return 0xF9000000 | (offset // 8) << 10 | rn << 5 | rt


def b(pc: int, target: int) -> int:
    return 0x14000000 | ((target - pc) // 4) & 0x3FFFFFF


def adr(rd: int, pc: int, target: int) -> int:
    imm = target - pc
    return 0x10000000 | (imm & 3) << 29 | ((imm >> 2) & 0x7FFFF) << 5 | rd


def br(rn: int) -> int:
    return 0xD61F0000 | rn << 5


class Code:
    """Instructions in order, each `(name of a label here or None, pc, labels -> word, our relocation or None)`."""

    def __init__(self):
        self.items = []

    def put(self, make, rel=None, label=None):
        self.items.append((label, make if callable(make) else lambda _pc, _at, w=make: w, rel))
        return self

    def build(self):
        at = {label: CALLER + 4 * i for i, (label, _m, _r) in enumerate(self.items) if label}
        words = [make(CALLER + 4 * i, at) for i, (_l, make, _r) in enumerate(self.items)]
        return (struct.pack(f"<{len(words)}I", *words), {4 * i: r for i, (_l, _m, r) in enumerate(self.items) if r},
                {label: a - CALLER for label, a in at.items()})


def ref(kind: int, symbol: str = S, addend: int = FIELD):
    return asmdiff.ObjReloc(kind, symbol, addend, bind="local")


def page(reg: int = PAGE_REG, symbol: str = S, address: int = STATIC + FIELD, addend: int = FIELD):
    return (lambda pc, _at: adrp(reg, pc, address)), ref(PAGE, symbol, addend)


def call(target: int, symbol: str):
    return (lambda pc, _at: bl(pc, target)), asmdiff.ObjReloc(283, symbol, 0)


def assignment(*, before=(), after_page=(), before_store=(), after_store=(), reg: int = PAGE_REG, store: int = STATIC + FIELD,
               store_symbol: str = S, store_addend: int = FIELD, symbol: str = S, atexit: bool = True, tail=()):
    """The assignment, with instructions `(make, relocation, label)` added before the page load (`before`), after its
    first low half (`after_page`), just before the store (`before_store`, on the fall-through path into it), just after
    it (`after_store`) and at the end (`tail`). The store's low half encodes `store` and our relocation there is `store_symbol` + `store_addend`."""
    code = Code()
    for item in before:
        code.put(*item)
    code.put(*page(reg, symbol), label="page")
    code.put(ldr(8, reg, (STATIC + FIELD) & 0xFFF), ref(LDST, symbol), "first")
    for item in after_page:
        code.put(*item)
    code.put(lambda pc, at: cbz(8, pc, at["store"]))
    code.put(ldr(1, reg, (STATIC + FIELD) & 0xFFF), ref(LDST, symbol), "second")
    code.put(lambda pc, at: cbz(1, pc, at["store"]))
    for item in before_store:
        code.put(*item)
    code.put(str_(0, reg, store & 0xFFF), ref(LDST, store_symbol, store_addend), "store")
    for item in after_store:
        code.put(*item)
    if atexit:
        code.put(*call(ATEXIT, "__cxa_atexit"))
    code.put(RET)
    for item in tail:
        code.put(*item)
    return code.build()


JUMPS, LOAD_ENTRY = 0x7100300010, 0x38605960      # the switch's table in the original; ldrb w0, [x11, w0, uxtw]


class WithTable(Original if asmdiff else object):
    """The original with a switch's jump table of one-byte entries at JUMPS, in read-only data."""

    def __init__(self, code: bytes, table: bytes):
        super().__init__(code)
        self.table = table

    def data_at(self, address: int, size: int):
        return self.table[address - JUMPS:address - JUMPS + size] if address >= JUMPS else None

    def region(self, address: int, size: int = 1):
        return "rodata" if JUMPS <= address < JUMPS + 0x100 else super().region(address, size)


def switch(compare=0x7100041F, guard=0x54000008, between=()):
    """`before` of assignment(): a switch on w0 with two cases, `cmp w0, #1; b.hi page`, whose first case goes round a
    `mov` to the page load (the label "page") and whose second runs on into it."""
    table = asmdiff.ObjReloc(PAGE, ".rodata." + FN, 0, section=True)
    low = asmdiff.ObjReloc(LOW, ".rodata." + FN, 0, section=True)
    return [(compare, None, "compare"), *between,
            (lambda pc, at: guard | ((at["page"] - pc) // 4) << 5, None),
            (lambda pc, _at: adrp(11, pc, JUMPS), table, "table"), (add(11, 11, JUMPS & 0xFFF), low, "low"),
            (lambda pc, at: adr(10, pc, at["anchor"]), None), (LOAD_ENTRY, None),
            (0x8B000000 | 0 << 16 | 2 << 10 | 10 << 5 | 10, None, "scale"), (br(10), None, "br"),
            (mov(3, 4), None, "anchor"), (lambda pc, at: b(pc, at["page"]), None), (mov(3, 5), None, "two")]


@unittest.skipIf(check is None, "pyelftools or capstone not installed")
class SharedPage(unittest.TestCase):
    def report(self, built, function: str = FN):
        """(report after check.owned_statics, the offsets of `owned` check_relocs recorded, labels) of the function,
        whose bytes are the original's."""
        code, relocs, at = built
        original = Original(code)
        res = asmdiff.FunctionResult(function, CALLER, len(code), len(code), relocs=relocs)
        rep = asmdiff.check_relocs(res, original, TARGETS.get)
        compared = {off for off, *_ in rep.owned}
        check.owned_statics([res], {0: rep}, {function}, FULL)
        return rep, compared, at

    def assert_compared(self, built):
        rep, compared, at = self.report(built)
        self.assertLessEqual({at["page"], at["second"], at["store"]}, compared)
        return rep, at

    def assert_store_unchecked(self, built, function: str = FN):
        """The store's reference has no address recorded and is still counted as unresolved."""
        rep, compared, at = self.report(built, function)
        self.assertNotIn(at["store"], compared)
        self.assertIn(at["store"], rep.unresolved_at)
        self.assertEqual(rep.unchecked["unresolved"], len(rep.unresolved))
        self.assertGreater(rep.unchecked["unresolved"], 0)
        return rep, compared, at

    # The good case.
    def test_every_low_half_of_the_page_is_compared(self):
        rep, at = self.assert_compared(assignment())
        self.assertEqual(rep.mismatches, [])
        self.assertEqual({w for *_x, w in rep.owned}, {STATIC})
        self.assertEqual(rep.unchecked["unresolved"], 3)   # compared here; check.py's run verifies or counts them

    def test_a_call_keeps_a_callee_saved_page(self):
        rep, _at = self.assert_compared(assignment(before_store=[call(ELSEWHERE, "fn_7100000600")]))
        self.assertEqual(rep.mismatches, [])

    def test_a_loop_back_past_the_page_is_followed(self):
        again = (lambda pc, at: cbz(9, pc, at["second"])), None
        rep, _at = self.assert_compared(assignment(before_store=[again]))
        self.assertEqual(rep.mismatches, [])

    def test_a_page_kept_in_a_copy(self):
        """The store goes through a copy of the page register: compared, and wrong when it encodes another place."""
        for store, wrong in ((STATIC + FIELD, set()), (STATIC + FIELD + 8, {"static"})):
            code = Code().put(*page(), label="page").put(mov(9, PAGE_REG))
            code.put(ldr(8, PAGE_REG, (STATIC + FIELD) & 0xFFF), ref(LDST))
            code.put(ldr(8, PAGE_REG, (STATIC + FIELD) & 0xFFF), ref(LDST), "second")
            built = code.put(str_(0, 9, store & 0xFFF), ref(LDST), "store").put(RET).build()
            with self.subTest(hex(store)):
                rep, at = self.assert_compared(built)
                self.assertEqual({m.kind for m in rep.mismatches if m.offset == at["store"]}, wrong)

    def test_a_function_that_registers_nothing(self):
        rep, _at = self.assert_compared(assignment(atexit=False))
        self.assertEqual(rep.mismatches, [])
        rep, at = self.assert_compared(assignment(atexit=False, store=STATIC + FIELD + 8))
        self.assertIn((at["store"], "static"), {(m.offset, m.kind) for m in rep.mismatches})

    def test_a_guard(self):
        rep, _at = self.assert_compared(assignment(symbol=G, store_symbol=G))
        self.assertEqual(rep.mismatches, [])
        rep, at = self.assert_compared(assignment(symbol=G, store_symbol=G, store=STATIC + FIELD + 8))
        self.assertIn((at["store"], "static"), {(m.offset, m.kind) for m in rep.mismatches})

    def test_a_call_in_tail_position(self):
        """A `br` in a function with no jump table leaves the function, as a `ret` does."""
        rep, _at = self.assert_compared(assignment(tail=[(br(9), None)]))
        self.assertEqual(rep.mismatches, [])
        rep, at = self.assert_compared(assignment(store=STATIC + FIELD + 8, tail=[(br(9), None)]))
        self.assertIn((at["store"], "static"), {(m.offset, m.kind) for m in rep.mismatches})

    # What must fail: a reference to another place.
    def test_a_wrong_low_half_fails(self):
        built = assignment(store=STATIC + FIELD + 8)
        rep, at = self.assert_compared(built)
        self.assertIn((at["store"], "static"), {(m.offset, m.kind) for m in rep.mismatches})

    def test_each_altered_low_half_of_the_original_fails(self):
        """The good function with one low half of the original moved by a slot, as a wrong source would leave it."""
        code, relocs, at = assignment()
        for name in ("second", "store"):
            words = bytearray(code)
            word, = struct.unpack_from("<I", words, at[name])
            struct.pack_into("<I", words, at[name], word ^ 1 << 10)
            with self.subTest(name):
                rep, _compared, _at = self.report((bytes(words), relocs, at))
                self.assertIn((at[name], "static"), {(m.offset, m.kind) for m in rep.mismatches})

    # What must stay unchecked.
    def test_a_wrong_addend_is_not_paired(self):
        self.assert_store_unchecked(assignment(store_addend=FIELD + 8))

    def test_another_symbol_is_not_paired(self):
        self.assert_store_unchecked(assignment(store_symbol="_ZZ13fn_7100000100vE1t"))

    def test_an_overwritten_register(self):
        self.assert_store_unchecked(assignment(before_store=[(mov(PAGE_REG, 9), None)]))
        self.assert_store_unchecked(assignment(before_store=[(add(PAGE_REG, PAGE_REG, 8), None)]))

    def test_a_call_that_clobbers_the_register(self):
        self.assert_store_unchecked(assignment(reg=9, before_store=[call(ELSEWHERE, "fn_7100000600")]))

    def test_a_path_with_another_value(self):
        """A branch around the page load, with the register set to something else before it."""
        self.assert_store_unchecked(assignment(before=[(mov(PAGE_REG, 9), None),
                                                       ((lambda pc, at: cbz(0, pc, at["store"])), None)]))

    def test_a_path_from_the_start(self):
        self.assert_store_unchecked(assignment(before=[((lambda pc, at: cbz(0, pc, at["store"])), None)]))

    def test_a_loop_back_to_the_start(self):
        """The first instruction branches past the page load and a loop comes back to it, so it has a predecessor, on
        whose path the page is loaded; the entry itself reaches the store with nothing loaded."""
        self.assert_store_unchecked(assignment(
            before=[((lambda pc, at: cbz(0, pc, at["store"])), None, "start")],
            after_store=[((lambda pc, at: cbz(9, pc, at["start"])), None)]))

    def test_a_straight_line_overwrite(self):
        """No branch at all: page load, low half, another write of the register, low half."""
        for name, make in (("mov", mov(PAGE_REG, 9)), ("add", add(PAGE_REG, PAGE_REG, 8)),
                           ("ldr", ldr(PAGE_REG, 9, 0)), ("adrp", lambda pc, _at: adrp(PAGE_REG, pc, STATIC)),
                           (None, mov(9, PAGE_REG))):
            code = Code().put(*page(), label="page").put(ldr(8, PAGE_REG, (STATIC + FIELD) & 0xFFF), ref(LDST))
            code.put(make).put(str_(0, PAGE_REG, (STATIC + FIELD) & 0xFFF), ref(LDST), "store")
            built = code.put(*call(ATEXIT, "__cxa_atexit")).put(RET).build()
            with self.subTest(name):
                if name is None:   # a read of the register: the same function is compared
                    _rep, compared, at = self.report(built)
                    self.assertIn(at["store"], compared)
                else:
                    self.assert_store_unchecked(built)

    def test_an_atomic_on_a_path(self):
        """ARMv8.1 atomics that return into x21 as a later operand, which capstone's written registers leave out."""
        for name, word in (("ldadd x1, x21, [x2]", 0xF8210055), ("ldaddal x1, x21, [x2]", 0xF8E10055),
                           ("swp x1, x21, [x2]", 0xF8218055), ("cas x21, x1, [x2]", 0xC8B57C41),
                           ("casp x20, x21, x2, x3, [x4]", 0x48347C82)):
            with self.subTest(name):
                self.assert_store_unchecked(assignment(before_store=[(word, None)]))

    def test_the_second_register_of_a_pair_load(self):
        for name, word in (("ldp x1, x21, [x2]", 0xA9405441), ("ldxp x1, x21, [x2]", 0xC87F5441)):
            with self.subTest(name):
                self.assert_store_unchecked(assignment(before_store=[(word, None)]))

    def test_two_page_loads(self):
        """Two paths, each with its own load of the same page: not one page load."""
        second = [((lambda pc, at: cbz(0, pc, at["page"])), None),
                  page(), ((lambda pc, at: b(pc, at["store"])), None)]
        self.assert_store_unchecked(assignment(before=second))

    def test_an_indirect_jump_anywhere(self):
        """A `br` that may go to a place of the function: an `adr` of the code, or a table in read-only data."""
        self.assert_store_unchecked(assignment(tail=[(lambda pc, at: adr(10, pc, at["store"]), None), (br(9), None)]))
        table = asmdiff.ObjReloc(PAGE, ".rodata.fn", 0, section=True)
        self.assert_store_unchecked(assignment(tail=[(lambda pc, _at: adrp(10, pc, ELSEWHERE), table), (br(9), None)]))

    # A switch whose jump table is the original's says where its `br` goes.
    def switched(self, *, entries=("anchor", "two"), theirs=None, **kw):
        """(report, compared offsets, labels) of the assignment after switch(); `entries` the labels our table's entries
        lead to, `theirs` the original's table when it is another."""
        code, relocs, at = assignment(**{"before": switch(), **kw})
        ours = bytes((at[e] - at["anchor"]) // 4 for e in entries)
        res = asmdiff.FunctionResult(FN, CALLER, len(code), len(code), relocs=relocs, section=".text." + FN,
                                     rodata=(asmdiff.ObjData((at["table"],), ours, {}, 1),))
        rep = asmdiff.check_relocs(res, WithTable(code, ours if theirs is None else theirs), TARGETS.get)
        compared = {off for off, *_ in rep.owned}
        check.owned_statics([res], {0: rep}, {FN}, FULL)
        return rep, compared, at

    def assert_switched(self, whole: bool, **kw):
        rep, compared, at = self.switched(**kw)
        self.assertEqual({at["second"], at["store"]} <= compared, whole)
        if not whole:
            self.assertNotIn(at["store"], compared)
            self.assertIn(at["store"], rep.unresolved_at)
        return rep, at

    def test_a_switch_whose_table_is_the_originals(self):
        rep, _at = self.assert_switched(True)
        self.assertEqual((rep.checked["jumptable"], rep.mismatches), (1, []))

    def test_a_wrong_low_half_after_a_switch_fails(self):
        rep, at = self.assert_switched(True, store=STATIC + FIELD + 8)
        self.assertIn((at["store"], "static"), {(m.offset, m.kind) for m in rep.mismatches})

    def test_a_case_that_passes_by_the_page_load(self):
        """One entry leads straight to the store, or to the low half before it: the page isn't on every path there."""
        for label in ("store", "second"):
            with self.subTest(label):
                rep, _at = self.assert_switched(False, entries=("anchor", label))
                self.assertEqual(rep.checked["jumptable"], 1)

    def test_a_switch_whose_table_is_not_the_originals(self):
        rep, _at = self.assert_switched(False, theirs=b"\x00\x01")
        self.assertEqual([m.kind for m in rep.mismatches], ["jumptable"])

    def test_a_second_indirect_jump(self):
        self.assert_switched(False, tail=[(br(9), None)])

    def test_a_switch_entered_past_its_compare(self):
        for label in ("table", "low", "scale", "br"):
            with self.subTest(label):
                self.assert_switched(False, tail=[(lambda pc, at, t=label: b(pc, at[t]), None)])
        self.assert_switched(True, after_store=[((lambda pc, at: cbz(9, pc, at["compare"])), None)], atexit=False)

    def test_a_switch_without_its_compare(self):
        self.assert_switched(False, before=switch(compare=0x7100043F))                   # cmp w1, #1
        self.assert_switched(False, before=switch(guard=0x54000001))                     # b.ne
        self.assert_switched(False, before=switch(between=[(0x7100083F, None)]))         # cmp w1, #2 sets them again
        self.assert_switched(True, before=switch(between=[(str_(3, 4, 8), None)]))       # a store leaves them

    def test_an_undecodable_instruction_anywhere(self):
        self.assert_store_unchecked(assignment(tail=[(0xFFFFFFFF, None)]))

    def test_an_unknown_predecessor(self):
        """Code after a return that no branch goes to (an exception landing pad looks so) leads to the store."""
        self.assert_store_unchecked(assignment(tail=[(mov(3, 4), None),
                                                     ((lambda pc, at: b(pc, at["store"])), None)]))

    def test_a_reference_to_the_unwinder(self):
        for name in ("_Unwind_Resume", "__cxa_begin_catch"):
            with self.subTest(name):
                self.assert_store_unchecked(assignment(tail=[call(ELSEWHERE, name)]))

    def test_another_functions_static(self):
        """Its address is known, but no function of the object says where the static is: still unresolved."""
        rep, _compared, at = self.report(assignment(symbol=OTHER_FN_S, store_symbol=OTHER_FN_S))
        self.assertIn(at["store"], rep.unresolved_at)
        self.assertEqual((rep.unchecked["unresolved"], rep.checked["static"]), (3, 0))

    # A static no relocation names.
    def formed(self, imm: int, through_load: bool = False, layout=(0, 0x40)):
        """The guard's address, then the static's as the guard's plus `imm`: our object has the guard at offset 0 and
        the static 0x40 after it (`layout`)."""
        code = Code().put(*page(8, G, STATIC, 0), label="page").put(add(8, 8, STATIC & 0xFFF), ref(LOW, G, 0))
        code.put(ldr(9, 8, imm) if through_load else add(0, 8, imm), None, "sum").put(RET)
        code, relocs, at = code.build()
        res = asmdiff.FunctionResult(FN, CALLER, len(code), len(code), relocs=relocs, layout=asmdiff.ObjLayout(
            {G: (3, layout[0], 8), S: (3, layout[1], 16)}))
        return asmdiff.check_relocs(res, Original(code), TARGETS.get), at

    def test_a_static_formed_from_its_guard(self):
        for through_load in (False, True):
            rep, at = self.formed(0x40, through_load)
            self.assertIn((at["sum"], S, "formed", STATIC + 0x40), rep.owned)
        rep, at = self.formed(0x48)     # inside the static: its start is 8 before
        self.assertIn((at["sum"], S, "formed", STATIC + 0x40), rep.owned)
        self.assertEqual(rep.unchecked["unresolved"], 1)   # the guard's own; a sum is never counted

    def test_a_sum_outside_the_static_forms_nothing(self):
        for imm in (0x38, 0x50):
            rep, _at = self.formed(imm)
            self.assertEqual([o for o in rep.owned if o[2] == "formed"], [])

    def test_a_static_formed_at_two_addresses_is_a_mismatch(self):
        """Two sums that name one static of ours but two places of the original (the second after another guard)."""
        rep, at = self.formed(0x40)
        res = asmdiff.FunctionResult(FN, CALLER, 16, 16)
        rep.owned.append((12, S, "formed", STATIC + 0x60))
        check.owned_statics([res], {0: rep}, {FN}, FULL)
        self.assertEqual({(m.kind, m.symbol) for m in rep.mismatches}, {("static", S)})
        self.assertEqual({m.offset for m in rep.mismatches}, {at["sum"], 12})


if __name__ == "__main__":
    unittest.main()
