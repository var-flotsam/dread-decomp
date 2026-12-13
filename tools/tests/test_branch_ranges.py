"""tools/dread/branch_ranges.py, the second prover of data/unflippable_branches.csv (from #1233, with its tests),
and how a row it proved is read: tools/dread/unflippable.py's row_problems, exempt and survey, and
tools/equiv_test.py's coverage. Hand-assembled functions only (no game data)."""
import unittest

from tools.tests import _path  # noqa: F401
import equiv_test
from dread import branch_ranges as br
from dread import unflippable as uf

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
SWITCH = words(0x2a0003e8, 0x71000d1f, 0x540001a8, 0x90000a09, 0x91004129, 0x1000008a, 0x3868692b, 0x8b0b094a,
               0xd61f0140, 0x7100091f, 0x54000080, 0xd65f03c0, 0xd65f03c0, 0xd65f03c0, 0xd65f03c0, 0xd65f03c0)
# 0 mov w8, w0; 4 cmp w8, #3; 8 b.hi 0x3c; c adrp x9 (0x140 pages on: the table, as rodata is, far from the code);
# 10 add x9, x9, #0x10; 14 adr x10, 0x24; 18 ldrb w11, [x9, x8]; 1c add x10, x10, x11, lsl #2; 20 br x10;
# 24 cmp w8, #2 (cases 0 and 1); 28 b.eq 0x38; 2c ret; 30 ret (case 2); 34 ret (case 3); 38 ret; 3c ret (the default)
SWITCH_CASES = [A + 0x24, A + 0x24, A + 0x30, A + 0x34]
SAME_TARGET = words(0xb4000000 | (1 << 5), 0xb5000040, 0xd65f03c0, 0xd65f03c0)
# 0 cbz x0, 4 (both ways reach 4); 4 cbnz x0, 0xc; 8 ret; c ret
MOVN = words(0x12800001 | (0xffff << 5), 0x37f80041, 0xd65f03c0, 0xd65f03c0)
# 0 movn w1, #0xffff (0xffff0000); 4 tbnz w1, #31, 0xc; 8 ret; c ret
NESTED = words(0xb4000060, 0xb4000060, 0xd65f03c0, 0xd65f03c0, 0xb4000041, 0xd65f03c0, 0xd65f03c0)
# 0 cbz x0, 0xc; 4 cbz x0, 0x10; 8 ret; c ret; 10 cbz x1, 0x18; 14 ret; 18 ret


def tables(cases):
    return lambda ins, i: cases


class Encodings(unittest.TestCase):
    def test_the_switch(self):
        import capstone
        cs = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
        got = [f"{i.mnemonic} {i.op_str}" for i in cs.disasm(SWITCH, A)][:9]
        self.assertEqual(got, ["mov w8, w0", "cmp w8, #3", "b.hi #0x710000103c", "adrp x9, #0x7100141000",
                               "add x9, x9, #0x10", "adr x10, #0x7100001024", "ldrb w11, [x9, x8]",
                               "add x10, x10, x11, lsl #2", "br x10"])


class Proofs(unittest.TestCase):
    def proved(self, code, t=None):
        try:
            return {b - A: way for b, way in br.analyse(code, A, t).decided.items()}
        except br.Refused:
            return {}

    def test_a_test_repeated_with_nothing_between(self):
        self.assertEqual(self.proved(CBZ_TWICE), {0x4: "taken"})
        self.assertEqual(self.proved(CMP_TWICE), {0xc: "taken"})
        self.assertEqual(self.proved(TBZ_TWICE), {0x4: "taken"})

    def test_both_ways_to_one_block_keep_both_states(self):
        self.assertEqual(self.proved(SAME_TARGET), {})

    def test_movn_inverts_its_immediate(self):
        self.assertEqual(self.proved(MOVN), {0x4: "not taken"})

    def test_a_block_the_graph_does_not_reach_refuses(self):
        # 0 cbz x0, 0xc; 4 br x1; 8 mov x1, #1 (reached by nothing shown); c ret
        with self.assertRaises(br.Refused):
            br.analyse(words(0xb4000060, 0xd61f0020, 0xd2800021, 0xd65f03c0), A)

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
        with self.assertRaises(br.Refused):
            br.analyse(SWITCH, A, tables(None))
        with self.assertRaises(br.Refused):
            br.analyse(SWITCH, A)
        with self.assertRaises(br.Refused):   # (a target outside the function)
            br.analyse(SWITCH, A, tables([A + 0x24, A + 0x24, A + 0x30, A + 0x1000]))

    def test_an_instruction_that_does_not_decode_refuses(self):
        self.assertEqual(self.proved(words(0xb4000060, 0x00000000, 0xd65f03c0)), {})

    def test_a_reference_into_its_own_body_refuses(self):
        # 0 cbz x0, 0xc; 4 bl 0xc (a call into its own body: 0xc runs with a state the graph does not show);
        # 8 ret; c cbz x0, 0x14; 10 ret; 14 ret
        code = words(0xb4000060, 0x94000002, 0xd65f03c0, 0xb4000040, 0xd65f03c0, 0xd65f03c0)
        with self.assertRaises(br.Refused):
            br.analyse(code, A)
        # the switch's table on the function's own page: refused too (the jump table's own adr is the only
        # reference into the body allowed)
        near = SWITCH[:0xc] + words(0x90000009) + SWITCH[0x10:]
        with self.assertRaises(br.Refused):
            br.analyse(near, A, tables(SWITCH_CASES))

    def test_a_br_whose_target_is_formed_from_adr_refuses(self):
        # (review of #1235, finding 1) 0 adr x16, A-8; 4 add x16, x16, #0x48 (A+0x40: in the body); 8 mov w2, #1;
        # c-2c mov w3, #0 (the adr more than ten instructions before the br: not a jump table's); 30 cbz x0, 0x3c;
        # 34 mov w2, #0; 38 b 0x40; 3c br x16; 40 cbnz w2, 0x48; 44 ret; 48 ret. With x0 == 0 the br lands at
        # 0x40 with w2 == 1, and the cbnz is taken: the graph that took the br for a tail call shows only w2 == 0
        tail = words(0xb4000060, 0x52800002, 0x14000002, 0xd61f0200, 0x35000042, 0xd65f03c0, 0xd65f03c0)
        filler = words(*[0x52800003] * 9)
        code = words(0x10ffffd0, 0x91012210, 0x52800022) + filler + tail
        with self.assertRaises(br.Refused) as e:
            br.analyse(code, A)
        self.assertIn("br", str(e.exception))
        # adrp of the page before, add #1, lsl #12 and add #0x40: the same place
        b = A + 0x1000
        code = words(0xf0fffff0, 0x91400610, 0x91010210, 0x52800022) + words(*[0x52800003] * 8) + tail
        with self.assertRaises(br.Refused):
            br.analyse(code, b)
        # a br whose target is loaded (no adr): a tail call, as before
        self.assertEqual(self.proved(INDIRECT), {0x8: "not taken"})

    def test_a_case_block_reached_only_through_its_table_is_scanned(self):
        # (review of #1235, finding 2) the switch, its case block at 0x24 forming an address in the body
        # (adr x0, A-8; add x0, x0, #0x30) and passing it to a callee
        case = words(0x10fffea0, 0x9100c000, 0x94000400)
        code = SWITCH[:0x24] + case + SWITCH[0x30:]
        self.assertEqual(len(code), len(SWITCH))
        with self.assertRaises(br.Refused) as e:
            br.analyse(code, A, tables(SWITCH_CASES))
        self.assertIn("self-reference", str(e.exception))

    def test_instructions_only_the_impossible_outcome_reaches(self):
        self.assertEqual(br.cut_instructions(NESTED, A, {(A + 4, True)}), {A + 0x10, A + 0x14, A + 0x18})
        self.assertEqual(br.cut_instructions(SWITCH, A, {(A + 0x28, True)}, tables(SWITCH_CASES)), {A + 0x38})


class Sets(unittest.TestCase):
    def test_next_fit(self):
        self.assertEqual(br.next_fit(0, 0, 0, 32), 0)
        self.assertEqual(br.next_fit(5, 0b1, 0, 32), 6)
        self.assertEqual(br.next_fit(5, 0, 0b1000, 32), 8)
        self.assertEqual(br.next_fit(9, 0, 0b1000, 32), 9)
        self.assertEqual(br.next_fit(0x10, 0, 0b1000, 32), 0x18)
        self.assertIsNone(br.next_fit(0xFFFFFFFF, 1, 0, 32))
        # exhaustively against a scan, for 6-bit values
        for lo in range(64):
            for kz in range(0, 64, 5):
                for ko in range(0, 64, 7):
                    want = next((v for v in range(lo, 64) if not v & kz and v & ko == ko), None)
                    got = br.next_fit(lo, kz, ko, 32)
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
                rs = br.compare_set(cond, c, w)
                for a in samples + [c - 1 & m, c + 1 & m]:
                    inside = any(lo <= a <= hi for lo, hi in rs)
                    self.assertEqual(inside, flags(a, c)[cond], (cond, hex(a), hex(c)))


class _Run:
    def __init__(self, visited, outcomes=()):
        self.visited, self.outcomes, self.calls = set(visited), set(outcomes), 0


class Rows(unittest.TestCase):
    """A row whose argument is `ranges`: read, proved again and counted by the table's one reader."""

    def setUp(self):
        self._rows, uf._rows = uf._rows, {}
        uf._cache.clear()
        equiv_test.UNFLIPPABLE_USED.clear()

    def tearDown(self):
        uf._rows = self._rows
        uf._cache.clear()
        equiv_test.UNFLIPPABLE_USED.clear()

    @staticmethod
    def row(code, branch, never="taken", argument=uf.RANGES):
        return uf.Row(A, branch, never, argument, uf.code_digest(code, A))

    def test_a_ranges_row_is_proved_by_the_second_prover_alone(self):
        self.assertEqual(uf.row_problems(self.row(UNSIGNED_LOOP, A + 0x10), UNSIGNED_LOOP), [])
        # the first prover does not prove a case block's test (it refuses br): a row naming its forms fails
        t = tables(SWITCH_CASES)
        self.assertEqual(uf.row_problems(self.row(SWITCH, A + 0x28), SWITCH, t), [])
        self.assertTrue(uf.row_problems(self.row(SWITCH, A + 0x28, argument="value"), SWITCH, t))
        # and a ranges row the second does not prove fails
        self.assertTrue(uf.row_problems(self.row(UNSIGNED_LOOP, A + 0x10, never="not taken"), UNSIGNED_LOOP))
        self.assertTrue(uf.row_problems(self.row(CALL_WRITES_X0, A + 8), CALL_WRITES_X0))
        # `ranges` stands alone
        self.assertIn("argument", uf.row_problems(self.row(CBZ_TWICE, A + 4, argument="ranges+value"),
                                                  CBZ_TWICE)[0])

    def test_a_switch_row_reads_the_table(self):
        t = tables(SWITCH_CASES)
        r = self.row(SWITCH, A + 0x28)
        self.assertEqual(uf.row_problems(r, SWITCH, t), [])
        self.assertTrue(uf.row_problems(r, SWITCH, tables([A + 0x24, A + 0x24, A + 0x24, A + 0x34])))
        self.assertTrue(uf.row_problems(r, SWITCH, tables(None)))
        # the instructions only the impossible outcome reaches, by the second prover's graph (the first refuses br)
        ex = uf.exempt(A, SWITCH, [r], t)
        self.assertEqual(ex.outcomes, {(A + 0x28, True)})
        self.assertEqual(ex.instructions, {A + 0x38})

    def test_the_survey_reports_both_provers(self):
        got = {(b - A, taken): (isinstance(p1, uf.Proof), isinstance(p2, uf.Proof))
               for b, taken, p1, p2 in uf.survey(CBZ_TWICE, A)}
        self.assertEqual(got[(4, True)], (True, True))
        self.assertEqual(got[(4, False)], (False, False))
        got = {(b - A, taken): (isinstance(p1, uf.Proof), isinstance(p2, uf.Proof))
               for b, taken, p1, p2 in uf.survey(SWITCH, A, tables(SWITCH_CASES))}
        self.assertEqual(got[(0x28, True)], (False, True))
        self.assertEqual(got[(0x28, False)], (False, False))

    def test_coverage_counts_a_ranges_row(self):
        # x1 >= 10 after the loop: the cbz at 0x10 is never taken, and 0x18 never runs
        code = UNSIGNED_LOOP
        runs = [(k, {}, _Run({A + 4 * j for j in range(6)}, {(A + 0xC, True), (A + 0xC, False), (A + 0x10, False)}))
                for k in range(4)]
        self.assertEqual(equiv_test.coverage_verdict(code, A, runs)[0], "inconclusive")
        r = self.row(code, A + 0x10)
        uf._rows = {A: [r]}
        self.assertEqual(equiv_test.coverage_verdict(code, A, runs)[0], "pass")
        self.assertEqual(equiv_test.UNFLIPPABLE_USED[A], uf.rows_key([r]))

    def test_a_run_that_contradicts_a_row_refuses_the_verdict(self):
        # (review of #1235) a compared run takes the outcome the row proves impossible, or runs an instruction only
        # that outcome reaches: the row or its prover is wrong, and the verdict is refused, naming the branch
        code = UNSIGNED_LOOP
        r = self.row(code, A + 0x10)
        uf._rows = {A: [r]}
        both = {(A + 0xC, True), (A + 0xC, False)}
        for run in (_Run({A + 4 * j for j in range(6)}, both | {(A + 0x10, False), (A + 0x10, True)}),
                    _Run({A + 4 * j for j in range(7)}, both | {(A + 0x10, False)})):
            runs = [(k, {}, _Run({A + 4 * j for j in range(6)}, both | {(A + 0x10, False)})) for k in range(3)]
            verdict, detail = equiv_test.coverage_verdict(code, A, runs + [(3, {}, run)])
            self.assertEqual(verdict, "inconclusive")
            self.assertIn("unflippable_branches.csv", detail)
            self.assertNotIn(A, equiv_test.UNFLIPPABLE_USED)
        self.assertIn(f"{A + 0x18:#x}", detail)   # (the last run: the instruction only `taken` reaches)
        taken = _Run({A + 4 * j for j in range(6)}, both | {(A + 0x10, True)})
        self.assertIn(f"{A + 0x10:#x} taken", equiv_test.coverage_verdict(code, A, runs + [(3, {}, taken)])[1])
        # the same runs without the contradicting one: a pass, resting on the row
        self.assertEqual(equiv_test.coverage_verdict(code, A, runs + runs[:1])[0], "pass")


if __name__ == "__main__":
    unittest.main()
