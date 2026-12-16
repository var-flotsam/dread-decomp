"""tools/dread/check_orphans.py (check.py's pruning of results whose source is gone) and tools/progress.py's
cached_diffs(), which counts a cached result only when this checkout has its source. Temporary directories and a
throwaway git repository only; no game data."""

import subprocess
import tempfile
import unittest
from pathlib import Path

from tools.tests import _path  # noqa: F401
from dread import check_orphans


def touch(p: Path, text: str = "x") -> Path:
    p.parent.mkdir(parents=True, exist_ok=True)
    p.write_text(text, encoding="utf-8")
    return p


def cached(cache: Path, rel: str) -> list[Path]:
    """The files check.py writes for src/<rel>.cpp."""
    return [touch(cache / (rel + s)) for s in check_orphans.SIBLINGS]


class Orphans(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.cache = Path(self.tmp.name) / "build" / "check" / "9.9.9"

    def test_source_rel(self):
        d = self.cache / "game" / "Foo.o.diff.json"
        self.assertEqual(check_orphans.source_rel(d, self.cache), "game/Foo.cpp")

    def test_only_gone_sources_are_orphans_and_all_their_files_go(self):
        live = cached(self.cache, "game/Live")
        dead = cached(self.cache, "game_old/Dead")
        alive = {"game/Live.cpp"}.__contains__
        found = check_orphans.orphans(self.cache, alive)
        self.assertEqual(found, [self.cache / "game_old" / "Dead.o.diff.json"])
        self.assertEqual(check_orphans.prune(self.cache, found), 1)
        self.assertTrue(all(p.exists() for p in live))
        self.assertFalse(any(p.exists() for p in dead))

    def test_older_diffs_left_without_the_newest_are_orphans(self):
        # (an older pruner deleted only .o, .o.inputs.json, .d and .o.diff.json; review of #1278)
        left = [touch(self.cache / "game_old" / ("Left" + s)) for s in check_orphans.OLDER_DIFFS]
        live = cached(self.cache, "game/Live")
        found = check_orphans.orphans(self.cache, {"game/Live.cpp"}.__contains__)
        self.assertEqual(found, [self.cache / "game_old" / "Left.o.diff.json"])
        self.assertEqual(check_orphans.prune(self.cache, found), 1)
        self.assertFalse(any(p.exists() for p in left))
        self.assertTrue(all(p.exists() for p in live))

    def test_an_object_without_a_diff_is_not_an_orphan(self):
        # (only a .o.diff.json is counted by progress.py; a lone object is check.py's to rebuild)
        touch(self.cache / "game" / "Lone.o")
        self.assertEqual(check_orphans.orphans(self.cache, lambda rel: False), [])

    def test_missing_cache(self):
        self.assertEqual(check_orphans.orphans(self.cache / "nope", lambda rel: False), [])

    def test_prune_refuses_a_path_outside_the_cache(self):
        outside = touch(Path(self.tmp.name) / "elsewhere" / "X.o.diff.json")
        with self.assertRaises(ValueError):
            check_orphans.prune(self.cache, [outside])
        self.assertTrue(outside.exists())


def git(cwd: Path, *args: str) -> str:
    return subprocess.run(["git", *args], cwd=cwd, capture_output=True, text=True, check=True).stdout


class Liveness(unittest.TestCase):
    """A source counts as alive in this checkout, at the ref, or in any other worktree of the repository."""

    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        base = Path(self.tmp.name)
        self.main = base / "main"
        self.main.mkdir()
        git(self.main, "init", "-q", "-b", "main")
        git(self.main, "config", "user.email", "t@example.com")
        git(self.main, "config", "user.name", "t")
        touch(self.main / "src" / "game" / "AtRef.cpp")
        git(self.main, "add", "-A")
        git(self.main, "commit", "-q", "-m", "one")
        git(self.main, "branch", "ref-branch")
        (self.main / "src" / "game" / "AtRef.cpp").unlink()   # gone from this checkout, still at the ref
        touch(self.main / "src" / "game" / "Here.cpp")
        self.other = base / "other"
        git(self.main, "worktree", "add", "-q", "-b", "side", str(self.other))
        touch(self.other / "src" / "game" / "InOtherWorktree.cpp")

    def test_alive(self):
        alive = check_orphans.liveness(self.main, "ref-branch")
        self.assertIsNotNone(alive)
        for rel in ("game/Here.cpp", "game/AtRef.cpp", "game/InOtherWorktree.cpp"):
            self.assertTrue(alive(rel), rel)
        self.assertFalse(alive("game/Nowhere.cpp"))

    def test_an_unreadable_ref_prunes_nothing(self):
        self.assertIsNone(check_orphans.liveness(self.main, "no-such-ref"))


class ProgressCountsLiveResultsOnly(unittest.TestCase):
    def test_cached_diffs(self):
        try:
            import progress
        except ImportError as e:   # a dependency of progress.py missing
            self.skipTest(str(e))
        with tempfile.TemporaryDirectory() as tmp:
            cache, src = Path(tmp) / "cache", Path(tmp) / "src"
            touch(src / "game" / "Here.cpp")
            cached(cache, "game/Here")
            cached(cache, "game/Gone")
            self.assertEqual(progress.cached_diffs(cache, src), [cache / "game" / "Here.o.diff.json"])


if __name__ == "__main__":
    unittest.main()
