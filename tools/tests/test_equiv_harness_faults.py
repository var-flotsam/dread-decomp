"""Faults of tools/equiv_test.py's emulator test that were the harness's, not the code's (2026-12-02).

A dry run of `--minor --unjudged --any-kind` gave 54 `fail` verdicts, 38 of them from the test itself, and 40
inconclusive ones from functions it could not find or name. Each class here has the smallest input that shows
it, and the check that the fix did not make the test more lenient about anything a callee or caller sees:

  A  a call to the function's own address (a recursion) is the original's address, its facts the original's;
  C  a stack object passed to a call ends at the next frame address the function forms anywhere, not only at
     those formed so far: a neighbouring local whose address is taken later is not compared (a byte of the
     object itself still is);
  E  the bytes of an indirect result buffer (x8, to a callee that reads it) before the call are no input;
  F  read-only data: a string of any character width, and data whose bytes the original points at, at the
     original's address;
  I  a symbol of the original's dynamic table is found by its mangled spelling, and a bare name it holds with
     other parameters too is not taken for ours;
  the IR's aliases of a template instance (`alias ... bitcast`, module asm `.set`), and an instance defined
  under its mangled name beside an fn_<addr> alias;
  D  a byte of a call's stack object that the original has not stored since the entry is not compared (a
     leftover); one it has set still is, and memory outside the frame is compared as before;
  H  the object returned through x8 is compared at a call only when the callee can see it (an address inside
     it in an argument register or x8, or stored to memory), and at the return always.

RULES 11 (2026-12-03, the triage of the remaining fails in PR #885), each the harness's fault:

  G  strcmp, strlen and memcmp write nothing, memcpy, memmove and memset only their destination (owner, narrow:
     these six and no other callee); the call is still an event, its target and arguments compared;
  O  an out-parameter pattern fills the object's own bytes: no 8-byte floor, never past another stack object
     passed to the same call (the lift fills to the original's extent, its own frame may be tighter);
  X  an escaped stack object rewritten by a later callee (the rounds where callees write) is rewritten in the
     lift's run as far as in the original's, not cut short by an unrelated local of the lift's own frame;
  E2 an empty literal is anchored at a place the original points at that our object does not reach by name,
     first one that ends another literal of ours (the linker's tail merge);
  S  a recursive call compares the argument registers our IR gives the function, not every vector register its
     caller left written that its ABI facts (or their absence) let in.

Hand-assembled words with P-code written by hand (tools/tests/test_equiv_calibration.py's), synthetic IR and a
fixture compiled with the project compiler: no game data.
"""

import subprocess
import tempfile
import unittest
from pathlib import Path

from tools.tests import _path  # noqa: F401
from tools.tests import test_equiv_calibration as cal
import buildcfg
import fetch_toolchains

pcode_emu, equiv_test = cal.pcode_emu, getattr(cal, "equiv_test", None)

SUB_SP_32, ADD_SP_32, MOV_X0_SP, MOV_X8_SP = 0xD10083FF, 0x910083FF, 0x910003E0, 0x910003E8
ADD_X1_SP_8, STR_X19_SP_8, STR_X2_SP, STR_X3_SP = 0x910023E1, 0xF90007F3, 0xF90003E2, 0xF90003E3
# (x21 holds the return address, x22 its entry value: callee-saved, the same on either side of a call)
MOV_X19_X8, MOV_X8_X0, STR_X21_X19, STR_X22_X19, STR_X19_X9 = 0xAA0803F3, 0xAA0003E8, 0xF9000275, 0xF9000276, 0xF9000133
BL_SELF = 0x94000000 | (-1 & 0x3FFFFFF)   # bl to the instruction before: at offset 4, the function's start


def _ops():
    sp = (2, pcode_emu.SP, 8)
    u = (1, 0x400, 8)

    def at(off):
        return [(cal.OPCODES["INT_ADD"], u, (sp, cal._c(off)))]
    return {SUB_SP_32: [(cal.OPCODES["INT_ADD"], sp, (sp, cal._c(-32)))],
            ADD_SP_32: [(cal.OPCODES["INT_ADD"], sp, (sp, cal._c(32)))],
            MOV_X0_SP: [(cal.OPCODES["COPY"], cal._x(0), (sp,))],
            MOV_X8_SP: [(cal.OPCODES["COPY"], cal._x(8), (sp,))],
            ADD_X1_SP_8: [(cal.OPCODES["INT_ADD"], cal._x(1), (sp, cal._c(8)))],
            STR_X19_SP_8: at(8) + [(cal.OPCODES["STORE"], None, ((0, 3, 8), u, cal._x(19)))],
            STR_X2_SP: [(cal.OPCODES["STORE"], None, ((0, 3, 8), sp, cal._x(2)))],
            STR_X3_SP: [(cal.OPCODES["STORE"], None, ((0, 3, 8), sp, cal._x(3)))],
            MOV_X19_X8: cal._mov(19, 8), MOV_X8_X0: cal._mov(8, 0), STR_X21_X19: cal._st(21, 19),
            STR_X22_X19: cal._st(22, 19), STR_X19_X9: cal._st(19, 9)}


class _Facts:
    def __init__(self, args):
        self.args, self.wide, self.stack_slots, self.fwd = frozenset(args), frozenset(args), 0, frozenset()


def machine(code: bytes, facts=None, lift=None, ovr=None):
    """tools/tests/test_equiv_calibration.py's machine, with ABI facts for every callee and, given `lift`, the code
    laid out as a lift object (its own addresses, its function registered at the original's)."""
    base, size = pcode_emu.BASE, len(code)
    db = {"ops": cal.OPS, "userops": {}, "opcodes": cal.OPCODES}
    if lift is None:
        inside, word = (lambda a: base <= a < base + size), (lambda a: int.from_bytes(code[a - base:a - base + 4], "little"))
    else:
        inside, word = (lambda a: lift.text[0] <= a < lift.text[1]), (lambda a: pcode_emu._word(lift, a))
    seen = []

    def facts_of(t):
        seen.append(t)
        return facts
    m = pcode_emu.Machine(db, cal._Image(code), 0, inside, word, lift, lambda t: None, facts_of, {}, (), ovr or {},
                          True)
    m.setup()
    m.arg_slots = 0
    m.facts_asked = seen
    return m


def lift_of(code: bytes):
    lo = pcode_emu.LiftObject()
    start = pcode_emu.LIFT_BASE
    lo.mem[start // pcode_emu.PAGE] = bytearray(code.ljust(pcode_emu.PAGE, b"\0"))
    lo.functions = {cal.A: (start, len(code))}
    lo.text = (start, start + len(code))
    return lo


def run(words, facts=None, as_lift=False, ovr=None):
    code = cal._code(words)
    lo = lift_of(code) if as_lift else None
    m = machine(code, facts, lo, ovr)
    m.run(lo.functions[cal.A][0] if lo else pcode_emu.BASE)
    return m


@unittest.skipIf(pcode_emu is None or equiv_test is None, "pyelftools or capstone is not installed")
class _Emulated(unittest.TestCase):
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

    def compare(self, original, ours, facts=None, ours_as_lift=False, ret=None, result=None, ovr=None):
        pcode_emu.RELAXED.clear()
        with equiv_test.strict(result):
            return pcode_emu.compare(run(original, facts, ovr=ovr), run(ours, facts, ours_as_lift, ovr), ret)


class A_Recursion(_Emulated):
    # f() { f(); }: the original calls its own address; the lift's object calls its own start, which load_object
    # never anchors (a reference from a function into itself)
    WORDS = [cal.MOV_X21_LR, BL_SELF, cal.MOV_LR_X21, cal.RET]

    def test_the_lift_s_recursive_call_is_the_original_s_address(self):
        m = run(self.WORDS, as_lift=True)
        calls = [v for v, _ in m.events if v[0] == "call"]
        self.assertEqual([c[1] for c in calls], [cal.A])
        self.assertIn(cal.A, m.facts_asked)            # the original's facts, not none for an unknown address
        self.assertNotIn(pcode_emu.LIFT_BASE, m.facts_asked)

    def test_a_recursion_agrees_with_itself(self):
        self.assertEqual(self.compare(self.WORDS, self.WORDS, ours_as_lift=True), "")

    def test_a_call_elsewhere_still_differs(self):
        other = cal.calls(cal.MOV_X21_LR, None, cal.MOV_LR_X21, cal.RET)   # bl to CALLEE, not to itself
        self.assertIn("target", self.compare(self.WORDS, other, ours_as_lift=True))


class C_FrameObjects(_Emulated):
    # g(&a) with a neighbouring local b at a+8 whose address the function forms only after the call (h(&b)); the
    # original stores b (the argument x0, kept in x19) before the call, ours after it. The callee is given a, not b.
    def function(self, before, after, neighbour=True):
        later = [ADD_X1_SP_8, 2] if neighbour else []
        return cal.calls(cal.MOV_X21_LR, cal.MOV_X19_X0, SUB_SP_32, *before, MOV_X0_SP, None, *after, *later,
                         cal.MOV_LR_X21, ADD_SP_32, cal.RET)

    def test_a_local_only_ours_places_inside_the_original_s_object_still_differs(self):
        # (the original's object runs on past +8, ours forms another local there: compared to the original's end)
        self.assertIn("argument x0", self.compare(self.function([STR_X19_SP_8], [], neighbour=False),
                                                  self.function([], [STR_X19_SP_8])))

    def test_the_forms_of_frame_addresses(self):
        add_x29_sp_16, sub_x1_x29_8, add_x0_x1_16 = 0x910043FD, 0xD10023A1, 0x91004020
        self.assertEqual(pcode_emu.frame_forms([MOV_X0_SP, ADD_X1_SP_8, add_x29_sp_16, sub_x1_x29_8, ADD_SP_32,
                                                add_x0_x1_16, 0x914007E0]),
                         {(31, 0), (31, 8), (31, 16), (29, -8), (31, 0x1000)})

    def test_a_neighbour_whose_address_is_formed_later_is_not_compared(self):
        # (before: "call 0 ...: argument x0", the neighbour's bytes compared as the object's)
        self.assertEqual(self.compare(self.function([STR_X19_SP_8], []), self.function([], [STR_X19_SP_8])), "")

    def test_the_object_itself_still_differs(self):
        self.assertIn("argument x0", self.compare(self.function([STR_X2_SP], []), self.function([], [STR_X2_SP])))

    def test_without_the_strict_rules_nothing_is_scanned(self):
        m = run(self.function([], []))
        self.assertIsNone(getattr(m, "frame_forms", None))
        self.assertEqual(m.frame_starts(), set())


class E_IndirectResult(_Emulated):
    # T r = f(); with r's storage written before the call in one version only (a stale value, a neighbour's
    # padding): the callee builds its result there and reads none of it
    def function(self, before, reg=MOV_X8_SP):
        return cal.calls(cal.MOV_X21_LR, SUB_SP_32, *before, reg, None, cal.MOV_LR_X21, ADD_SP_32, cal.RET)

    def test_the_buffer_s_bytes_are_no_input_of_a_callee_that_reads_x8(self):
        sret = _Facts({8})
        self.assertEqual(self.compare(self.function([STR_X2_SP]), self.function([]), facts=sret), "")

    def test_an_ordinary_pointer_argument_is_still_compared(self):
        # (the same buffer passed in x0 to a callee that reads x0: an input)
        self.assertIn("argument x0", self.compare(self.function([STR_X2_SP], MOV_X0_SP), self.function([], MOV_X0_SP),
                                                  facts=_Facts({0})))

    def test_an_unknown_callee_s_x8_is_left_as_it_was(self):
        self.assertIn("argument x8", self.compare(self.function([STR_X2_SP]), self.function([])))


class D_UnsetBytes(_Emulated):
    # T t; T_ctor(&t): ours's frame holds a leftover where the original's t lies (another local stored there
    # earlier), the original's bytes there were never stored: the constructor fills them
    def function(self, before, after=()):
        return cal.calls(cal.MOV_X21_LR, SUB_SP_32, *before, MOV_X0_SP, None, *after, cal.MOV_LR_X21, ADD_SP_32,
                         cal.RET)

    def test_a_leftover_where_the_original_stored_nothing_is_not_compared(self):
        # (before: "call 0 ...: argument x0 (stack[-- -- ...] vs stack[<x2's bytes> ...])")
        self.assertEqual(self.compare(self.function([]), self.function([STR_X2_SP])), "")
        self.assertEqual(pcode_emu.RELAXED, {"D"})

    def test_nothing_relaxed_when_nothing_differs(self):
        self.assertEqual(self.compare(self.function([STR_X2_SP]), self.function([STR_X2_SP])), "")
        self.assertEqual(pcode_emu.RELAXED, set())

    def test_a_byte_the_original_set_and_ours_did_not_still_differs(self):
        self.assertIn("argument x0", self.compare(self.function([STR_X2_SP]), self.function([])))

    def test_a_byte_the_original_set_to_another_value_still_differs(self):
        self.assertIn("argument x0", self.compare(self.function([STR_X2_SP]), self.function([STR_X3_SP])))

    def test_memory_outside_the_frame_is_compared_as_before(self):
        # (ours also stores x3 through x1, an object outside the frame)
        self.assertIn("memory at event 0", self.compare(self.function([]), self.function([STR_X2_SP,
                                                                                          cal.STR_X3_X1])))

    def test_without_the_strict_rules_no_byte_is_marked(self):
        m = run(self.function([]))
        call = next(v for v, _ in m.events if v[0] == "call")
        self.assertEqual(len(dict(call[3])[0]), 6)
        self.assertNotIn("stack_set", m.__dict__)


class H_ResultStores(_Emulated):
    # T f() { T r; r.a = v; g(); ... return r; }, r built in place at x8 (kept in x19, x8 then reused): the
    # original stores r.a before the call, ours after. g is given nothing that reaches r.
    SIZE = 16

    def function(self, before, after=(), keep=MOV_X8_X0):
        return cal.calls(cal.MOV_X21_LR, MOV_X19_X8, keep, *before, None, *after, cal.MOV_LR_X21, cal.RET)

    def test_a_store_moved_across_a_call_that_cannot_see_the_object_agrees(self):
        self.assertEqual(self.compare(self.function([STR_X21_X19]), self.function([], [STR_X21_X19]),
                                      result=self.SIZE), "")
        self.assertEqual(pcode_emu.RELAXED, {"H"})

    def test_without_the_object_s_size_nothing_is_relaxed(self):
        # (as before: the IR gives no sret extent)
        self.assertIn("memory at event 0", self.compare(self.function([STR_X21_X19]), self.function([], [STR_X21_X19])))

    def test_also_when_callees_write_memory(self):
        clobber = {pcode_emu.CLOBBER: 1}
        self.assertEqual(self.compare(self.function([STR_X21_X19]), self.function([], [STR_X21_X19]),
                                      result=self.SIZE, ovr=clobber), "")

    def test_the_object_s_address_passed_to_the_callee_still_differs(self):
        self.assertIn("memory at event 0", self.compare(self.function([cal.MOV_X0_X19, STR_X21_X19]),
                                                        self.function([cal.MOV_X0_X19], [STR_X21_X19]),
                                                        result=self.SIZE))

    def test_the_object_s_address_left_in_x8_still_differs(self):
        self.assertIn("memory at event 0", self.compare(self.function([STR_X21_X19], keep=MOV_X19_X8),
                                                        self.function([], [STR_X21_X19], keep=MOV_X19_X8),
                                                        result=self.SIZE))

    def test_the_object_s_address_stored_to_a_global_first_still_differs(self):
        escape = [cal.MOV_X9_G, STR_X19_X9]
        self.assertIn("memory at event 0", self.compare(self.function(escape + [STR_X21_X19]),
                                                        self.function(escape, [STR_X21_X19]), result=self.SIZE))

    def test_a_result_that_differs_at_the_return_still_differs(self):
        self.assertIn("memory at event 1", self.compare(self.function([STR_X21_X19]), self.function([], [STR_X22_X19]),
                                                        result=self.SIZE))
        self.assertIn("memory at event 1", self.compare(self.function([STR_X21_X19]), self.function([]),
                                                        result=self.SIZE))


ADD_X0_SP_8, MOV_X1_SP, ADD_X1_SP_4, ADD_X1_SP_16 = 0x910023E0, 0x910003E1, 0x910013E1, 0x910043E1
LDR_X0_SP_8, LDR_X0_SP, FMOV_S0_W2, FMOV_S0_W3 = 0xF94007E0, 0xF94003E0, 0x1E270040, 0x1E270060


def _ops11():
    sp = (2, pcode_emu.SP, 8)
    u = (1, 0x400, 8)

    def add(d, off):
        return [(cal.OPCODES["INT_ADD"], cal._x(d), (sp, cal._c(off)))]
    return {ADD_X0_SP_8: add(0, 8), MOV_X1_SP: [(cal.OPCODES["COPY"], cal._x(1), (sp,))], ADD_X1_SP_4: add(1, 4),
            ADD_X1_SP_16: add(1, 16),
            LDR_X0_SP_8: [(cal.OPCODES["INT_ADD"], u, (sp, cal._c(8))), (cal.OPCODES["LOAD"], cal._x(0), ((0, 3, 8), u))],
            LDR_X0_SP: [(cal.OPCODES["LOAD"], cal._x(0), ((0, 3, 8), sp))],
            FMOV_S0_W2: [(cal.OPCODES["COPY"], (2, pcode_emu.Q0, 4), (cal._x(2, 4),))],
            FMOV_S0_W3: [(cal.OPCODES["COPY"], (2, pcode_emu.Q0, 4), (cal._x(3, 4),))]}


def bl_to(at: int, to: int) -> int:
    return 0x94000000 | (((to - at) // 4) & 0x3FFFFFF)


class _Rules11(_Emulated):
    CLOBBER = {pcode_emu.CLOBBER: 1} if pcode_emu is not None else {}

    def setUp(self):
        super().setUp()
        cal.OPS.update(_ops11())

    def run11(self, words, imports=None, ovr=None, guide=None, as_lift=False):
        code = cal._code(words)
        lo = lift_of(code) if as_lift else None
        m = machine(code, None, lo, ovr)
        names = {pcode_emu.BASE + off: name for off, name in (imports or {}).items()}
        m.imports = names.get
        m.guide = guide
        m.run(lo.functions[cal.A][0] if lo else pcode_emu.BASE)
        return m

    def compare11(self, original, ours, imports=None, ovr=None, ret=None, guided=False, own=None, as_lift=False):
        """compare() with imports by offset ({CALLEE: "strcmp"}), the lift's run given the original's call log as
        production gives it (port_lift's guide), and `own` the function's address for strict()."""
        pcode_emu.RELAXED.clear()
        with equiv_test.strict(None, own):
            a = self.run11(original, imports, ovr)
            b = self.run11(ours, imports, ovr, a.call_log if guided else None, as_lift)
            return pcode_emu.compare(a, b, ret)


class G_KnownLibc(_Rules11):
    # v = *p; f(p, q); return v   against   f(p, q); return *p, in a round where callees write memory
    BEFORE = cal.calls(cal.MOV_X21_LR, cal.MOV_X19_X0, cal.LDR_X20_X19, None, cal.MOV_X0_X20, cal.MOV_LR_X21, cal.RET)
    AFTER = cal.calls(cal.MOV_X21_LR, cal.MOV_X19_X0, None, cal.LDR_X20_X19, cal.MOV_X0_X20, cal.MOV_LR_X21, cal.RET)
    N = {("r", 2): 16}   # (a length for memcmp, memcpy, memmove and memset)

    def test_a_load_moved_across_a_function_that_writes_nothing_agrees(self):
        # (before: "event 1 before ..." / the result: the call rewrote all memory but the stack, *p included)
        for name in ("strcmp", "strlen", "memcmp"):
            with self.subTest(name):
                self.assertEqual(self.compare11(self.BEFORE, self.AFTER, {cal.CALLEE: name}, {**self.CLOBBER, **self.N},
                                                "x64"), "")

    def test_any_other_callee_still_writes_anything(self):
        for name in ("strncmp", "memchr", "strcpy", "nn::os::LockMutex"):
            with self.subTest(name):
                d = self.compare11(self.BEFORE, self.AFTER, {cal.CALLEE: name}, {**self.CLOBBER, **self.N}, "x64")
                self.assertTrue(d and not d.startswith("skip"), d)

    def test_a_write_to_the_destination_still_differs(self):
        for name in ("memset", "memcpy", "memmove"):
            with self.subTest(name):
                # (memset's byte, memcpy's and memmove's source: the code's own words, not zero)
                src = 0x5A if name == "memset" else pcode_emu.BASE
                d = self.compare11(self.BEFORE, self.AFTER, {cal.CALLEE: name}, {**self.N, ("r", 1): src}, "x64")
                self.assertTrue(d and not d.startswith("skip"), d)

    def test_memory_past_the_destination_is_not_written(self):
        # (x19 = p, the destination p + 32: [p + 32, p + 48) is written, *p is not)
        before = cal.calls(cal.MOV_X21_LR, cal.MOV_X19_X0, cal.ADD_X8_X0_32, cal.MOV_X0_X8, cal.LDR_X20_X19, None,
                           cal.MOV_X0_X20, cal.MOV_LR_X21, cal.RET)
        after = cal.calls(cal.MOV_X21_LR, cal.MOV_X19_X0, cal.ADD_X8_X0_32, cal.MOV_X0_X8, None, cal.LDR_X20_X19,
                          cal.MOV_X0_X20, cal.MOV_LR_X21, cal.RET)
        for name in ("memset", "memcpy", "memmove"):
            with self.subTest(name):
                self.assertEqual(self.compare11(before, after, {cal.CALLEE: name}, {**self.CLOBBER, **self.N}, "x64"), "")

    def test_the_call_is_still_an_event_with_its_target_compared(self):
        other = cal.calls(cal.MOV_X21_LR, cal.MOV_X19_X0, cal.LDR_X20_X19, 2, cal.MOV_X0_X20, cal.MOV_LR_X21, cal.RET)
        self.assertIn("target", self.compare11(self.BEFORE, other, {cal.CALLEE: "strcmp", cal.CALLEE2: "strlen"},
                                               self.N, "x64"))

    def test_no_out_parameter_pattern_through_a_stack_pointer(self):
        # (a local, set to x2, passed to strlen: it holds x2 after the call, not the pattern)
        words = cal.calls(cal.MOV_X21_LR, SUB_SP_32, STR_X2_SP, MOV_X0_SP, None, LDR_X0_SP, ADD_SP_32, cal.MOV_LR_X21,
                          cal.RET)
        with equiv_test.strict():
            m = self.run11(words, {cal.CALLEE: "strlen"}, {("r", 2): 0x41})
        self.assertEqual(m.x(0), 0x41)
        self.assertEqual(len([v for v, _ in m.events if v[0] == "call"]), 1)
        self.assertEqual(m.calls, 0)   # (not numbered: the other calls' keys stay as they were)

    def test_without_the_strict_rules_nothing_changes(self):
        # (the port's oracle models all six itself, MODELED, with no event)
        m = self.run11(self.BEFORE, {cal.CALLEE: "strcmp"})
        self.assertEqual([v for v, _ in m.events if v[0] == "call"], [])
        self.assertEqual(pcode_emu.KNOWN_EFFECTS, frozenset())


class O_OutParameterExtent(_Rules11):
    # g(&p, &fmt); return p   with fmt (4 bytes) directly below p in ours, 8 bytes below it in the original: the
    # lift fills fmt to the original's extent (8), so its pattern ran on over p, filled first (0x71001587f0)
    def function(self, fmt):
        return cal.calls(cal.MOV_X21_LR, SUB_SP_32, ADD_X0_SP_8, fmt, None, LDR_X0_SP_8, ADD_SP_32, cal.MOV_LR_X21,
                         cal.RET)

    def test_a_small_object_below_another_argument_is_filled_to_that_argument(self):
        # (before: "result")
        self.assertEqual(self.compare11(self.function(MOV_X1_SP), self.function(ADD_X1_SP_4), ret="x64",
                                        guided=True), "")

    def test_the_same_layout_agrees_as_before(self):
        self.assertEqual(self.compare11(self.function(MOV_X1_SP), self.function(MOV_X1_SP), ret="x64", guided=True), "")

    def test_no_eight_byte_floor(self):
        # (the 4-byte object's pattern stops at its end: the 4 bytes above it, p's own, hold p's pattern)
        with equiv_test.strict():
            m = self.run11(self.function(ADD_X1_SP_4))
            one = self.run11(cal.calls(cal.MOV_X21_LR, SUB_SP_32, ADD_X0_SP_8, None, LDR_X0_SP_8, ADD_SP_32,
                                       cal.MOV_LR_X21, cal.RET))
        self.assertEqual(m.x(0), one.x(0))


class X_EscapedExtent(_Rules11):
    # g(&a); h(); g(&a): a escapes at the first call, a callee rewrites it at the second (callees write memory),
    # the third is given it again. The original forms a frame address at a + 16, ours at a + 8 (an unrelated local
    # of disjoint lifetime coloured into a's bytes, 0x710006deac): a's extent is 16 in the original's frame
    def function(self, formed, between=()):
        return cal.calls(cal.MOV_X21_LR, SUB_SP_32, MOV_X0_SP, None, 2, *between, MOV_X0_SP, None, formed, ADD_SP_32,
                         cal.MOV_LR_X21, cal.RET)

    def test_the_lift_rewrites_the_object_as_far_as_the_original(self):
        # (before: "call 2 ...: argument x0", bytes 8 to 15: the second call's values against the first's pattern)
        self.assertEqual(self.compare11(self.function(ADD_X1_SP_16), self.function(ADD_X1_SP_8), ovr=self.CLOBBER,
                                        guided=True), "")

    def test_a_store_of_ours_into_the_object_still_differs(self):
        d = self.compare11(self.function(ADD_X1_SP_16), self.function(ADD_X1_SP_8, [STR_X2_SP]), ovr=self.CLOBBER,
                           guided=True)
        self.assertIn("argument x0", d)

    def test_the_original_s_run_records_how_far_it_rewrote(self):
        with equiv_test.strict():
            m = self.run11(self.function(ADD_X1_SP_16), ovr=self.CLOBBER)
        self.assertEqual(m.call_log[1][3], {(1, 0): 16})


class S_SelfCall(_Rules11):
    # f(x) { v0 = <scratch>; f(x); }: the original leaves x2 in s0 before its recursion, ours x3; f takes x0 only
    def function(self, fmov):
        return [cal.MOV_X21_LR, fmov, bl_to(8, 0), cal.MOV_LR_X21, cal.RET]

    def setUp(self):
        super().setUp()
        self.saved_params = dict(equiv_test.PARAMS)
        equiv_test.PARAMS[cal.A] = frozenset({("x", 0)})

    def tearDown(self):
        equiv_test.PARAMS.clear()
        equiv_test.PARAMS.update(self.saved_params)
        super().tearDown()

    def test_a_register_the_function_takes_no_argument_in_is_not_compared(self):
        self.assertEqual(self.compare11(self.function(FMOV_S0_W2), self.function(FMOV_S0_W3), own=cal.A, as_lift=True),
                         "")

    def test_also_when_its_abi_facts_say_it_reads_the_register(self):
        # (the facts are a liveness over-approximation: 0x710010e470's say v0-v4 for a function of three pointers)
        facts = _Facts({0, 100})
        pcode_emu.RELAXED.clear()
        with equiv_test.strict(None, cal.A):
            a = run(self.function(FMOV_S0_W2), facts)
            b = run(self.function(FMOV_S0_W3), facts, as_lift=True)
            self.assertEqual(pcode_emu.compare(a, b, None), "")
        with equiv_test.strict():
            a = run(self.function(FMOV_S0_W2), facts)
            b = run(self.function(FMOV_S0_W3), facts, as_lift=True)
            self.assertIn("argument v0", pcode_emu.compare(a, b, None))

    def test_the_parameters_of_a_function_that_takes_a_reference(self):
        ll = ("define weak_odr void @_Z1fP1EKR1C(%struct.E*, %struct.E*, %struct.C* dereferenceable(4)) #0 {\n}\n"
              "@fn_7100000100 = alias void (), bitcast (void (%struct.E*, %struct.E*, %struct.C*)* @_Z1fP1EKR1C to "
              "void ()*)\n")
        want = frozenset({("x", 0), ("x", 1), ("x", 2)})
        self.assertEqual(equiv_test.ir_signature(ll, "fn_7100000100", equiv_test._IR_SKIP_PARAMS), (None, want))
        # (the proofs' parse is left as it was: the attribute is not skipped, the arguments unknown)
        self.assertEqual(equiv_test.ir_signature(ll, "fn_7100000100"), (None, None))

    def test_before_and_without_the_signature_it_was(self):
        self.assertIn("argument v0", self.compare11(self.function(FMOV_S0_W2), self.function(FMOV_S0_W3),
                                                    as_lift=True))
        equiv_test.PARAMS.pop(cal.A)
        self.assertIn("argument v0", self.compare11(self.function(FMOV_S0_W2), self.function(FMOV_S0_W3), own=cal.A,
                                                    as_lift=True))

    def test_an_argument_it_takes_still_differs(self):
        ours = [cal.MOV_X21_LR, cal.MOV_X0_X20, bl_to(8, 0), cal.MOV_LR_X21, cal.RET]
        self.assertIn("argument x0", self.compare11(self.function(FMOV_S0_W2), ours, own=cal.A, as_lift=True))

    def test_another_callee_is_left_as_it_was(self):
        # (the same scratch before a call elsewhere: every written vector register, as before)
        other = [cal.MOV_X21_LR, FMOV_S0_W3, cal.bl(8), cal.MOV_LR_X21, cal.RET]
        mine = [cal.MOV_X21_LR, FMOV_S0_W2, cal.bl(8), cal.MOV_LR_X21, cal.RET]
        self.assertIn("argument v0", self.compare11(mine, other, own=cal.A))


@unittest.skipIf(equiv_test is None, "pyelftools or capstone is not installed")
class E2_EmptyLiterals(unittest.TestCase):
    # the original points at two empty strings: the named one at +2 (the NUL after "ab"), a literal at +3
    BASE = 0x7100000000
    IMAGE = bytes(0x100) + b"ab\0\0"

    def test_a_literal_goes_to_the_place_no_name_of_ours_reaches(self):
        b = self.BASE
        refs = {b + 0x102, b + 0x103}
        self.assertEqual(equiv_test.original_place(b"\0", refs, self.IMAGE, b, claimed=lambda: {b + 0x102}), b + 0x103)
        # (before, and still with nothing claimed: the first)
        self.assertEqual(equiv_test.original_place(b"\0", refs, self.IMAGE, b), b + 0x102)
        self.assertEqual(equiv_test.original_place(b"\0", refs, self.IMAGE, b, claimed=lambda: set()), b + 0x102)

    def test_the_tail_of_a_literal_of_ours_first(self):
        # (the original's empty literal merged into "cd"'s terminator; the other place ends a table of bytes whose
        # end the original points at)
        b, image = self.BASE, bytes(0x100) + b"\x01\x02\0\x03cd\0"
        refs = {b + 0x102, b + 0x106}
        self.assertEqual(equiv_test.original_place(b"\0", refs, image, b, claimed=set, literals={b"cd\0", b"\0"}),
                         b + 0x106)   # ("cd" itself the tail of a longer string of the original's)
        self.assertEqual(equiv_test.original_place(b"\0", refs, image, b, claimed=set, literals={b"\0"}), b + 0x102)

    def test_all_claimed_the_first_and_one_place_is_not_asked_about(self):
        b = self.BASE
        refs = {b + 0x102, b + 0x103}
        self.assertEqual(equiv_test.original_place(b"\0", refs, self.IMAGE, b, claimed=lambda: set(refs)), b + 0x102)

        def never():
            raise AssertionError("asked")
        self.assertEqual(equiv_test.original_place(b"\0", {b + 0x103}, self.IMAGE, b, claimed=never), b + 0x103)


@unittest.skipIf(equiv_test is None, "pyelftools or capstone is not installed")
class ResultSize(unittest.TestCase):
    LL = ('%struct.P = type { i8, i32, [3 x i16] }\n'
          '%"class.n::Q" = type <{ i8, i32 }>\n'
          '%struct.O = type opaque\n'
          '%struct.R = type { %struct.P, double, i8* }\n'
          'define void @_Z1pv(%struct.P* noalias sret %0) #0 {\n}\n'
          'define void @_Z1qv(%"class.n::Q"* noalias nocapture sret %0, i32 %1) #0 {\n}\n'
          'define void @_Z1rv(%struct.R* noalias sret, i8* nocapture readnone) #0 {\n}\n'
          'define void @_Z1ov(%struct.O* noalias sret %0) #0 {\n}\n'
          'define i32 @_Z1iv(i32 %0) #0 {\n}\n'
          '@fn_7100000100 = alias void (), bitcast (void (%struct.R*, i8*)* @_Z1rv to void ()*)\n')

    def test_the_sret_pointee_s_size_with_padding(self):
        self.assertEqual(equiv_test.result_size(self.LL, "_Z1pv"), 16)   # 1, pad 3, 4, 6, pad 2
        self.assertEqual(equiv_test.result_size(self.LL, "_Z1qv"), 5)    # packed
        self.assertEqual(equiv_test.result_size(self.LL, "_Z1rv"), 32)
        self.assertEqual(equiv_test.result_size(self.LL, "fn_7100000100"), 32)

    def test_unknown_or_none(self):
        self.assertIsNone(equiv_test.result_size(self.LL, "_Z1ov"))
        self.assertIsNone(equiv_test.result_size(self.LL, "_Z1iv"))
        self.assertIsNone(equiv_test.result_size(self.LL, "_Z1nv"))


@unittest.skipIf(equiv_test is None, "pyelftools or capstone is not installed")
class F_ReadOnlyData(unittest.TestCase):
    BASE = 0x7100000000
    IMAGE = bytes(0x100) + b"ab\0\0" + "hi".encode("utf-32-le") + bytes(4) + (0xCE8CD9D5C167D2A1).to_bytes(8, "little")

    def test_a_string_of_any_width(self):
        blob = "hi".encode("utf-32-le") + bytes(4) + "x".encode("utf-32-le") + bytes(4)
        self.assertEqual(equiv_test.string_at(blob, 0, 4), "hi".encode("utf-32-le") + bytes(4))
        self.assertEqual(equiv_test.string_at(blob, 4, 4), "i".encode("utf-32-le") + bytes(4))   # a merged tail
        self.assertEqual(equiv_test.string_at(b"ab\0cd\0", 3), b"cd\0")
        self.assertEqual(equiv_test.string_at(b"ab", 0), b"ab")   # no terminator: to the end

    def test_the_place_the_original_points_at_first_then_aligned_anywhere(self):
        b, utf32 = self.BASE, "hi".encode("utf-32-le") + bytes(4)
        rodata = (b + 0x100, b + len(self.IMAGE))
        self.assertEqual(equiv_test.original_place(utf32, {b + 0x104}, self.IMAGE, b, rodata, 4), b + 0x104)
        self.assertEqual(equiv_test.original_place(utf32, set(), self.IMAGE, b, rodata, 4), b + 0x104)
        self.assertIsNone(equiv_test.original_place(utf32, set(), self.IMAGE, b, (b + 0x105, rodata[1]), 4))

    def test_other_read_only_data_only_where_the_original_points_at_it(self):
        b, word = self.BASE, (0xCE8CD9D5C167D2A1).to_bytes(8, "little")
        self.assertEqual(equiv_test.original_place(word, {b + 0x100, b + 0x110}, self.IMAGE, b), b + 0x110)
        self.assertIsNone(equiv_test.original_place(word, {b + 0x100}, self.IMAGE, b))   # (no search: a value)
        self.assertIsNone(equiv_test.original_place(word[:7] + b"\0", {b + 0x110}, self.IMAGE, b))
        self.assertIsNone(equiv_test.original_place(b"", {b + 0x110}, self.IMAGE, b))


@unittest.skipIf(equiv_test is None, "pyelftools or capstone is not installed")
class I_Overloads(unittest.TestCase):
    EXACT = {"_ZnwmRKSt9nothrow_t": 0x710123A090, "_Znwm": 0x7100083B60, "memcpy": 0x7101238E00}
    OVERLOADS = {"operator new": {"_Znwm", "_ZnwmRKSt9nothrow_t"}, "memcpy": {"memcpy"},
                 "nn::os::LockMutex": {"_ZN2nn2os9LockMutexEPNS0_9MutexTypeE"}}

    def by(self, mangled, bare):
        return equiv_test.by_symbol(mangled, bare, self.EXACT, self.OVERLOADS)

    def test_an_import_by_its_mangled_symbol(self):
        # (before: the nothrow operator new found by its bare name, the plain one's address)
        self.assertEqual(self.by("_ZnwmRKSt9nothrow_t", "operator new"), (0x710123A090, True))
        self.assertEqual(self.by("_Znwm", "operator new"), (0x7100083B60, True))

    def test_an_overload_the_table_does_not_hold_is_not_guessed(self):
        self.assertEqual(self.by("_ZnwmSt11align_val_t", "operator new"), (None, True))

    def test_a_name_without_overloads_is_left_to_the_bare_lookup(self):
        self.assertEqual(self.by("_ZN2nn2os9LockMutexEP8UnkMutex", "nn::os::LockMutex"), (None, False))
        self.assertEqual(self.by("fn_7100000100", "fn_7100000100"), (None, False))


@unittest.skipIf(equiv_test is None, "pyelftools or capstone is not installed")
class IrAliases(unittest.TestCase):
    LL = ("define linkonce_odr i32 @_ZNSt3__17__sort3IR3CmpP1EEEjT0_S5_S5_T_(%struct.E* %0, %struct.E* %1, "
          "%struct.E* %2, %struct.C* %3) #0 {\n}\n"
          "define weak_odr void @_ZN14libcxx_adapted6__sortIR3CmpP1EEEvT0_S5_T_(%struct.E* %0, %struct.E* %1, "
          "%struct.C* %2) #0 {\n}\n"
          "@fn_7100000100 = alias void (), bitcast (i32 (%struct.E*, %struct.E*, %struct.E*, %struct.C*)* "
          "@_ZNSt3__17__sort3IR3CmpP1EEEjT0_S5_S5_T_ to void ()*)\n"
          'module asm ".globl fn_7100000200"\n'
          'module asm ".set fn_7100000200, _ZN14libcxx_adapted6__sortIR3CmpP1EEEvT0_S5_T_"\n')

    def test_an_alias_through_a_bitcast_takes_its_target_s_signature(self):
        self.assertEqual(equiv_test.ir_signature(self.LL, "fn_7100000100"),
                         ("x32", frozenset({("x", 0), ("x", 1), ("x", 2), ("x", 3)})))

    def test_a_module_asm_set_takes_its_target_s_signature(self):
        self.assertEqual(equiv_test.ir_signature(self.LL, "fn_7100000200"),
                         (None, frozenset({("x", 0), ("x", 1), ("x", 2)})))

    def test_no_definition_no_signature(self):
        self.assertIsNone(equiv_test.ir_signature(self.LL, "fn_7100000300"))


FIXTURE = """
struct E { int v; };
template <class T> __attribute__((noinline)) unsigned Sort3(T* a, T* b) { return a->v < b->v; }
template <class T> __attribute__((noinline)) unsigned Sort4(T* a, T* b) { return Sort3(a, b) + Sort3(b, a); }
template unsigned Sort3<E>(E*, E*);
template unsigned Sort4<E>(E*, E*);
extern "C" void fn_7100000100() __attribute__((alias("_Z5Sort3I1EEjPT_S2_")));
asm(".globl fn_7100000200\\n.set fn_7100000200, _Z5Sort4I1EEjPT_S2_");
extern "C" const char* fn_7100000300(int i) {
    static const unsigned long s_table[2] = {0x1122334455667788ul, 0x99aabbccddeeff00ul};
    return (const char*)&s_table[i];
}
extern "C" const char g_unk_name[];
extern "C" const char* fn_7100000400() { return g_unk_name; }
"""


@unittest.skipUnless(equiv_test is not None and fetch_toolchains.clang_path(buildcfg.COMPILER).is_file(),
                     "needs the project compiler and pyelftools")
class ObjectLayout(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        d = Path(tempfile.mkdtemp())
        src, cls.obj = d / "layout.cpp", d / "layout.o"
        src.write_text(FIXTURE, encoding="utf-8")
        subprocess.run(buildcfg.cxx_command(src, cls.obj), check=True)
        cls.layout = equiv_test.object_layout(cls.obj, {})

    def test_an_instance_is_found_through_the_fn_alias_beside_it(self):
        # (before: "unresolved unsigned int Sort3<E>(E*, E*)" in the function that calls it)
        self.assertEqual(self.layout.fn_alias.get("_Z5Sort3I1EEjPT_S2_"), 0x7100000100)
        self.assertEqual(self.layout.fn_alias.get("_Z5Sort4I1EEjPT_S2_"), 0x7100000200)

    def test_read_only_data_ends_where_the_next_item_starts(self):
        name = next(n for n in self.layout.symbols if "s_table" in n)
        section, value, size = self.layout.symbols[name]
        self.assertEqual(size, 16)
        self.assertNotIn(section, self.layout.relocated)
        self.assertEqual(self.layout.next_start(section, value, value + size), value + size)   # nothing inside it

    def test_the_names_it_refers_to_and_does_not_define(self):
        self.assertIn("g_unk_name", self.layout.undefined)
        self.assertNotIn("fn_7100000400", self.layout.undefined)


if __name__ == "__main__":
    unittest.main()
