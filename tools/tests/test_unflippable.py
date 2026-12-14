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
            uf._prove(g, at, True, False)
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
