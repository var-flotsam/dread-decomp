"""tools/branch_proof.py: proofs that one way of a branch is never taken, on hand-assembled functions (no game data),
and how tools/equiv_test.py counts a recorded one toward coverage."""
import tempfile
import unittest
from pathlib import Path

from tools.tests import _path  # noqa: F401
import branch_proof as bp
import equiv_test

A = 0x7100001000


def words(*ws):
    return b"".join(w.to_bytes(4, "little") for w in ws)


# Each function is its assembly (llvm-mc -triple=aarch64), offsets from A on the left.
CBZ_TWICE = words(0xb4000060, 0xb4000060, 0x52800020, 0xd65f03c0, 0x52800040, 0xd65f03c0)
# 0 cbz x0, 0xc; 4 cbz x0, 0x10; 8 mov w0, #1; c ret; 10 mov w0, #2; 14 ret
KEPT_ACROSS_CALL = words(0xaa0003f3, 0xb4000073, 0x94000040, 0xb4000053, 0xd65f03c0, 0xd65f03c0)
# 0 mov x19, x0; 4 cbz x19, 0x10; 8 bl; c cbz x19, 0x14; 10 ret; 14 ret
CALL_WRITES_X0 = words(0xb4000060, 0x94000040, 0xb4000040, 0xd65f03c0, 0xd65f03c0)
# 0 cbz x0, 0xc; 4 bl; 8 cbz x0, 0x10; c ret; 10 ret
SYSCALL = words(0xaa0003f3, 0xb4000073, 0xd4000001, 0xb4000053, 0xd65f03c0, 0xd65f03c0)
# 0 mov x19, x0; 4 cbz x19, 0x10; 8 svc #0; c cbz x19, 0x14; 10 ret; 14 ret
MERGE = words(0xb4000060, 0xaa0003e1, 0x14000002, 0xd2800001, 0xb4000041, 0xd65f03c0, 0xd65f03c0)
# 0 cbz x0, 0xc; 4 mov x1, x0; 8 b 0x10; c mov x1, #0; 10 cbz x1, 0x18; 14 ret; 18 ret
CMP_TWICE = words(0x71000c1f, 0x54000061, 0x71000c1f, 0x54000041, 0xd65f03c0, 0xd65f03c0)
# 0 cmp w0, #3; 4 b.ne 0x10; 8 cmp w0, #3; c b.ne 0x14; 10 ret; 14 ret
LOOP = words(0x52800141, 0x71000421, 0x54ffffe1, 0x34000041, 0xd65f03c0, 0xd65f03c0)
# 0 mov w1, #10; 4 subs w1, w1, #1; 8 b.ne 4; c cbz w1, 0x14; 10 ret; 14 ret
UNSIGNED_LOOP = words(0xd2800001, 0x91000421, 0xf100283f, 0x54ffffc3, 0xb4000041, 0xd65f03c0, 0xd65f03c0)
# 0 mov x1, #0; 4 add x1, x1, #1; 8 cmp x1, #10; c b.lo 4; 10 cbz x1, 0x18; 14 ret; 18 ret
FLAGS_WRITTEN = words(0x71000c1f, 0x54000061, 0xd51b4201, 0x54000041, 0xd65f03c0, 0xd65f03c0)
# 0 cmp w0, #3; 4 b.ne 0x10; 8 msr nzcv, x1; c b.ne 0x14; 10 ret; 14 ret
TBZ_TWICE = words(0x36180040, 0x36180040, 0xd65f03c0, 0xd65f03c0)
# 0 tbz w0, #3, 8; 4 tbz w0, #3, 0xc; 8 ret; c ret
SIGN = words(0xf100001f, 0x5400004a, 0xb7f80040, 0xd65f03c0, 0xd65f03c0)
# 0 cmp x0, #0; 4 b.ge 0xc; 8 tbnz x0, #63, 0x10; c ret; 10 ret
WIDTH = words(0xb4000040, 0x34000040, 0xd65f03c0, 0xd65f03c0)
# 0 cbz x0, 8; 4 cbz w0, 0xc; 8 ret; c ret
ZEXT = words(0x2a0003e1, 0x34000041, 0xb4000041, 0xd65f03c0, 0xd65f03c0)
# 0 mov w1, w0; 4 cbz w1, 0x10; 8 cbz x1, 0x10; c ret; 10 ret
WRITEBACK = words(0xb4000061, 0xf8408422, 0xb4000041, 0xd65f03c0, 0xd65f03c0)
# 0 cbz x1, 0xc; 4 ldr x2, [x1], #8; 8 cbz x1, 0x10; c ret; 10 ret
INDIRECT = words(0xb4000040, 0xd61f0020, 0xb4000040, 0xd65f03c0, 0xd65f03c0)
# 0 cbz x0, 8; 4 br x1 (a tail call); 8 cbz x0, 0x10; c ret; 10 ret
SWITCH = words(0x2a0003e8, 0x71000d1f, 0x540001a8, 0x90000009, 0x91004129, 0x1000008a, 0x3868692b, 0x8b0b094a,
               0xd61f0140, 0x7100091f, 0x54000080, 0xd65f03c0, 0xd65f03c0, 0xd65f03c0, 0xd65f03c0, 0xd65f03c0)
# 0 mov w8, w0; 4 cmp w8, #3; 8 b.hi 0x3c; c adrp x9; 10 add x9, x9, #0x10; 14 adr x10, 0x24; 18 ldrb w11, [x9, x8];
# 1c add x10, x10, x11, lsl #2; 20 br x10; 24 cmp w8, #2 (cases 0 and 1); 28 b.eq 0x38; 2c ret; 30 ret (case 2);
# 34 ret (case 3); 38 ret; 3c ret (the default)
SWITCH_CASES = [A + 0x24, A + 0x24, A + 0x30, A + 0x34]
SAME_TARGET = words(0xb4000000 | (1 << 5), 0xb5000040, 0xd65f03c0, 0xd65f03c0)
# 0 cbz x0, 4 (both ways reach 4); 4 cbnz x0, 0xc; 8 ret; c ret
MOVN = words(0x12800001 | (0xffff << 5), 0x37f80041, 0xd65f03c0, 0xd65f03c0)
# 0 movn w1, #0xffff (0xffff0000); 4 tbnz w1, #31, 0xc; 8 ret; c ret
NESTED = words(0xb4000060, 0xb4000060, 0xd65f03c0, 0xd65f03c0, 0xb4000041, 0xd65f03c0, 0xd65f03c0)
# 0 cbz x0, 0xc; 4 cbz x0, 0x10; 8 ret; c ret; 10 cbz x1, 0x18; 14 ret; 18 ret


def tables(cases):
    return lambda ins, i: cases


class Proofs(unittest.TestCase):
    def proved(self, code, t=None):
        return {b - A: way for b, (way, _) in bp.prove(code, A, t).items()}

    def test_a_test_repeated_with_nothing_between(self):
        self.assertEqual(self.proved(CBZ_TWICE), {0x4: "taken"})
        self.assertEqual(self.proved(CMP_TWICE), {0xc: "taken"})
        self.assertEqual(self.proved(TBZ_TWICE), {0x4: "taken"})

    def test_the_proof_text(self):
        text = bp.prove(CBZ_TWICE, A)[A + 4][1]
        self.assertEqual(text, "cbz never taken: x0 is in [0x1, 0xffffffffffffffff] at 64 bits on every path "
                               "from the entry")

    def test_both_ways_to_one_block_keep_both_states(self):
        self.assertEqual(self.proved(SAME_TARGET), {})

    def test_movn_inverts_its_immediate(self):
        self.assertEqual(self.proved(MOVN), {0x4: "not taken"})

    def test_a_block_the_graph_does_not_reach_refuses(self):
        # 0 cbz x0, 0xc; 4 br x1; 8 mov x1, #1 (reached by nothing shown); c ret
        with self.assertRaises(bp.Refused):
            bp.analyse(words(0xb4000060, 0xd61f0020, 0xd2800021, 0xd65f03c0), A)

    def test_a_write_of_the_flags_forgets_the_compare(self):
        self.assertEqual(self.proved(FLAGS_WRITTEN), {})

    def test_a_call_keeps_callee_saved_registers_only(self):
        self.assertEqual(self.proved(KEPT_ACROSS_CALL), {0xc: "taken"})
        self.assertEqual(self.proved(CALL_WRITES_X0), {})
        self.assertEqual(self.proved(SYSCALL), {})

    def test_a_merge_keeps_what_every_path_knows(self):
        self.assertEqual(self.proved(MERGE), {})   # (x1 is 0 on one path)

    def test_loops(self):
        self.assertEqual(self.proved(LOOP), {})    # (the counter's old value is tested, not its new one)
        self.assertEqual(self.proved(UNSIGNED_LOOP), {0x10: "taken"})   # (x1 >= 10 after the loop)

    def test_a_signed_compare_decides_the_sign_bit(self):
        self.assertEqual(self.proved(SIGN), {0x8: "not taken"})

    def test_widths(self):
        # x0 != 0 says nothing of w0
        self.assertEqual(self.proved(WIDTH), {})
        # a 32-bit write zeroes the upper half: w1 != 0 is x1 != 0
        self.assertEqual(self.proved(ZEXT), {0x8: "taken"})

    def test_a_write_back_base_is_a_new_value(self):
        self.assertEqual(self.proved(WRITEBACK), {})

    def test_a_branch_through_a_register_leaves(self):
        # the br does not fall through: 0x8 is reached only with x0 == 0
        self.assertEqual(self.proved(INDIRECT), {0x8: "not taken"})

    def test_a_case_block_knows_its_indices(self):
        self.assertEqual(self.proved(SWITCH, tables(SWITCH_CASES)), {0x28: "taken"})
        # a table that sends index 2 to the case block too: w8 may be 2 there
        self.assertEqual(self.proved(SWITCH, tables([A + 0x24, A + 0x24, A + 0x24, A + 0x34])), {})

    def test_a_switch_whose_table_is_not_read_refuses_the_function(self):
        with self.assertRaises(bp.Refused):
            bp.analyse(SWITCH, A, tables(None))
        with self.assertRaises(bp.Refused):
            bp.analyse(SWITCH, A)
        with self.assertRaises(bp.Refused):   # (a target outside the function)
            bp.analyse(SWITCH, A, tables([A + 0x24, A + 0x24, A + 0x30, A + 0x1000]))
        self.assertEqual(bp.prove(SWITCH, A), {})

    def test_an_instruction_that_does_not_decode_refuses(self):
        self.assertEqual(bp.prove(words(0xb4000060, 0x00000000, 0xd65f03c0), A), {})


class Sets(unittest.TestCase):
    def test_next_fit(self):
        self.assertEqual(bp.next_fit(0, 0, 0, 32), 0)
        self.assertEqual(bp.next_fit(5, 0b1, 0, 32), 6)
        self.assertEqual(bp.next_fit(5, 0, 0b1000, 32), 8)
        self.assertEqual(bp.next_fit(9, 0, 0b1000, 32), 9)
        self.assertEqual(bp.next_fit(0x10, 0, 0b1000, 32), 0x18)
        self.assertIsNone(bp.next_fit(0xFFFFFFFF, 1, 0, 32))
        # exhaustively against a scan, for 6-bit values
        for lo in range(64):
            for kz in range(0, 64, 5):
                for ko in range(0, 64, 7):
                    want = next((v for v in range(lo, 64) if not v & kz and v & ko == ko), None)
                    got = bp.next_fit(lo, kz, ko, 32)
                    self.assertEqual(got if got is not None and got < 64 else None, want, (lo, kz, ko))

    def test_compare_sets_match_the_flags(self):
        # every condition against the flags of cmp a, c computed directly, at 8 bits' worth of values in 32 bits
        w = 32
        m = (1 << w) - 1

        def flags(a, c):
            r = (a - c) & m
            n, z = r >> (w - 1), r == 0
            carry = a >= c
            sa, sc = (a - (1 << w) if a >> (w - 1) else a), (c - (1 << w) if c >> (w - 1) else c)
            v = not -(1 << (w - 1)) <= sa - sc < (1 << (w - 1))
            return {"eq": z, "ne": not z, "hs": carry, "lo": not carry, "hi": carry and not z, "ls": not carry or z,
                    "ge": n == v, "lt": n != v, "gt": not z and n == v, "le": z or n != v, "mi": bool(n),
                    "pl": not n}
        samples = [0, 1, 2, 3, 0x7FFFFFFE, 0x7FFFFFFF, 0x80000000, 0x80000001, 0xFFFFFFFE, 0xFFFFFFFF, 1234567]
        for c in samples:
            for cond in ("eq", "ne", "hs", "lo", "hi", "ls", "ge", "lt", "gt", "le", "mi", "pl"):
                rs = bp.compare_set(cond, c, w)
                for a in samples + [c - 1 & m, c + 1 & m]:
                    inside = any(lo <= a <= hi for lo, hi in rs)
                    self.assertEqual(inside, flags(a, c)[cond], (cond, hex(a), hex(c)))


class Excusal(unittest.TestCase):
    def test_what_a_recorded_way_excuses(self):
        ex = bp.excused(CBZ_TWICE, A, {A + 4: "taken"})
        self.assertEqual(ex.ways, {(A + 4, "taken")})
        self.assertEqual(ex.instructions, {A + 0x10, A + 0x14})
        self.assertEqual(ex.branches, frozenset())

    def test_a_branch_only_the_way_reaches_needs_neither_way(self):
        ex = bp.excused(NESTED, A, {A + 4: "taken"})
        self.assertEqual(ex.instructions, {A + 0x10, A + 0x14, A + 0x18})
        self.assertEqual(ex.branches, {A + 0x10})

    def test_a_row_that_does_not_prove_again_excuses_nothing(self):
        self.assertEqual(bp.excused(CBZ_TWICE, A, {A + 4: "not taken"}), bp.Excused())
        self.assertEqual(bp.excused(CBZ_TWICE, A, {A: "taken"}), bp.Excused())
        self.assertEqual(bp.excused(CALL_WRITES_X0, A, {A + 8: "taken"}), bp.Excused())


class _Run:
    def __init__(self, visited, outcomes=()):
        self.visited, self.outcomes, self.calls = set(visited), set(outcomes), 0


class Coverage(unittest.TestCase):
    """equiv_test.coverage_verdict with a recorded proof."""

    def setUp(self):
        self.saved = equiv_test.BRANCH_PROOFS
        equiv_test._EXCUSED.clear()

    def tearDown(self):
        equiv_test.BRANCH_PROOFS = self.saved
        equiv_test._EXCUSED.clear()

    def agreed(self):
        # x0 == 0 and x0 != 0: everything but the second cbz's taken way and its target ran
        zero = _Run({A, A + 0xc}, {(A, True)})
        other = _Run({A, A + 4, A + 8, A + 0xc}, {(A, False), (A + 4, False)})
        return [(n, {}, r) for n, r in enumerate([zero, other] * 2)]

    def test_without_a_row_the_branch_keeps_it_inconclusive(self):
        equiv_test.BRANCH_PROOFS = {}
        self.assertEqual(equiv_test.coverage_verdict(CBZ_TWICE, A, self.agreed())[0], "inconclusive")

    def test_a_row_that_holds_covers_the_way_and_what_it_reaches(self):
        equiv_test.BRANCH_PROOFS = {A: {A + 4: "taken"}}
        v, d = equiv_test.coverage_verdict(CBZ_TWICE, A, self.agreed(), "ok")
        self.assertEqual(v, "pass")
        self.assertEqual(d, "ok; 1 branch proved one way (data/branch_proofs.csv)")

    def test_a_run_that_takes_a_proved_way_voids_the_proof(self):
        equiv_test.BRANCH_PROOFS = {A: {A + 4: "taken"}}
        runs = self.agreed() + [(9, {}, _Run({A, A + 4, A + 0x10, A + 0x14}, {(A, False), (A + 4, True)}))]
        # (the run covers everything, so the verdict is a pass; it is the proof that no longer counts)
        v, d = equiv_test.coverage_verdict(CBZ_TWICE, A, runs, "ok")
        self.assertEqual((v, d), ("pass", "ok"))

    def test_a_row_that_no_longer_holds_counts_for_nothing(self):
        equiv_test.BRANCH_PROOFS = {A: {A + 4: "not taken"}}
        self.assertEqual(equiv_test.coverage_verdict(CBZ_TWICE, A, self.agreed())[0], "inconclusive")


class Table(unittest.TestCase):
    def row(self, **k):
        r = {"function": "0x7100001000", "branch": "0x7100001004", "impossible": "taken", "prover": str(bp.PROVER),
             "proof": "cbz never taken"}
        r.update(k)
        return r

    def test_form(self):
        with tempfile.TemporaryDirectory() as d:
            p = Path(d) / "branch_proofs.csv"
            bp.write_table([self.row()], p)
            self.assertEqual(bp.check_form(bp.read_table(p), p), [])
            self.assertEqual(bp.rows_by_function(p), {A: {A + 4: "taken"}})
        self.assertTrue(bp.check_form([self.row(impossible="never")], Path("/nonexistent")))
        self.assertTrue(bp.check_form([self.row(branch="0x71000010")], Path("/nonexistent")))
        self.assertTrue(bp.check_form([self.row(branch="0x7100000ffc")], Path("/nonexistent")))
        self.assertTrue(bp.check_form([self.row(), self.row()], Path("/nonexistent")))
        self.assertTrue(bp.check_form([self.row(proof="")], Path("/nonexistent")))

    def test_the_committed_table(self):
        self.assertEqual(bp.check_form(bp.read_table()), [])


if __name__ == "__main__":
    unittest.main()
