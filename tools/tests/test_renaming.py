"""tools/dread/renaming.py's proof on hand-assembled instruction words (no game data, no compiler)."""

import struct
import unittest

from tools.tests import _path  # noqa: F401

try:
    from dread import renaming
    import capstone  # noqa: F401
except ImportError:  # capstone missing
    renaming = None
try:
    import equiv_test
except ImportError:  # (its optional imports)
    equiv_test = None

STP_20_19 = 0xA9BE4FF4    # stp x20, x19, [sp, #-32]!
STP_21_19 = 0xA9BE4FF5    # stp x21, x19, [sp, #-32]!
STP_FP_LR = 0xA9017BFD    # stp x29, x30, [sp, #16]
ADD_FP = 0x910043FD       # add x29, sp, #16
MOV_X20_X0 = 0xAA0003F4   # mov x20, x0
MOV_X21_X0 = 0xAA0003F5   # mov x21, x0
LDR_X8_X20 = 0xF9400288   # ldr x8, [x20]
LDR_X8_X21 = 0xF94002A8   # ldr x8, [x21]
BL = 0x94004000           # bl +0x10000 (relocated; outside the function: a call into its own body is refused)
ADD_X0_X8 = 0x8B080000    # add x0, x0, x8
LDP_FP_LR = 0xA9417BFD    # ldp x29, x30, [sp, #16]
LDP_20_19 = 0xA8C24FF4    # ldp x20, x19, [sp], #32
LDP_21_19 = 0xA8C24FF5    # ldp x21, x19, [sp], #32
RET = 0xD65F03C0
LDR_W8 = 0xB9400008       # ldr w8, [x0]
LDR_W9 = 0xB9400009       # ldr w9, [x0]
ADD_W0_W8 = 0x11000500    # add w0, w8, #1
ADD_W0_W9 = 0x11000520    # add w0, w9, #1
CMP_W8 = 0x71000D1F       # cmp w8, #3
CMP_W9 = 0x71000D3F       # cmp w9, #3
BEQ_8 = 0x54000040        # b.eq +8
LDR_X8 = 0xF9400008       # ldr x8, [x0]
LDR_X9 = 0xF9400009       # ldr x9, [x0]
MOV_X1_X8 = 0xAA0803E1    # mov x1, x8
MOV_X1_X9 = 0xAA0903E1    # mov x1, x9
MOV_X0_X8 = 0xAA0803E0    # mov x0, x8
MOV_X0_X9 = 0xAA0903E0    # mov x0, x9
MOV_X8_X2 = 0xAA0203E8    # mov x8, x2
MOV_X9_X2 = 0xAA0203E9    # mov x9, x2
B = 0x14000000            # b (relocated: a tail call)
SUB_X0_X8_X1 = 0xCB010100  # sub x0, x8, x1
SUB_X0_X1_X8 = 0xCB080020  # sub x0, x1, x8
ADD_X8 = 0x8B010008       # add x8, x0, x1
ADD_X9 = 0x8B010009       # add x9, x0, x1
SUB_X0_X9_X1 = 0xCB010120  # sub x0, x9, x1
LDR_X0_X1 = 0xF9400020    # ldr x0, [x1]
LDR_X8_X1 = 0xF9400028    # ldr x8, [x1]
X0_ONLY = frozenset({("x", 0)})


def code(*words) -> bytes:
    return b"".join(struct.pack("<I", w) for w in words)


@unittest.skipIf(renaming is None, "capstone is not installed")
class Renaming(unittest.TestCase):
    def proved(self, a, b, **kw):
        ok, why = renaming.prove(code(*a), code(*b), **kw)
        return ok, why

    def test_a_scratch_register_renamed(self):
        ok, why = self.proved([LDR_W8, ADD_W0_W8, RET], [LDR_W9, ADD_W0_W9, RET])
        self.assertTrue(ok, why)

    def test_a_register_read_that_does_not_hold_the_value(self):
        ok, why = self.proved([LDR_W8, ADD_W0_W8, RET], [LDR_W9, ADD_W0_W8, RET])
        self.assertFalse(ok)
        self.assertIn("reads w8", why.replace("x8", "w8"))

    def test_another_order_is_no_renaming(self):
        ok, _ = self.proved([LDR_X8, ADD_X8, RET], [ADD_X8, LDR_X8, RET])
        self.assertFalse(ok)

    def test_operands_in_another_role(self):
        # x8 - x1 against x1 - x8: the same registers, read in other places
        ok, _ = self.proved([ADD_X8, SUB_X0_X8_X1, RET], [ADD_X8, SUB_X0_X1_X8, RET])
        self.assertFalse(ok)
        ok, why = self.proved([ADD_X8, SUB_X0_X8_X1, RET], [ADD_X9, SUB_X0_X9_X1, RET])
        self.assertTrue(ok, why)

    def test_a_callee_saved_register_renamed_across_a_call(self):
        # x20 in the original, x21 in ours: each saved in the prologue and restored before the return
        a = [STP_20_19, STP_FP_LR, ADD_FP, MOV_X20_X0, BL, LDR_X8_X20, ADD_X0_X8, LDP_FP_LR, LDP_20_19, RET]
        b = [STP_21_19, STP_FP_LR, ADD_FP, MOV_X21_X0, BL, LDR_X8_X21, ADD_X0_X8, LDP_FP_LR, LDP_21_19, RET]
        ok, why = self.proved(a, b, relocated={16})
        self.assertTrue(ok, why)
        # restored into the wrong register: x20 would come back holding the caller's x21
        b2 = b[:-2] + [LDP_FP_LR, LDP_20_19, RET]
        ok, _ = self.proved(a, b2, relocated={16})
        self.assertFalse(ok)

    def test_a_value_in_a_caller_saved_register_does_not_survive_a_call(self):
        ok, why = self.proved([MOV_X8_X2, BL, MOV_X0_X8, RET], [MOV_X9_X2, BL, MOV_X0_X9, RET], relocated={4},
                              call_args=lambda off: X0_ONLY)
        self.assertFalse(ok)
        self.assertIn("reads x8", why)

    def test_an_argument_register_must_hold_the_same_value(self):
        # (each call last, one that does not return: no frame record to restore the link register from)
        # x1 set from the renamed register: the same value in both
        ok, why = self.proved([LDR_X8, MOV_X1_X8, BL], [LDR_X9, MOV_X1_X9, BL], relocated={8},
                              call_args=lambda off: frozenset({("x", 0), ("x", 1)}))
        self.assertTrue(ok, why)
        # x8 is an argument register (the indirect result): a callee that may read it (no facts) sees what only
        # one version loaded
        ok, why = self.proved([LDR_X8, BL], [LDR_X9, BL], relocated={4})
        self.assertFalse(ok)
        self.assertIn("argument register x8", why)
        # one that reads only x0 does not
        ok, why = self.proved([LDR_X8, BL], [LDR_X9, BL], relocated={4}, call_args=lambda off: X0_ONLY)
        self.assertTrue(ok, why)
        # nor does the return after it read a link register the call left as it pleased
        ok, why = self.proved([LDR_X8, BL, RET], [LDR_X9, BL, RET], relocated={4}, call_args=lambda off: X0_ONLY)
        self.assertFalse(ok)

    def test_branches_and_joins(self):
        a = [LDR_W8, CMP_W8, BEQ_8, ADD_W0_W8, RET]
        b = [LDR_W9, CMP_W9, BEQ_8, ADD_W0_W9, RET]
        ok, why = self.proved(a, b)
        self.assertTrue(ok, why)

    def test_the_result_register(self):
        # x0 is the result: it must hold the same value at the return, unless the function returns nothing
        a, b = [LDR_X8, MOV_X0_X8, RET], [LDR_X9, MOV_X0_X9, RET]
        self.assertTrue(self.proved(a, b)[0])
        a, b = [LDR_X0_X1, RET], [LDR_X8_X1, RET]   # the loaded value left in x0, or in x8
        self.assertFalse(self.proved(a, b, results=[("x", 0)])[0])
        self.assertTrue(self.proved(a, b, results=[])[0])

    def test_a_tail_call(self):
        two = frozenset({("x", 0), ("x", 1)})
        ok, why = self.proved([LDR_X8, MOV_X1_X8, B], [LDR_X9, MOV_X1_X9, B], relocated={8},
                              call_args=lambda off: two)
        self.assertTrue(ok, why)
        ok, _ = self.proved([LDR_X8, B], [LDR_X9, B], relocated={4})
        self.assertFalse(ok)  # (x8 again: an argument the callee may read)

    def test_lengths_must_agree(self):
        self.assertFalse(self.proved([LDR_W8, RET], [LDR_W8, LDR_W8, RET])[0])


# The review of #830 (2026-12-01): pairs that differ in behaviour and were proved. Each must be refused now.
SVC = 0xD4000001              # svc #0
MOV_X0_X1 = 0xAA0103E0        # mov x0, x1
MOV_X0_X2 = 0xAA0203E0        # mov x0, x2
STP_19_LR_PRE = 0xA9BF7BF3    # stp x19, x30, [sp, #-16]!
STP_20_LR_PRE = 0xA9BF7BF4    # stp x20, x30, [sp, #-16]!
MOV_X0_SP = 0x910003E0        # mov x0, sp
LDP_19_LR_POST = 0xA8C17BF3   # ldp x19, x30, [sp], #16
LDP_20_LR_POST = 0xA8C17BF4   # ldp x20, x30, [sp], #16
STP_FP_LR_32 = 0xA9BE7BFD     # stp x29, x30, [sp, #-32]!
STR_X19_16 = 0xF9000BF3       # str x19, [sp, #16]
STR_X20_16 = 0xF9000BF4       # str x20, [sp, #16]
ADD_X0_SP_16 = 0x910043E0     # add x0, sp, #16
LDR_X19_16 = 0xF9400BF3       # ldr x19, [sp, #16]
LDR_X20_16 = 0xF9400BF4       # ldr x20, [sp, #16]
LDP_FP_LR_32 = 0xA8C27BFD     # ldp x29, x30, [sp], #32
MOV_V2_V0 = 0x4EA01C02        # mov v2.16b, v0.16b
MOV_V3_V0 = 0x4EA01C03        # mov v3.16b, v0.16b
ORR_V2_IMM = 0x4F001422       # orr v2.4s, #1
BIC_V2_IMM = 0x6F047402       # bic v2.4s, #0x80, lsl #24
MOV_V0_V2 = 0x4EA21C40        # mov v0.16b, v2.16b
STR_X19_PRE = 0xF81F0FF3      # str x19, [sp, #-16]!
STR_X20_PRE = 0xF81F0FF4      # str x20, [sp, #-16]!
LDR_LR_POST = 0xF84107FE      # ldr x30, [sp], #16
LDR_X2 = 0xF9400002           # ldr x2, [x0]
MOV_X1_X2 = 0xAA0203E1        # mov x1, x2
STP_FP_LR_16 = 0xA9BF7BFD     # stp x29, x30, [sp, #-16]!
MOV_FP_SP = 0x910003FD        # mov x29, sp
LDP_FP_LR_16 = 0xA8C17BFD     # ldp x29, x30, [sp], #16
V0_ONLY = [("v", 0)]


@unittest.skipIf(renaming is None, "capstone is not installed")
class ReviewOf830(unittest.TestCase):
    proved = Renaming.proved

    def test_a_system_call_is_no_proof(self):
        # (svc ended the walk as a trap: what followed it was never checked)
        ok, why = self.proved([SVC, MOV_X0_X1, RET], [SVC, MOV_X0_X2, RET])
        self.assertFalse(ok)
        self.assertIn("system call", why)
        self.assertFalse(self.proved([SVC, MOV_X0_X1, RET], [SVC, MOV_X0_X1, RET])[0])

    def test_vector_orr_and_bic_with_an_immediate_read_their_destination(self):
        for op in (ORR_V2_IMM, BIC_V2_IMM):
            with self.subTest(hex(op)):
                ok, why = self.proved([MOV_V2_V0, op, MOV_V0_V2, RET], [MOV_V3_V0, op, MOV_V0_V2, RET],
                                      results=V0_ONLY)
                self.assertFalse(ok)
                self.assertIn("reads v2", why)
                # (the control: v2 renamed to v3 throughout is still a renaming)
                ok, why = self.proved([MOV_V2_V0, op, MOV_V0_V2, RET], [MOV_V2_V0, op, MOV_V0_V2, RET],
                                      results=V0_ONLY)
                self.assertTrue(ok, why)

    def test_a_frame_address_escapes_while_a_save_differs(self):
        # the callee is passed sp: it may read the slot that holds the caller's x19 in one, x20 in the other
        ok, why = self.proved([STP_19_LR_PRE, MOV_X0_SP, BL, LDP_19_LR_POST, RET],
                              [STP_20_LR_PRE, MOV_X0_SP, BL, LDP_20_LR_POST, RET], relocated={8})
        self.assertFalse(ok)
        self.assertIn("escapes", why)
        a = [STP_FP_LR_32, STR_X19_16, ADD_X0_SP_16, BL, LDR_X19_16, LDP_FP_LR_32, RET]
        b = [STP_FP_LR_32, STR_X20_16, ADD_X0_SP_16, BL, LDR_X20_16, LDP_FP_LR_32, RET]
        ok, why = self.proved(a, b, relocated={12})
        self.assertFalse(ok)
        self.assertIn("escapes", why)  # (not the frame record's reload: ldp x29, x30 is two 8-byte slots)

    def test_the_frame_pointer_set_up_is_no_escape(self):
        # (control: a differing save and x29 pointed at the frame record, no address passed on)
        a = [STP_20_19, STP_FP_LR, ADD_FP, MOV_X20_X0, BL, LDR_X8_X20, ADD_X0_X8, LDP_FP_LR, LDP_20_19, RET]
        b = [STP_21_19, STP_FP_LR, ADD_FP, MOV_X21_X0, BL, LDR_X8_X21, ADD_X0_X8, LDP_FP_LR, LDP_21_19, RET]
        ok, why = self.proved(a, b, relocated={16})
        self.assertTrue(ok, why)
        # and a frame address passed on with no save differing is no differing slot reached
        ok, why = self.proved([STP_FP_LR_16, MOV_FP_SP, MOV_X0_SP, BL, LDP_FP_LR_16, RET],
                              [STP_FP_LR_16, MOV_FP_SP, MOV_X0_SP, BL, LDP_FP_LR_16, RET], relocated={12})
        self.assertTrue(ok, why)

    def test_a_tail_call_checks_the_link_register(self):
        ok, why = self.proved([STR_X19_PRE, LDR_LR_POST, B], [STR_X20_PRE, LDR_LR_POST, B], relocated={8},
                              call_args=lambda off: frozenset())
        self.assertFalse(ok)

    def test_argument_and_result_registers_of_the_original(self):
        # Our IR drops a parameter (x2) the callee reads, and declares void where the callers read x0: from the IR
        # alone both pairs are proved; with the original's facts (equiv_test.abi_registers) neither is.
        a, b = [LDR_X8, MOV_X1_X8, B], [LDR_X2, MOV_X1_X2, B]
        three = frozenset({("x", 0), ("x", 1), ("x", 2)})
        ir = frozenset({("x", 0), ("x", 1)})
        self.assertTrue(self.proved(a, b, relocated={8}, args=ir, call_args=lambda off: three)[0])
        if equiv_test is None:
            self.skipTest("equiv_test does not import here")
        results, args = equiv_test.abi_registers((None, ir), {0, 1, 2}, False)
        ok, why = self.proved(a, b, relocated={8}, args=args, results=results, call_args=lambda off: three)
        self.assertFalse(ok)
        self.assertIn("x2", why)
        a, b = [LDR_X0_X1, RET], [LDR_X8_X1, RET]
        self.assertTrue(self.proved(a, b, results=[])[0])
        for used, main in ((True, frozenset({0})), (None, frozenset())):
            results, args = equiv_test.abi_registers((None, frozenset({("x", 1)})), {1}, used, main)
            self.assertFalse(self.proved(a, b, results=results, args=args)[0], used)
        # (control: callers that read no result leave a void function's x0 alone)
        results, args = equiv_test.abi_registers((None, frozenset({("x", 1)})), {1}, False)
        self.assertTrue(self.proved(a, b, results=results, args=args)[0])

    def test_abi_registers(self):
        if equiv_test is None:
            self.skipTest("equiv_test does not import here")
        x, v = (lambda n: ("x", n)), (lambda n: ("v", n))
        self.assertEqual(equiv_test.abi_registers(("x32", frozenset({x(0)})), {0}, True, frozenset({0})),
                         ([x(0)], frozenset({x(0)})))
        self.assertEqual(equiv_test.abi_registers((None, frozenset({x(0)})), {0, 100}, None)[0], [x(0), v(0)])
        self.assertEqual(equiv_test.abi_registers((None, frozenset({x(0)})), None, False)[1], None)
        self.assertEqual(equiv_test.abi_registers((None, frozenset()), {1, 101}, True, frozenset({0}), ("x", 2)),
                         ([x(0), x(1)], frozenset({x(1), v(1)})))


# Every operand's role, as tools/dread/renaming.py reads it, against the architecture's (the review's scan of
# instruction forms): (word, instruction, registers written, registers read), x registers as numbers, v as vN.
# A register read and not checked, or written and not tracked, would let a renaming through that is none.
ROLES = [
    (0x9b020c20, "madd x0, x1, x2, x3", "0", "1 2 3"),
    (0x9b220c20, "smaddl x0, w1, w2, x3", "0", "1 2 3"),
    (0x9bc27c20, "umulh x0, x1, x2", "0", "1 2"),
    (0x1ac20820, "udiv w0, w1, w2", "0", "1 2"),
    (0x93c20c20, "extr x0, x1, x2, #3", "0", "1 2"),
    (0xd3431820, "ubfx x0, x1, #3, #4", "0", "1"),
    (0x937d0c20, "sbfiz x0, x1, #3, #4", "0", "1"),
    (0xb37d0c20, "bfi x0, x1, #3, #4", "0", "0 1"),
    (0x33031820, "bfxil w0, w1, #3, #4", "0", "0 1"),
    (0xf2a00020, "movk x0, #1, lsl #16", "0", "0"),
    (0x9a820420, "csinc x0, x1, x2, eq", "0", "1 2"),
    (0xda821420, "csneg x0, x1, x2, ne", "0", "1 2"),
    (0xba020020, "adcs x0, x1, x2", "0", "1 2"),
    (0xda0103e0, "ngc x0, x1", "0", "1"),
    (0xdac00020, "rbit x0, x1", "0", "1"),
    (0x5ac01020, "clz w0, w1", "0", "1"),
    (0x9ac25c20, "crc32cx w0, w1, x2", "0", "1 2"),
    (0xfa410000, "ccmp x0, x1, #0, eq", "", "0 1"),
    (0xea01001f, "tst x0, x1", "", "0 1"),
    (0x1f020c20, "fmadd s0, s1, s2, s3", "v0", "v1 v2 v3"),
    (0x1e380020, "fcvtzs w0, s1", "0", "v1"),
    (0x9e620020, "scvtf d0, x1", "v0", "1"),
    (0x9e660020, "fmov x0, d1", "0", "v1"),
    (0x9e670020, "fmov d0, x1", "v0", "1"),
    (0x9eaf0020, "fmov v0.d[1], x1", "v0", "v0 1"),
    (0x0e0c3c20, "umov w0, v1.s[1]", "0", "v1"),
    (0x4e062c20, "smov x0, v1.h[1]", "0", "v1"),
    (0x4e040c20, "dup v0.4s, w1", "v0", "1"),
    (0x4e140420, "dup v0.4s, v1.s[2]", "v0", "v1"),
    (0x6e0c0420, "mov v0.s[1], v1.s[0]", "v0", "v0 v1"),
    (0x4e181c20, "ins v0.d[1], x1", "v0", "v0 1"),
    (0x4eb1b820, "addv s0, v1.4s", "v0", "v1"),
    (0x0e205820, "cnt v0.8b, v1.8b", "v0", "v1"),
    (0x4e032020, "tbl v0.16b, {v1.16b, v2.16b}, v3.16b", "v0", "v1 v2 v3"),
    (0x4e031020, "tbx v0.16b, {v1.16b}, v3.16b", "v0", "v0 v1 v3"),
    (0x6e022020, "ext v0.16b, v1.16b, v2.16b, #4", "v0", "v1 v2"),
    (0x0e612820, "xtn v0.4h, v1.4s", "v0", "v1"),
    (0x4e612820, "xtn2 v0.8h, v1.4s", "v0", "v0 v1"),
    (0x4e616820, "fcvtn2 v0.4s, v1.2d", "v0", "v0 v1"),
    (0x4f10a420, "sshll2 v0.4s, v1.8h, #0", "v0", "v1"),
    (0x4e821820, "uzp1 v0.4s, v1.4s, v2.4s", "v0", "v1 v2"),
    (0x4e827820, "zip2 v0.4s, v1.4s, v2.4s", "v0", "v1 v2"),
    (0x4fa21020, "fmla v0.4s, v1.4s, v2.s[1]", "v0", "v0 v1 v2"),
    (0x4e22cc20, "fmla v0.4s, v1.4s, v2.4s", "v0", "v0 v1 v2"),
    (0x4ea29420, "mla v0.4s, v1.4s, v2.4s", "v0", "v0 v1 v2"),
    (0x6e621c20, "bsl v0.16b, v1.16b, v2.16b", "v0", "v0 v1 v2"),
    (0x6ea21c20, "bit v0.16b, v1.16b, v2.16b", "v0", "v0 v1 v2"),
    (0x7e30d820, "faddp s0, v1.2s", "v0", "v1"),
    (0x6e30c820, "fmaxnmv s0, v1.4s", "v0", "v1"),
    (0x6f3d0420, "ushr v0.4s, v1.4s, #3", "v0", "v1"),
    (0x6f3d1420, "usra v0.4s, v1.4s, #3", "v0", "v0 v1"),
    (0x6f435420, "sli v0.2d, v1.2d, #3", "v0", "v0 v1"),
    (0x6f00e400, "movi v0.2d, #0", "v0", ""),
    (0x4f001420, "orr v0.4s, #1", "v0", "v0"),
    (0x6f001420, "bic v0.4s, #1", "v0", "v0"),
    (0x6f000420, "mvni v0.4s, #1", "v0", ""),
    (0x4f03f600, "fmov v0.4s, #1.0", "v0", ""),
    (0x4ea21c20, "orr v0.16b, v1.16b, v2.16b", "v0", "v1 v2"),
    (0x32000020, "orr w0, w1, #1", "0", "1"),
    (0x4c40a840, "ld1 {v0.4s, v1.4s}, [x2]", "v0 v1", "2"),
    (0x0d409040, "ld1 {v0.s}[1], [x2]", "v0", "v0 2"),
    (0x4d40c840, "ld1r {v0.4s}, [x2]", "v0", "2"),
    (0x4cdf8840, "ld2 {v0.4s, v1.4s}, [x2], #32", "v0 v1 2", "2"),
    (0x4c00a840, "st1 {v0.4s, v1.4s}, [x2]", "", "v0 v1 2"),
    (0x0d009040, "st1 {v0.s}[1], [x2]", "", "v0 2"),
    (0x4c838840, "st2 {v0.4s, v1.4s}, [x2], x3", "2", "v0 v1 2 3"),
    (0xa8400440, "ldnp x0, x1, [x2]", "0 1", "2"),
    (0xa8000440, "stnp x0, x1, [x2]", "", "0 1 2"),
    (0x69c10440, "ldpsw x0, x1, [x2, #8]!", "0 1 2", "2"),
    (0x3ce27820, "ldr q0, [x1, x2, lsl #4]", "v0", "1 2"),
    (0x3ca2d820, "str q0, [x1, w2, sxtw #4]", "", "v0 1 2"),
    (0x88dffc20, "ldar w0, [x1]", "0", "1"),
    (0xc89ffc20, "stlr x0, [x1]", "", "0 1"),
    (0xc87f8440, "ldaxp x0, x1, [x2]", "0 1", "2"),
    (0xc8238440, "stlxp w3, x0, x1, [x2]", "3", "0 1 2"),
    (0xc8037c40, "stxr w3, x0, [x2]", "3", "0 2"),
    (0x48207c82, "casp x0, x1, x2, x3, [x4]", "0 1", "0 1 2 3 4"),
    (0x88e0fc41, "casal w0, w1, [x2]", "0", "0 1 2"),
    (0xf8e08041, "swpal x0, x1, [x2]", "1", "0 2"),
    (0xb8e00041, "ldaddal w0, w1, [x2]", "1", "0 2"),
    (0xf8201041, "ldclr x0, x1, [x2]", "1", "0 2"),
    (0xb820305f, "stset w0, [x2]", "", "0 2"),
    (0xf9800020, "prfm pldl1keep, [x1]", "", "1"),
    (0xd53bd040, "mrs x0, tpidr_el0", "0", ""),
    (0xd51bd040, "msr tpidr_el0, x0", "", "0"),
    (0xd51b4200, "msr nzcv, x0", "", "0"),
    (0xd53b4200, "mrs x0, nzcv", "0", ""),
    (0xd5087520, "sys #0, c7, c5, #1, x0", "", "0"),
    (0xd50b7e20, "dc civac, x0", "", "0"),
    (0xd61f0020, "br x1", "", "1"),
    (0xd65f0020, "ret x1", "", "1"),
    (0xb4000001, "cbz x1, .", "", "1"),
    (0x37180001, "tbnz w1, #3, .", "", "1"),
    (0x10000000, "adr x0, .", "0", ""),
    (0xf8408c20, "ldr x0, [x1, #8]!", "0 1", "1"),
    (0xf8008420, "str x0, [x1], #8", "1", "0 1"),
    (0xa9400821, "ldp x1, x2, [x1]", "1 2", "1"),
    (0xd3407c20, "uxtw x0, w1", "0", "1"),
    (0x13003c20, "sxth w0, w1", "0", "1"),
    (0xcb0103e0, "neg x0, x1", "0", "1"),
    (0xaa2103e0, "mvn x0, x1", "0", "1"),
    (0x1a9f17e0, "cset w0, eq", "0", ""),
    (0xda9f03e0, "csetm x0, ne", "0", ""),
    (0x9a81a420, "cinc x0, x1, lt", "0", "1"),
    (0x1e620c20, "fcsel d0, d1, d2, eq", "v0", "v1 v2"),
    (0x7ea2d420, "fabd s0, s1, s2", "v0", "v1 v2"),
    (0x5ea1d820, "frecpe s0, s1", "v0", "v1"),
    (0x1e61c020, "fsqrt d0, d1", "v0", "v1"),
    (0x1e624020, "fcvt s0, d1", "v0", "v1"),
    (0x1e202008, "fcmp s0, #0.0", "", "v0"),
    (0x1e210400, "fccmp s0, s1, #0, eq", "", "v0 v1"),
    (0x6e828420, "sqrdmlah v0.4s, v1.4s, v2.4s", "v0", "v0 v1 v2"),
    (0x4e602820, "saddlp v0.4s, v1.8h", "v0", "v1"),
    (0x4e606820, "sadalp v0.4s, v1.8h", "v0", "v0 v1"),
]


# A form of every mnemonic in tools/dread/renaming.py's PURE, the table of register operations both proofs
# understand (review of #846: an unknown instruction is no proof): (word, instruction, registers written,
# registers read, flags: r read, w written).
PURE_FORMS = [
    (0x8b020020, "add x0, x1, x2", "0", "1 2", ""),
    (0xab020020, "adds x0, x1, x2", "0", "1 2", "w"),
    (0xcb020020, "sub x0, x1, x2", "0", "1 2", ""),
    (0xf1000420, "subs x0, x1, #1", "0", "1", "w"),
    (0xcb0103e0, "neg x0, x1", "0", "1", ""),
    (0x8a020020, "and x0, x1, x2", "0", "1 2", ""),
    (0x72001c20, "ands w0, w1, #0xff", "0", "1", "w"),
    (0xaa020c20, "orr x0, x1, x2, lsl #3", "0", "1 2", ""),
    (0x4a020020, "eor w0, w1, w2", "0", "1 2", ""),
    (0x8a220020, "bic x0, x1, x2", "0", "1 2", ""),
    (0x2a2103e0, "mvn w0, w1", "0", "1", ""),
    (0xaa0103e0, "mov x0, x1", "0", "1", ""),
    (0x52824680, "mov w0, #0x1234", "0", "", ""),
    (0xf2a00020, "movk x0, #1, lsl #16", "0", "0", ""),
    (0xd37df020, "lsl x0, x1, #3", "0", "1", ""),
    (0x9ac22020, "lsl x0, x1, x2", "0", "1 2", ""),
    (0x53037c20, "lsr w0, w1, #3", "0", "1", ""),
    (0x9343fc20, "asr x0, x1, #3", "0", "1", ""),
    (0x93407c20, "sxtw x0, w1", "0", "1", ""),
    (0x13003c20, "sxth w0, w1", "0", "1", ""),
    (0x93401c20, "sxtb x0, w1", "0", "1", ""),
    (0x53003c20, "uxth w0, w1", "0", "1", ""),
    (0x53001c20, "uxtb w0, w1", "0", "1", ""),
    (0xd3431820, "ubfx x0, x1, #3, #4", "0", "1", ""),
    (0x13031820, "sbfx w0, w1, #3, #4", "0", "1", ""),
    (0xd37d0c20, "ubfiz x0, x1, #3, #4", "0", "1", ""),
    (0x937d0c20, "sbfiz x0, x1, #3, #4", "0", "1", ""),
    (0xb37d0c20, "bfi x0, x1, #3, #4", "0", "0 1", ""),
    (0x9b027c20, "mul x0, x1, x2", "0", "1 2", ""),
    (0x9b020c20, "madd x0, x1, x2, x3", "0", "1 2 3", ""),
    (0x9b028c20, "msub x0, x1, x2, x3", "0", "1 2 3", ""),
    (0x9b220c20, "smaddl x0, w1, w2, x3", "0", "1 2 3", ""),
    (0x9ba20c20, "umaddl x0, w1, w2, x3", "0", "1 2 3", ""),
    (0x9b227c20, "smull x0, w1, w2", "0", "1 2", ""),
    (0x9ba27c20, "umull x0, w1, w2", "0", "1 2", ""),
    (0x9b427c20, "smulh x0, x1, x2", "0", "1 2", ""),
    (0x9bc27c20, "umulh x0, x1, x2", "0", "1 2", ""),
    (0x1ac20c20, "sdiv w0, w1, w2", "0", "1 2", ""),
    (0x9ac20820, "udiv x0, x1, x2", "0", "1 2", ""),
    (0x9a820020, "csel x0, x1, x2, eq", "0", "1 2", "r"),
    (0x1a9f07e0, "cset w0, ne", "0", "", "r"),
    (0x9a82b420, "csinc x0, x1, x2, lt", "0", "1 2", "r"),
    (0x1a81d420, "cinc w0, w1, gt", "0", "1", "r"),
    (0xda815420, "cneg x0, x1, mi", "0", "1", "r"),
    (0xeb01001f, "cmp x0, x1", "", "0 1", "w"),
    (0x3100041f, "cmn w0, #1", "", "0", "w"),
    (0xf27d001f, "tst x0, #8", "", "0", "w"),
    (0xfa411004, "ccmp x0, x1, #4, ne", "", "0 1", "rw"),
    (0x3a430800, "ccmn w0, #3, #0, eq", "", "0", "rw"),
    (0x10000000, "adr x0, .", "0", "", ""),
    (0x90000000, "adrp x0, .", "0", "", ""),
    (0x4ea28420, "add v0.4s, v1.4s, v2.4s", "v0", "v1 v2", ""),
    (0x4e221c20, "and v0.16b, v1.16b, v2.16b", "v0", "v1 v2", ""),
    (0x4fa28020, "mul v0.4s, v1.4s, v2.s[1]", "v0", "v1 v2", ""),
    (0x4ea11c20, "mov v0.16b, v1.16b", "v0", "v1", ""),
    (0x4e0c1c20, "mov v0.s[1], w1", "v0", "v0 1", ""),
    (0x1e222820, "fadd s0, s1, s2", "v0", "v1 v2", ""),
    (0x1e623820, "fsub d0, d1, d2", "v0", "v1 v2", ""),
    (0x1e220820, "fmul s0, s1, s2", "v0", "v1 v2", ""),
    (0x1e621820, "fdiv d0, d1, d2", "v0", "v1 v2", ""),
    (0x1e228820, "fnmul s0, s1, s2", "v0", "v1 v2", ""),
    (0x7ea2d420, "fabd s0, s1, s2", "v0", "v1 v2", ""),
    (0x1e60c020, "fabs d0, d1", "v0", "v1", ""),
    (0x1e214020, "fneg s0, s1", "v0", "v1", ""),
    (0x1e61c020, "fsqrt d0, d1", "v0", "v1", ""),
    (0x1e224820, "fmax s0, s1, s2", "v0", "v1 v2", ""),
    (0x1e625820, "fmin d0, d1, d2", "v0", "v1 v2", ""),
    (0x1e226820, "fmaxnm s0, s1, s2", "v0", "v1 v2", ""),
    (0x1e227820, "fminnm s0, s1, s2", "v0", "v1 v2", ""),
    (0x1f020c20, "fmadd s0, s1, s2, s3", "v0", "v1 v2 v3", ""),
    (0x1f428c20, "fmsub d0, d1, d2, d3", "v0", "v1 v2 v3", ""),
    (0x1f220c20, "fnmadd s0, s1, s2, s3", "v0", "v1 v2 v3", ""),
    (0x1f628c20, "fnmsub d0, d1, d2, d3", "v0", "v1 v2 v3", ""),
    (0x1e212000, "fcmp s0, s1", "", "v0 v1", "w"),
    (0x1e602018, "fcmpe d0, #0.0", "", "v0", "w"),
    (0x1e210400, "fccmp s0, s1, #0, eq", "", "v0 v1", "rw"),
    (0x1e61b418, "fccmpe d0, d1, #8, lt", "", "v0 v1", "rw"),
    (0x1e22cc20, "fcsel s0, s1, s2, gt", "v0", "v1 v2", "r"),
    (0x1e204020, "fmov s0, s1", "v0", "v1", ""),
    (0x1e260020, "fmov w0, s1", "0", "v1", ""),
    (0x1e6e1000, "fmov d0, #1.0", "v0", "", ""),
    (0x1e22c020, "fcvt d0, s1", "v0", "v1", ""),
    (0x1e780020, "fcvtzs w0, d1", "0", "v1", ""),
    (0x9e390020, "fcvtzu x0, s1", "0", "v1", ""),
    (0x1e240020, "fcvtas w0, s1", "0", "v1", ""),
    (0x9e700020, "fcvtms x0, d1", "0", "v1", ""),
    (0x1e310020, "fcvtmu w0, s1", "0", "v1", ""),
    (0x1e220020, "scvtf s0, w1", "v0", "1", ""),
    (0x9e630020, "ucvtf d0, x1", "v0", "1", ""),
    (0x1e264020, "frinta s0, s1", "v0", "v1", ""),
    (0x1e654020, "frintm d0, d1", "v0", "v1", ""),
    (0x1e24c020, "frintp s0, s1", "v0", "v1", ""),
    (0x0f10a420, "sshll v0.4s, v1.4h, #0", "v0", "v1", ""),
]


@unittest.skipIf(renaming is None, "capstone is not installed")
class PureForms(unittest.TestCase):
    def test_every_mnemonic_of_the_table_has_a_form(self):
        import capstone
        cs = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
        seen = {next(cs.disasm(code(w), 0)).mnemonic for w, *_ in PURE_FORMS}
        self.assertEqual(seen, set(renaming.PURE))

    def test_roles(self):
        import capstone
        cs = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
        cs.detail = True
        reg = (lambda t: ("v", int(t[1:])) if t.startswith("v") else ("x", int(t)))
        for word, text, writes, reads, _ in PURE_FORMS:
            with self.subTest(text):
                i = next(cs.disasm(code(word), 0))
                self.assertTrue(renaming.understood(i.mnemonic, i.op_str))
                ins = renaming._Insn(cs, i, i, False)
                self.assertLessEqual({reg(t) for t in reads.split()}, {a for a, _ in ins.uses}, "a read not checked")
                self.assertLessEqual({reg(t) for t in writes.split()}, {a for a, _ in ins.defs}, "a write not tracked")


# The review of #846 (2026-12-01): what the walk shared with the symbolic proof, and its own holes.
REC = [0xa9bf7bfd, 0xd1000400, 0x97fffffe, 0xa8c17bfd, RET]   # frame; sub x0, x0, #1; bl <entry>; ret


@unittest.skipIf(renaming is None, "capstone is not installed")
class ReviewOf846(unittest.TestCase):
    proved = Renaming.proved

    def test_a_reference_into_the_function_s_own_body(self):
        x0 = [("x", 0)]
        # bl to +0x10, where the two differ by a register: the code there was never walked
        a = [0xaa1e03f5, 0x94000003, 0xaa1503fe, RET, MOV_X0_X1, RET]
        b = [0xaa1e03f5, 0x94000003, 0xaa1503fe, RET, MOV_X0_X2, RET]
        ok, why = self.proved(a, b, results=x0)
        self.assertFalse(ok)
        self.assertIn("self-reference", why)
        # adr of +0xc, then a load from it: the word read differs
        a = [0x10000068, 0xb9400100, RET, MOV_X0_X1, RET]
        b = [0x10000068, 0xb9400100, RET, MOV_X0_X2, RET]
        ok, why = self.proved(a, b, results=x0)
        self.assertFalse(ok)
        self.assertIn("self-reference", why)
        # adrp of the page the function lies on, at its address
        ok, why = self.proved([0x90000008, 0xf9400100, RET], [0x90000008, 0xf9400100, RET], base=0x7100001000)
        self.assertFalse(ok)
        self.assertIn("self-reference", why)
        # (control: a recursive call to the entry)
        ok, why = self.proved(REC, REC, results=x0, base=0x7100001000)
        self.assertTrue(ok, why)

    def test_a_register_post_index_on_sp(self):
        # stp x19 / x20 (a differing save); sub sp, sp, #128; ld1 {v0.16b}, [sp], x2; add sp, sp, #128; ldp from
        # the save: sp is no longer where the walk thought, so the restore reads another slot
        a = [0xa9bf7bf3, 0xd10203ff, 0x4cc273e0, 0x910203ff, 0xa8c17bf3, RET]
        b = [0xa9bf7bf4, 0xd10203ff, 0x4cc273e0, 0x910203ff, 0xa8c17bf4, RET]
        ok, why = self.proved(a, b, results=[])
        self.assertFalse(ok)
        self.assertIn("unknown offset", why)
        # (control: a post-index by an immediate keeps sp known: ld1 [sp], #16; add sp, sp, #112)
        a2 = [0xa9bf7bf3, 0xd10203ff, 0x4cdf73e0, 0x9101c3ff, 0xa8c17bf3, RET]
        b2 = [0xa9bf7bf4, 0xd10203ff, 0x4cdf73e0, 0x9101c3ff, 0xa8c17bf4, RET]
        ok, why = self.proved(a2, b2, results=[])
        self.assertTrue(ok, why)

    def test_a_save_on_one_path_only(self):
        # sub sp, sp, #16; cbz x0, 1f; str x19 / x20, [sp]; 1: ldr x19 / x20, [sp]: on the path that skips the
        # store the load gives back no entry value, and the two clobber different callee-saved registers
        a = [0xd10043ff, 0xb4000040, 0xf90003f3, 0xf94003f3, 0x910043ff, RET]
        b = [0xd10043ff, 0xb4000040, 0xf90003f4, 0xf94003f4, 0x910043ff, RET]
        ok, why = self.proved(a, b, results=[])
        self.assertFalse(ok)
        self.assertIn("differing save", why)

    def test_an_instruction_not_in_the_tables(self):
        ok, why = self.proved([0xdac00028, 0xaa0803e0, RET], [0xdac00029, 0xaa0903e0, RET])   # rbit x8 / x9
        self.assertFalse(ok)
        self.assertIn("does not model", why)


@unittest.skipIf(renaming is None, "capstone is not installed")
class Round5(unittest.TestCase):
    """The review of #846, round 5 (2026-12-01)."""
    proved = Renaming.proved

    def test_an_address_formed_from_adr_or_adrp_moved_into_the_body(self):
        x0 = [("x", 0)]
        nop = 0xd503201f
        for name, words, base in (
                # adr x8, <end>; sub x8, x8, #8; ldr w0, [x8]
                ("adr to the end, sub back", [0x100000c8, 0xd1002108, 0xb9400100, RET], 0x1000),
                # adr x8, .-8; ldr w0, [x8, #24]
                ("adr before the start, an offset into the body", [0x10ffffc8, 0xb9401900, RET, nop], 0x1000),
                # adrp x8, <two pages before>; add x8, x8, #2, lsl #12; ldr w0, [x8, #16]
                ("adrp of an earlier page, add lsl 12", [0xd0ffffe8, 0x91400908, 0xb9401100, RET], 0x2000)):
            with self.subTest(name):
                # the last two words, never walked, differ: the word read is not the same in both
                ok, why = self.proved(words + [MOV_X0_X1, RET], words + [MOV_X0_X2, RET], results=x0, base=base)
                self.assertFalse(ok)
                self.assertIn("self-reference", why)
        # adr x8, .-0x40; ldr x0, [x8, x1, lsl #3]: an index added to an address near the body
        ok, why = self.proved([0x10fffe08, 0xf8617900, RET], [0x10fffe08, 0xf8617900, RET], results=x0,
                              base=0x1000)
        self.assertFalse(ok)
        self.assertIn("self-reference", why)
        # (controls: the address of the function before this one passed to a tail call; adrp of a far page, an
        # add and an indexed load. Stored, the address before this one is refused since round 6: Round6)
        for words, base in (([0x10fffe08, 0xaa0803e0, 0x14004000], 0x1000),
                            ([0x90001008, 0x91004108, 0xf8617900, RET], 0x7100100000)):
            ok, why = self.proved(words, words, results=x0, base=base)
            self.assertTrue(ok, why)

    def test_a_structure_post_index_moves_the_base(self):
        # capstone reports the amount of some structure forms' post-index only in their text: the base (sp too,
        # for the frame's slots) moves by the register list's size
        import capstone
        cs = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
        cs.detail = True
        # st1 {v0.16b}, [sp], #16; st2 {v0.4s, v1.4s}, [x0], #32; st4 (four .4s), [x0], #64;
        # ld2 {v0.s, v1.s}[1], [x0], #8; ld1r {v0.4s}, [x0], #4
        for word, amount in ((0x4c9f73e0, 16), (0x4c9f8800, 32), (0x4c9f0800, 64), (0x0dff9000, 8),
                             (0x4ddfc800, 4)):
            with self.subTest(hex(word)):
                i = next(cs.disasm(code(word), 0))
                ins = renaming._Insn(cs, i, i, False)
                self.assertEqual((ins.post, ins.post_reg), (amount, False))
        # the walk refuses the round's structure pairs on its own (they are no renaming)
        a = [0xaa0003e9, 0x4c9f8800, 0xf9000001, 0xf9001122, RET]
        b = [0xaa0003e9, 0x4c9f8800, 0xf9001122, 0xf9000001, RET]
        self.assertFalse(self.proved(a, b, results=[("x", 0)])[0])


@unittest.skipIf(renaming is None, "capstone is not installed")
class Round6(unittest.TestCase):
    """The review of #851, round 6 (2026-12-01): a constant near the body that leaves the registers is no longer
    followed (loaded back from memory, or received by the entry from a call of itself), so it is refused there.
    The cases are tools/tests/test_symbolic.py's (both proofs share self_references)."""
    proved = Renaming.proved

    def test_a_near_constant_leaving_the_registers(self):
        from tools.tests.test_symbolic import ROUND_6_NEAR, TAIL_A, TAIL_B
        x0 = [("x", 0)]
        # each store, exclusive or atomic form that writes x8 (adr x8, .-8) to [x1], then ldr x9, [x1];
        # ldr w0, [x9, #28]: stnp x8, x8; stlr; stxr w3, x8; swp x8, x3; cas x3, x8; stadd x8; ldadd x8, x3
        stores = [("stnp", 0xa8002028), ("stlr", 0xc89ffc28), ("stxr", 0xc8037c28), ("swp", 0xf8288023),
                  ("cas", 0xc8a37c28), ("stadd", 0xf828003f), ("ldadd", 0xf8280023)]
        cases = ROUND_6_NEAR + [(f"the constant written by {m}", [0x10ffffc8, w, 0xf9400029, 0xb9401d20, RET])
                                for m, w in stores]
        for name, words in cases:
            with self.subTest(name):
                ok, why = self.proved(words + TAIL_A, words + TAIL_B, results=x0, base=0x7100100000)
                self.assertFalse(ok)
                self.assertIn("self-reference", why)

    def test_a_far_constant_spilled_is_proved(self):
        from tools.tests.test_symbolic import ROUND_6_FAR, TAIL_A, TAIL_B
        for name, words in ROUND_6_FAR:
            with self.subTest(name):
                ok, why = self.proved(words + TAIL_A, words + TAIL_B, results=[("x", 0)], base=0x7100100000)
                self.assertTrue(ok, why)


class InteriorPointers(unittest.TestCase):
    """What both proofs assume and do not check function by function: no pointer held in data points into a
    function's body other than at its entry (a landing pad or a pointer called through would enter code neither
    proof walked). The main module is position-independent, so every pointer in its data has a dynamic
    relocation; each one's target is checked against every function's [entry, end). Run on the user's own dump
    when it is present (orig/ and build/recon/, both untracked); it reports counts only."""

    def test_no_pointer_in_data_points_into_a_function_s_body(self):
        import bisect
        try:
            import asmdiff
            original = asmdiff.Original("2.1.0")
        except (ImportError, OSError):
            self.skipTest("no 2.1.0 dump (orig/2.1.0) or no recon (build/recon/2.1.0)")
        starts = sorted(original.sizes)
        pointers = inside = 0
        for off in original.img.relocs:
            target, _ = original.got_slot(asmdiff.BASE + off)
            if target is None:
                continue
            pointers += 1
            k = bisect.bisect_right(starts, target) - 1
            if k >= 0 and starts[k] < target < starts[k] + original.sizes[starts[k]]:
                inside += 1
        self.assertGreater(pointers, 100000, "too few pointers found: the scan reads the wrong thing")
        self.assertEqual(inside, 0, f"{inside} of {pointers} pointers in data point into a function's body")

    def test_no_direct_branch_enters_another_function_s_body(self):
        """The same for code: no b, bl, b.cond, cbz/cbnz or tbz/tbnz of one function targets another function's
        body other than at its entry (the word decoded by its fields, no disassembler)."""
        import bisect
        try:
            import asmdiff
            original = asmdiff.Original("2.1.0")
        except (ImportError, OSError):
            self.skipTest("no 2.1.0 dump (orig/2.1.0) or no recon (build/recon/2.1.0)")
        starts = sorted(original.sizes)

        def sext(v: int, bits: int) -> int:
            return v - (1 << bits) if v >> (bits - 1) else v
        branches = inside = 0
        for a in starts:
            code = original.function(a)
            end = a + len(code)
            for k in range(0, len(code) - 3, 4):
                w = int.from_bytes(code[k:k + 4], "little")
                if w & 0x7C000000 == 0x14000000:                          # b, bl
                    d = sext(w & 0x3FFFFFF, 26)
                elif w & 0xFF000010 == 0x54000000 or w & 0x7E000000 == 0x34000000:   # b.cond; cbz, cbnz
                    d = sext((w >> 5) & 0x7FFFF, 19)
                elif w & 0x7E000000 == 0x36000000:                          # tbz, tbnz
                    d = sext((w >> 5) & 0x3FFF, 14)
                else:
                    continue
                branches += 1
                t = a + k + 4 * d
                if a <= t < end:
                    continue
                j = bisect.bisect_right(starts, t) - 1
                if j >= 0 and starts[j] < t < starts[j] + original.sizes[starts[j]]:
                    inside += 1
        self.assertGreater(branches, 500000, "too few branches found: the scan reads the wrong thing")
        self.assertEqual(inside, 0, f"{inside} of {branches} direct branches enter another function's body")


@unittest.skipIf(renaming is None, "capstone is not installed")
class OperandRoles(unittest.TestCase):
    def test_every_read_is_checked_and_every_write_tracked(self):
        import capstone
        cs = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
        cs.detail = True
        reg = (lambda t: ("v", int(t[1:])) if t.startswith("v") else ("x", int(t)))
        for word, text, writes, reads in ROLES:
            with self.subTest(text):
                i = next(cs.disasm(code(word), 0))
                try:
                    ins = renaming._Insn(cs, i, i, False)
                except renaming.NoProof:
                    continue  # (refused: no proof is made through it, which is sound)
                self.assertLessEqual({reg(t) for t in reads.split()}, {a for a, _ in ins.uses}, "a read not checked")
                self.assertLessEqual({reg(t) for t in writes.split()}, {a for a, _ in ins.defs}, "a write not tracked")


if __name__ == "__main__":
    unittest.main()
