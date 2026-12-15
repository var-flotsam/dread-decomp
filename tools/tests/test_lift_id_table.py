"""tools/gen_lift.py: the game manager's id table guard is the hand-written GameManagerIdTable(), whose header
only the files that read it include; the load of the guard's address its check alone reads is not written out
(UNNAMED_GUARDS); O functions src/lifted/ does not define are not candidates. No game data: the functions are
a few hand-encoded A64 words and the Original is a stand-in. Skipped when pyelftools or capstone is not
installed."""

import csv
import struct
import tempfile
import unittest
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401

try:
    import gen_lift
except ImportError:  # pyelftools or capstone missing
    gen_lift = None

BASE = 0x7100000000
ADDR = 0x7100001000
SLOT = 0x7101cbbb20   # the id table guard's GOT slot (GUARDS)
GUARD = 0x7101d57848  # the guard the slot points to
TABLE = 0x7101d552d0  # the table itself (ID_TABLE)
TABLE_SLOT = 0x7101cbbb28  # a stand-in GOT slot holding the table's address
RET, MOV_X0_X1 = 0xD65F03C0, 0xAA0103E0


def adrp(rd, pc, target):
    off = ((target >> 12) - (pc >> 12)) & 0x1FFFFF
    return 0x90000000 | ((off & 3) << 29) | ((off >> 2) << 5) | rd


def ldr(rt, rn, imm):
    return 0xF9400000 | ((imm // 8) << 10) | (rn << 5) | rt


def ldarb(rt, rn):
    return 0x08DFFC00 | (rn << 5) | rt


def tbz(rt, pc, target):
    return 0x36000000 | ((((target - pc) // 4) & 0x3FFF) << 5) | rt


def bl(pc, target):
    return 0x94000000 | (((target - pc) // 4) & 0x3FFFFFF)


def b(pc, target):
    return 0x14000000 | (((target - pc) // 4) & 0x3FFFFFF)


def guarded(reg: int, tail: list[int]) -> list[int]:
    """The guard's address loaded into x<reg> through its GOT slot, its flag checked (ldarb w8; tbz to the
    initialisation), then `tail`; the initialisation calls __cxa_guard_acquire and branches back."""
    resume = ADDR + 16
    init = resume + 4 * len(tail)
    return ([adrp(reg, ADDR, SLOT), ldr(reg, reg, SLOT & 0xFFF), ldarb(8, reg), tbz(8, ADDR + 12, init)] + tail
            + [adrp(0, init, SLOT), ldr(0, 0, SLOT & 0xFFF), bl(init + 8, gen_lift.GUARD_ACQUIRE),
               b(init + 12, resume)])


class _Reloc:
    type, addend = 1027, GUARD - BASE  # R_AARCH64_RELATIVE


class _TableReloc:
    type, addend = 1027, TABLE - BASE


class _Img:
    data, symbols = b"", []
    relocs = {SLOT - BASE: _Reloc(), TABLE_SLOT - BASE: _TableReloc()}

    def pointer(self, a):
        r = self.relocs.get(a)
        return r.addend if r else None


class _Original:
    version, module = "test", "main"

    def __init__(self, words: list[int]):
        self.code = b"".join(struct.pack("<I", w) for w in words)
        self.sizes = {ADDR: len(self.code)}
        self.img = _Img()

    def function(self, address: int) -> bytes:
        return self.code

    def got_slot(self, slot: int):
        return None, None

    def plt_import(self, address: int):
        return None


@unittest.skipIf(gen_lift is None, "gen_lift needs pyelftools and capstone")
class IdTable(unittest.TestCase):
    def test_guard_statement_is_the_helper(self):
        stmt, calls = gen_lift.GUARDS[SLOT]
        self.assertEqual(stmt, "(void)GameManagerIdTable();")
        self.assertEqual(calls, [])
        self.assertIn(SLOT, gen_lift.UNNAMED_GUARDS)

    def test_header_only_for_readers(self):
        reader = "void fn_7100000010() {\n    (void)GameManagerIdTable();\n    return;\n}"
        other = "void fn_7100000020() {\n    return;\n}"
        self.assertEqual(gen_lift.head_lines([other]), gen_lift.HEADER)
        head = gen_lift.head_lines([other, reader])
        self.assertEqual(head[0], gen_lift.HEADER[0])
        self.assertEqual(head[1], gen_lift.ID_TABLE_INCLUDE)
        self.assertEqual(head[2:], gen_lift.HEADER[1:])

    def test_comment_is_not_a_reader(self):
        self.assertFalse(gen_lift.uses_id_table("    // GameManagerIdTable() in a comment"))
        self.assertTrue(gen_lift.uses_id_table("    (void)GameManagerIdTable();"))

    def test_no_own_singleton(self):
        self.assertFalse(any("Singleton" in line for line in gen_lift.HEADER))


def lift(cls, words: list[int], returns: str):
    lifter = cls(_Original(words), ADDR, 0, returns)
    lifter.opts = frozenset()
    return lifter, lifter.lift()


@unittest.skipIf(gen_lift is None, "gen_lift needs pyelftools and capstone")
class UnnamedGuard(unittest.TestCase):
    """The guard's address, which only its check reads, is not written out, so no g_unk_ names it; a later
    read of the register that held it gives up rather than read something else (FlatLifter included, where
    the label the initialisation branches back to clears what a call left)."""

    def test_load_not_written_out(self):
        for cls in (gen_lift.Lifter, gen_lift.FlatLifter):
            with self.subTest(lifter=cls.__name__):
                lifter, r = lift(cls, guarded(1, [RET]), "void")
                self.assertIsNotNone(r, getattr(lifter, "reason", None))
                self.assertIn("(void)GameManagerIdTable();", r[0])
                text = r[0] + "\n".join(r[1])
                self.assertNotIn(f"g_unk_{GUARD:x}", text)

    def test_other_read_gives_up(self):
        # mov x0, x1 after the check: x1 still holds the guard's address in the original
        for cls in (gen_lift.Lifter, gen_lift.FlatLifter):
            with self.subTest(lifter=cls.__name__):
                lifter, r = lift(cls, guarded(1, [MOV_X0_X1, RET]), "value")
                self.assertIsNone(r, r and r[0])
                self.assertIn("unknown value", lifter.reason)

    def test_only_the_id_table_and_the_file_path_pool(self):
        # the id table's guard and the file-path pool's (whose helper is base::global::EnsureFilePathPool)
        self.assertEqual(gen_lift.UNNAMED_GUARDS, frozenset({SLOT, 0x7101cba0c0}))


def table_load(pc: int) -> list[int]:
    """x0 = the table's address, through its GOT slot, then ret."""
    return [adrp(0, pc, TABLE_SLOT), ldr(0, 0, TABLE_SLOT & 0xFFF), RET]


@unittest.skipIf(gen_lift is None, "gen_lift needs pyelftools and capstone")
class TableAddress(unittest.TestCase):
    """A function that checks the id table's guard reads the table's address through the helper's result,
    never through a declaration of its own: `extern char g_unk_7101d552d0[]` beside the header's static would
    make Clang rename the static, giving each such file a table of its own (data/one_definition_known.csv)."""

    def test_through_the_helper(self):
        for cls in (gen_lift.Lifter, gen_lift.FlatLifter):
            with self.subTest(lifter=cls.__name__):
                lifter, r = lift(cls, guarded(1, table_load(ADDR + 16)), "value")
                self.assertIsNotNone(r, getattr(lifter, "reason", None))
                text = r[0] + "\n".join(r[1])
                self.assertNotIn(f"g_unk_{TABLE:x}", text)
                self.assertNotIn("(void)GameManagerIdTable();", r[0])
                self.assertIn(f"char* {gen_lift.ID_TABLE_VAR} = nullptr;", r[0])
                self.assertIn(f"{gen_lift.ID_TABLE_VAR} = (char*)&GameManagerIdTable();", r[0])
                self.assertTrue(gen_lift.uses_id_table(r[0]))

    def test_without_the_guard_a_declaration(self):
        lifter, r = lift(gen_lift.Lifter, table_load(ADDR), "value")
        self.assertIsNotNone(r, getattr(lifter, "reason", None))
        self.assertIn(f"extern char g_unk_{TABLE:x}[];", r[1])
        self.assertNotIn(gen_lift.ID_TABLE_VAR, r[0])


@unittest.skipIf(gen_lift is None, "gen_lift needs pyelftools and capstone")
class Candidates(unittest.TestCase):
    """An O function src/lifted/ does not define is defined by another source: not a candidate."""

    def test_o_outside_lifted_left_out(self):
        rows = [("0x7100000100", "U"), ("0x7100000200", "O"), ("0x7100000300", "O"), ("0x7100000400", "m")]
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / "data" / "functions").mkdir(parents=True)
            (root / "src" / "lifted").mkdir(parents=True)
            with (root / "data" / "functions" / "main_00.csv").open("w", newline="", encoding="utf-8") as f:
                w = csv.writer(f)
                w.writerow(["address", "size", "name", "name_source", "subsystem", "status"])
                for a, s in rows:
                    w.writerow([a, 8, f"fn_{a[2:]}", "unknown", "", s])
            orig = mock.Mock()
            orig.sizes = {int(a, 16): 8 for a, _ in rows}
            with mock.patch.object(gen_lift, "ROOT", root), \
                    mock.patch.object(gen_lift, "OUT", root / "src" / "lifted"), \
                    mock.patch.object(gen_lift, "defined_elsewhere", return_value=set()), \
                    mock.patch.object(gen_lift, "read_out", return_value={0x7100000200: "..."}):
                self.assertEqual(gen_lift.candidates(orig), [0x7100000100, 0x7100000200])


@unittest.skipIf(gen_lift is None, "gen_lift needs pyelftools and capstone")
class ScratchUnits(unittest.TestCase):
    """build_all builds the functions that read the id table in scratch units of their own, the only ones
    that include its header."""

    def test_readers_apart(self):
        reader = ("void fn_7100000010() {\n    (void)GameManagerIdTable();\n    return;\n}",
                  {"extern char g_unk_7101000000[];"})
        other = ("void fn_7100000020() {\n    return;\n}", {"extern char g_unk_7101000008[];"})
        lifted = [{0x7100000010: reader, 0x7100000020: other}]
        written: dict[str, str] = {}

        def run(cmd, **kw):
            src = next(Path(c) for c in cmd if str(c).endswith(".cpp"))
            written[src.name] = src.read_text(encoding="utf-8")
            return mock.Mock(returncode=0, stderr="")

        with tempfile.TemporaryDirectory() as tmp, \
                mock.patch.object(gen_lift.subprocess, "run", side_effect=run), \
                mock.patch.object(gen_lift.asmdiff, "diff_object", return_value=[]):
            gen_lift.build_all(mock.Mock(), lifted, Path(tmp))
        self.assertEqual(len(written), 2)
        readers = [t for t in written.values() if gen_lift.ID_TABLE_INCLUDE in t.split("\n")]
        others = [t for t in written.values() if gen_lift.ID_TABLE_INCLUDE not in t.split("\n")]
        self.assertEqual(len(readers), 1)
        self.assertIn("fn_7100000010", readers[0])
        self.assertNotIn("fn_7100000020", readers[0])
        self.assertIn("fn_7100000020", others[0])
        self.assertNotIn("fn_7100000010", others[0])


if __name__ == "__main__":
    unittest.main()
