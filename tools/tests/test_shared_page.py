"""A page load whose later low halves name the same static (tools/dread/shared_page.py): the reference is compared
with the function's others when every path back from it ends at the one page load, and stays unchecked otherwise.

The function is an assignment to a counted member of a static registered at exit: the old value read through the page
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


def assignment(*, before=(), after_page=(), before_store=(), reg: int = PAGE_REG, store: int = STATIC + FIELD,
               store_symbol: str = S, store_addend: int = FIELD, symbol: str = S, atexit: bool = True, tail=()):
    """The assignment, with instructions `(make, relocation, label)` added before the page load (`before`), after its
    first low half (`after_page`), just before the store (`before_store`, on the fall-through path into it) and at the
    end (`tail`). The store's low half encodes `store` and our relocation there is `store_symbol` + `store_addend`."""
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
    if atexit:
        code.put(*call(ATEXIT, "__cxa_atexit"))
    code.put(RET)
    for item in tail:
        code.put(*item)
    return code.build()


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

    def test_two_page_loads(self):
        """Two paths, each with its own load of the same page: not one page load."""
        second = [((lambda pc, at: cbz(0, pc, at["page"])), None),
                  page(), ((lambda pc, at: b(pc, at["store"])), None)]
        self.assert_store_unchecked(assignment(before=second))

    def test_an_indirect_jump_anywhere(self):
        self.assert_store_unchecked(assignment(tail=[(br(9), None)]))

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

    def test_a_function_that_registers_nothing(self):
        self.assert_store_unchecked(assignment(atexit=False))

    def test_a_guard_and_another_functions_static(self):
        for symbol in (G, OTHER_FN_S):
            with self.subTest(symbol):
                self.assert_store_unchecked(assignment(symbol=symbol, store_symbol=symbol))


if __name__ == "__main__":
    unittest.main()
