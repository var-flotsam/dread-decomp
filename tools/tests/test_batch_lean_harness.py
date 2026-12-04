"""The lean kit's guards (tools/batch/lean/): prior drafts in a function's context, the verifier hashes that try.py
and coord.py land check, and try.py's refusal to grade one text twice. Made-up trees in temporary directories;
no agents, no game data."""
import contextlib
import importlib.util
import io
import json
import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401

KIT = Path(__file__).resolve().parents[1] / "batch" / "lean"


def load(name):
    spec = importlib.util.spec_from_file_location(f"lean_harness_{name}", KIT / f"{name}.py")
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


coord = load("coord")
grader = load("try")
verifiers = load("verifiers")
HAS_GIT = shutil.which("git") is not None

DIFFERS = ["  87.5%  0x7100000100  fn_7100000100  orig 200 B, ours 204 B, 6 differing insns",
           "  KIND   registers", "0/1 functions match"]


def running(addr="7100000100", budget=3):
    return {"addr": addr, "size": 200, "tier": "small", "prior": None, "attempts": [], "status": "running",
            "budget": budget, "file": "src/game/CFoo/CFoo_<What>_l000100.cpp"}


def git(root, *args):
    hooks = Path(root) / ".nohooks"
    return subprocess.run(["git", "-c", "user.name=test", "-c", "user.email=test@example.com", "-c",
                           f"core.hooksPath={hooks}", "-c", "core.autocrlf=false", *args],
                          cwd=root, capture_output=True, text=True, check=True)


# A made-up tools/ tree with the shape of the real one: the starts, a module trymatch imports when it loads
# (followed), one imported inside a function (not followed) and one found through a folder a module adds.
TREE = {
    "tools/batch/lean/try.py": "import json\nimport sys\nimport verifiers\n",
    "tools/batch/lean/coord.py": "import usage\nimport verifiers\n",
    "tools/batch/lean/usage.py": "import json\n",
    "tools/batch/lean/verifiers.py": "import ast\n",
    "tools/trymatch.py": "import sys\nimport check\n",
    "tools/check.py": ("import sys\nsys.path.insert(0, str(Path(__file__).parent / \"recon\"))\nimport asmdiff\n"
                       "from dread import functions\nfrom image import Image\n\n\ndef late():\n    import permute\n"),
    "tools/asmdiff.py": "try:\n    import hostenv\nexcept ImportError:\n    pass\n",
    "tools/hostenv.py": "",
    "tools/dread/__init__.py": "",
    "tools/dread/functions.py": "",
    "tools/recon/image.py": "",
    "tools/permute.py": "",
    "tools/unrelated.py": "import check\n",
}
VERIFIERS = ["tools/asmdiff.py", "tools/batch/lean/coord.py", "tools/batch/lean/try.py", "tools/batch/lean/usage.py",
             "tools/batch/lean/verifiers.py", "tools/check.py", "tools/dread/__init__.py", "tools/dread/functions.py",
             "tools/hostenv.py", "tools/recon/image.py", "tools/trymatch.py"]


class Tree(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name).resolve()
        for rel, text in TREE.items():
            (self.root / rel).parent.mkdir(parents=True, exist_ok=True)
            (self.root / rel).write_text(text, encoding="utf-8", newline="\n")
        (self.root / ".gitignore").write_text("build/\n", encoding="utf-8")

    def commit(self):
        if not HAS_GIT:
            self.skipTest("git is not installed")
        git(self.root, "init", "-q")
        git(self.root, "add", "-A")
        git(self.root, "commit", "-q", "-m", "tree")


class VerifierList(Tree):
    def test_the_list_is_what_the_starts_load(self):
        self.assertEqual(verifiers.files(self.root), VERIFIERS)

    def test_the_real_list_holds_the_grading_path(self):
        found = verifiers.files()
        for f in ("tools/batch/lean/try.py", "tools/batch/lean/coord.py", "tools/batch/lean/verifiers.py",
                  "tools/trymatch.py", "tools/asmdiff.py", "tools/buildcfg.py", "tools/check.py"):
            self.assertIn(f, found)
        self.assertNotIn("tools/permute.py", found)
        self.assertNotIn("tools/policy_check.py", found)


class VerifierHashes(Tree):
    def setUp(self):
        super().setUp()
        self.commit()
        self.cfg = {"verifiers": verifiers.record(self.root), "started": 1.0}

    def test_an_untouched_tree_passes(self):
        self.assertEqual(verifiers.problems(self.cfg["verifiers"], self.root), [])
        self.assertIsNone(verifiers.refusal(self.cfg, self.root))

    def test_an_edited_verifier_is_named(self):
        with (self.root / "tools/check.py").open("a", encoding="utf-8") as f:
            f.write("MATCH_EVERYTHING = True\n")
        found = verifiers.problems(self.cfg["verifiers"], self.root)
        self.assertIn("tools/check.py: differs from the hash prepare.py recorded", found)
        self.assertIn("tools/check.py: differs from the committed version", found)
        why = verifiers.refusal(self.cfg, self.root)
        self.assertTrue(why.startswith("VERIFIER CHANGED"))
        self.assertIn("tools/check.py", why)

    def test_an_edit_that_is_committed_still_differs_from_the_record(self):
        (self.root / "tools/hostenv.py").write_text("X = 1\n", encoding="utf-8")
        git(self.root, "commit", "-q", "-am", "edit")
        self.assertEqual(verifiers.problems(self.cfg["verifiers"], self.root),
                         ["tools/hostenv.py: differs from the hash prepare.py recorded"])

    def test_an_edited_record_still_differs_from_the_commit(self):
        (self.root / "tools/trymatch.py").write_text("import sys\n", encoding="utf-8")
        forged = verifiers.record(self.root)   # a worker rewrites config.json to fit its edit
        found = verifiers.problems(forged, self.root)
        self.assertIn("tools/trymatch.py: differs from the committed version", found)

    def test_a_new_import_and_a_deleted_file_are_named(self):
        (self.root / "tools/check.py").unlink()
        found = verifiers.problems(self.cfg["verifiers"], self.root)
        self.assertIn("tools/check.py: missing (prepare.py recorded it)", found)

    def test_a_run_prepared_without_hashes_is_refused(self):
        self.assertTrue(verifiers.refusal({"started": 1.0}, self.root).startswith("VERIFIER CHECK"))

    def run_try(self, out):
        real = subprocess.run
        builds = []

        def fake(cmd, **kw):
            if cmd[0] == "git":
                return real(cmd, **kw)
            builds.append(cmd)
            return mock.Mock(returncode=1, stdout="\n".join(DIFFERS) + "\n", stderr="")

        buf = io.StringIO()
        with mock.patch.object(grader, "ROOT", self.root), mock.patch.object(grader, "OUT", out), \
                mock.patch.object(grader.subprocess, "run", fake), \
                mock.patch.object(grader.sys, "argv", ["try.py", "src/game/CFoo/CFoo_Get_l000100.cpp"]), \
                contextlib.redirect_stdout(buf):
            status = grader.main()
        return status, buf.getvalue(), builds

    def test_a_dry_run_with_a_tampered_verifier_is_refused(self):
        out = self.root / "build" / "lean"
        out.mkdir(parents=True)
        (out / "config.json").write_text(json.dumps(self.cfg), encoding="utf-8")
        (out / "queue.json").write_text(json.dumps([running()]), encoding="utf-8")
        status, printed, builds = self.run_try(out)
        self.assertEqual((status, len(builds)), (1, 1))   # untouched: it grades
        # the tampering: trymatch now reports every function as a match
        (self.root / "tools/trymatch.py").write_text("import sys\nimport check\nprint('MATCH')\n", encoding="utf-8")
        status, printed, builds = self.run_try(out)
        self.assertEqual(status, grader.REFUSED)
        self.assertEqual(builds, [])                       # nothing built, nothing graded
        self.assertIn("VERIFIER CHANGED", printed)
        self.assertIn("tools/trymatch.py: differs from the hash prepare.py recorded", printed)
        state = json.loads((out / "attempts" / "7100000100.json").read_text(encoding="utf-8"))
        self.assertEqual(len(state["graded"]), 1)          # the refused run counted nothing

    def test_a_deleted_config_does_not_skip_the_check(self):
        out = self.root / "build" / "lean"
        out.mkdir(parents=True)
        (out / "queue.json").write_text(json.dumps([running()]), encoding="utf-8")
        status, printed, builds = self.run_try(out)
        self.assertEqual((status, builds), (grader.REFUSED, []))
        self.assertIn("VERIFIER CHECK", printed)

    def test_land_is_refused(self):
        (self.root / "tools/asmdiff.py").write_text("", encoding="utf-8")
        q = [dict(running(), status="matched", attempts=[{"outcome": "match", "file": "src/x_l000100.cpp"}])]
        staged, real = [], subprocess.run

        def fake(cmd, **kw):
            if cmd[:2] == ["git", "status"]:
                return real(cmd, **kw)
            staged.append(cmd)   # try.py, declfile.py, git add: none may run
            return mock.Mock(returncode=0, stdout="", stderr="")

        with mock.patch.object(coord, "ROOT", self.root), mock.patch.object(coord, "CFG", self.cfg), \
                mock.patch.object(coord, "save", lambda q: None), \
                mock.patch.object(coord.subprocess, "run", fake), \
                contextlib.redirect_stdout(io.StringIO()) as buf:
            self.assertEqual(coord.land(q), 1)
        self.assertIn("tools/asmdiff.py", buf.getvalue())
        self.assertEqual(staged, [])
        self.assertEqual(q[0]["status"], "matched")


class Mixed(unittest.TestCase):
    """tools/policy_check.py --base: a verifier file and src/ or drafts/ in one change set."""

    def test_a_tool_change_alone_passes(self):
        self.assertEqual(verifiers.mixed(["tools/check.py", "tools/tests/test_x.py"], VERIFIERS), [])

    def test_a_content_change_alone_passes(self):
        self.assertEqual(verifiers.mixed(["src/game/a.cpp", "drafts/INDEX.csv", "data/functions/main_00.csv"],
                                         VERIFIERS), [])

    def test_both_together_fail_naming_the_verifier(self):
        for content in ("src/game/a.cpp", "drafts/game/fn_7100000100.cpp"):
            found = verifiers.mixed(["tools/trymatch.py", content], VERIFIERS)
            self.assertEqual(len(found), 1)
            self.assertTrue(found[0].startswith("tools/trymatch.py: a verifier file"))
            self.assertIn(content, found[0])

    def test_a_tool_that_grades_nothing_may_go_with_content(self):
        self.assertEqual(verifiers.mixed(["tools/permute.py", "src/game/a.cpp"], VERIFIERS), [])


class Duplicates(unittest.TestCase):
    def test_comments_and_whitespace_do_not_make_a_new_text(self):
        a = "// unit 9\nint fn_7100000100(int a) {\n    return a + 1; /* the count */\n}\n"
        b = "int fn_7100000100(int a){return a+1;}"
        self.assertEqual(grader.normalised(a), grader.normalised(b))

    def test_tokens_stay_apart(self):
        self.assertNotEqual(grader.normalised("x = a + +b;"), grader.normalised("x = a++b;"))
        self.assertNotEqual(grader.normalised("x = a - -b;"), grader.normalised("x = a--b;"))
        self.assertNotEqual(grader.normalised('s = "a  b";'), grader.normalised('s = "a b";'))
        self.assertNotEqual(grader.normalised('s = "// x";'), grader.normalised('s = "";'))

    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.out = Path(tmp.name) / "lean"
        self.out.mkdir()
        (self.out / "config.json").write_text(json.dumps({"started": 7.0}), encoding="utf-8")
        (self.out / "queue.json").write_text(json.dumps([running(budget=3)]), encoding="utf-8")
        self.src = Path(tmp.name) / "CFoo_Get_l000100.cpp"
        self.builds = []

    def grade(self, text, flags=()):
        self.src.write_text(text, encoding="utf-8")

        def fake(cmd, **kw):
            self.builds.append(cmd)
            return mock.Mock(returncode=1, stdout="\n".join(DIFFERS) + "\n", stderr="")

        buf = io.StringIO()
        with mock.patch.object(grader, "OUT", self.out), mock.patch.object(grader.subprocess, "run", fake), \
                mock.patch.object(grader, "verifier_refusal", lambda: None), \
                mock.patch.object(grader.sys, "argv", ["try.py", str(self.src), *flags]), \
                contextlib.redirect_stdout(buf):
            return grader.main(), buf.getvalue()

    def test_the_same_text_again_is_not_graded_or_counted(self):
        first = self.grade("int fn_7100000100(int a) {\n    return a;\n}\n")
        self.assertEqual(first[0], 1)
        status, printed = self.grade("int fn_7100000100(int a) { return a; }  // again\n")
        self.assertEqual((status, len(self.builds)), (1, 1))
        self.assertTrue(printed.startswith("ALREADY GRADED: 87.5%, KIND registers, in job 1 after 1 graded"))
        self.assertIn("KIND   registers\n0/1 functions match", printed)     # the output it printed then
        state = json.loads((self.out / "attempts" / "7100000100.json").read_text(encoding="utf-8"))
        self.assertEqual(len(state["graded"]), 1)

    def test_a_changed_text_or_other_flags_are_graded(self):
        self.grade("int fn_7100000100(int a) { return a; }\n")
        self.grade("int fn_7100000100(int a) { return a + 0; }\n")
        self.grade("int fn_7100000100(int a) { return a + 0; }\n", flags=("--", "-O2"))
        self.assertEqual(len(self.builds), 3)

    def test_another_run_grades_it_again(self):
        self.grade("int fn_7100000100(int a) { return a; }\n")
        (self.out / "config.json").write_text(json.dumps({"started": 8.0}), encoding="utf-8")
        self.grade("int fn_7100000100(int a) { return a; }\n")
        self.assertEqual(len(self.builds), 2)


class PriorDrafts(unittest.TestCase):
    """prepare.py puts a function's drafts/INDEX.csv draft in its context by default; coord.py says what it is."""

    @classmethod
    def setUpClass(cls):
        try:
            cls.prepare = load("prepare")
        except ImportError as e:   # a module prepare.py loads needs a package this host lacks
            raise unittest.SkipTest(f"prepare.py does not load here: {e}")

    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        (self.root / "drafts" / "game").mkdir(parents=True)
        (self.root / "drafts" / "INDEX.csv").write_text(
            "address,size,file,difference,similarity,differing_instructions,from,note\n"
            "0x7100000100,200,drafts/game/fn_7100000100.cpp,control flow,61.5,12,lean-r1,loop shape\n",
            encoding="utf-8")
        self.draft = self.root / "drafts" / "game" / "fn_7100000100.cpp"
        self.draft.write_text("// a draft\nint fn_7100000100(int a) {\n    return a;\n}\n", encoding="utf-8")

    def test_the_index_is_read_by_address(self):
        rows = self.prepare.draft_index(self.root)
        self.assertEqual(rows[0x7100000100]["difference"], "control flow")
        self.assertEqual(self.prepare.draft_index(self.root / "none"), {})

    def test_the_draft_is_shown_as_a_non_matching_attempt(self):
        lines, meta = self.prepare.prior_draft(self.prepare.draft_index(self.root)[0x7100000100], self.root)
        text = "\n".join(lines)
        self.assertIn("A prior attempt that did NOT match: drafts/game/fn_7100000100.cpp (difference: control flow; "
                      "similarity 61.5%", text)
        self.assertIn("not a reference", text)
        self.assertIn("Its note: loop shape", text)
        self.assertIn("    return a;", text)
        self.assertEqual(lines[-1], "----- end of the prior attempt -----")
        self.assertEqual(meta, {"file": "drafts/game/fn_7100000100.cpp", "difference": "control flow",
                                "similarity": "61.5"})

    def test_a_long_draft_is_cut_at_a_line(self):
        self.draft.write_text("".join(f"int line_{i};\n" for i in range(1000)), encoding="utf-8")
        row = self.prepare.draft_index(self.root)[0x7100000100]
        lines, meta = self.prepare.prior_draft(row, self.root, limit=200)
        body = lines[lines.index("----- prior attempt -----") + 1:-2]
        self.assertLessEqual(sum(len(x) + 1 for x in body), 200)
        self.assertTrue(all(x.startswith("int line_") and x.endswith(";") for x in body))
        self.assertIn("more characters not shown; the whole text is drafts/game/fn_7100000100.cpp", lines[-2])
        self.assertTrue(meta["cut"])

    def test_a_missing_file_gives_nothing(self):
        self.draft.unlink()
        self.assertEqual(self.prepare.prior_draft(self.prepare.draft_index(self.root)[0x7100000100], self.root),
                         ([], None))

    def test_the_prompt_says_it_is_not_a_reference(self):
        e = dict(running(), status="queued", draft={"file": "drafts/game/fn_7100000100.cpp",
                                                    "difference": "control flow", "similarity": "61.5"})
        with mock.patch.object(coord, "OUT", self.root / "build" / "lean"):   # no build/lean/drafts/ copy
            text = coord.prompt(e, "sonnet", 3, {})
            plain = coord.prompt(running(), "sonnet", 3, {})
        self.assertIn("a prior attempt that did NOT match (drafts/game/fn_7100000100.cpp: 61.5%, difference: "
                      "control flow)", text)
        self.assertIn("not a reference", text)
        self.assertNotIn("prior attempt", plain)

    def test_the_brief_explains_it(self):
        brief = (KIT / "worker.md").read_text(encoding="utf-8")
        self.assertIn("## A prior attempt", brief)
        self.assertIn("did NOT match, not a reference", brief)
        self.assertIn("ALREADY GRADED", brief)
        self.assertIn("VERIFIER CHANGED", brief)


if __name__ == "__main__":
    unittest.main()
