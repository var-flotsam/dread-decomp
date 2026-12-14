"""tools/equiv_test.py's strict argument comparison and bytes the original stored from an undefined value.

The original's run marks a value loaded from a save slot (a callee-saved register's entry value, which no C
code reads as data) as undefined, and a byte stored from it goes to undef_mem: compare() skips that byte in
memory. A stack object passed to a call is compared through its window (pcode_emu.Machine.stackref), where
such a byte held None, as one never written; the strict comparison then called it a difference from the other
build's defined byte. This is what made 0x7100d55920 a contradiction (a proof held, the test failed): a count
a callee made up ran the function's loop past a two-element local into the frame's save slots, and the copy of
that out-of-bounds element passed to the next call was undefined in the original's run only (a lift's own
save slots are not marked, pcode_emu exec's LOAD). The bytes the original stored from an undefined value are
compared by neither run now; a byte only our build stores from an undefined value still differs.

Hand-assembled words with P-code written by hand, on tools/pcode_emu.py, as test_equiv_calibration does: no
game data.
"""

import types
import unittest

from tools.tests import _path  # noqa: F401
from tools.tests import test_equiv_calibration as cal

pcode_emu, equiv_test = cal.pcode_emu, getattr(cal, "equiv_test", None)

SUB_SP_32, ADD_SP_32, MOV_X0_SP = 0xD10083FF, 0x910083FF, 0x910003E0
STR_X19_SP_16, LDR_X8_SP_16, LDR_X19_SP_16 = 0xF9000BF3, 0xF9400BE8, 0xF9400BF3
STR_X8_SP, STR_X19_SP = 0xF90003E8, 0xF90003F3


def _ops():
    sp = (2, pcode_emu.SP, 8)
    u = (1, 0x400, 8)

    def at(off):
        return [(cal.OPCODES["INT_ADD"], u, (sp, cal._c(off)))]

    def ld(d, off):
        return at(off) + [(cal.OPCODES["LOAD"], cal._x(d), ((0, 3, 8), u))]

    def st(s, off):
        return at(off) + [(cal.OPCODES["STORE"], None, ((0, 3, 8), u, cal._x(s)))]
    return {SUB_SP_32: [(cal.OPCODES["INT_ADD"], sp, (sp, cal._c(-32)))],
            ADD_SP_32: [(cal.OPCODES["INT_ADD"], sp, (sp, cal._c(32)))],
            MOV_X0_SP: [(cal.OPCODES["COPY"], cal._x(0), (sp,))],
            STR_X19_SP_16: st(19, 16), LDR_X8_SP_16: ld(8, 16), LDR_X19_SP_16: ld(19, 16),
            STR_X8_SP: st(8, 0), STR_X19_SP: st(19, 0)}


def _function(store):
    """x19 saved at sp+16; `store` puts a word into the local at sp; the local passed to a call; restore, return.
    The save is not the frame's only callee-saved register in a real function, but one is enough here."""
    return cal.calls(cal.MOV_X21_LR, SUB_SP_32, STR_X19_SP_16, *store, MOV_X0_SP, None, cal.MOV_LR_X21,
                     LDR_X19_SP_16, ADD_SP_32, cal.RET)


# the local filled from the save slot, read as data (an index run past a local): undefined in the original's run
FROM_SAVE = _function([LDR_X8_SP_16, STR_X8_SP])
# the same word, stored from the register itself: defined
FROM_REGISTER = _function([STR_X19_SP])
# the callee's facts: x0 alone, estimate and bound (abi_facts.Facts)
X0_ONLY = types.SimpleNamespace(args=frozenset({0}), wide=frozenset({0}), stack_slots=0, fwd=frozenset())


@unittest.skipIf(pcode_emu is None or equiv_test is None, "pyelftools or capstone is not installed")
class UndefinedBytesInACallsStackObject(unittest.TestCase):
    def setUp(self):
        self.saved = dict(pcode_emu.OPNAMES)
        self.ops = dict(cal.OPS)
        pcode_emu.set_opcodes(cal.OPCODES)
        cal._frame_ops()
        cal.OPS.update(_ops())

    def tearDown(self):
        pcode_emu.OPNAMES.clear()
        pcode_emu.OPNAMES.update(self.saved)
        cal.OPS.clear()
        cal.OPS.update(self.ops)

    def compare(self, original, ours, known=True):
        """`known`: the callee's facts say it reads x0 alone (FROM_SAVE leaves x8 set, FROM_REGISTER does not: with
        no facts, a callee may read x8 too, and the input decides nothing, pcode_emu.BOUND_ONLY)."""
        def run(words):
            m = cal.machine(cal._code(words), 0, {})
            if known:
                m.facts = lambda target: X0_ONLY
            m.run(pcode_emu.BASE)
            return m
        with equiv_test.strict():
            return pcode_emu.compare(run(original), run(ours), None)

    def test_a_call_records_the_registers_only_the_bound_holds(self):
        # (a known callee whose estimate is x0 and whose bound is x0 and x8: Machine.call compares x0 and records x8,
        # which FROM_SAVE leaves set, for compare's BOUND_ONLY; with the bound equal to the estimate it records none)
        def bound_only(bound):
            m = cal.machine(cal._code(FROM_SAVE), 0, {})
            m.facts = lambda target: types.SimpleNamespace(args=frozenset({0}), bound=frozenset(bound),
                                                           wide=frozenset({0}), stack_slots=0, fwd=frozenset())
            with equiv_test.strict():
                m.run(pcode_emu.BASE)
            return [8 in regs for regs in m.bound_only.values()]
        self.assertEqual(bound_only({0, 8}), [True])
        self.assertEqual(bound_only({0}), [False])

    def test_a_recursion_s_register_outside_our_parameters_is_bound_only(self):
        # (#1170: a call to the function itself compares only the parameters our IR gives it, SELF_ARGS; a register its
        # facts' bound names beyond them, x8 here, was compared by nothing. It is bound-only now: a difference there
        # makes the input decide nothing, never a pass)
        own = pcode_emu.BASE + cal.CALLEE
        facts = types.SimpleNamespace(args=frozenset({0, 8}), bound=frozenset({0, 8}), wide=frozenset({0, 8}),
                                      stack_slots=0, fwd=frozenset())
        saved = dict(equiv_test.PARAMS)
        equiv_test.PARAMS[own] = frozenset({("x", 0)})
        try:
            m = cal.machine(cal._code(FROM_SAVE), 0, {})
            m.facts = lambda target: facts
            with equiv_test.strict(own=own):
                m.run(pcode_emu.BASE)
        finally:
            equiv_test.PARAMS.clear()
            equiv_test.PARAMS.update(saved)
        self.assertEqual([8 in regs for regs in m.bound_only.values()], [True])

    def test_a_callee_without_facts_may_read_the_x8_only_one_build_set(self):
        self.assertIn(pcode_emu.BOUND_ONLY, self.compare(FROM_SAVE, FROM_REGISTER, known=False))

    def test_the_original_s_run_marks_the_local_undefined(self):
        m = cal.run(FROM_SAVE, 0, {})
        call = next(v for v, _ in m.events if v[0] == "call")
        window = dict(call[3])[0]
        self.assertEqual(window[1][:8], (None,) * 8)
        self.assertEqual(set(range(8)) <= window[5], True)

    def test_a_byte_the_original_stored_from_an_undefined_value_is_not_compared(self):
        # (before: "call 0 ...: argument x0 (stack[-- -- ...] vs stack[...])", the contradiction's form)
        self.assertEqual(self.compare(FROM_SAVE, FROM_REGISTER), "")

    def test_a_byte_only_ours_stores_from_an_undefined_value_still_differs(self):
        self.assertIn("argument x0", self.compare(FROM_REGISTER, FROM_SAVE))

    def test_each_against_itself(self):
        self.assertEqual(self.compare(FROM_SAVE, FROM_SAVE), "")
        self.assertEqual(self.compare(FROM_REGISTER, FROM_REGISTER), "")


if __name__ == "__main__":
    unittest.main()
