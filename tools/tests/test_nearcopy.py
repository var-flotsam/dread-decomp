"""tools/nearcopy.py's normalisation, reference extraction, ranking and land mode on hand-assembled
AArch64 words and made-up sources (no game data)."""

import contextlib
import io
import re
import struct
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401
import nearcopy

RET = 0xD65F03C0
NOP = 0xD503201F


def bl(pc, target):
    return 0x94000000 | (((target - pc) >> 2) & 0x3FFFFFF)


def b(pc, target):
    return 0x14000000 | (((target - pc) >> 2) & 0x3FFFFFF)


def adrp(rd, pc, target):
    imm = ((target & ~0xFFF) - (pc & ~0xFFF)) >> 12
    return 0x90000000 | ((imm & 3) << 29) | (((imm >> 2) & 0x7FFFF) << 5) | rd


def add_imm(rd, rn, imm):
    return 0x91000000 | (imm << 10) | (rn << 5) | rd


def ldr_x(rt, rn, off):
    return 0xF9400000 | ((off // 8) << 10) | (rn << 5) | rt


def str_x(rt, rn, off):
    return 0xF9000000 | ((off // 8) << 10) | (rn << 5) | rt


def ldr_w(rt, rn, off):
    return 0xB9400000 | ((off // 4) << 10) | (rn << 5) | rt


def movz(rd, imm):
    return 0xD2800000 | (imm << 5) | rd


def b_cond(off, cond=0):
    return 0x54000000 | (((off >> 2) & 0x7FFFF) << 5) | cond


def cbz(rt, off):
    return 0xB4000000 | (((off >> 2) & 0x7FFFF) << 5) | rt


def code(*words):
    return struct.pack(f"<{len(words)}I", *words)


class Norm(unittest.TestCase):
    def test_masks_branch_and_call_targets(self):
        a = nearcopy.norm(code(bl(0, 0x1000), b(4, 0x2000), b_cond(8), cbz(0, 8)))
        z = nearcopy.norm(code(bl(0, 0x5000), b(4, 0x9000), b_cond(16), cbz(0, 20)))
        self.assertEqual(a, z)

    def test_masks_adrp_page_add_and_unsigned_offsets(self):
        a = nearcopy.norm(code(adrp(8, 0, 0x10000), add_imm(8, 8, 0x10), ldr_x(0, 8, 0x18), str_x(1, 0, 8)))
        z = nearcopy.norm(code(adrp(8, 0, 0x70000), add_imm(8, 8, 0x40), ldr_x(0, 8, 0x80), str_x(1, 0, 16)))
        self.assertEqual(a, z)

    def test_keeps_registers_and_other_immediates(self):
        self.assertNotEqual(nearcopy.norm(code(adrp(8, 0, 0)))[0], nearcopy.norm(code(adrp(9, 0, 0)))[0])
        self.assertNotEqual(nearcopy.norm(code(ldr_x(0, 8, 8))), nearcopy.norm(code(ldr_x(0, 9, 8))))
        self.assertNotEqual(nearcopy.norm(code(movz(0, 1))), nearcopy.norm(code(movz(0, 2))))
        self.assertNotEqual(nearcopy.norm(code(bl(0, 8))), nearcopy.norm(code(b(0, 8))))

    def test_other_words_untouched(self):
        self.assertEqual(nearcopy.norm(code(RET, NOP)), [RET, NOP])


class Refs(unittest.TestCase):
    BASE = 0x7100004000

    def test_calls_outside_the_function_only(self):
        pc = self.BASE
        body = code(bl(pc, 0x7100009000), b(pc + 4, pc + 8), RET, b(pc + 12, 0x7100001000))
        self.assertEqual(nearcopy.refs(pc, body), [0x7100009000, 0x7100001000])

    def test_backward_call(self):
        self.assertEqual(nearcopy.refs(self.BASE, code(bl(self.BASE, self.BASE - 0x100))), [self.BASE - 0x100])

    def test_adrp_add_and_ldr(self):
        pc = self.BASE
        body = code(adrp(8, pc, 0x7100123000), add_imm(0, 8, 0x456),
                    adrp(9, pc + 8, 0x7100200000), ldr_x(1, 9, 0x18), ldr_w(2, 9, 0x24))
        # the 64-bit ldr scales its offset by 8, the 32-bit one by 4; the first load overwrites x1 only
        self.assertEqual(nearcopy.refs(pc, body), [0x7100123456, 0x7100200018, 0x7100200024])

    def test_page_forgotten_once_overwritten(self):
        pc = self.BASE
        body = code(adrp(8, pc, 0x7100123000), add_imm(8, 8, 0x10), add_imm(0, 8, 0x20))
        self.assertEqual(nearcopy.refs(pc, body), [0x7100123010])

        body = code(adrp(8, pc, 0x7100123000), ldr_x(8, 8, 0x10), ldr_x(0, 8, 0x20))
        self.assertEqual(nearcopy.refs(pc, body), [0x7100123010])

    def test_store_keeps_the_page(self):
        pc = self.BASE
        body = code(adrp(8, pc, 0x7100123000), str_x(8, 8, 0x10), ldr_x(0, 8, 0x20))
        self.assertEqual(nearcopy.refs(pc, body), [0x7100123010, 0x7100123020])

    def test_simd_q_load_scaled_by_16(self):
        pc = self.BASE
        ldr_q = 0x3DC00000 | (2 << 10) | (8 << 5) | 0  # ldr q0, [x8, #0x20]
        self.assertEqual(nearcopy.refs(pc, code(adrp(8, pc, 0x7100123000), ldr_q)), [0x7100123020])

    def test_simd_load_keeps_the_page(self):
        pc = self.BASE
        ldr_q = 0x3DC00000 | (2 << 10) | (8 << 5) | 8  # ldr q8, [x8, #0x20]: writes v8, not x8
        self.assertEqual(nearcopy.refs(pc, code(adrp(8, pc, 0x7100123000), ldr_q, add_imm(0, 8, 4))),
                         [0x7100123020, 0x7100123004])

    def test_negative_page(self):
        pc = 0x7100800000
        self.assertEqual(nearcopy.refs(pc, code(adrp(0, pc, 0x7100100000), add_imm(0, 0, 8))), [0x7100100008])


class DefiningFile(unittest.TestCase):
    def setUp(self):
        nearcopy._defining.clear()   # it caches each address's answer
        self.addCleanup(nearcopy._defining.clear)

    def grep(self, lines):
        out = subprocess.CompletedProcess([], 0, stdout="".join(l + "\n" for l in lines), stderr="")
        return mock.patch.object(nearcopy.subprocess, "run", lambda *a, **k: out)

    def test_hand_written_before_generated(self):
        with self.grep(["src/lifted/x.cpp:3:void fn_7100000100() {",
                        "src/game/A.cpp:9:void fn_7100000100(int a) {"]):
            self.assertEqual(nearcopy.defining_file(0x7100000100), "src/game/A.cpp")

    def test_declarations_comments_and_callees_skipped(self):
        with self.grep(["src/a.cpp:1:void fn_7100000100();",
                        "src/b.cpp:2:int x = 0;  // see 7100000100",
                        "src/c.cpp:3:    callee_7100000100(x)"]):
            self.assertEqual(nearcopy.defining_file(0x7100000100), "?")

    def test_clone_template_counts(self):
        with self.grep(["src/clones/c.cpp:5:template struct UnkClone_fn_7100000100<int>;"]):
            self.assertEqual(nearcopy.defining_file(0x7100000100), "src/clones/c.cpp")


class FakeOriginal:
    def __init__(self, funcs):
        self.funcs = funcs
        self.sizes = {a: len(c) for a, c in funcs.items()}

    def function(self, a):
        return self.funcs[a]


class Main(unittest.TestCase):
    O1, O2, U1, U2, U3 = 0x7100010000, 0x7100010100, 0x7100020000, 0x7100020100, 0x7100020200

    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        root = Path(self.tmp.name)
        (root / "data" / "functions").mkdir(parents=True)
        body = [movz(0, 1), movz(1, 2), movz(2, 3), movz(3, 4), movz(4, 5), movz(5, 6), movz(6, 7), movz(7, 8)]
        o1 = body + [bl(self.O1 + 32, 0x7100000500), RET]
        o2 = [NOP] * 9 + [RET]
        u1 = body + [bl(self.U1 + 32, 0x7100000500), RET]          # identical to O1 after masking, same callee
        u2 = body[:7] + [movz(7, 9), bl(self.U2 + 32, 0x7100000600), RET]  # one word differs, other callee
        u3 = [movz(0, 0x99)] * 10                                    # no chunk in common
        funcs = {self.O1: code(*o1), self.O2: code(*o2), self.U1: code(*u1), self.U2: code(*u2), self.U3: code(*u3)}
        lines = ["address,size,name,name_source,subsystem,status"]
        for a, st in ((self.O1, "O"), (self.O2, "O"), (self.U1, "U"), (self.U2, "U"), (self.U3, "U")):
            lines.append(f"0x{a:x},{len(funcs[a])},fn_{a:x},unknown,game,{st}")
        (root / "data" / "functions" / "main_00.csv").write_text("\n".join(lines) + "\n")
        self.patches = [mock.patch.object(nearcopy, "ROOT", root),
                        mock.patch.object(nearcopy.asmdiff, "Original", lambda version: FakeOriginal(funcs)),
                        mock.patch.object(nearcopy, "defining_file", lambda a: "src/x.cpp")]
        for p in self.patches:
            p.start()

    def tearDown(self):
        for p in self.patches:
            p.stop()
        self.tmp.cleanup()

    def run_main(self, *argv):
        out, err = io.StringIO(), io.StringIO()
        with mock.patch.object(sys, "argv", ["nearcopy.py", "--version", "0.0.0", *argv]), \
                contextlib.redirect_stdout(out), contextlib.redirect_stderr(err):
            self.assertEqual(nearcopy.main(), 0)
        return out.getvalue().splitlines(), err.getvalue()

    def test_ranking(self):
        lines, err = self.run_main("7100020000", "7100030000")
        self.assertIn("2 candidates: 1 at 100%, 1 at 90-99%", err)
        self.assertEqual(lines[1].split(), ["100.0%", "40", "U=0x7100020000", "O=0x7100010000", "refs=0", "src/x.cpp"])
        self.assertEqual(lines[2].split()[0], "90.0%")
        self.assertIn("refs=1", lines[2])

    def test_range_and_min_size(self):
        lines, err = self.run_main("7100020100", "7100020200")
        self.assertEqual(len(lines), 2)
        self.assertIn("1 candidates", err)
        lines, err = self.run_main("7100020000", "7100030000", "--min", "44")
        self.assertIn("0 candidates", err)

    def test_refs_mode(self):
        lines, _ = self.run_main("--refs", f"{self.U2:x}", f"{self.O1:x}")
        self.assertEqual(lines, ["  0 U 0x7100000600  O 0x7100000500   <- differs"])

    def test_m_functions_are_ranked_too(self):
        csv_path = Path(self.tmp.name) / "data" / "functions" / "main_00.csv"
        csv_path.write_text(csv_path.read_text().replace(",U\n", ",m\n", 1))
        lines, err = self.run_main("7100020000", "7100030000")
        self.assertIn("2 candidates", err)
        self.assertEqual(lines[1].split()[2], "m=0x7100020000")
        lines, err = self.run_main("7100020000", "7100030000", "--status", "U")
        self.assertIn("1 candidates", err)


# ---- the land mode ----------------------------------------------------------------------------------------

P, C, X, Y = 0x7100010000, 0x7100020000, 0x7100000500, 0x7100000600   # partner, copy, their callees
REAL_FILE_PROBLEMS = nearcopy.file_problems   # Land patches it


def call_body(pc, callee, off=0x10, extra=0):
    """Load a field, call a callee, `extra` more instructions: the code a partner and its copy share."""
    return code(ldr_x(0, 0, off), bl(pc + 4, callee), *[movz(1, k) for k in range(extra)], RET)


class Masked(unittest.TestCase):
    def test_targets_masked_struct_offsets_kept(self):
        self.assertEqual(nearcopy.masked(P, call_body(P, X)), nearcopy.masked(C, call_body(C, Y)))
        self.assertNotEqual(nearcopy.masked(P, call_body(P, X)), nearcopy.masked(C, call_body(C, X, off=0x18)))
        # norm() masks the offset too: the two are near copies, not exact ones
        self.assertEqual(nearcopy.norm(call_body(P, X)), nearcopy.norm(call_body(C, X, off=0x18)))

    def test_a_branch_inside_the_function_is_kept_one_out_masked(self):
        self.assertEqual(nearcopy.masked(P, code(b(P, P + 4), RET)), [b(P, P + 4), RET])
        self.assertEqual(nearcopy.masked(P, code(b(P, X), RET)), [0x14000000, RET])

    def test_a_page_and_its_offset_are_masked(self):
        a = nearcopy.masked(P, code(adrp(8, P, 0x7100123000), ldr_x(0, 8, 0x18), ldr_x(1, 0, 0x20)))
        z = nearcopy.masked(C, code(adrp(8, C, 0x7100456000), ldr_x(0, 8, 0x40), ldr_x(1, 0, 0x20)))
        self.assertEqual(a, z)
        self.assertNotEqual(a, nearcopy.masked(C, code(adrp(8, C, 0x7100456000), ldr_x(0, 8, 0x40), ldr_x(1, 0, 0x28))))


def rows(*entries):
    return [{"address": f"0x{a:x}", "size": str(n), "status": st} for a, n, st in entries]


class ExactCopies(unittest.TestCase):
    def test_partners_with_equal_offsets_first(self):
        far, near = 0x7100030000, 0x7100040000
        funcs = {P: call_body(P, X, off=0x18), near: call_body(near, X), C: call_body(C, Y), far: counter_code()}
        got = nearcopy.exact_copies(FakeOriginal(funcs), rows((P, 12, "O"), (near, 12, "O"), (C, 12, "m"), (far, 12, "U")))
        self.assertEqual([(c.address, c.status) for c in got], [(C, "m")])
        self.assertEqual(got[0].partners, [(near, 1, True), (P, 1, False)])

    def test_statuses_and_size(self):
        funcs = {P: call_body(P, X), C: call_body(C, Y)}
        self.assertEqual(nearcopy.exact_copies(FakeOriginal(funcs), rows((P, 12, "O"), (C, 12, "O"))), [])
        self.assertEqual(nearcopy.exact_copies(FakeOriginal(funcs), rows((P, 12, "O"), (C, 12, "U")), ("m",)), [])
        self.assertEqual(nearcopy.exact_copies(FakeOriginal(funcs), rows((P, 12, "O"), (C, 12, "U")), min_size=16), [])


def counter_code():
    return code(movz(0, 1), movz(1, 2), RET)


class Reading(unittest.TestCase):
    TEXT = ("#include \"types.h\"\n"
            "void fn_7100010000(void* self);\n"
            "static int x = fn_7100010000(0) + 1;  // fn_7100010000( in a comment\n"
            "\n"
            "// Calls it.\n"
            "void fn_7100010000(void* self)\n"
            "{\n"
            "    if (self) {\n"
            "        fn_7100000500(\"}\");\n"
            "    }\n"
            "}\n"
            "UNK_FAM(7100030000, 7100010000)\n"
            "UNK_FAM(7100010000, 2)\n")

    def test_definition_at_skips_declarations_and_calls(self):
        lines = self.TEXT.split("\n")
        self.assertEqual(nearcopy.definition_at(lines, P), (5, 10))
        self.assertEqual(nearcopy.comment_above(lines, 5), 4)
        self.assertIsNone(nearcopy.definition_at(lines, X))

    def test_a_macro_line_is_its_first_address_s(self):
        lines = self.TEXT.split("\n")
        self.assertEqual(nearcopy.macro_line_at(lines, P), 12)
        self.assertEqual(nearcopy.macro_line_at(lines, 0x7100030000), 11)

    def test_substitute_swaps_in_one_pass(self):
        self.assertEqual(nearcopy.substitute("fn_7100000500(g_unk_7100000600); // 7100000500", {X: Y, Y: X}),
                         "fn_7100000600(g_unk_7100000500); // 7100000600")
        self.assertEqual(nearcopy.substitute("fn_71000005001()", {X: Y}), "fn_71000005001()")

    def test_names_by_address_reads_code_only(self):
        self.assertTrue(nearcopy.names_by_address("    fn_7100000500(self);", X))
        self.assertFalse(nearcopy.names_by_address("    helper(self);  // fn_7100000500", X))

    def test_as_macro_body(self):
        self.assertEqual(nearcopy.as_macro_body(["int a; // one", "// two", "}"]), ["int a; /* one */", "/* two */", "}"])
        self.assertIsNone(nearcopy.as_macro_body(["#if 1", "#endif"]))
        self.assertIsNone(nearcopy.as_macro_body(["int a; // a */ b"]))
        self.assertEqual(nearcopy.continued(["ab", "c"]), ["ab \\", "c"])

    def test_target_map(self):
        self.assertEqual(nearcopy.target_map([X, 1, X], [Y, 1, Y]), {X: Y})
        self.assertIsNone(nearcopy.target_map([X, X], [Y, 1]))
        self.assertIsNone(nearcopy.target_map([X], [Y, 1]))

    def test_defines_global(self):
        self.assertTrue(nearcopy.defines_global("u32 g_unk_7100000600[2] = {};\n"))
        self.assertFalse(nearcopy.defines_global("extern u32 g_unk_7100000600[2];\nvoid f(int g_x);\n"))

    def test_expand_macros_writes_out_the_family_s_definitions(self):
        text = ("#define FAM(addr, ref1) \\\n"
                "    void fn_##addr(void* self) { \\\n"
                "        fn_##ref1(self); \\\n"
                "    }\n"
                "FAM(7100010000, 7100000500)\n")
        self.assertEqual(nearcopy.expand_macros(text).split("\n")[-4:],
                         ["void fn_7100010000(void* self) {", "    fn_7100000500(self);", "}", ""])

    def test_parse_trymatch(self):
        out = (" MATCH  0x7100010000  fn_7100010000  orig 12 B, ours 12 B, 0 differing insns\n"
               " MATCH  0x7100020000  fn_7100020000  orig 12 B, ours 12 B, 0 differing insns\n"
               "  UNCHECKED  0x7100020000  fn_7100020000  unresolved 1 > ceiling 0: got guard variable\n"
               "  TAG-KNOWN  0x7100020000  known\n"
               " 91.0%  0x7100030000  fn_7100030000  orig 12 B, ours 16 B, 1 differing insns\n"
               "  KIND   registers\n"
               "1/3 functions match (2 not mapped to an address)\n")
        j = nearcopy.parse_trymatch(out, 1)
        self.assertEqual((j.passing, j.count, j.unmapped, j.error), ({P}, 3, 2, ""))
        self.assertEqual(j.lines[C][1].split()[0], "UNCHECKED")
        broken = nearcopy.parse_trymatch("src/a.cpp:3: error: unknown type name 'Foo'\n", 2)
        self.assertEqual((broken.passing, broken.error), (set(), "src/a.cpp:3: error: unknown type name 'Foo'"))


class Land(unittest.TestCase):
    """plan_copy, render and land on a made-up tree, trymatch replaced by a judge that passes what a file defines."""
    WRAPPER = ("// A unit.\n#include \"types.h\"\n\nvoid fn_7100000500(void* self);\n\n"
               "// Calls it.\nvoid fn_7100010000(void* self) {\n    fn_7100000500(self);\n}\n\nvoid tail() {\n}\n")
    FAMILY = ("// A unit.\n#include \"types.h\"\n\nvoid fn_7100000500(void* self);\n\n"
              "// Calls it.\nvoid fn_7100010000(void* self) {\n    if (!self)\n        return;  // none\n"
              "    fn_7100000500(self);\n    fn_7100000500(self);\n}\n")
    MACRO = ("#include \"types.h\"\n\n#define FAM(addr, ref) \\\n    void fn_##addr(void* self) { fn_##ref(self); }\n"
             "struct UnkTag_7100010000;\nFAM(7100000100, 7100000500)\nFAM(7100010000, 7100000500)\nFAM(7100030000, 7100000500)\n")
    OWN = ("#include \"types.h\"\n\n// Its own text.\n// NON_MATCHING(minor): one register.\n"
           "void fn_7100020000(void* self) {\n    fn_7100000600(self);\n}\n")

    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.root = Path(self.tmp.name)
        self.orig = FakeOriginal({P: call_body(P, X), C: call_body(C, Y)})
        self.failing: set[int] = set()
        self.judged: list[str] = []
        for p in [mock.patch.object(nearcopy, "ROOT", self.root),
                  mock.patch.object(nearcopy, "definition_file", self.definition_file),
                  mock.patch.object(nearcopy, "header_declaration", lambda a: None),
                  mock.patch.object(nearcopy, "file_problems", lambda files, tree: set())]:
            p.start()
            self.addCleanup(p.stop)
        self.addCleanup(self.tmp.cleanup)

    def write(self, rel, text):
        (self.root / rel).parent.mkdir(parents=True, exist_ok=True)
        (self.root / rel).write_text(text, encoding="utf-8", newline="\n")

    def definition_file(self, addr, texts):
        for f in sorted(self.root.rglob("*.cpp")):
            rel = f.relative_to(self.root).as_posix()
            lines = nearcopy.read(rel, texts)
            if nearcopy.macro_line_at(lines, addr) is not None or nearcopy.definition_at(lines, addr) is not None:
                return rel
        return None

    def judge(self, version, rel):
        """Every function the file defines matches, but those in self.failing."""
        self.judged.append(rel)
        path = self.root / rel
        text = nearcopy.expand_macros(path.read_text(encoding="utf-8")) if path.is_file() else ""
        found = sorted({int(m, 16) for m in re.findall(r"^\w[^;\n]*\bfn_([0-9a-f]{10})\(", text, re.M)})
        j = nearcopy.Judged(count=len(found))
        for a in found:
            j.lines[a] = [f"MATCH  {a:#x}" if a not in self.failing else f"50.0%  {a:#x}", "KIND  other"]
            if a not in self.failing:
                j.passing.add(a)
        return j

    def plan(self, status="U"):
        copy = nearcopy.Copy(C, 12, status, [(P, 1, True)])
        return nearcopy.plan_copy(copy, self.orig, {}, {C: "drafts/game/fn_7100020000.cpp"})

    def test_a_short_body_is_written_again_under_the_copy_s_name(self):
        self.write("src/game/A.cpp", self.WRAPPER)
        p = self.plan()
        self.assertEqual((p.why, p.form, p.file, p.subst), ("", "wrapper", "src/game/A.cpp", {X: Y}))
        landed = nearcopy.land("0.0.0", [p], write=True, judge=self.judge, tree={})
        self.assertEqual(landed, [p])
        self.assertEqual((self.root / "src/game/A.cpp").read_text(encoding="utf-8"),
                         "// A unit.\n#include \"types.h\"\n\nvoid fn_7100000500(void* self);\n"
                         "void fn_7100000600(void* self);\n\n"
                         "// Calls it.\nvoid fn_7100010000(void* self) {\n    fn_7100000500(self);\n}\n\n"
                         "// The same code as fn_7100010000, at another address.\n"
                         "void fn_7100020000(void* self) {\n    fn_7100000600(self);\n}\n\nvoid tail() {\n}\n")

    def test_a_longer_body_becomes_one_macro_of_both(self):
        self.write("src/game/A.cpp", self.FAMILY)
        p = self.plan()
        self.assertEqual(p.form, "family")
        text = nearcopy.render("src/game/A.cpp", self.FAMILY, [p])
        self.assertIn("// One text for fn_7100010000 and its exact copy fn_7100020000, the same code at other "
                      "addresses:\n#define COPIES_OF_FN_7100010000(addr, ref1)", text)
        self.assertIn("        return; /* none */", text)
        self.assertTrue(text.endswith("COPIES_OF_FN_7100010000(7100010000, 7100000500)\n"
                                      "COPIES_OF_FN_7100010000(7100020000, 7100000600)\n"))
        expanded = nearcopy.expand_macros(text)
        self.assertIn("void fn_7100020000(void* self) {\n    if (!self)", expanded)
        self.assertIn("    fn_7100000600(self);", expanded)
        self.assertEqual(nearcopy.land("0.0.0", [p], write=True, judge=self.judge, tree={}), [p])
        self.assertEqual((self.root / "src/game/A.cpp").read_text(encoding="utf-8"), text)

    def test_no_family_or_a_barrier_holds_a_longer_body(self):
        self.write("src/game/A.cpp", self.FAMILY)
        copy = nearcopy.Copy(C, 12, "U", [(P, 1, True)])
        self.assertIn("--no-family", nearcopy.plan_copy(copy, self.orig, {}, {}, family=False).why)
        self.write("src/game/A.cpp", self.FAMILY.replace("    if (!self)", "    asm(\"\" : \"+r\"(self));\n    if (!self)"))
        self.assertIn("a barrier or goto", nearcopy.plan_copy(copy, self.orig, {}, {}).why)

    def test_a_macro_line_joins_its_family_in_address_order(self):
        self.write("src/game/A.cpp", self.MACRO)
        p = self.plan()
        self.assertEqual(p.form, "macro")
        text = nearcopy.render("src/game/A.cpp", self.MACRO, [p])
        self.assertIn("struct UnkTag_7100010000;\nstruct UnkTag_7100020000;\n", text)
        self.assertIn("FAM(7100010000, 7100000500)\nFAM(7100020000, 7100000600)\nFAM(7100030000, 7100000500)\n", text)

    def test_an_m_copy_leaves_its_own_file_which_goes_when_empty(self):
        self.write("src/game/A.cpp", self.WRAPPER)
        self.write("src/game/B.cpp", self.OWN)
        p = self.plan("m")
        self.assertEqual(p.own, "src/game/B.cpp")
        self.assertEqual(nearcopy.render("src/game/B.cpp", self.OWN, [p]), "#include \"types.h\"\n")
        self.assertEqual(nearcopy.land("0.0.0", [p], write=True, judge=self.judge, tree={}), [p])
        self.assertFalse((self.root / "src/game/B.cpp").exists())
        self.assertIn("fn_7100020000", (self.root / "src/game/A.cpp").read_text(encoding="utf-8"))

    def test_without_write_every_file_is_put_back(self):
        self.write("src/game/A.cpp", self.WRAPPER)
        self.write("src/game/B.cpp", self.OWN.replace("\n", "\r\n"))
        before = {r: (self.root / r).read_bytes() for r in ("src/game/A.cpp", "src/game/B.cpp")}
        p = self.plan("m")
        self.assertEqual(nearcopy.land("0.0.0", [p], write=False, judge=self.judge, tree={}), [p])
        self.assertEqual({r: (self.root / r).read_bytes() for r in before}, before)

    def test_a_copy_that_does_not_match_is_held_and_its_file_put_back(self):
        self.write("src/game/A.cpp", self.WRAPPER)
        self.failing = {C}
        p = self.plan()
        self.assertEqual(nearcopy.land("0.0.0", [p], write=True, judge=self.judge, tree={}), [])
        self.assertTrue(p.why.startswith("does not match"))
        self.assertEqual((self.root / "src/game/A.cpp").read_text(encoding="utf-8"), self.WRAPPER)

    def test_over_its_ceiling_it_lands_only_when_asked(self):
        self.write("src/game/A.cpp", self.WRAPPER)
        base = self.judge

        def judge(version, rel):
            j = base(version, rel)
            if C in j.passing:
                j.passing.discard(C)
                j.lines[C] = [f"MATCH  {C:#x}", "UNCHECKED  unresolved 1 > ceiling 0: guard"]
            return j
        p = self.plan()
        self.assertEqual(nearcopy.land("0.0.0", [p], write=False, judge=judge, tree={}), [])
        self.assertIn("UNCHECKED", p.why)
        p = self.plan()
        self.assertEqual(nearcopy.land("0.0.0", [p], write=False, judge=judge, tree={}, over_ceiling=True), [p])
        self.assertEqual(p.over, ["UNCHECKED  unresolved 1 > ceiling 0: guard"])

    def test_a_function_that_stops_matching_holds_the_copy(self):
        self.write("src/game/A.cpp", self.WRAPPER)
        base = self.judge

        def judge(version, rel):   # the partner matches before the edit and not after it
            j = base(version, rel)
            if C in j.lines:
                j.passing.discard(P)
            return j
        p = self.plan()
        self.assertEqual(nearcopy.land("0.0.0", [p], write=True, judge=judge, tree={}), [])
        self.assertIn("0x7100010000 no longer matches", p.why)

    def test_a_new_declaration_problem_holds_the_copy(self):
        self.write("src/game/A.cpp", self.WRAPPER)
        p = self.plan()
        with mock.patch.object(nearcopy, "file_problems",
                               lambda files, tree: {"src/game/A.cpp fn_7100020000: declared elsewhere with other types"}
                               if "fn_7100020000" in tree.get("src/game/A.cpp", "") else set()):
            self.assertEqual(nearcopy.land("0.0.0", [p], write=True, judge=self.judge,
                                           tree={"src/game/A.cpp": self.WRAPPER}), [])
        self.assertTrue(p.why.startswith("a declaration problem"))
        self.assertEqual(self.judged, ["src/game/A.cpp"])   # judged once, before; never built with the copy

    def test_a_target_not_named_by_address_holds_the_copy(self):
        self.write("src/game/A.cpp", self.WRAPPER.replace("fn_7100000500(self);\n}", "Helper(self);\n}"))
        self.assertIn("other than by address", self.plan().why)

    def test_differing_offsets_hold_the_copy(self):
        self.write("src/game/A.cpp", self.WRAPPER)
        copy = nearcopy.Copy(C, 12, "U", [(P, 1, False)])
        self.assertIn("struct offsets differ", nearcopy.plan_copy(copy, self.orig, {}, {}).why)

    def test_decl_check_sees_a_macro_family_s_definitions(self):
        tree = {"include/game/A.h": "#pragma once\nvoid fn_7100020000(int* self);\n",
                "src/game/A.cpp": nearcopy.render("src/game/A.cpp", self.MACRO, [])
                + "FAM(7100020000, 7100000600)\n"}
        self.assertTrue(any("fn_7100020000" in x for x in REAL_FILE_PROBLEMS({"src/game/A.cpp"}, tree)))
        tree["include/game/A.h"] = "#pragma once\nvoid fn_7100020000(void* self);\n"
        self.assertFalse(any("fn_7100020000" in x for x in REAL_FILE_PROBLEMS({"src/game/A.cpp"}, tree)))


if __name__ == "__main__":
    unittest.main()
