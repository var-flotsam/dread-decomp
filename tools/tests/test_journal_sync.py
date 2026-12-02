"""tools/journal_sync.py: journal entries from pull request descriptions. Made-up text; no network."""
import unittest

from tools.tests import _path  # noqa: F401
import journal_sync

SHA_A = "a" * 40
SHA_B = "b" * 40

BODY = """<!-- claude-projects-attribution: {"github_login":"someone"} -->
_Requested by **someone** · [project thread](https://example.invalid)_

## What this changes

Three functions of unit 12 match.

- `fn_7100000100` returns its node.
- `fn_7100000200` is held in drafts.

## Progress

<!-- tools/progress.py before -> after -->
O 10 -> 13.

## Checklist

- [x] No game data.

🤖 Generated with [Claude Code](https://claude.com/claude-code)
"""


class Description(unittest.TestCase):
    def test_only_the_what_this_changes_section(self):
        self.assertEqual(journal_sync.description(BODY),
                         "Three functions of unit 12 match.\n\n- `fn_7100000100` returns its node.\n"
                         "- `fn_7100000200` is held in drafts.")

    def test_a_body_without_the_section_loses_attribution_checklist_and_footer(self):
        body = ("_Requested by **x**_\n\nRenamed a tool.\n\n## Checklist\n\n- [x] done\n\n"
                "🤖 Generated with [Claude Code](https://claude.com/claude-code)\n")
        self.assertEqual(journal_sync.description(body), "Renamed a tool.")

    def test_an_empty_body(self):
        self.assertEqual(journal_sync.description(None), "")


class Entry(unittest.TestCase):
    def test_one_paragraph_follows_the_bold_title(self):
        self.assertEqual(journal_sync.entry(7, "Match two things.", "2026-11-16", "## What this changes\n\nThey match.\n"),
                         "**Match two things (#7, 2026-11-16).** They match.")

    def test_several_paragraphs_go_under_the_title(self):
        e = journal_sync.entry(8, "Batch", "2026-11-16", BODY)
        self.assertTrue(e.startswith("**Batch (#8, 2026-11-16).**\n\nThree functions"))

    def test_no_description_leaves_the_title(self):
        self.assertEqual(journal_sync.entry(9, "Fix", "2026-11-16", ""), "**Fix (#9, 2026-11-16).**")


class Limit(unittest.TestCase):
    def test_a_short_description_is_kept_whole(self):
        self.assertEqual(journal_sync.shorten("one\ntwo", 5, limit=100), "one\ntwo")

    def test_a_long_description_is_cut_at_a_line_and_names_its_pull_request(self):
        text = "\n".join(f"| `0x71{i:08x}` | `CFoo_Name{i}` | reads iCount |" for i in range(2000))
        out = journal_sync.shorten(text, 812, limit=20_000)
        head, tail = out.rsplit("\n\n", 1)
        self.assertEqual(tail, "(The rest of this description is in pull request #812.)")
        self.assertLessEqual(len(head.encode("utf-8")), 20_000)
        self.assertTrue(text.startswith(head + "\n"))        # whole lines only
        self.assertTrue(head.endswith("reads iCount |"))

    def test_a_cut_never_splits_a_character(self):
        out = journal_sync.shorten("é" * 50, 3, limit=11)    # 2 bytes each: 5 fit, the sixth would be split
        self.assertTrue(out.startswith("ééééé\n\n("))

    def test_the_entry_uses_the_limit(self):
        body = "## What this changes\n\n" + "\n".join("line %d" % i for i in range(100)) + "\n"
        e = journal_sync.entry(9, "Names", "2026-12-01", body, limit=60)
        self.assertTrue(e.startswith("**Names (#9, 2026-12-01).**\n\nline 0\n"))
        self.assertTrue(e.endswith("in pull request #9.)"))


class Insert(unittest.TestCase):
    JOURNAL = (f"# Journal\n\n## Session log (newest first)\n\n<!-- journal_sync: through {SHA_A} -->\n\n"
               "**Older entry.** Text.\n")

    def test_entries_go_under_the_marker_and_the_marker_moves(self):
        out = journal_sync.insert(self.JOURNAL, ["**New (#2).** B.", "**Newer? no, older (#1).** A."], SHA_B)
        self.assertEqual(out, f"# Journal\n\n## Session log (newest first)\n\n<!-- journal_sync: through {SHA_B} -->\n\n"
                              "**New (#2).** B.\n\n**Newer? no, older (#1).** A.\n\n**Older entry.** Text.\n")

    def test_entries_go_in_when_no_blank_line_follows_the_marker(self):
        for tail in ("\n**Older entry.** Text.\n", "", "\n"):
            j = f"# Journal\n\n<!-- journal_sync: through {SHA_A} -->{tail}"
            out = journal_sync.insert(j, ["**New (#2).** B."], SHA_B)
            self.assertIn("**New (#2).** B.", out)
            self.assertIn(f"through {SHA_B}", out)
            if "Older" in tail:
                self.assertTrue(out.endswith("**New (#2).** B.\n\n**Older entry.** Text.\n"))

    def test_a_journal_without_the_marker_is_refused(self):
        with self.assertRaises(SystemExit):
            journal_sync.insert("# Journal\n", ["x"], SHA_B)


class Console(unittest.TestCase):
    def test_a_cp1252_console_prints_any_character(self):
        import io
        raw = io.BytesIO()
        stream = io.TextIOWrapper(raw, encoding="cp1252", newline="\n")
        with self.assertRaises(UnicodeEncodeError):
            print("O 10 → 13 \U0001f916", file=stream)
        journal_sync.utf8_output(stream, object())   # a stream that cannot be reconfigured is left alone
        print("O 10 → 13 \U0001f916", file=stream)
        stream.flush()
        self.assertTrue(raw.getvalue().endswith("O 10 → 13 \U0001f916\n".encode("utf-8")))


if __name__ == "__main__":
    unittest.main()
