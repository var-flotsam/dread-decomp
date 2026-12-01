"""tools/dread/renaming.py's proof on hand-assembled instruction words (no game data, no compiler)."""

import struct
import unittest

from tools.tests import _path  # noqa: F401

try:
    from dread import renaming
    import capstone  # noqa: F401
except ImportError:  # capstone missing
    renaming = None

STP_20_19 = 0xA9BE4FF4    # stp x20, x19, [sp, #-32]!
STP_21_19 = 0xA9BE4FF5    # stp x21, x19, [sp, #-32]!
STP_FP_LR = 0xA9017BFD    # stp x29, x30, [sp, #16]
ADD_FP = 0x910043FD       # add x29, sp, #16
MOV_X20_X0 = 0xAA0003F4   # mov x20, x0
MOV_X21_X0 = 0xAA0003F5   # mov x21, x0
LDR_X8_X20 = 0xF9400288   # ldr x8, [x20]
LDR_X8_X21 = 0xF94002A8   # ldr x8, [x21]
BL = 0x94000000           # bl (relocated)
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


if __name__ == "__main__":
    unittest.main()
