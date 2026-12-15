"""tools/table_merge.py: keyed tables merged row by row (no game data)."""

import shutil
import subprocess
import sys
import tempfile
import time
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import table_merge as tm  # noqa: E402

H = "address,size,note\n"
BASE = H + "0x10,4,a\n0x20,4,b\n0x30,4,c\n"


class Rows(unittest.TestCase):
    def test_each_side_adds_a_neighbouring_row(self):
        ours = H + "0x10,4,a\n0x14,4,ours\n0x20,4,b\n0x30,4,c\n"
        theirs = H + "0x10,4,a\n0x18,4,theirs\n0x20,4,b\n0x30,4,c\n"
        text, conflicts = tm.merge(BASE, ours, theirs, 1, tm.rank)
        self.assertEqual(conflicts, [])
        self.assertEqual(text, H + "0x10,4,a\n0x14,4,ours\n0x18,4,theirs\n0x20,4,b\n0x30,4,c\n")

    def test_one_side_changes_and_the_other_removes_another_row(self):
        ours = H + "0x10,4,a\n0x20,8,B\n0x30,4,c\n"
        theirs = H + "0x10,4,a\n0x20,4,b\n"
        self.assertEqual(tm.merge(BASE, ours, theirs, 1), (H + "0x10,4,a\n0x20,8,B\n", []))

    def test_the_same_change_on_both_sides_is_no_conflict(self):
        both = H + "0x10,4,a\n0x20,8,B\n0x30,4,c\n"
        self.assertEqual(tm.merge(BASE, both, both, 1), (both, []))

    def test_two_different_changes_to_one_row_conflict_on_that_row_only(self):
        ours = H + "0x10,4,a\n0x20,8,ours\n0x30,4,c\n0x40,4,new\n"
        theirs = H + "0x10,4,a\n0x20,8,theirs\n0x30,4,c\n"
        text, conflicts = tm.merge(BASE, ours, theirs, 1)
        self.assertEqual(conflicts, [("0x20",)])
        self.assertEqual(text, H + "0x10,4,a\n" + tm.OURS + "0x20,8,ours\n" + tm.SEP + "0x20,8,theirs\n" + tm.THEIRS
                         + "0x30,4,c\n0x40,4,new\n")

    def test_a_row_changed_on_one_side_and_removed_on_the_other_conflicts(self):
        ours = H + "0x20,4,b\n0x30,4,c\n"
        theirs = H + "0x10,4,changed\n0x20,4,b\n0x30,4,c\n"
        text, conflicts = tm.merge(BASE, ours, theirs, 1)
        self.assertEqual(conflicts, [("0x10",)])
        self.assertIn(tm.OURS + tm.SEP + "0x10,4,changed\n" + tm.THEIRS, text)
        text, conflicts = tm.merge(BASE, theirs, ours, 1)
        self.assertEqual(conflicts, [("0x10",)])
        self.assertIn(tm.OURS + "0x10,4,changed\n" + tm.SEP + tm.THEIRS, text)

    def test_both_sides_add_one_key_with_different_rows(self):
        text, conflicts = tm.merge(BASE, BASE + "0x40,4,ours\n", BASE + "0x40,4,theirs\n", 1)
        self.assertEqual(conflicts, [("0x40",)])

    def test_a_file_new_on_both_sides(self):
        self.assertEqual(tm.merge("", H + "0x20,4,b\n", H + "0x10,4,a\n", 1, tm.rank),
                         (H + "0x10,4,a\n0x20,4,b\n", []))

    def test_a_quoted_comma_and_doubled_quotes_in_the_key_are_one_field(self):
        h = "spelling,size\n"
        base = h + '"base::FixedVector<CStrId, 10>",0x54\n"say ""hi"", then",0x1\n'
        ours = base.replace('then",0x1', 'then",0x2')
        theirs = base + '"base::Pair<u32, u32>",0x8\n'
        text, conflicts = tm.merge(base, ours, theirs, 1)
        self.assertEqual(conflicts, [])
        self.assertEqual(text, ours + '"base::Pair<u32, u32>",0x8\n')
        # each side changes another row keyed by a quoted field: no conflict
        _, conflicts = tm.merge(base, ours, base.replace('"base::FixedVector<CStrId, 10>",0x54',
                                                         '"base::FixedVector<CStrId, 10>",0x55'), 1)
        self.assertEqual(conflicts, [])


class FailsClosed(unittest.TestCase):
    """What the merge cannot take for certain raises NotATable, so the driver merges by line (git's own merge)."""

    def refused(self, base, ours, theirs, n=1, order=tm.rank):
        with self.assertRaises(tm.NotATable):
            tm.merge(base, ours, theirs, n, order)

    def test_a_column_added_on_one_side_with_rows_added_on_the_other(self):
        wider = "address,size,note,extra\n0x10,4,a,\n0x20,4,b,\n0x30,4,c,\n"
        self.refused(BASE, wider, BASE + "0x40,4,new\n")     # would mix rows of three and four fields
        self.refused(BASE, wider, BASE)                       # any header change: git's line merge takes it
        self.refused(BASE, BASE, "addr,size,note\n" + BASE[len(H):])

    def test_a_row_of_another_width_than_its_header(self):
        self.refused(BASE, BASE + "0x40,4\n", BASE)
        self.refused(BASE, BASE + "0x40,4,n,extra\n", BASE)

    def test_a_side_emptied(self):
        self.refused(BASE, "", BASE + "0x40,4,n\n")         # would leave a row without a header
        self.refused("", "", H + "0x40,4,n\n")
        self.refused("", H + "0x40,4,n\n", "address,size\n0x50,4\n")   # added on both sides, different headers

    def test_carriage_returns(self):
        crlf = BASE.replace("\n", "\r\n")
        self.refused(BASE, crlf, BASE + "0x40,4,n\n")         # one side converted: would mix line ends
        self.refused(crlf, crlf + "0x40,4,o\r\n", crlf + "0x50,4,t\r\n")   # all sides: not the tables' form
        self.refused(BASE, BASE + "0x40,4,n\r\n", BASE)

    def test_no_line_feed_at_the_end(self):
        self.refused(BASE, BASE[:-1], BASE + "0x40,4,n\n")
        self.refused(BASE[:-1], BASE[:-1], BASE[:-1])

    def test_a_byte_order_mark(self):
        self.refused(BASE, "﻿" + BASE, BASE + "0x40,4,n\n")
        # on all three sides it is part of the header line, the same on every side
        bom = "﻿" + BASE
        self.assertEqual(tm.merge(bom, bom + "0x40,4,n\n", bom, 1, tm.rank), (bom + "0x40,4,n\n", []))

    def test_one_number_spelled_two_ways_in_a_key(self):
        self.refused(BASE, BASE + "0x40,4,o\n", BASE + "0X40,4,t\n")
        self.refused(BASE, BASE + "0x40,4,o\n", BASE + "64,4,t\n")
        self.refused(BASE, BASE.replace("0x10,", "16,"), BASE)
        self.refused(BASE + "0x40,4,o\n", BASE + "0x40,4,o\n", BASE + "0x0040,4,t\n")
        self.refused(BASE, H + "0xa0,4,o\n" + BASE[len(H):], H + "0xA0,4,t\n" + BASE[len(H):], 1, None)

    def test_a_key_repeated_on_one_side_only(self):
        self.refused(BASE + "0x10,4,z\n", BASE, BASE)         # on the base only
        self.refused(BASE, BASE + "0x10,4,again\n", BASE)

    def test_a_line_break_inside_a_field(self):
        self.refused(BASE, BASE + '0x40,4,"two\nlines"\n', BASE)


class Order(unittest.TestCase):
    def test_a_sorted_table_sorts_numbers_as_numbers_and_an_unsorted_side_turns_sorting_off(self):
        h = "address,x\n"
        base = h + "0x8,a\n0x10,b\n"
        self.assertEqual(tm.merge(base, base + "0x100,ours\n", h + "0x8,a\n0x9,theirs\n0x10,b\n", 1, tm.rank),
                         (h + "0x8,a\n0x9,theirs\n0x10,b\n0x100,ours\n", []))
        unsorted = h + "0x10,b\n0x8,a\n"
        self.assertEqual(tm.merge(unsorted, unsorted + "0x1,ours\n", unsorted + "0x2,theirs\n", 1, tm.rank),
                         (unsorted + "0x1,ours\n0x2,theirs\n", []))

    def test_an_unsorted_table_keeps_our_order_and_appends_ours_then_theirs(self):
        h = "class,offset,name\n"
        base = h + "Z,0x8,a\nA,0x8,b\n"
        ours = base + "M,0x10,ours\n"
        theirs = base + "B,0x0,theirs\n"
        self.assertEqual(tm.merge(base, ours, theirs, 2), (base + "M,0x10,ours\nB,0x0,theirs\n", []))

    def test_a_row_the_other_side_inserted_follows_the_row_it_follows_there(self):
        h = "class,offset,name\n"
        base = h + "Z,0x8,a\nA,0x8,b\n"
        theirs = h + "Z,0x8,a\nZ,0x10,theirs\nA,0x8,b\n"
        ours = base + "M,0x10,ours\n"
        self.assertEqual(tm.merge(base, ours, theirs, 2),
                         (h + "Z,0x8,a\nZ,0x10,theirs\nA,0x8,b\nM,0x10,ours\n", []))

    def test_a_two_column_key_tells_rows_of_one_class_apart(self):
        h = "class,offset,name\n"
        base = h + "A,0x0,a\n"
        text, conflicts = tm.merge(base, base + "A,0x8,ours\n", base + "A,0x10,theirs\n", 2)
        self.assertEqual(conflicts, [])
        self.assertEqual(text, base + "A,0x8,ours\nA,0x10,theirs\n")

    def test_the_relocation_ceiling_keeps_its_writers_order(self):
        h = "scope,kind,count,reason\n"
        base = h + "generated:0x7100000010,unresolved,1,\n0x7100000008,unresolved,1,\n"
        ours = h + "generated:0x7100000010,unresolved,1,\ngenerated:0x7100000020,section,2,\n" \
            "0x7100000008,unresolved,1,\n"
        theirs = h + "generated:0x7100000010,unresolved,1,\n0x7100000004,string,1,\n0x7100000008,unresolved,1,\n"
        n, order = tm.table("data/reloc_ceiling.csv")
        self.assertEqual(tm.merge(base, ours, theirs, n, order),
                         (h + "generated:0x7100000010,unresolved,1,\ngenerated:0x7100000020,section,2,\n"
                          "0x7100000004,string,1,\n0x7100000008,unresolved,1,\n", []))

    def test_the_ceiling_order_is_the_writers(self):
        from dread import reloc_ceiling
        keys = [("0x7100000004", "string"), ("generated", "unresolved"), ("generated:0x7100000010", "section"),
                ("0x71000000f0", "condbr19"), ("generated:0x7100000008", "unresolved"), ("0x7100000004", "other")]
        self.assertEqual(sorted(keys, key=tm.ceiling_rank), sorted(keys, key=reloc_ceiling._order))


class Tables(unittest.TestCase):
    def test_only_listed_tables_have_a_key(self):
        self.assertEqual(tm.key_columns("data/equivalence.csv"), 1)
        self.assertIsNone(tm.key_columns("drafts/INDEX.csv"))   # one file a row since 2026-12-15: no driver
        self.assertEqual(tm.key_columns("data/functions/main_07.csv"), 1)
        self.assertEqual(tm.key_columns("data/class_members.csv"), 2)
        for path in ("data/tu_map.csv", "data/family_reads.csv", "data/reloc_classes.csv", "data/got_bounds.csv",
                     "src/game/a.cpp"):
            self.assertIsNone(tm.key_columns(path), path)

    def test_every_listed_table_is_assigned_the_driver_and_merges_as_a_table(self):
        root = Path(tm.ROOT)
        attributes = (root / ".gitattributes").read_text(encoding="utf-8")
        for pattern, n, order in tm.KEYS:
            line = next((l for l in attributes.splitlines() if l.startswith(pattern + " ")), "")
            self.assertIn("merge=table", line.split(), pattern)
            paths = sorted(root.glob(pattern))
            self.assertTrue(paths, pattern)
            for path in paths:
                text = path.read_bytes().decode("utf-8")
                # NotATable on a repeated key, a key spelled two ways, a row of another width, a carriage return
                merged, conflicts = tm.merge(text, text, text, n, order)
                self.assertEqual((merged, conflicts), (text, []), path)
                if order:
                    keys = tm.rows(text, n)[2]
                    self.assertEqual(keys, sorted(keys, key=order), f"{path} is not in its writer's order")

    def test_a_functions_sized_table_merges_in_well_under_a_second(self):
        h = "address,size,name,name_source,subsystem,status\n"
        rows = [f"{0x7100000000 + 16 * i:#x},16,fn_{0x7100000000 + 16 * i:x},unknown,game?,U\n" for i in range(8000)]
        base = h + "".join(rows)
        ours = h + "".join(r.replace(",U\n", ",O\n") if i % 7 == 0 else r for i, r in enumerate(rows))
        theirs = h + "".join(r for i, r in enumerate(rows) if i % 11) + "0x7200000000,4,x,unknown,y,U\n"
        start = time.perf_counter()
        _, conflicts = tm.merge(base, ours, theirs, 1, tm.rank)
        self.assertLess(time.perf_counter() - start, 1.0)
        self.assertEqual(len(conflicts), len(range(0, 8000, 77)))   # changed on ours, removed on theirs


class Driver(unittest.TestCase):
    def run_driver(self, base, ours, theirs, path, encode=lambda s: s.encode("utf-8")):
        with tempfile.TemporaryDirectory() as d:
            files = []
            for name, text in (("base", base), ("ours", ours), ("theirs", theirs)):
                f = Path(d) / name
                f.write_bytes(encode(text))
                files.append(str(f))
            r = subprocess.run([sys.executable, tm.__file__, *files, path], capture_output=True, text=True)
            return r.returncode, Path(files[1]).read_bytes().decode("utf-8", "replace"), r.stderr

    def test_a_clean_merge_writes_ours_and_exits_zero(self):
        code, text, _ = self.run_driver(BASE, BASE + "0x40,4,ours\n", H + "0x05,4,theirs\n" + BASE[len(H):],
                                        "data/equivalence.csv")
        self.assertEqual((code, text), (0, H + "0x05,4,theirs\n" + BASE[len(H):] + "0x40,4,ours\n"))

    def test_a_conflict_exits_one_and_names_the_row(self):
        code, text, err = self.run_driver(BASE, BASE.replace("b", "x"), BASE.replace("b", "y"), "data/equivalence.csv")
        self.assertEqual(code, 1)
        self.assertIn(tm.OURS, text)
        self.assertIn("0x20", err)

    def test_a_path_without_a_key_is_merged_by_line(self):
        code, text, _ = self.run_driver("a\nb\nc\n", "a\nb\nc\nd\n", "A\nb\nc\n", "docs/notes.md")
        self.assertEqual((code, text), (0, "A\nb\nc\nd\n"))

    def test_a_table_with_a_repeated_key_is_merged_by_line(self):
        code, text, err = self.run_driver(BASE, BASE + "0x10,4,again\n", H + "0x05,4,t\n" + BASE[len(H):],
                                          "data/equivalence.csv")
        self.assertEqual(code, 0)
        self.assertIn("merged by line", err)
        self.assertEqual(text, H + "0x05,4,t\n" + BASE[len(H):] + "0x10,4,again\n")

    def test_a_column_added_against_an_appended_row_is_a_conflict(self):
        wider = "address,size,note,extra\n0x10,4,a,\n0x20,4,b,\n0x30,4,c,\n"
        code, text, err = self.run_driver(BASE, wider, BASE + "0x40,4,new\n", "data/equivalence.csv")
        self.assertEqual(code, 1)
        self.assertIn("merged by line", err)
        self.assertIn("<<<<<<<", text)

    def test_text_that_is_not_utf8_is_merged_by_line(self):
        latin = lambda s: s.encode("latin-1")   # noqa: E731
        code, _, err = self.run_driver(BASE, BASE + "0x40,4,café\n", BASE, "data/equivalence.csv", latin)
        self.assertEqual(code, 0)
        self.assertIn("merged by line", err)


@unittest.skipUnless(shutil.which("git"), "needs git")
class Git(unittest.TestCase):
    """The driver through git itself, in a repository of its own (the project's config is never touched)."""

    def merge(self, driver: str, ours: str, theirs: str, base: str = BASE):
        with tempfile.TemporaryDirectory() as d:
            def git(*args):
                return subprocess.run(["git", "-c", "user.name=t", "-c", "user.email=t",
                                       "-c", "core.autocrlf=false", "-c", "merge.table.name=keyed table merge",
                                       "-c", f"merge.table.driver={driver}", *args],
                                      cwd=d, capture_output=True, text=True)
            git("init", "-q", "-b", "main")
            (Path(d) / ".gitattributes").write_text("*.csv merge=table\n", newline="\n")
            table = Path(d) / "data" / "equivalence.csv"
            table.parent.mkdir()
            for branch, text in (("main", base), ("theirs", theirs), ("main", ours)):
                if branch == "theirs":
                    git("checkout", "-q", "-b", "theirs")
                elif text is not base:
                    git("checkout", "-q", "main")
                table.write_bytes(text.encode("utf-8"))
                git("add", "-A")
                git("commit", "-q", "-m", branch)
            r = git("merge", "-q", "theirs")
            unmerged = git("ls-files", "-u").stdout
            return r.returncode, table.read_bytes().decode("utf-8"), unmerged

    def test_git_runs_the_driver(self):
        script = Path(tm.__file__).as_posix()
        driver = f'"{Path(sys.executable).as_posix()}" "{script}" %O %A %B %P'
        code, text, unmerged = self.merge(driver, BASE + "0x40,4,ours\n", H + "0x05,4,theirs\n" + BASE[len(H):])
        self.assertEqual((code, unmerged), (0, ""))
        self.assertEqual(text, H + "0x05,4,theirs\n" + BASE[len(H):] + "0x40,4,ours\n")

    def test_a_driver_that_cannot_start_is_a_conflict(self):
        ours = BASE + "0x40,4,ours\n"
        code, text, unmerged = self.merge("no-such-python-table-merge tools/table_merge.py %O %A %B %P",
                                          ours, H + "0x05,4,theirs\n" + BASE[len(H):])
        self.assertNotEqual(code, 0)
        self.assertIn("data/equivalence.csv", unmerged)        # git leaves the file unmerged, never takes a side
        self.assertEqual(text, ours)                       # with our side in it and no markers: check it by hand


if __name__ == "__main__":
    unittest.main()
