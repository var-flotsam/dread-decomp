"""tools/dread/unflippable.py and its use in tools/equiv_test.py's coverage: a branch outcome no input can take
counts as covered only with a recorded row whose proof holds (owner, 2026-12-12), one branch at a time.

Synthetic code only (instruction words encoded here, read back with capstone in test_encodings); no game data."""
import unittest

from tools.tests import _path  # noqa: F401
import equiv_test
from dread import unflippable as uf

A = 0x1000


def words(*ws):
    return b"".join(w.to_bytes(4, "little") for w in ws)


LDR_X8_X0_8 = 0xF9400408      # ldr x8, [x0, #8]
LDR_W0_X8 = 0xB9400100        # ldr w0, [x8]
STR_X1_X0_8 = 0xF9000401      # str x1, [x0, #8]
STR_X1_X0_16 = 0xF9000801     # str x1, [x0, #0x10]
BL_OUT = 0x94000040           # bl +0x100 (outside the function)
RET = 0xD65F03C0
BRK = 0xD4200000              # brk #0
CMP_W1_5 = 0x7100143F         # cmp w1, #5
CMP_W1_9 = 0x7100243F         # cmp w1, #9


def cbz_x8(here: int, to: int) -> int:
    return 0xB4000000 | (((to - here) // 4) & 0x7FFFF) << 5 | 8


def b_hi(here: int, to: int) -> int:
    return 0x54000000 | (((to - here) // 4) & 0x7FFFF) << 5 | 8


def null_retest(between: int | None = None) -> bytes:
    """ldr x8, [x0, #8]; cbz x8, ret; [between]; ldr x8, [x0, #8]; cbz x8, trap; ldr w0, [x8]; ret; ret; brk.
    The second cbz is never taken unless `between` may change the field."""
    body = [LDR_X8_X0_8, None] + ([between] if between is not None else []) + [LDR_X8_X0_8, None, LDR_W0_X8, RET,
                                                                                  RET, BRK]
    ret_at = A + 4 * (len(body) - 2)
    trap_at = A + 4 * (len(body) - 1)
    second = 3 if between is not None else 2
    body[1] = cbz_x8(A + 4, ret_at)
    body[second + 1] = cbz_x8(A + 4 * (second + 1), trap_at)
    return words(*body)


# cmp w1, #5; b.hi ret; cmp w1, #9; b.hi trap; ret; ret; brk: the second b.hi is never taken (w1 <= 5 there)
RANGE = words(CMP_W1_5, b_hi(A + 4, A + 0x14), CMP_W1_9, b_hi(A + 0xC, A + 0x18), RET, RET, BRK)


class Encodings(unittest.TestCase):
    """The words above are the instructions their comments name (capstone reads them back)."""

    def test_encodings(self):
        import capstone
        cs = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
        got = [f"{i.mnemonic} {i.op_str}".strip() for i in cs.disasm(null_retest(), A)]
        self.assertEqual(got, ["ldr x8, [x0, #8]", "cbz x8, #0x1018", "ldr x8, [x0, #8]", "cbz x8, #0x101c",
                               "ldr w0, [x8]", "ret", "ret", "brk #0"])
        got = [f"{i.mnemonic} {i.op_str}".strip() for i in cs.disasm(RANGE, A)]
        self.assertEqual(got, ["cmp w1, #5", "b.hi #0x1014", "cmp w1, #9", "b.hi #0x1018", "ret", "ret", "brk #0"])
        for w, text in ((STR_X1_X0_8, "str x1, [x0, #8]"), (STR_X1_X0_16, "str x1, [x0, #0x10]"),
                        (BL_OUT, "bl #0x1100"), (0x39400008, "ldrb w8, [x0]"), (0x36180000 | 3 << 5 | 8,
                                                                              "tbz w8, #3, #0x100c"),
                        (0x6B02003F, "cmp w1, w2"), (0x54000000 | 3 << 5, "b.eq #0x100c"), (0xD61F0100, "br x8"),
                        (0x52800028, "mov w8, #1"), (0xB9000808, "str w8, [x0, #8]"), (0xB9400809, "ldr w9, [x0, #8]"),
                        (0x34000000 | 2 << 5 | 9, "cbz w9, #0x1008"), (0xB4000040, "cbz x0, #0x1008"),
                        (0xEB01003F, "cmp x1, x1"), (0x54000041, "b.ne #0x1008")):
            i = next(cs.disasm(words(w), A))
            self.assertEqual(f"{i.mnemonic} {i.op_str}", text)


class Proofs(unittest.TestCase):
    def test_the_same_field_tested_again(self):
        p = uf.prove(null_retest(), A, A + 0xC, True)
        self.assertEqual(p.argument, "value")

    def test_a_store_that_misses_the_field_changes_nothing(self):
        uf.prove(null_retest(STR_X1_X0_16), A, A + 0x10, True)

    def test_a_store_or_call_between_refuses(self):
        for between in (STR_X1_X0_8, BL_OUT):
            with self.assertRaises(uf.Refused):
                uf.prove(null_retest(between), A, A + 0x10, True)

    def test_a_proof_of_one_direction_is_not_the_other(self):
        with self.assertRaises(uf.Refused):
            uf.prove(null_retest(), A, A + 0xC, False)
        with self.assertRaises(uf.Refused):
            uf.prove(RANGE, A, A + 0xC, False)

    def test_a_range_decided_by_an_earlier_compare(self):
        self.assertEqual(uf.prove(RANGE, A, A + 0xC, True).argument, "value")

    def test_a_bit_tested_again(self):
        # ldrb w8, [x0]; tbz w8, #3, ret; tbz w8, #3, trap; ret; ret; brk
        code = words(0x39400008, 0x36180000 | 3 << 5 | 8, 0x36180000 | 3 << 5 | 8, RET, RET, BRK)
        self.assertEqual(uf.prove(code, A, A + 8, True).argument, "bit")
        with self.assertRaises(uf.Refused):
            uf.prove(code, A, A + 8, False)

    def test_the_same_flags_read_again(self):
        # cmp w1, w2; b.eq ret; b.eq trap; ret; ret; brk (nothing sets the flags between the two)
        code = words(0x6B02003F, 0x54000000 | 3 << 5, 0x54000000 | 3 << 5, RET, RET, BRK)
        self.assertEqual(uf.prove(code, A, A + 8, True).argument, "flags")

    def test_a_value_stored_and_read_back(self):
        # mov w8, #1; str w8, [x0, #8]; [between]; ldr w9, [x0, #8]; cbz w9, trap; ret; brk
        def code(*between):
            n = 2 + len(between)
            return words(0x52800028, 0xB9000808, *between, 0xB9400809, 0x34000000 | 2 << 5 | 9, RET, BRK), n + 1
        got, at = code()
        self.assertEqual(uf.prove(got, A, A + 4 * at, True).argument, "value")
        got, at = code(STR_X1_X0_16)        # (a store that misses the word)
        uf.prove(got, A, A + 4 * at, True)
        got, at = code(STR_X1_X0_8)         # (a store over it)
        with self.assertRaises(uf.Refused):
            uf.prove(got, A, A + 4 * at, True)

    def test_a_pointer_used_before_its_null_test(self):
        # ldr x8, [x0, #8]; cbz x0, trap; ret; brk: had x0 been null, the load would have faulted
        code = words(LDR_X8_X0_8, 0xB4000040, RET, BRK)
        self.assertEqual(uf.prove(code, A, A + 4, True).argument, "value")
        with self.assertRaises(uf.Refused):
            uf.prove(code, A, A + 4, False)
        import pcode_emu
        self.assertEqual(uf.NULL_PAGE, pcode_emu.NULL_PAGE)

    def test_a_register_compared_with_itself(self):
        # cmp x1, x1; b.ne trap; ret; brk
        code = words(0xEB01003F, 0x54000041, RET, BRK)
        self.assertEqual(uf.prove(code, A, A + 4, True).argument, "flags")

    def test_an_indirect_jump_is_refused(self):
        with self.assertRaises(uf.Refused):
            uf.prove(words(0xD61F0100) + null_retest(), A, A + 0x10, True)   # br x8 first

    def test_a_branch_the_entry_decides_nothing_for(self):
        with self.assertRaises(uf.Refused):
            uf.prove(null_retest(), A, A + 0x4, True)   # (the first test: the caller's field may be null)

    def test_not_a_branch(self):
        with self.assertRaises(uf.Refused):
            uf.prove(null_retest(), A, A + 0x8, True)

    def test_instructions_only_the_impossible_outcome_reaches(self):
        self.assertEqual(uf.cut_instructions(null_retest(), A, {(A + 0xC, True)}), {A + 0x1C})
        self.assertEqual(uf.cut_instructions(null_retest(), A, set()), set())


def specs(*items):
    """(code, address) of a function written as the fuzzer's specs (tools/tests/test_unflippable_fuzz.py encode():
    labels are spec indexes), placed where the fuzzer places its functions."""
    from tools.tests import test_unflippable_fuzz as fz
    code, _ = fz.assemble(list(items))
    return code, fz.A


class Loops(unittest.TestCase):
    """The first prover's loop summary (module docstring, "loops"): a fact from before a loop about what the loop
    never writes holds inside it, however many times it went round."""

    # cbz x19, out; H: bl; ldr x1, [x20]; cbz x1, skip; cbz x19, trap; skip: sub x2, x2, #1; cbnz x2, H; out: ret;
    # trap: ret. The second cbz x19 is never taken: x19 is not zero after the first, and nothing in the loop writes
    # it (a call keeps x19). Going backwards round the loop never ends (the call makes each load new).
    CARRIED = [("cbz", 64, 19, 8), ("bl",), ("ldr", 8, 1, 20, 0), ("cbz", 64, 1, 5), ("cbz", 64, 19, 9),
               ("sub", 64, 2, 2, 1), ("cbnz", 64, 2, 1), ("ret",), ("ret",), ("ret",)]

    def prove(self, items, at, taken=True):
        code, a = specs(*items)
        return uf.prove(code, a, a + 4 * at, taken)

    def test_a_fact_from_before_the_loop_carries(self):
        p = self.prove(self.CARRIED, 4)
        self.assertEqual(p.argument, "loop+value")
        code, a = specs(*self.CARRIED)
        with self.assertRaises(uf.Refused):   # (without the summary: round the loop until MAX_BLOCKS)
            uf._prove(uf._graph(code, a), 4, True, None)
        with self.assertRaises(uf.Refused):   # (and the other outcome is not shown impossible)
            self.prove(self.CARRIED, 4, False)

    def test_what_the_loop_writes_does_not_carry(self):
        for k, item in ((5, ("sub", 64, 19, 19, 1)), (1, ("movz", 64, 19, 0)), (5, ("ldr", 8, 19, 20, 8))):
            got = list(self.CARRIED)
            got[k] = item
            with self.subTest(item=item), self.assertRaises(uf.Refused) as e:
                self.prove(got, 4)
            self.assertIn("with loops summed up: ", str(e.exception))   # (both passes' reasons)

    def test_a_call_in_the_loop_forgets_a_caller_saved_register(self):
        got = [("cbz", 64, 1, 8) if s == ("cbz", 64, 19, 8) else ("cbz", 64, 1, 9) if s == ("cbz", 64, 19, 9)
               else ("ldr", 8, 3, 20, 0) if s == ("ldr", 8, 1, 20, 0) else ("cbz", 64, 3, 5)
               if s == ("cbz", 64, 1, 5) else s for s in self.CARRIED]
        with self.assertRaises(uf.Refused):
            self.prove(got, 4)
        got[1] = ("movz", 64, 2, 7)   # (no call: x1 carries)
        self.assertIn("value", self.prove(got, 4).argument)

    def test_a_store_in_the_loop_forgets_a_field(self):
        # ldr x1, [x20]; cbz x1, out; H: bl; ldr x1, [x20]; cbz x1, trap; [store]; sub x19, x19, #1; cbnz x19, H;
        # out: ret; trap: ret
        def field(store):
            return [("ldr", 8, 1, 20, 0), ("cbz", 64, 1, 8), ("movz", 64, 2, 1), ("ldr", 8, 1, 20, 0),
                    ("cbz", 64, 1, 9), store, ("sub", 64, 19, 19, 1), ("cbnz", 64, 19, 2), ("ret",), ("ret",)]
        self.assertIn("value", self.prove(field(("str", 8, 31, 20, 8)), 4).argument)   # (another word)
        for store in (("str", 8, 31, 20, 0), ("str", 4, 31, 20, 4), ("bl",)):
            with self.subTest(store=store), self.assertRaises(uf.Refused):
                self.prove(field(store), 4)

    def test_flags_from_before_the_loop(self):
        # cmp w19, #5; b.hi out; H: ldr x1, [x20]; [x]; sub x2, x2, #1; cbnz x2, H; b.hi trap; ret;
        # out: ret; trap: ret. The b.hi after the loop reads the flags of the compare before it.
        def flags(x):
            return [("subs", 32, 31, 19, 5), ("bcc", "hi", 8), ("ldr", 8, 1, 20, 0), x, ("sub", 64, 2, 2, 1),
                    ("cbnz", 64, 2, 2), ("bcc", "hi", 9), ("ret",), ("ret",), ("ret",)]
        got = self.prove(flags(("str", 8, 1, 20, 0)), 6)   # (a store leaves the flags alone)
        self.assertEqual(got.argument, "flags+loop+value")
        code, a = specs(*flags(("str", 8, 1, 20, 0)))
        with self.assertRaises(uf.Refused):
            uf._prove(uf._graph(code, a), 6, True, None)
        for x in (("cmpr", 64, 3, 2, 0), ("bl",)):   # (a compare, a call: the flags are new)
            with self.subTest(x=x), self.assertRaises(uf.Refused):
                self.prove(flags(x), 6)

    def test_nested_loops(self):
        # cbz x19, out; H1: bl; H2: ldr x1, [x20]; cbz x1, skip; cbz x19, trap; skip: bl; sub x2, x2, #1;
        # cbnz x2, H2; [x]; cbnz x3, H1; ret; out: ret; trap: ret
        def nested(x):
            return [("cbz", 64, 19, 11), ("bl",), ("ldr", 8, 1, 20, 0), ("cbz", 64, 1, 5), ("cbz", 64, 19, 12),
                    ("bl",), ("sub", 64, 2, 2, 1), ("cbnz", 64, 2, 2), x, ("cbnz", 64, 3, 1), ("ret",), ("ret",),
                    ("ret",)]
        self.assertEqual(self.prove(nested(("sub", 64, 3, 3, 1)), 4).argument, "loop+value")
        with self.assertRaises(uf.Refused):   # (the outer loop writes x19)
            self.prove(nested(("movz", 64, 19, 0)), 4)

    def test_a_cycle_entered_in_two_places_is_not_summed_up(self):
        # cbz x19, C; A: cbz x19, trap; C: bl; sub x2, x2, #1; cbnz x2, A; ret; trap: ret
        # (x19 is zero on the way into C, and C goes on to A, where the test is taken)
        items = [("cbz", 64, 19, 2), ("cbz", 64, 19, 6), ("bl",), ("sub", 64, 2, 2, 1), ("cbnz", 64, 2, 1),
                 ("ret",), ("ret",)]
        code, a = specs(*items)
        self.assertEqual(uf._loops(uf._graph(code, a)), {})
        with self.assertRaises(uf.Refused):
            self.prove(items, 1)

    def test_a_loop_row_is_read_back(self):
        code, a = specs(*self.CARRIED)
        row = uf.Row(a, a + 16, "taken", "loop+value", uf.code_digest(code, a))
        self.assertEqual(uf.row_problems(row, code), [])
        self.assertTrue(uf.row_problems(uf.Row(a, a + 16, "taken", "value", row.digest), code))
        self.assertEqual(uf.exempt(a, code, [row]).outcomes, frozenset({(a + 16, True)}))

    def test_a_function_without_a_loop_proves_as_before(self):
        g = uf._graph(null_retest(), A)
        self.assertEqual(uf._loops(g), {})
        self.assertEqual(uf.prove(null_retest(), A, A + 0xC, True).argument, "value")
        self.assertEqual(uf._prove(g, 3, True, uf._loops(g)).argument, "value")
        loops = {0: uf._Loop(frozenset(), frozenset(), False)}   # (a summary no settling path passes)
        self.assertEqual(uf._prove(uf._graph(RANGE, A), 3, True, loops).argument, "value")

    # x19 = 1; H: cbz x2, after; bl; ldr x1, [x20]; cbz x1, S; movz x3, #1; S: sub x2, x2, #1; b H;
    # after: cbz x19, trap; ret; trap: ret. The exit test is never taken: the loop keeps x19.
    WHILE = [("movz", 64, 19, 1), ("cbz", 64, 2, 8), ("bl",), ("ldr", 8, 1, 20, 0), ("cbz", 64, 1, 6),
             ("movz", 64, 3, 1), ("sub", 64, 2, 2, 1), ("b", 1), ("cbz", 64, 19, 10), ("ret",), ("ret",)]

    def test_dominance_by_its_definition(self):
        # h dominates s when no way in reaches s once h is taken out (each way in starting at a root: the entry or
        # a block the entry does not reach), on the fuzzer's functions, pads included
        import random
        from tools.tests import test_unflippable_fuzz as fz
        rnd = random.Random(5)
        checked = 0
        for k in range(300):
            items, _ = fz.generate(rnd, "pad" if k % 2 else "plain")
            code, a = specs(*items)
            try:
                g = uf._graph(code, a)
            except uf.Refused:
                continue
            dominates = uf._dominance(uf._dominators(g))
            roots = uf._roots(g)
            for h in g.starts:
                seen, todo = set(), [r for r in roots if r != h]
                while todo:
                    x = todo.pop()
                    if x not in seen:
                        seen.add(x)
                        todo.extend(t for t in g.succ[x] if t != h)
                for t in g.starts:
                    self.assertEqual(dominates(h, t), t == h or t not in seen, (items, h, t))
            checked += 1
        self.assertGreater(checked, 100)

    def test_a_block_with_no_way_in_that_jumps_into_the_loop(self):
        self.assertEqual(self.prove(self.WHILE, 8).argument, "loop+value")
        # ... then a landing pad (after the last ret, so nothing reaches it): mov x9, #0; b <into the loop>.
        # Entered there (by an unwind), x19 is any value, so the test after the loop may be taken: no header
        # dominates the block it enters, though the pad writes nothing the summary would forget.
        for into in (5, 6):   # (the body; its latch)
            items = self.WHILE + [("movz", 64, 9, 0), ("b", into)]
            with self.subTest(into=into), self.assertRaises(uf.Refused):
                self.prove(items, 8)
        # an inner loop's body: x19 = 1; H1: cbz x2, after; H2: bl; ldr x1, [x20]; cbz x1, S; movz x3, #1;
        # S: sub x4, x4, #1; cbnz x4, H2; sub x2, x2, #1; b H1; after: cbz x19, trap; ret; trap: ret; pad
        nested = [("movz", 64, 19, 1), ("cbz", 64, 2, 10), ("bl",), ("ldr", 8, 1, 20, 0), ("cbz", 64, 1, 6),
                  ("movz", 64, 3, 1), ("sub", 64, 4, 4, 1), ("cbnz", 64, 4, 2), ("sub", 64, 2, 2, 1), ("b", 1),
                  ("cbz", 64, 19, 12), ("ret",), ("ret",)]
        self.assertEqual(self.prove(nested, 10).argument, "loop+value")
        with self.assertRaises(uf.Refused):
            self.prove(nested + [("movz", 64, 9, 0), ("b", 5)], 10)


class _Run:
    def __init__(self, visited, outcomes):
        self.visited, self.outcomes, self.calls = set(visited), set(outcomes), 0


class Coverage(unittest.TestCase):
    """equiv_test.coverage_verdict with rows given to the reader (no table file)."""

    def setUp(self):
        self._rows, uf._rows = uf._rows, {}
        uf._cache.clear()
        equiv_test.UNFLIPPABLE_USED.clear()

    def tearDown(self):
        uf._rows = self._rows
        uf._cache.clear()
        equiv_test.UNFLIPPABLE_USED.clear()

    def rows(self, code, *rows):
        uf._rows = {A: list(rows)}
        uf._cache.clear()

    def row(self, code, branch, never="taken", argument="value", digest=None):
        return uf.Row(A, branch, never, argument, digest or uf.code_digest(code, A))

    @staticmethod
    def runs(code):
        """Inputs that reach everything the entry can: both ways of the first test, the second never taken."""
        n = len(code) // 4
        everything = {A + 4 * k for k in range(n)} - {A + 4 * (n - 1)}
        outs = {(A + 4, True), (A + 4, False), (A + 0xC, False)}
        return [(k, {}, _Run(everything, outs)) for k in range(4)]

    def test_without_a_row_the_outcome_is_required(self):
        code = null_retest()
        v, d = equiv_test.coverage_verdict(code, A, self.runs(code))
        self.assertEqual(v, "inconclusive")
        self.assertIn("instructions ran", d)

    def test_a_proved_row_counts(self):
        code = null_retest()
        self.rows(code, self.row(code, A + 0xC))
        self.assertEqual(equiv_test.coverage_verdict(code, A, self.runs(code))[0], "pass")
        self.assertEqual(equiv_test.UNFLIPPABLE_USED[A], uf.rows_key([self.row(code, A + 0xC)]))

    def test_a_forged_row_is_refused(self):
        # a row for the first test, which the caller's state decides: its proof fails, so it counts for nothing
        code = null_retest()
        forged = self.row(code, A + 0x4)
        self.assertTrue(uf.row_problems(forged, code))
        self.rows(code, self.row(code, A + 0xC), forged)
        runs = [(k, {}, _Run({A + 4 * j for j in range(7)}, {(A + 4, False), (A + 0xC, False)})) for k in range(4)]
        v, d = equiv_test.coverage_verdict(code, A, runs)
        self.assertEqual(v, "inconclusive")
        self.assertIn("one way", d)
        # and a row that names another argument than its proof uses
        self.assertTrue(uf.row_problems(self.row(code, A + 0xC, argument="bit"), code))

    def test_a_stale_digest_is_refused(self):
        code = null_retest()
        stale = self.row(code, A + 0xC, digest=uf.code_digest(null_retest(STR_X1_X0_16), A))
        self.assertIn("stale", uf.row_problems(stale, code)[0])
        self.rows(code, stale)
        self.assertEqual(equiv_test.coverage_verdict(code, A, self.runs(code))[0], "inconclusive")

    def test_a_row_for_one_direction_does_not_cover_the_other(self):
        code = null_retest()
        self.assertTrue(uf.row_problems(self.row(code, A + 0xC, never="not taken"), code))
        self.rows(code, self.row(code, A + 0xC, never="not taken"))
        v, _ = equiv_test.coverage_verdict(code, A, self.runs(code))
        self.assertEqual(v, "inconclusive")
        self.assertEqual(uf.exempt(A, code).outcomes, frozenset())

    def test_one_row_covers_only_its_own_branch(self):
        # two branches no input takes (the second test here, and the range's): a row for one covers it alone
        code = words(CMP_W1_5, b_hi(A + 4, A + 0x14), CMP_W1_9, b_hi(A + 0xC, A + 0x18), RET, RET, BRK)
        self.rows(code, self.row(code, A + 0xC))
        ex = uf.exempt(A, code)
        self.assertEqual(ex.outcomes, {(A + 0xC, True)})
        self.assertEqual(ex.instructions, {A + 0x18})
        joined = null_retest()   # (another function's rows never reach this one: rows are by address)
        self.assertEqual(uf.exempt(A + 0x100, joined).outcomes, frozenset())
        runs = [(k, {}, _Run({A + 4 * j for j in range(6)}, {(A + 4, True), (A + 4, False), (A + 0xC, False)}))
                for k in range(4)]
        self.assertEqual(equiv_test.coverage_verdict(code, A, runs)[0], "pass")
        # the first branch both ways is still required: without its outcome `taken` the verdict is not a pass
        runs = [(k, {}, _Run({A + 4 * j for j in range(6)}, {(A + 4, False), (A + 0xC, False)})) for k in range(4)]
        self.assertEqual(equiv_test.coverage_verdict(code, A, runs)[0], "inconclusive")

    def test_a_run_that_takes_a_proved_impossible_outcome_refuses_the_verdict(self):
        # (review of #1235: once a pass that rested on nothing; a run taking the outcome a row proves impossible
        # shows the row or its prover wrong, so no verdict is given, whether or not it would have needed the row)
        code = null_retest()
        self.rows(code, self.row(code, A + 0xC))
        runs = [(k, {}, _Run({A + 4 * j for j in range(8)}, {(A + 4, True), (A + 4, False), (A + 0xC, False),
                                                              (A + 0xC, True)})) for k in range(4)]
        verdict, detail = equiv_test.coverage_verdict(code, A, runs)
        self.assertEqual(verdict, "inconclusive")
        self.assertIn(f"{A + 0xC:#x} taken", detail)
        self.assertNotIn(A, equiv_test.UNFLIPPABLE_USED)


class Callees(unittest.TestCase):
    """What a known callee returns (the module's docstring, "callees"): its own code, read by `callees`, bounds x0
    after the call. The fuzzer's instructions (tools/tests/test_unflippable_fuzz.py): every `bl` there goes to
    fz.CALLEE."""

    @staticmethod
    def pair(callee, caller):
        from tools.tests import test_unflippable_fuzz as fz
        code, _ = fz.assemble(caller)
        cc, _ = fz.assemble(callee, fz.CALLEE)
        return code, fz.A, (lambda t: cc if t == fz.CALLEE else None)

    def test_a_constant_returned(self):
        # callee: mov w0, #5; ret. caller: bl; cbz x0, (ret); ret; ret
        code, base, read = self.pair([("movz", 32, 0, 5), ("ret",)], [("bl",), ("cbz", 64, 0, 3), ("ret",), ("ret",)])
        self.assertEqual(uf.prove(code, base, base + 4, True, read).argument, "callee+value")
        with self.assertRaises(uf.Refused):
            uf.prove(code, base, base + 4, False, read)
        with self.assertRaises(uf.Refused):
            uf.prove(code, base, base + 4, True, lambda t: None)   # (no code for it: nothing known)

    def test_with_a_loop_summed_up(self):
        # callee: mov w0, #5; ret. caller: bl; a loop that leaves x0 alone (subs x1, x1, #1; b.ne); cbz x0; ret; ret.
        # The branch needs both: the loop summed up to reach the call, and the callee's result (the review of #1247)
        code, base, read = self.pair([("movz", 32, 0, 5), ("ret",)],
                                     [("bl",), ("subs", 64, 1, 1, 1), ("bcc", "ne", 1), ("cbz", 64, 0, 5),
                                      ("ret",), ("ret",)])
        self.assertEqual(uf.prove(code, base, base + 12, True, read).argument, "callee+loop+value")
        with self.assertRaises(uf.Refused) as e:
            uf.prove(code, base, base + 12, True, lambda t: None)
        reasons = str(e.exception)
        self.assertIn("; with loops summed up: ", reasons)
        self.assertIn("; with callee results: ", reasons)
        self.assertLess(reasons.index("with loops summed up"), reasons.index("with callee results"))
        # (the loop writes x0: the callee's result is forgotten, so nothing is proved)
        code, base, read = self.pair([("movz", 32, 0, 5), ("ret",)],
                                     [("bl",), ("subs", 64, 0, 0, 1), ("bcc", "ne", 1), ("cbz", 64, 0, 5),
                                      ("ret",), ("ret",)])
        with self.assertRaises(uf.Refused):
            uf.prove(code, base, base + 12, True, read)

    def test_with_a_spill_kept(self):
        # callee: mov w0, #5; ret. caller: bl; str x0, [sp, #8]; bl; ldr x1, [sp, #8]; cbz x1; ret; ret. The branch
        # needs both: the first call's result, and its slot kept across the second call
        code, base, read = self.pair([("movz", 32, 0, 5), ("ret",)],
                                     [("bl",), ("str", 8, 0, 31, 8), ("bl",), ("ldr", 8, 1, 31, 8), ("cbz", 64, 1, 6),
                                      ("ret",), ("ret",)])
        self.assertEqual(uf.prove(code, base, base + 16, True, read).argument, "callee+spill+value")
        with self.assertRaises(uf.Refused) as e:
            uf.prove(code, base, base + 16, True, lambda t: None)
        self.assertIn("; with spills kept: ", str(e.exception))
        self.assertIn("; with callee results: ", str(e.exception))
        # (the slot's address passed to the second call: the frame is not private, so nothing is proved)
        code, base, read = self.pair([("movz", 32, 0, 5), ("ret",)],
                                     [("bl",), ("str", 8, 0, 31, 8), ("addsp", 0, 8), ("bl",), ("ldr", 8, 1, 31, 8),
                                      ("cbz", 64, 1, 7), ("ret",), ("ret",)])
        with self.assertRaises(uf.Refused):
            uf.prove(code, base, base + 20, True, read)

    def test_every_return_counts(self):
        # callee: cbz x1, 3; mov w0, #5; ret; mov w0, #0; ret: 0 or 5
        callee = [("cbz", 64, 1, 3), ("movz", 32, 0, 5), ("ret",), ("movz", 32, 0, 0), ("ret",)]
        for test, provable in (([("cbz", 64, 0, 3)], False),                              # (0 is one of them)
                               ([("subs", 64, 31, 0, 9), ("bcc", "hi", 4)], True)):         # (neither is over 9)
            code, base, read = self.pair(callee, [("bl",)] + test + [("ret",), ("ret",)])
            at = base + 4 * len(test)
            if provable:
                self.assertIn("callee", uf.prove(code, base, at, True, read).argument.split("+"))
            else:
                with self.assertRaises(uf.Refused):
                    uf.prove(code, base, at, True, read)

    def test_the_width_read(self):
        # callee: mov x0, #-2 (all ones but bit 0): bit 63 is set, w0 is 0xfffffffe
        code, base, read = self.pair([("movn", 64, 0, 1), ("ret",)],
                                     [("bl",), ("tbz", 0, 63, 3), ("ret",), ("ret",)])
        self.assertIn("callee", uf.prove(code, base, base + 4, True, read).argument.split("+"))
        # callee: ldrb w0, [x20]: bit 31 is clear
        code, base, read = self.pair([("ldr", 1, 0, 20, 0), ("ret",)],
                                     [("bl",), ("tbnz", 0, 31, 3), ("ret",), ("ret",)])
        self.assertIn("callee", uf.prove(code, base, base + 4, True, read).argument.split("+"))
        with self.assertRaises(uf.Refused):
            uf.prove(code, base, base + 4, False, read)

    def test_what_gives_nothing(self):
        caller = [("bl",), ("cbz", 64, 0, 3), ("ret",), ("ret",)]
        for callee in ([("cbz", 64, 1, 3), ("movz", 32, 0, 5), ("ret",), ("btail",)],   # (a tail call out)
                       [("movz", 32, 0, 5), ("blr",), ("ret",)],                        # (another's result)
                       [("movr", 32, 0, 1), ("ret",)],                                  # (an argument)
                       [("movz", 32, 0, 5)]):                                           # (falls off its end)
            code, base, read = self.pair(callee, caller)
            with self.assertRaises(uf.Refused, msg=callee):
                uf.prove(code, base, base + 4, True, read)
        # caller: blr x16 (no address): nothing known, whatever is at the callee's
        code, base, read = self.pair([("movz", 32, 0, 5), ("ret",)], [("blr",), ("cbz", 64, 0, 3), ("ret",), ("ret",)])
        with self.assertRaises(uf.Refused):
            uf.prove(code, base, base + 4, True, read)

    def test_a_call_between_forgets_it(self):
        # caller: bl; bl; cbz x0: x0 is the second call's, which is the same callee here
        code, base, read = self.pair([("movz", 32, 0, 5), ("ret",)],
                                     [("bl",), ("movz", 64, 0, 0), ("blr",), ("cbz", 64, 0, 5), ("ret",), ("ret",)])
        with self.assertRaises(uf.Refused):
            uf.prove(code, base, base + 12, True, read)

    def test_both_reasons(self):
        # (review of #1247: a refusal gives the plain pass's reason and the callee pass's)
        code, base, read = self.pair([("movz", 32, 0, 5), ("ret",)], [("bl",), ("cbz", 64, 0, 3), ("ret",), ("ret",)])
        with self.assertRaises(uf.Refused) as e:
            uf.prove(code, base, base + 4, False, read)
        plain, _, called = str(e.exception).partition("; with callee results: ")
        self.assertIn("undecided from the function's entry", plain)
        self.assertIn("not taken on the path", called)

    def test_callee_only_when_a_bound_decided(self):
        # (review of #1247) a path the callee's result closes names `callee`; one closed by the code alone does not.
        # caller: bl; cbz x0 (never taken: 5); mov x9, #0; cbz x9 (always taken), so its not-taken needs no callee
        code, base, read = self.pair([("movz", 32, 0, 5), ("ret",)],
                                     [("bl",), ("cbz", 64, 0, 5), ("movz", 64, 9, 0), ("cbz", 64, 9, 5),
                                      ("ret",), ("ret",)])
        self.assertIn("callee", uf.prove(code, base, base + 4, True, read).argument.split("+"))
        self.assertNotIn("callee", uf.prove(code, base, base + 12, False, read).argument.split("+"))

    def test_a_proof_without_a_callee_is_what_it_was(self):
        def never(t):
            raise AssertionError("not read")
        self.assertEqual(uf.prove(RANGE, A, A + 0xC, True, never).argument, "value")
        code = words(LDR_X8_X0_8, 0xB4000040, BL_OUT, RET, BRK)   # (a call after it)
        self.assertEqual(uf.prove(code, A, A + 4, True, never).argument, "value")

    def test_a_callee_row_is_read_back(self):
        code, base, read = self.pair([("movz", 32, 0, 5), ("ret",)], [("bl",), ("cbz", 64, 0, 3), ("ret",), ("ret",)])
        row = uf.Row(base, base + 4, "taken", "callee+value", uf.code_digest(code, base))
        saved = uf.callee_code
        try:
            uf.callee_code = read
            self.assertEqual(uf.row_problems(row, code), [])
            uf.callee_code = lambda t: None
            self.assertTrue(uf.row_problems(row, code))
        finally:
            uf.callee_code = saved


class CalleeRuns(unittest.TestCase):
    """A function with a row that names `callee` judged end to end on tools/pcode_emu.py (the hand-assembled
    harness of tools/tests/test_equiv_guards.py): the emulator makes a callee's result up, so without the bound a run
    takes the outcome the row proves impossible and coverage refuses the verdict; with it (equiv_test.callee_bounds,
    pcode_emu.Machine.callee_results), the run keeps to the proof's model and the function reaches `behaves`
    (coordinator's decision on #1247)."""

    MOVZ_W0_5 = 0x528000A0   # mov w0, #5: the callee's whole body, with ret
    NOP = 0xD503201F

    def setUp(self):
        try:
            import pcode_emu
            from tools.tests import test_equiv_guards as gd
            if gd.pcode_emu is None:
                raise ImportError
        except ImportError:
            self.skipTest("pyelftools or capstone is not installed")
        self.pe, self.gd = pcode_emu, gd
        self.saved = dict(pcode_emu.OPNAMES), uf._rows, uf.callee_code
        pcode_emu.set_opcodes(gd.OPCODES)
        a = gd.A
        callee = words(self.MOVZ_W0_5, RET)
        uf.callee_code = lambda t: callee if t == a + gd.ACQUIRE else None   # (its code, at the first callee's)
        # mov x21, x30; bl callee; cbz w0, +20; mov x30, x21; nop; nop; ret; mov x30, x21; ret
        self.words = [gd.MOV_X21_LR, gd.bl(4, gd.ACQUIRE), gd.CBZ_W0_20, gd.MOV_LR_X21, gd.NOP, gd.NOP, gd.RET,
                      gd.MOV_LR_X21, gd.RET]
        self.code = words(*self.words)
        uf._rows = {}
        uf._cache.clear()
        equiv_test.UNFLIPPABLE_USED.clear()
        equiv_test.CALLEE_BOUNDS.clear()

    def tearDown(self):
        self.pe.OPNAMES.clear()
        self.pe.OPNAMES.update(self.saved[0])
        uf._rows, uf.callee_code = self.saved[1], self.saved[2]
        uf._cache.clear()
        equiv_test.UNFLIPPABLE_USED.clear()
        equiv_test.CALLEE_BOUNDS.clear()

    def oracle(self):
        """What equiv_test.callee_bounds reads of port_lift.Oracle: the original's code by address."""
        code, a = self.code, self.gd.A

        class Orig:
            @staticmethod
            def function(x):
                return code if x == a else None

        return type("O", (), {"orig": Orig})()

    def judge(self, bounded: bool):
        """Coverage of the function against itself on the inputs and one more: the call's result set to 0, as
        port_lift's search sets a call's result to take the other side of a branch."""
        gd, a = self.gd, self.gd.A
        bounds = equiv_test.callee_bounds(self.oracle(), a) if bounded else {}
        # (and one where callees write memory, which coverage requires of a function that calls)
        inputs = [(seed, {}) for seed in range(4)] + [(0, {("c", 1): 0}), (1, {self.pe.CLOBBER: 1})]
        agreed, results = [], []
        for seed, ovr in inputs:
            ms = []
            for _ in range(2):   # (the original's run and the lift's: the same words, each bounded alike)
                m = gd.machine(self.code, seed, ovr)
                m.callee_results = bounds
                m.run(a)
                ms.append(m)
            self.assertEqual(self.pe.compare(ms[0], ms[1], "x64"), "")
            agreed.append((seed, ovr, ms[0]))
            results.append(ms[0].results[0])
        return equiv_test.coverage_verdict(self.code, a, agreed), results

    def test_a_callee_row_reaches_behaves(self):
        a = self.gd.A
        proof = uf.prove(self.code, a, a + 8, True)
        self.assertIn("callee", proof.argument.split("+"))
        row = uf.Row(a, a + 8, "taken", proof.argument, uf.code_digest(self.code, a))
        self.assertEqual(uf.row_problems(row, self.code), [])
        uf._rows = {a: [row]}
        uf._cache.clear()
        # without the bound: the made-up 0 takes the branch the row proves never taken
        (v, d), results = self.judge(False)
        self.assertEqual(v, "inconclusive")
        self.assertIn("proves never happens", d)
        self.assertIn(0, results)
        # with it: every call returns what the callee's code can (5), and the verdict is a pass, so `behaves`
        self.assertEqual(equiv_test.callee_bounds(self.oracle(), a), {a + self.gd.ACQUIRE: {
            64: [(5, 5)], 32: [(5, 5)]}})
        (v, d), results = self.judge(True)
        self.assertEqual(v, "pass", d)
        self.assertEqual(set(results), {5})
        self.assertEqual(equiv_test.settle("control flow (a functional difference)", None, v, d)[0],
                         equiv_test.BEHAVES)
        self.assertEqual(equiv_test.UNFLIPPABLE_USED[a], uf.rows_key([row]))

    def test_through_the_oracle(self):
        """The real wiring (review of #1247): equiv_test.prepare sets port_lift.Oracle.callee_bounds, and
        Oracle.machine fills Machine.callee_results for the function under test (addr), and for no other machine."""
        import port_lift
        gd, a, code = self.gd, self.gd.A, self.code
        proof = uf.prove(code, a, a + 8, True)
        uf._rows = {a: [uf.Row(a, a + 8, "taken", proof.argument, uf.code_digest(code, a))]}
        uf._cache.clear()

        class Img:   # (what port_lift.Oracle reads of the original's image: the code at BASE, no relocations)
            data = code.ljust(0x1000, b"\0")
            relocs: dict = {}
            text = (0, 0x1000)
            rwdata = (0x1000, 0x2000)

            @staticmethod
            def pointer(off):
                return None

        class Orig:
            img = Img()

            @staticmethod
            def function(x):
                return code if x == a else None

        class Facts:
            import_name = staticmethod(gd.imports)

            @staticmethod
            def facts(x):
                return None

        db = {"ops": {**gd.cal.OPS, **gd.OPS}, "userops": {}, "opcodes": gd.OPCODES}
        oracle = port_lift.Oracle(Orig(), Facts(), db, 4)
        self.assertIsNone(oracle.callee_bounds)   # (every run as it was until equiv_test prepares it)

        def machine(ovr, addr):
            return oracle.machine(0, lambda x: a <= x < a + len(code),
                                  lambda x: int.from_bytes(code[x - a:x - a + 4], "little"), None, {},
                                  overrides=ovr, track=True, addr=addr)

        free = machine({("c", 1): 0}, a)
        self.assertEqual(free.callee_results, {})
        free.run(a)
        self.assertEqual(free.results[0], 0)   # (unprepared: the made-up 0 stands)
        equiv_test.prepare(oracle)
        m = machine({("c", 1): 0}, a)
        self.assertEqual(m.callee_results, {a + gd.ACQUIRE: {64: [(5, 5)], 32: [(5, 5)]}})
        m.run(a)
        self.assertEqual(m.results[0], 5)   # (the call's result drawn from inside what the callee returns)
        self.assertEqual(machine({}, None).callee_results, {})   # (a machine for no function under test)
        uf._rows = {}
        uf._cache.clear()
        equiv_test.CALLEE_BOUNDS.clear()
        self.assertEqual(machine({}, a).callee_results, {})   # (no row that names `callee`: nothing bounded)

    def test_without_a_callee_row_the_runs_are_as_they_were(self):
        a = self.gd.A
        self.assertEqual(equiv_test.callee_bounds(self.oracle(), a), {})   # (no row)
        _, free = self.judge(False)
        _, bounded = self.judge(True)
        self.assertEqual(free, bounded)
        self.assertIn(0, free)
        # a row of the same function that names no callee bounds nothing either
        row = uf.Row(a, a + 8, "taken", "callee+value", uf.code_digest(self.code, a))
        uf._rows = {a: [uf.Row(a, a + 8, "taken", "value", row.digest)]}   # (its proof fails: it counts for nothing)
        uf._cache.clear()
        equiv_test.CALLEE_BOUNDS.clear()
        self.assertEqual(uf.callee_results(a, self.code), {})

    def test_within(self):
        within = self.pe.within
        self.assertEqual(within(7, {64: [(0, 9)], 32: [(0, 9)]}), 7)               # (inside: kept)
        self.assertEqual(within(12, {64: [(0, 9)]}), 2)                             # (12 mod 10)
        self.assertEqual(within(12, {64: [(0, 9)]}), within(12, {64: [(0, 9)]}))     # (the same each time)
        self.assertEqual(within(0, {64: [(5, 5)], 32: [(5, 5)]}), 5)
        for v in (0, 1, 0xFFFFFFFF, 1 << 32, -1, 0x123456789):   # (both widths at once)
            x = within(v, {64: [(0, 0xFFFFFFFF), (1 << 63, (1 << 64) - 1)], 32: [(16, 31)]})
            self.assertTrue(x <= 0xFFFFFFFF or x >= 1 << 63, hex(x))
            self.assertTrue(16 <= x & 0xFFFFFFFF <= 31, hex(x))
        self.assertEqual(within(3, {64: [(0, 9)], 32: [(20, 30)]}), 3)              # (no value in both: as it was)


class Table(unittest.TestCase):
    def test_round_trip_and_key(self):
        import tempfile
        from pathlib import Path
        code = null_retest()
        r = uf.Row(A, A + 0xC, "taken", "value", uf.code_digest(code, A))
        with tempfile.TemporaryDirectory() as d:
            p = Path(d) / "t.csv"
            uf.write_table([r], p)
            self.assertEqual(uf.read_table(p), [r])
            self.assertTrue(p.read_text(encoding="utf-8").startswith("function,branch,never,argument,digest\n"))
        self.assertNotEqual(uf.rows_key([r]), uf.rows_key([uf.Row(A, A + 0xC, "not taken", "value", r.digest)]))

    def test_a_malformed_table_counts_for_nothing(self):
        import csv
        import tempfile
        from pathlib import Path
        with tempfile.TemporaryDirectory() as d:
            p = Path(d) / "t.csv"
            big = "x" * (csv.field_size_limit() + 1)
            p.write_text(f"function,branch,never,argument,digest\n{A:#x},{A + 0xC:#x},taken,value,{big}\n",
                         encoding="utf-8")
            with self.assertRaises(ValueError):        # (csv.Error inside: a field over the size limit)
                uf.read_table(p)
            saved = uf._rows
            try:
                uf._rows = None
                self.assertEqual(uf.rows_by_function(p), {})
            finally:
                uf._rows = saved

    def test_the_checks_note(self):
        import unflippable as cli
        code = null_retest()

        class Orig:
            sizes = {A: len(code)}

            @staticmethod
            def function(a):
                return code
        r = uf.Row(A, A + 0xC, "taken", "value", uf.code_digest(code, A))
        uf._cache.clear()
        self.assertEqual(cli.check(Orig, [r], {A: uf.rows_key([r])}), [])
        self.assertTrue(cli.check(Orig, [], {A: uf.rows_key([r])}))            # a row the verdict rests on deleted
        self.assertTrue(cli.check(Orig, [r, r], {}))                            # listed twice
        bad = uf.Row(A, A + 0x4, "taken", "value", r.digest)
        self.assertTrue(cli.check(Orig, [bad], {}))                             # a row whose proof fails

    def test_the_check_is_a_report(self):
        # (owner, 2026-12-15, decision 7: the problems are listed and the run exits 0; an unreadable table, 1)
        from unittest import mock
        import unflippable as cli
        with mock.patch.object(cli, "original", lambda version: None), \
                mock.patch.object(cli, "notes", lambda: {}), \
                mock.patch.object(cli, "check", lambda orig, rows, verdicts: ["0x1000: a problem"]), \
                mock.patch.object(uf, "read_table", lambda: []), mock.patch("builtins.print") as out:
            self.assertEqual(cli.main(["--check"]), 0)
        said = [c[0][0] for c in out.call_args_list if c[0]]
        self.assertIn("0x1000: a problem", said)
        self.assertIn("a report", said[-1])

        def unreadable():
            raise ValueError("bad row")
        with mock.patch.object(cli, "original", lambda version: None), \
                mock.patch.object(uf, "read_table", unreadable), mock.patch("builtins.print"):
            self.assertEqual(cli.main(["--check"]), 1)



class Spills(unittest.TestCase):
    """A value spilled to the frame and loaded back after a call (the module's docstring, "spills"). Functions in the
    fuzzer's specs (tools/tests/test_unflippable_fuzz.py: subsp, addspsp, addsp, stpx, ldpx; 31 as a base is sp)."""

    @staticmethod
    def code(items):
        from tools.tests import test_unflippable_fuzz as fz
        return fz.assemble(items)[0], fz.A

    def prove(self, items, at, taken=True):
        code, a = self.code(items)
        return uf.prove(code, a, a + 4 * at, taken)

    @staticmethod
    def spilled(mid, store=("str", 8, 0, 31, 8), load=("ldr", 8, 1, 31, 8)):
        # sub sp, sp, #32; cbz x0, out; [store x0 to the frame]; [mid]; [load it into x1]; cbz x1, out;
        # add sp, sp, #32; ret; out: ret. x1 is x0 as it was before the calls, so not zero.
        items = [("subsp", 32), ("cbz", 64, 0, None), store, *mid, load, ("cbz", 64, 1, None), ("addspsp", 32),
                 ("ret",), ("ret",)]
        return [x[:-1] + (len(items) - 1,) if x[-1] is None else x for x in items], len(items) - 4

    def test_a_spill_carries_a_fact_across_calls(self):
        items, at = self.spilled([("bl",), ("bl",)])
        self.assertEqual(self.prove(items, at).argument, "spill+value")
        code, a = self.code(items)
        g = uf._graph(code, a)
        self.assertTrue(uf._private_frame(g))
        with self.assertRaises(uf.Refused):   # (the paths alone: the load after the call is a new value)
            uf._prove(g, at, True, None, False)
        with self.assertRaises(uf.Refused):   # (and it can be zero no more than before: the other way is open)
            self.prove(items, at, False)

    def test_a_pair(self):
        for store, load in ((("stpx", 2, 0, 31, 0), ("ldpx", 2, 1, 31, 0)),    # (x0 the pair's second half)
                            (("stpx", 0, 2, 31, 8), ("ldr", 8, 1, 31, 8)),     # (a pair stored, one half loaded)
                            (("str", 8, 0, 31, 8), ("ldpx", 1, 2, 31, 8))):    # (one stored, a pair loaded)
            with self.subTest(store=store, load=load):
                items, at = self.spilled([("bl",)], store, load)
                if load[0] == "ldpx" and store[0] == "str":
                    with self.assertRaises(uf.Refused):   # (the pair's other half was not that store's)
                        self.prove(items, at)
                else:
                    self.assertEqual(self.prove(items, at).argument, "spill+value")

    def test_four_bytes_of_a_value_whose_upper_half_is_zero(self):
        # (mov w0, w0 first: then 4 bytes hold it whole)
        items, at = self.spilled([("bl",)], ("str", 4, 0, 31, 8), ("ldr", 4, 1, 31, 8))
        items.insert(1, ("movr", 32, 0, 0))
        items = [x[:-1] + (x[-1] + 1,) if x[0] == "cbz" else x for x in items]
        self.assertEqual(self.prove(items, at + 1, True).argument, "spill+value")

    def test_what_breaks_it(self):
        for name, mid in (("the slot's address passed to the call", [("addsp", 0, 8), ("bl",)]),
                          ("an address in the frame stored away", [("addsp", 3, 16), ("str", 8, 3, 20, 0), ("bl",)]),
                          ("an address in the frame kept in a callee-saved register and passed later",
                           [("addsp", 19, 0), ("bl",), ("movr", 64, 0, 19), ("bl",)]),
                          ("sp above the slot at the call", [("addspsp", 32), ("bl",), ("subsp", 32)]),
                          ("the function's own store over the slot", [("addsp", 9, 8), ("str", 8, 31, 9, 0), ("bl",)])):
            with self.subTest(name):
                items, at = self.spilled(mid)
                code, a = self.code(items)
                self.assertEqual(uf._private_frame(uf._graph(code, a)), "address" not in name)
                with self.assertRaises(uf.Refused):
                    self.prove(items, at)

    def test_an_escape_on_another_path_counts(self):
        # cbz x2 over `add x0, sp, #8; bl`: the frame escapes on one path, so no path keeps it
        items, at = self.spilled([("cbz", 64, 2, 6), ("addsp", 0, 8), ("bl",), ("bl",)])
        code, a = self.code(items)
        self.assertFalse(uf._private_frame(uf._graph(code, a)))
        with self.assertRaises(uf.Refused):
            self.prove(items, at)

    def test_a_block_with_no_way_in_counts(self):
        # a landing pad after the last ret: add x0, sp, #8; bl; b <the test of x0>. Entered there, a callee is
        # given the slot's address (and may keep it), then the path from the test on spills, calls and reloads
        # without passing the pad: the frame is not private.
        items, at = self.spilled([("bl",)])
        self.assertEqual(self.prove(items, at).argument, "spill+value")
        pad = items + [("addsp", 0, 8), ("bl",), ("b", 1)]
        code, a = self.code(pad)
        self.assertFalse(uf._private_frame(uf._graph(code, a)))
        with self.assertRaises(uf.Refused) as e:
            self.prove(pad, at)
        self.assertNotIn("with spills kept", str(e.exception))   # (not tried: the frame escapes)

    def test_both_reasons(self):
        items, at = self.spilled([("bl",), ("str", 8, 31, 31, 8), ("bl",)])   # (a store over the slot)
        with self.assertRaises(uf.Refused) as e:
            self.prove(items, at)
        self.assertIn("; with spills kept: ", str(e.exception))

    def test_a_proof_without_a_spill_is_what_it_was(self):
        # the same test twice with no call between: the paths prove it, and the argument names no spill
        items = [("subsp", 32), ("cbz", 64, 0, 6), ("str", 8, 0, 31, 8), ("ldr", 8, 1, 31, 8), ("cbz", 64, 1, 6),
                 ("addspsp", 32), ("ret",)]
        self.assertEqual(self.prove(items, 4).argument, "value")

    def test_a_spill_row_is_read_back(self):
        items, at = self.spilled([("bl",)])
        code, a = self.code(items)
        row = uf.Row(a, a + 4 * at, "taken", "spill+value", uf.code_digest(code, a))
        self.assertEqual(uf.row_problems(row, code), [])
        self.assertEqual(uf.exempt(a, code, [row]).outcomes, {(a + 4 * at, True)})
        wrong = uf.Row(a, a + 4 * at, "taken", "value", uf.code_digest(code, a))
        self.assertTrue(uf.row_problems(wrong, code))

if __name__ == "__main__":
    unittest.main()
