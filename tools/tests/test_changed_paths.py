"""tools/changed_paths.py: the changed paths and tree contents the workflows decide from, in temporary repositories.

A path with a non-ASCII byte is itself (not `"src/game/\\303\\234nk.cpp"`), a submodule pointer bump counts whatever
`.gitmodules` or `diff.ignoreSubmodules` says, a move lists both paths, and the inputs hash is the old pipeline's
(`git ls-tree -r | awk | sha256sum`) for a tree it could read.
"""

import hashlib
import os
import subprocess
import tempfile
import unittest
from pathlib import Path

from tools import changed_paths

DECOMP = r"^(src|include|lib)/|^data/functions/"


class Repo:
    def __init__(self, path: Path):
        self.path = path
        path.mkdir(parents=True)
        self.git("init", "-q")

    def git(self, *args: str) -> str:
        return subprocess.run(["git", "-c", "user.name=t", "-c", "user.email=t@example.com",
                               "-c", "core.autocrlf=false", *args], cwd=self.path, check=True, capture_output=True,
                              text=True, encoding="utf-8").stdout.strip()

    def commit(self, files: dict[str, str]) -> str:
        for rel, text in files.items():
            p = self.path / rel
            p.parent.mkdir(parents=True, exist_ok=True)
            p.write_text(text, encoding="utf-8", newline="\n")
        self.git("add", "-A")
        self.git("commit", "-qm", "c")
        return self.git("rev-parse", "HEAD")

    def entries(self, names: list[str]) -> str:
        """Commit a tree of exactly these names (any bytes but NUL: they go into the index directly, no files, so
        a newline or a quote is fine on Windows too), all one blob."""
        blob = self.path / ".blob"
        blob.write_text("x\n", encoding="utf-8", newline="\n")
        oid = self.git("hash-object", "-w", str(blob))
        blob.unlink()
        self.git("read-tree", "--empty")
        for name in names:
            # (protectNTFS refuses a backslash or a quote in a name, though the tree is never checked out here)
            self.git("-c", "core.protectNTFS=false", "update-index", "--add", "--cacheinfo", f"100644,{oid},{name}")
        self.git("commit", "-q", "--allow-empty", "-m", "entries")
        return self.git("rev-parse", "HEAD")

    def submodule(self, sha: str, ignore: bool) -> str:
        if ignore:
            self.git("config", "-f", ".gitmodules", "submodule.lib/sub.path", "lib/sub")
            self.git("config", "-f", ".gitmodules", "submodule.lib/sub.url", "./sub")
            self.git("config", "-f", ".gitmodules", "submodule.lib/sub.ignore", "all")
            self.git("add", ".gitmodules")
        self.git("update-index", "--add", "--cacheinfo", f"160000,{sha * 40},lib/sub")
        self.git("commit", "-qm", "submodule")
        return self.git("rev-parse", "HEAD")


class ChangedPaths(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.repo = Repo(Path(self.tmp.name) / "repo")
        self.addCleanup(self.tmp.cleanup)

    def changed(self, rng: str) -> list[str]:
        return changed_paths.changed(self.repo.path, rng)

    def test_a_non_ascii_path_is_itself_and_matches_the_pattern(self):
        a = self.repo.commit({"docs/a.md": "a\n"})
        b = self.repo.commit({"src/game/Ünk.cpp": "int u;\n", "docs/b.md": "b\n"})
        got = self.changed(f"{a}...{b}")
        self.assertIn("src/game/Ünk.cpp", got)
        import re
        self.assertTrue(any(re.search(DECOMP, p) for p in got))
        # the bare git command is the bug: quoted, so no `^src/` pattern matches it
        plain = self.repo.git("-c", "core.quotePath=true", "diff", "--name-only", a, b).splitlines()
        self.assertFalse([p for p in plain if "nk.cpp" in p and p.startswith("src/")])

    def test_a_submodule_bump_counts_with_ignore_all(self):
        a = self.repo.submodule("1", ignore=True)
        b = self.repo.submodule("2", ignore=False)
        self.assertEqual(self.repo.git("diff", "--name-only", a, b), "")   # hidden from git diff
        self.assertEqual(self.changed(f"{a}..{b}"), ["lib/sub"])
        self.assertEqual(self.changed(f"{a}...{b}"), ["lib/sub"])
        self.repo.git("config", "diff.ignoreSubmodules", "all")
        self.assertEqual(self.changed(f"{a}..{b}"), ["lib/sub"])

    def test_a_move_lists_both_paths(self):
        a = self.repo.commit({"src/x/A.cpp": "int a;\n"})
        self.repo.git("mv", "src/x/A.cpp", "drafts_A.cpp")
        self.repo.git("commit", "-qm", "move")
        b = self.repo.git("rev-parse", "HEAD")
        self.assertEqual(self.changed(f"{a}..{b}"), ["drafts_A.cpp", "src/x/A.cpp"])

    def test_three_dots_diffs_from_the_merge_base(self):
        base = self.repo.commit({"docs/a.md": "a\n"})
        self.repo.git("checkout", "-q", "-b", "side")
        side = self.repo.commit({"src/s.cpp": "int s;\n"})
        self.repo.git("checkout", "-q", "-")
        main = self.repo.commit({"include/m.h": "int m;\n"})
        self.assertEqual(self.changed(f"{main}...{side}"), ["src/s.cpp"])
        self.assertEqual(self.changed(f"{main}..{side}"), ["include/m.h", "src/s.cpp"])
        self.assertEqual(base, self.repo.git("merge-base", main, side))

    def test_a_replace_ref_does_not_change_the_answer(self):
        a = self.repo.commit({"docs/a.md": "a\n"})
        b = self.repo.commit({"src/b.cpp": "int b;\n"})
        c = self.repo.commit({"docs/c.md": "c\n"})
        self.repo.git("replace", b, a)   # a fake history in which b changed nothing
        self.assertEqual(self.changed(f"{a}..{b}"), ["src/b.cpp"])
        self.assertEqual(self.changed(f"{a}..{c}"), ["docs/c.md", "src/b.cpp"])

    def test_not_a_range_is_an_error(self):
        with self.assertRaises(ValueError):
            self.changed("HEAD")

    def test_the_inputs_hash_is_the_old_pipelines_for_a_plain_tree(self):
        self.repo.commit({"src/a.cpp": "int a;\n", "docs/a.md": "a\n", "data/functions/main_00.csv": "x\n"})
        self.repo.submodule("3", ignore=False)
        old = self.repo.git("ls-tree", "-r", "HEAD")
        lines = [ln for ln in old.splitlines() if ln.split("\t", 1)[1].startswith(("src/", "include/", "lib/",
                                                                                   "data/functions/"))]
        want = hashlib.sha256(("\n".join(lines) + "\n").encode()).hexdigest()
        self.assertEqual(changed_paths.inputs_hash(self.repo.path, "HEAD", DECOMP), want)

    def test_the_inputs_hash_sees_a_non_ascii_path_and_a_submodule(self):
        self.repo.commit({"docs/a.md": "a\n"})
        h0 = changed_paths.inputs_hash(self.repo.path, "HEAD", DECOMP)
        self.repo.commit({"src/game/Ünk.cpp": "int u;\n"})
        h1 = changed_paths.inputs_hash(self.repo.path, "HEAD", DECOMP)
        self.assertNotEqual(h0, h1)
        self.repo.submodule("4", ignore=True)
        h2 = changed_paths.inputs_hash(self.repo.path, "HEAD", DECOMP)
        self.assertNotEqual(h1, h2)
        self.repo.git("update-index", "--cacheinfo", f"160000,{'5' * 40},lib/sub")
        self.repo.git("commit", "-qm", "bump")
        self.assertNotEqual(h2, changed_paths.inputs_hash(self.repo.path, "HEAD", DECOMP))

    NAMES = ["src/plain.cpp", "src/game/Ünk.cpp", 'src/q"uote.cpp', "src/back\\slash.cpp", "src/t\tab.cpp",
             "src/new\nline.cpp", "src/del\x7f.cpp", "src/bell\x07.cpp", "src/sp ace.cpp", "docs/Ünk.md"]

    def test_quote_path_is_git_s_own_quoting(self):
        self.repo.entries(self.NAMES)
        quoted = [ln.split("\t", 1)[1] for ln in self.repo.git("ls-tree", "-r", "--full-tree", "HEAD").split("\n")
                  if "\t" in ln and not ln.startswith(" ")]
        # (the listing is split on newlines, but the one name with a newline is quoted by git, so each line is one)
        self.assertEqual(sorted(quoted), sorted(changed_paths.quote_path(n) for n in self.NAMES))

    def test_the_inputs_hash_is_the_text_git_ls_tree_prints_for_the_matching_paths(self):
        self.repo.entries(self.NAMES)
        listing = self.repo.git("ls-tree", "-r", "--full-tree", "HEAD").split("\n")
        want = "".join(f"{ln}\n" for ln in listing if ln.split("\t", 1)[1].startswith(('src/', '"src/')))
        got = changed_paths.inputs_hash(self.repo.path, "HEAD", r"^src/")
        self.assertEqual(got, hashlib.sha256(want.encode()).hexdigest())

    def test_a_name_with_a_newline_cannot_forge_a_line(self):
        # (the unquoted form of the one-name tree reads as the two-name tree, so the two hashed alike)
        two = self.repo.entries(["src/a.cpp", "src/b.cpp"])
        meta = self.repo.git("ls-tree", "--full-tree", two, "src/a.cpp").split("\t")[0]
        h2 = changed_paths.inputs_hash(self.repo.path, two, r"^src/")
        one = self.repo.entries([f"src/a.cpp\n{meta}\tsrc/b.cpp"])
        h1 = changed_paths.inputs_hash(self.repo.path, one, r"^src/")
        self.assertNotEqual(h1, h2)
        forged = f"{meta}\tsrc/a.cpp\n{meta}\tsrc/b.cpp\n"
        self.assertEqual(h2, hashlib.sha256(forged.encode()).hexdigest())

    def test_a_name_with_a_newline_is_always_a_hit(self):
        import re
        rx = re.compile(r"\.md$")
        self.assertTrue(changed_paths.hits("docs/a.md", rx))
        self.assertFalse(changed_paths.hits("docs/a.md", rx, invert=True))
        # `$` matches before a final newline; the name is a hit either way instead of a silent skip or a false skip
        self.assertTrue(changed_paths.hits("src/a.cpp\n", re.compile(r"^docs/|\.md$"), invert=True))
        self.assertTrue(changed_paths.hits("src/a.md\n", re.compile(r"^docs/|\.md$"), invert=True))
        self.assertTrue(changed_paths.hits("tools/x.py\n", re.compile(r"^tools/x\.py$")))

    def test_an_error_is_exit_2_not_no_match(self):
        old = os.getcwd()
        os.chdir(self.repo.path)
        self.addCleanup(os.chdir, old)
        self.repo.commit({"docs/a.md": "a\n"})
        out = Path(self.tmp.name) / "c.txt"
        out.write_bytes(b"src/a.cpp\0")
        self.assertEqual(changed_paths.main(["match", "--list", str(out), "^src/"]), 0)
        self.assertEqual(changed_paths.main(["match", "--list", str(out), "^docs/"]), 1)
        self.assertEqual(changed_paths.main(["match", "--list", str(out), "("]), 2)           # a bad pattern
        self.assertEqual(changed_paths.main(["match", "--list", str(out) + "x", "^src/"]), 2)   # no such list
        self.assertEqual(changed_paths.main(["list", "--range", "nope...HEAD", "--out", str(out)]), 2)
        self.assertEqual(changed_paths.main(["list", "--range", "HEAD", "--out", str(out)]), 2)
        self.assertEqual(changed_paths.main(["inputs", "--rev", "nope", "^src/"]), 2)

    def test_the_command_line(self):
        a = self.repo.commit({"docs/a.md": "a\n"})
        b = self.repo.commit({"src/game/Ünk.cpp": "int u;\n", "docs/b.md": "b\n"})
        out = Path(self.tmp.name) / "changed.txt"
        old = os.getcwd()
        os.chdir(self.repo.path)
        self.addCleanup(os.chdir, old)
        self.assertEqual(changed_paths.main(["list", "--range", f"{a}...{b}", "--out", str(out)]), 0)
        self.assertEqual(out.read_bytes(), "docs/b.md\0src/game/Ünk.cpp\0".encode())
        self.assertEqual(changed_paths.main(["match", "--list", str(out), DECOMP]), 0)
        self.assertEqual(changed_paths.main(["match", "--list", str(out), "^tools/"]), 1)
        self.assertEqual(changed_paths.main(["match", "--invert", "--list", str(out), r"^docs/|\.md$"]), 0)
        self.assertEqual(changed_paths.main(["match", "--invert", "--list", str(out), "^docs/|^src/"]), 1)
        out.write_bytes(b"")
        self.assertEqual(changed_paths.main(["match", "--invert", "--list", str(out), "x"]), 1)


if __name__ == "__main__":
    unittest.main()
