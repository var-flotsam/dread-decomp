"""tools/policy_check.py's content rules. Samples are assembled at run time so this file itself
passes the check."""

import unittest

from tools.tests import _path  # noqa: F401
import policy_check


class Rules(unittest.TestCase):
    def test_listing(self):
        lines = "".join(f"71{i:08x}: " + "ld" + "r x0, [x1]\n" for i in range(4))
        self.assertTrue(policy_check.LISTING.search(lines))
        self.assertTrue(policy_check.LISTING.search(lines.split("\n", 1)[0] + "\n"))

    def test_single_line_caught(self):
        mn = "ld" + "r x0, [x1]"
        for prefix in ("", "// ", "/* ", " * ", "# ", "; "):
            self.assertTrue(policy_check.LISTING.search(f"{prefix}71000100a0: {mn}\n"), prefix)
        self.assertTrue(policy_check.LISTING.search(f"// 71000100a0: {mn}"))  # no trailing newline

    @staticmethod
    def _run(prefix, n=3, addr="71" + "0000a0", body=None):
        body = body or ("ld" + "r x0, [x1, #8]")
        return "".join(f"{prefix}{addr}{i:02x}: {body}\n" for i in range(n))

    def test_listing_in_comments(self):
        for prefix in ("// ", "//", "/* ", " * ", "# ", "; ", "    // ", "/// "):
            self.assertTrue(policy_check.LISTING.search(self._run(prefix)), prefix)
        # with encoding bytes, and a 0x prefix
        self.assertTrue(policy_check.LISTING.search(self._run("// 0x", body="e0 03 01 aa " + "mo" + "v x0, x1")))
        self.assertTrue(policy_check.LISTING.search(self._run("// ", body="a9bf7bfd " + "st" + "p x29, x30, [sp, #-16]!")))
        self.assertTrue(policy_check.LISTING.search(self._run("// ", body="r" + "et")))

    def test_prose_and_constants_not_listing(self):
        mn = "ld" + "r"
        prose = f"// the loader runs `{mn} x0, [x1]` first, then the table at 0x71000100a0 is read\n" * 3
        self.assertFalse(policy_check.LISTING.search(prose))
        self.assertFalse(policy_check.LISTING.search("// the " + mn + " x0, [x1] form is used\n"))
        consts = "".join(f"// 0x71000100{i:02x} and the next one\n" for i in range(4))
        self.assertFalse(policy_check.LISTING.search(consts))
        self.assertFalse(policy_check.LISTING.search("constexpr u64 kBase = 0x71000100a0;\n" * 4))
        self.assertFalse(policy_check.LISTING.search("// 71000100a0: and the rest\n// 71000100a4: add up the totals\n"))

    def test_keys(self):
        k = "".join(f"key_{i} = " + "ab" * 16 + "\n" for i in range(2))
        self.assertTrue(policy_check.KEYS.search(k))

    def test_home_paths(self):
        self.assertTrue(policy_check.HOME_PATH.search("C:" + "\\Users\\" + "someone\\x"))
        self.assertTrue(policy_check.HOME_PATH.search("/" + "home/" + "someone/x"))
        self.assertFalse(policy_check.HOME_PATH.search("%USERPROFILE%\\x and $HOME/x"))

    def test_email(self):
        self.assertTrue(policy_check.EMAIL.search("someone" + "@" + "mail.test.org"))
        self.assertFalse(policy_check.EMAIL.search("123+someone" + "@" + "users.noreply.github.com"))

    def test_local_dirs_and_types(self):
        self.assertTrue(policy_check.problems("orig/2.1.0/x"))
        self.assertTrue(policy_check.problems("src/x.nso"))


class VerifierSplit(unittest.TestCase):
    """--base fails a change set that touches a lean verifier file (tools/batch/lean/verifiers.py) and src/ or
    drafts/ together."""

    def run_base(self, changed):
        import contextlib
        import io
        import sys
        from unittest import mock
        with mock.patch.object(policy_check, "tracked", lambda base: []), \
                mock.patch.object(policy_check, "changed_since", lambda base: changed), \
                mock.patch.object(sys, "argv", ["policy_check.py", "--base", "origin/main"]), \
                contextlib.redirect_stdout(io.StringIO()) as out:
            return policy_check.main(), out.getvalue()

    def test_the_real_list_is_used(self):
        self.assertIn("tools/trymatch.py", policy_check.verifiers.files(policy_check.ROOT))

    def test_a_verifier_with_src_fails(self):
        status, out = self.run_base(["tools/trymatch.py", "src/game/a.cpp"])
        self.assertEqual(status, 1)
        self.assertIn("policy: tools/trymatch.py: a verifier file", out)

    def test_a_verifier_with_drafts_fails(self):
        self.assertEqual(self.run_base(["tools/batch/lean/try.py", "drafts/INDEX.csv"])[0], 1)

    def test_apart_they_pass(self):
        self.assertEqual(self.run_base(["tools/trymatch.py", "tools/tests/test_x.py"])[0], 0)
        self.assertEqual(self.run_base(["src/game/a.cpp", "data/functions/main_00.csv"])[0], 0)


if __name__ == "__main__":
    unittest.main()
