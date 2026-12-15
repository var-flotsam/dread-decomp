"""tools/fnlist_check.py: the function list against itself, its base and the module. Made-up rows; no game data."""
import unittest

from tools.tests import _path  # noqa: F401
import fnlist_check as fc

B = fc.BASE
NOP, FILL, STP = 0xD503201F, 0xE7FFDEFE, fc.PLT0_FIRST
STUB = [0x90000010, 0xF9400211, 0x91000210, 0xD61F0220]  # adrp x16; ldr x17, [x16]; add x16, x16; br x17


def row(addr: int, size: int, status: str = "U", subsystem: str = "game", source: str = "unknown",
        name: str | None = None) -> dict:
    return {"address": f"{addr:#x}", "size": str(size), "name": name or f"fn_{addr:x}", "name_source": source,
            "subsystem": subsystem, "status": status}


def table(*rows: dict) -> dict[str, list[dict]]:
    out: dict[str, list[dict]] = {}
    for r in rows:
        out.setdefault(f"main_{(int(r['address'], 16) - B) >> 20:02x}.csv", []).append(r)
    return out


class Table(unittest.TestCase):
    def test_a_good_table(self):
        t = table(row(B + 0x30, 0x10), row(B + 0x40, 0x20, "O"), row(B + 0x100000, 8, "L", "sdk"))
        self.assertEqual(fc.table_problems(t), [])

    def test_overlap_order_size_and_file(self):
        t = table(row(B + 0x30, 0x20), row(B + 0x40, 0x10), row(B + 0x50, 0))
        t["main_00.csv"].append(row(B + 0x10, 4))
        t["main_01.csv"] = [row(B + 0x60, 4)]
        got = "\n".join(fc.table_problems(t))
        self.assertIn("overlaps 0x7100000030", got)
        self.assertIn("size 0", got)
        self.assertIn("out of order", got)
        self.assertIn("belongs in main_00.csv", got)

    def test_l_follows_the_library_rule(self):
        t = table(row(B + 0x30, 4, "L", "game"), row(B + 0x40, 4, "U", "sdk"), row(B + 0x50, 4, "L", "runtime?"),
                  row(B + 0x60, 4, "L", "runtime?", "symbol"), row(B + 0x70, 4, "O", "lua?"))
        got = fc.table_problems(t)
        self.assertEqual(len(got), 3, got)
        self.assertTrue(all(a in "\n".join(got) for a in ("0x7100000030", "0x7100000040", "0x7100000050")))

    def test_columns(self):
        r = row(B + 0x30, 4)
        del r["name_source"]
        self.assertIn("columns", fc.table_problems({"main_00.csv": [r]})[0])

    def test_counted_leaves_out_library(self):
        rows = fc.by_address(table(row(B + 0x30, 4), row(B + 0x40, 8, "O"), row(B + 0x50, 16, "L", "sdk")))
        self.assertEqual(fc.counted(rows), (2, 12))


class AgainstBase(unittest.TestCase):
    BASE_ROWS = fc.by_address(table(row(B + 0x30, 16), row(B + 0x40, 16, "O"), row(B + 0x50, 16, "L", "sdk")))

    def test_statuses_names_and_subsystems_are_not_its_business(self):
        head = {a: dict(r) for a, r in self.BASE_ROWS.items()}
        head[B + 0x30].update(status="O", name="Foo::Bar", subsystem="gui", name_source="inferred")
        head[B + 0x40]["status"] = "m"
        self.assertEqual(fc.denominator_changes(self.BASE_ROWS, head), [])

    def test_removed_added_resized_and_l_moves(self):
        head = {a: dict(r) for a, r in self.BASE_ROWS.items()}
        del head[B + 0x30]
        head[B + 0x60] = row(B + 0x60, 4)
        head[B + 0x40]["size"] = "12"
        head[B + 0x50]["status"] = "U"
        got = fc.denominator_changes(self.BASE_ROWS, head)
        self.assertEqual([a for a, _ in got], [B + 0x30, B + 0x40, B + 0x50, B + 0x60])
        self.assertIn("removed", got[0][1])
        self.assertIn("size 16 -> 12", got[1][1])
        self.assertIn("status L -> U", got[2][1])
        self.assertIn("added", got[3][1])

    def test_a_row_the_change_adds_allows_that_address_only(self):
        found = [(B + 0x30, "removed"), (B + 0x40, "size")]
        ok, bad = fc.judge(found, [], set(), {B + 0x30})
        self.assertEqual(([a for a, _ in ok], [a for a, _ in bad]), ([B + 0x30], [B + 0x40]))

    def test_a_row_already_in_the_base_allows_nothing(self):
        ok, bad = fc.judge([(B + 0x30, "removed")], [], {B + 0x30}, {B + 0x30})
        self.assertEqual((ok, len(bad)), ([], 1))

    def test_a_generator_change_allows_everything(self):
        ok, bad = fc.judge([(B + 0x30, "removed")], ["data/library_symbols.csv"], set(), set())
        self.assertEqual((len(ok), bad), (1, []))

    def test_generator_inputs(self):
        # exact paths (the set itself is derived in tools/tests/test_decomp_paths.py); export scripts that write
        # untracked files under build/ waive nothing
        for p in ("tools/gen_functions_csv.py", "data/library_symbols.csv", "tools/dread/library.py",
                  "tools/recon/reflection.py"):
            self.assertEqual(fc.generator_inputs([p]), [p])
        # data/names.csv changes names only: no waiver (friction audit B46)
        for p in ("data/functions/main_00.csv", "tools/check.py", "src/foo.cpp", "tools/recon/eh_frame.py",
                  "tools/ghidra/analyze.py", "tools/dread/library.py.orig", "tools/dread/other.py",
                  "data/names.csv"):
            self.assertEqual(fc.generator_inputs([p]), [], p)

    def test_a_generator_change_waives_nothing_without_a_regeneration(self):
        ok, bad = fc.judge([(B + 0x30, "removed")], ["data/library_symbols.csv"], set(), set(), regenerated=False)
        self.assertEqual((ok, len(bad)), ([], 1))
        # an allowance row still allows its address
        ok, bad = fc.judge([(B + 0x30, "removed")], ["data/library_symbols.csv"], set(), {B + 0x30}, regenerated=False)
        self.assertEqual((len(ok), bad), (1, []))

    def test_only_the_six_status_letters(self):
        t = table(row(B + 0x30, 4, "X"), row(B + 0x40, 4, "o"), row(B + 0x50, 4, "O "), row(B + 0x60, 4, "W"))
        got = fc.table_problems(t)
        self.assertEqual(len(got), 3, got)
        self.assertTrue(all("not one of O m M W U L" in g for g in got))


class AgainstModule(unittest.TestCase):
    def module(self, words: list[int]):
        return lambda off: words[off // 4]

    @staticmethod
    def kind(rows: dict):
        return lambda a, s: rows.get(a)

    # word 1 holds the MOD0 offset (8); the MOD0 block is seven words, so the header ends at 0x24
    HEADER = [0, 8] + [0x30444F4D] + [1] * 6

    def test_extents(self):
        rows = fc.by_address(table(row(B + 0x30, 16), row(B + 0x40, 8)))
        self.assertEqual(fc.extent_problems(rows, {B + 0x30: 16, B + 0x40: 8}), [])
        got = fc.extent_problems(rows, {B + 0x30: 12, B + 0x50: 4})
        self.assertEqual(len(got), 3)
        self.assertIn("size 16, derived 12", got[0])
        self.assertIn("no function at this address", got[1])
        self.assertIn("with no row", got[2])

    def test_padding_header_and_plt0_between_rows(self):
        words = self.HEADER + [0, 0, 0] + [1] * 4 + [NOP, FILL] + [STP] + STUB + [NOP] * 3 + STUB + [NOP]
        rows = fc.by_address(table(row(B + 0x30, 16), row(B + 0x68, 16, "L", "linker", "symbol"),
                                   row(B + 0x80 + 0x100, 8, "L", "import", "symbol")))
        kinds = {B + 0x68: "linker", B + 0x180: "import"}
        got = fc.layout_problems(rows, self.module(words), 4 * len(words), 4 * len(words), self.kind(kinds))
        self.assertEqual(got, [])

    def test_code_no_row_covers(self):
        words = self.HEADER + [0, 0, 0] + [1] * 4 + [0x12345678] + [NOP]
        rows = fc.by_address(table(row(B + 0x30, 16)))
        got = fc.layout_problems(rows, self.module(words), 4 * len(words), 4 * len(words), self.kind({}))
        self.assertEqual(len(got), 1)
        self.assertIn("0x7100000040: a word between rows", got[0])

    def test_plt0_only_once(self):
        words = self.HEADER + [0, 0, 0] + [STP] + STUB + [STP] + STUB
        got = fc.layout_problems({}, self.module(words), 4 * len(words), 4 * len(words), self.kind({}))
        self.assertEqual(len(got), 1)
        self.assertIn("0x7100000044", got[0])

    def test_rows_outside_the_text_and_misclassed(self):
        words = self.HEADER + [0, 0, 0] + [1] * 4
        rows = fc.by_address(table(row(B + 0x10, 4), row(B + 0x30, 32), row(B + 0x20, 4, "L", "import", "symbol"),
                                   row(B + 0x1000, 4, "L", "import", "symbol")))
        kinds = {B + 0x20: "import", B + 0x10: "linker"}
        got = "\n".join(fc.layout_problems(rows, self.module(words), 0x40, 0x40, self.kind(kinds)))
        self.assertIn("0x7100000010 (fn_7100000010): subsystem game, but the bytes say linker", got)
        self.assertIn("0x7100001000 (fn_7100001000): subsystem import, but the bytes say written code", got)
        self.assertIn("0x7100000020 (fn_7100000020): an import placeholder inside the module", got)
        self.assertIn("0x7100000030 (fn_7100000030): outside the text section", got)
        self.assertIn("a row inside the module header", got)


class Derived(unittest.TestCase):
    def test_denominator_fails_other_columns_are_counted(self):
        rows = fc.by_address(table(row(B + 0x30, 16), row(B + 0x40, 16, "O"), row(B + 0x50, 16)))
        regen = fc.by_address(table(row(B + 0x30, 16, name="Foo::Bar", subsystem="gui"), row(B + 0x40, 8, "O"),
                                    row(B + 0x60, 4, "L", "sdk")))
        bad, others = fc.derived_problems(rows, regen)
        self.assertEqual(len(bad), 3, bad)
        self.assertIn("size 16, the generator writes 8", bad[0])
        self.assertIn("writes no row", bad[1])
        self.assertIn("the list lacks", bad[2])
        self.assertEqual(others, {"name": 1, "name_source": 0, "subsystem": 1})

    def test_l_flag(self):
        rows = fc.by_address(table(row(B + 0x30, 16)))
        bad, _ = fc.derived_problems(rows, fc.by_address(table(row(B + 0x30, 16, "L", "sdk"))))
        self.assertIn("status U, the generator writes L", bad[0])


if __name__ == "__main__":
    unittest.main()
