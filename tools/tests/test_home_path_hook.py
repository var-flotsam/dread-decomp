"""tools/hooks/home_path_hook.py, the PostToolUse hook for Write and Edit: it warns (never blocks) when an edited,
not-ignored file of a checkout holds a home path tools/policy_check.py rejects, and stays quiet otherwise.

The files are written in a scratch git repository (with a tools/policy_check.py of its own, which is how the hook
recognises a checkout), so the test touches nothing in the tree. The home paths are built from pieces so this file
does not itself hold one."""

import json
import shutil
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

from tools.tests import _path  # noqa: F401

ROOT = Path(__file__).resolve().parents[2]
SCRIPT = ROOT / "tools" / "hooks" / "home_path_hook.py"
SETTINGS = json.loads((ROOT / ".claude" / "settings.json").read_text(encoding="utf-8"))
HOME = "C:" + "\\Users\\" + "someone\\repos\\x"
HOME_POSIX = "/" + "home/" + "someone/x"


class Hook(unittest.TestCase):
    def setUp(self):
        self.dir = Path(tempfile.mkdtemp())
        self.repo = self.dir / "repo"
        (self.repo / "tools").mkdir(parents=True)
        (self.repo / "tools" / "policy_check.py").write_text("", encoding="utf-8")
        (self.repo / ".gitignore").write_text("ignored/\n", encoding="utf-8")
        subprocess.run(["git", "init", "-q", str(self.repo)], check=True, capture_output=True)

    def tearDown(self):
        shutil.rmtree(self.dir, ignore_errors=True)

    def write(self, rel, text, base=None):
        p = (base or self.repo) / rel
        p.parent.mkdir(parents=True, exist_ok=True)
        p.write_text(text, encoding="utf-8")
        return p

    def call(self, stdin):
        r = subprocess.run([sys.executable, str(SCRIPT)], input=stdin if isinstance(stdin, bytes) else stdin.encode(),
                           capture_output=True, timeout=30)
        self.assertEqual(r.returncode, 0, r.stderr)
        return r.stdout.decode().strip()

    def payload(self, path, tool="Edit"):
        return json.dumps({"hook_event_name": "PostToolUse", "tool_name": tool,
                           "tool_input": {"file_path": str(path)}, "tool_response": {}})

    def test_clean_file(self):
        p = self.write("docs/a.md", "Paths are written %USERPROFILE%\\repos or <main checkout>.\n")
        self.assertEqual(self.call(self.payload(p)), "")

    def test_home_path_warns(self):
        for text, tool in ((f"one\ntwo {HOME}\n", "Edit"), (f"{HOME_POSIX}\n", "Write")):
            with self.subTest(tool=tool):
                p = self.write("docs/b.md", text)
                out = json.loads(self.call(self.payload(p, tool)))
                spec = out["hookSpecificOutput"]
                self.assertEqual(spec["hookEventName"], "PostToolUse")
                self.assertIn("docs/b.md", spec["additionalContext"])
                self.assertIn("home path", spec["additionalContext"])
                self.assertNotIn("decision", out)
        p = self.write("docs/c.md", f"one\ntwo {HOME}\n")
        self.assertIn("docs/c.md:2", self.call(self.payload(p)))

    def test_gitignored_file(self):
        p = self.write("ignored/notes.md", HOME + "\n")
        self.assertEqual(self.call(self.payload(p)), "")

    def test_outside_a_checkout(self):
        p = self.write("loose.md", HOME + "\n", base=self.dir)
        self.assertEqual(self.call(self.payload(p)), "")

    def test_missing_file(self):
        self.assertEqual(self.call(self.payload(self.repo / "docs" / "gone.md")), "")

    def test_malformed_input(self):
        for stdin in ("not json", "", "[]", json.dumps({"tool_input": "x"}), json.dumps({"tool_input": {}}),
                      json.dumps({"tool_input": {"file_path": 7}})):
            with self.subTest(stdin=stdin):
                self.assertEqual(self.call(stdin), "")

    def test_byte_order_mark(self):
        p = self.write("docs/d.md", HOME + "\n")
        self.assertIn("additionalContext", self.call((chr(0xFEFF) + self.payload(p)).encode("utf-8")))

    def test_binary_file(self):
        p = self.repo / "docs" / "e.png"
        p.parent.mkdir(parents=True, exist_ok=True)
        p.write_bytes(b"\x89PNG\0\0" + HOME.encode())
        self.assertEqual(self.call(self.payload(p)), "")


class Settings(unittest.TestCase):
    def test_post_tool_use_entry(self):
        entries = SETTINGS["hooks"]["PostToolUse"]
        ours = [h for e in entries if set(e["matcher"].split("|")) >= {"Write", "Edit"} for h in e["hooks"]
                if "tools/hooks/home_path_hook.py" in h["command"]]
        self.assertEqual(len(ours), 1)
        self.assertTrue(ours[0]["command"].endswith("|| exit 0"))


if __name__ == "__main__":
    unittest.main()
