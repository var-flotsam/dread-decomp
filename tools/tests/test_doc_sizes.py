"""tools/doc_sizes.py: the sizes of the documents a session reads first, and the handoff's limit."""

import tempfile
import unittest
from pathlib import Path

from tools.tests import _path  # noqa: F401
import doc_sizes


class DocSizes(unittest.TestCase):
    def tree(self, files: dict[str, str]) -> Path:
        root = Path(tempfile.mkdtemp())
        for rel, text in files.items():
            p = root / rel
            p.parent.mkdir(parents=True, exist_ok=True)
            p.write_bytes(text.encode("utf-8"))
        return root

    def test_counts_lines_bytes_and_tokens(self):
        root = self.tree({"CLAUDE.md": "a\nbb\n", "docs/HANDOFF.md": "x" * 8})
        rows = {r["path"]: r for r in doc_sizes.measure(root)}
        self.assertEqual((rows["CLAUDE.md"]["lines"], rows["CLAUDE.md"]["bytes"]), (2, 5))
        self.assertEqual(rows["docs/HANDOFF.md"]["lines"], 1)  # no final newline still counts its line
        self.assertEqual(rows["docs/HANDOFF.md"]["tokens"], 2)

    def test_absent_file_is_listed_and_not_counted(self):
        rows = doc_sizes.measure(self.tree({"CLAUDE.md": "a\n"}))
        absent = [r for r in rows if not r["present"]]
        self.assertEqual({r["path"] for r in absent},
                         {"docs/HANDOFF.md", "docs/reviews/2026-12-01/followups.md"})
        self.assertIn("absent", "\n".join(doc_sizes.table(rows)))
        self.assertIn("| **Read before the first command** | 1 | 2 |", "\n".join(doc_sizes.table(rows)))

    def test_handoff_over_its_lines_or_bytes(self):
        lines, size = doc_sizes.LIMITS["docs/HANDOFF.md"]
        at_limit = self.tree({"docs/HANDOFF.md": "x\n" * lines})
        self.assertEqual(next(r for r in doc_sizes.measure(at_limit) if r["path"] == "docs/HANDOFF.md")["over"], [])
        too_long = self.tree({"docs/HANDOFF.md": "x\n" * (lines + 1)})
        self.assertEqual(next(r for r in doc_sizes.measure(too_long) if r["path"] == "docs/HANDOFF.md")["over"],
                         ["lines"])
        too_big = self.tree({"docs/HANDOFF.md": "x" * (size + 1)})
        self.assertEqual(next(r for r in doc_sizes.measure(too_big) if r["path"] == "docs/HANDOFF.md")["over"],
                         ["bytes"])

    def test_only_the_handoff_has_a_limit(self):
        root = self.tree({"CLAUDE.md": "x\n" * 10_000})
        self.assertEqual([r["path"] for r in doc_sizes.measure(root) if r["over"]], [])

    def test_check_and_summary(self):
        lines, _ = doc_sizes.LIMITS["docs/HANDOFF.md"]
        root = self.tree({"docs/HANDOFF.md": "x\n" * (lines + 1)})
        old = doc_sizes.ROOT
        doc_sizes.ROOT = root
        try:
            out = root / "summary.md"
            self.assertEqual(doc_sizes.main(["--summary", str(out)]), 0)  # the summary alone never fails
            self.assertIn("over: lines", out.read_text(encoding="utf-8"))
            self.assertEqual(doc_sizes.main(["--check", "--summary", str(out)]), 1)
        finally:
            doc_sizes.ROOT = old

    def test_the_tree_is_within_its_limits(self):
        self.assertEqual([r["path"] for r in doc_sizes.measure() if r["over"]], [])


if __name__ == "__main__":
    unittest.main()
