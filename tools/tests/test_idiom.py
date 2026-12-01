"""tools/idiom.py's abstraction, alignment and search on made-up instruction streams (no game data)."""

import struct
import unittest

from tools.tests import _path  # noqa: F401
import idiom


def toks(*lines):
    """Exact tokens of (mnemonic, operands) lines written as 'mnemonic operands'."""
    return idiom.exact_tokens([tuple((ln.split(" ", 1) + [""])[:2]) for ln in lines])


class Abstraction(unittest.TestCase):
    def test_targets_and_pages_are_blanked(self):
        t = toks("adrp x8, #0x7101cba000", "ldr x8, [x8, #0x88]", "bl #0x7100000250", "b.ne #0x7100001000",
                 "cbz w8, #0x40", "tbnz w0, #0, #0x50")
        self.assertEqual(t, ["adrp x8, <pg>", "ldr x8, [x8, #lo]", "bl <t>", "b.ne <t>", "cbz w8, <t>",
                             "tbnz w0, #0, <t>"])

    def test_our_zero_lo12_reads_like_the_originals(self):
        ours = toks("adrp x8, #0", "ldr x8, [x8]")
        orig = toks("adrp x8, #0x7101cba000", "ldr x8, [x8, #0x88]")
        self.assertEqual(ours, orig)

    def test_page_register_overwritten(self):
        t = toks("adrp x8, #0x1000", "ldr x8, [x8, #0x10]", "ldr w9, [x8, #0x10]")
        self.assertEqual(t[2], "ldr w9, [x8, #0x10]")  # x8 holds a loaded pointer now, not a page

    def test_levels(self):
        self.assertEqual(idiom.level_token("ldr w8, [x19, #0x30]", 1), "ldr w, [x, #m]")
        self.assertEqual(idiom.level_token("cmp w10, #1", 1), "cmp w, #1")
        self.assertEqual(idiom.level_token("cmp w10, #1", 2), "cmp w, #i")
        self.assertEqual(idiom.level_token("fcsel s0, s9, s0, ls", 1), "fcsel s, s, s, ls")
        self.assertEqual(idiom.level_token("mov w8, wzr", 1), "mov w, wzr")
        self.assertEqual(idiom.level_token("mov x0, #0x10", 1), "mov x, #0x10")  # 0x10 is not register x10

    def test_canon_renames_consistently(self):
        a = idiom.canon(["ldr w8, [x0]", "orr w8, w8, w9"])
        b = idiom.canon(["ldr w10, [x1]", "orr w10, w10, w11"])
        c = idiom.canon(["ldr w10, [x1]", "orr w10, w11, w10"])
        self.assertEqual(a, b)
        self.assertNotEqual(a, c)

    def test_canon_offsets(self):
        a = ["ldr w8, [x0, #0x10]"]
        b = ["ldr w8, [x0, #0x18]"]
        self.assertNotEqual(idiom.canon(a), idiom.canon(b))
        self.assertEqual(idiom.canon(a, offsets=False), idiom.canon(b, offsets=False))

    def test_disassemble_handles_undecodable_words(self):
        words = [0xD503201F, 0x00000000, 0xD65F03C0]  # nop, udf-or-invalid, ret
        insns = idiom.disassemble(b"".join(struct.pack("<I", w) for w in words))
        self.assertEqual(len(insns), 3)
        self.assertEqual(insns[0][0], "nop")
        self.assertEqual(insns[2][0], "ret")


class Regions(unittest.TestCase):
    def test_instruction_choice(self):
        orig = toks("bl #0x10", "mvn w8, w0", "and w0, w8, #1", "ret")
        ours = toks("bl #0x10", "eor w8, w0, #1", "and w0, w8, #1", "ret")
        self.assertEqual(idiom.regions(orig, ours), [idiom.Region("replace", 1, 2, 1, 2)])

    def test_constant(self):
        orig = toks("sub w10, w10, #3", "cmp w10, #1", "b.hi #0x40")
        ours = toks("sub w10, w10, #3", "cmp w10, #2", "b.hs #0x40")
        self.assertEqual(idiom.regions(orig, ours), [idiom.Region("replace", 1, 3, 1, 3)])

    def test_swapped_operands_found(self):
        orig = toks("ldr w8, [x1]", "ldr w10, [x0, #0x70]", "orr w8, w8, w10", "ret")
        ours = toks("ldr w8, [x1]", "ldr w10, [x0, #0x70]", "orr w8, w10, w8", "ret")
        self.assertEqual(idiom.regions(orig, ours), [idiom.Region("registers", 2, 3, 2, 3)])

    def test_swapped_compare_far_from_its_definitions(self):
        orig = toks("ldr x21, [x19, #0x30]", "bl #0x100", "mov v0.16b, v8.16b", "nop", "nop", "cmp x21, x0")
        ours = toks("ldr x21, [x19, #0x30]", "bl #0x100", "mov v0.16b, v8.16b", "nop", "nop", "cmp x0, x21")
        self.assertEqual(idiom.regions(orig, ours), [idiom.Region("registers", 5, 6, 5, 6)])

    def test_register_allocation_alone_is_not_a_region(self):
        orig = toks("ldr w8, [x1]", "ldr w10, [x0, #0x70]", "orr w8, w8, w10", "str w8, [x0]")
        ours = toks("ldr w9, [x1]", "ldr w11, [x0, #0x70]", "orr w9, w9, w11", "str w9, [x0]")
        self.assertEqual(idiom.regions(orig, ours), [])

    def test_call_results(self):
        orig = toks("mov x0, x19", "bl #0x10", "cmp x0, x20")
        ours = toks("mov x0, x19", "bl #0x10", "cmp x20, x0")
        self.assertEqual(idiom.regions(orig, ours), [idiom.Region("registers", 2, 3, 2, 3)])

    def test_insertion(self):
        orig = toks("ldr w8, [x0]", "add w8, w8, #1", "ret")
        ours = toks("ldr w8, [x0]", "and w8, w8, #0xff", "add w8, w8, #1", "ret")
        self.assertEqual(idiom.regions(orig, ours), [idiom.Region("insert", 1, 1, 1, 2)])

    def test_windows(self):
        r = idiom.Region("replace", 5, 6, 5, 6)
        w = idiom.windows(20, r, 2)
        self.assertEqual(w[0], (3, 8))
        self.assertIn((4, 6), w)
        self.assertIn((5, 7), w)
        self.assertTrue(all(hi - lo >= 2 for lo, hi in w))
        self.assertEqual(idiom.windows(20, idiom.Region("insert", 3, 3, 3, 4), 1), [(2, 4)])
        self.assertEqual(idiom.windows(20, idiom.Region("insert", 0, 0, 0, 1), 1), [])  # one instruction at most


class Search(unittest.TestCase):
    def corpus(self):
        c = idiom.Corpus()
        c.add(0x1000, toks("ldr w8, [x0, #0x10]", "mvn w8, w8", "and w0, w8, #1", "ret"))
        c.add(0x2000, toks("bl #0x20", "mvn w8, w0", "and w0, w8, #1", "ret"))
        c.add(0x3000, toks("bl #0x20", "mvn w9, w0", "and w0, w9, #1", "ret"))
        c.add(0x4000, toks("bl #0x20", "eor w8, w0, #1", "and w0, w8, #1", "ret"))
        c.sources = {0x2000: "src/game/A.cpp", 0x3000: "src/lifted/l.cpp"}
        return c

    def test_find_and_levels(self):
        c = self.corpus()
        want = toks("bl #0x99", "mvn w8, w0")
        self.assertEqual(sorted(c.find(want, 1)), [(0x2000, 0), (0x3000, 0)])
        self.assertEqual(c.find(toks("cmp w8, #3", "b.hi #0"), 1), [])

    def test_level_two_ignores_constants(self):
        c = idiom.Corpus()
        c.add(0x1000, toks("sub w8, w8, #3", "cmp w8, #1", "b.hi #0x10"))
        self.assertEqual(c.find(toks("sub w8, w8, #4", "cmp w8, #1"), 1), [])
        self.assertEqual(c.find(toks("sub w8, w8, #4", "cmp w8, #1"), 2), [(0x1000, 0)])

    def test_windows_do_not_cross_functions(self):
        c = idiom.Corpus()
        c.add(0x1000, toks("nop", "ret"))
        c.add(0x2000, toks("mvn w8, w0", "ret"))
        self.assertEqual(c.find(toks("ret", "mvn w8, w0"), 1), [])

    def test_skip_and_rank(self):
        c = self.corpus()
        want = toks("bl #0x99", "mvn w8, w0", "and w0, w8, #1")
        hits = c.find(want, 1, skip=0x3000)
        self.assertEqual(hits, [(0x2000, 0)])
        ranked = idiom.rank(c, {}, c.find(want, 1), want)
        best = max(ranked.items(), key=lambda kv: kv[1][0])[0]
        self.assertEqual(best, 0x2000)  # hand-written over generated, same pattern
        self.assertTrue(ranked[0x3000][0][1])  # w9 for w8 is the same register pattern

    def test_pickle_round_trip(self):
        import pickle
        c = self.corpus()
        c2 = pickle.loads(pickle.dumps(c))
        self.assertEqual(c2.find(toks("bl #0", "mvn w8, w0"), 1), c.find(toks("bl #0", "mvn w8, w0"), 1))


class Lines(unittest.TestCase):
    def test_parse_objdump_lines(self):
        text = "\n".join([
            "x.o:\tfile format ELF64-aarch64-little",
            "Disassembly of section .text._Z1fv:",
            "0000000000000000 _Z1fv:",
            "; C:\\src\\game\\A.cpp:12",
            "       0:      \tsub\tsp, sp, #16",
            "       4:      \tmov\tw0, wzr",
            "; C:\\src\\game\\A.cpp:13",
            "       8:      \tret",
            "0000000000000000 <_Z1gv>:",
            "; /inc/B.h:7",
            "       0:      \tret",
        ])
        got = idiom.parse_objdump_lines(text)
        self.assertEqual(got["_Z1fv"], {0: ("C:\\src\\game\\A.cpp", 12), 4: ("C:\\src\\game\\A.cpp", 12),
                                        8: ("C:\\src\\game\\A.cpp", 13)})
        self.assertEqual(got["_Z1gv"], {0: ("/inc/B.h", 7)})

    def test_generated(self):
        self.assertTrue(idiom.is_generated("src/lifted/lifted_001.cpp"))
        self.assertFalse(idiom.is_generated("src/game/A.cpp"))


if __name__ == "__main__":
    unittest.main()
