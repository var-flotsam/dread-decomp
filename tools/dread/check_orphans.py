"""Orphaned results of tools/check.py's cache: a `<obj>.diff.json` whose source is gone.

check.py keeps an object's files next to each other under build/check/<version>/, at the source's path relative to
src/ (`src/game/Foo.cpp` -> `game/Foo.o`, `game/Foo.o.diff.json` with the older diffs `game/Foo.o.diff-1.json` and
`game/Foo.o.diff-2.json`, `game/Foo.o.inputs.json`, `game/Foo.d`). Nothing
else deleted them, so a source that was moved, renamed or deleted left its last diff behind, and tools/progress.py
counted it in its origin and quality figures (review follow-up V7, 2026-12-01).

The cache is not separated by worktree: every checkout whose build/ is the same folder (a junction or link) writes
the same tree. So a result is an orphan only when its source exists in none of them: not in this checkout, not in
origin/main, and not on disk in any worktree `git worktree list` names. Another checkout's work in progress keeps
its results. check.py prunes at the end of a full run (every source compiled, none failed); it deletes only files
inside the cache directory.
"""

from __future__ import annotations

import subprocess
from pathlib import Path
from typing import Callable, Iterable

DIFF = ".o.diff.json"
# the cached diffs of one source besides DIFF (check.slot_paths' older diffs, up to check.DIFF_SLOTS, and
# check.swap_path: tools/tests/test_diff_reuse.py holds them to this list)
OLDER_DIFFS = (".o.diff-1.json", ".o.diff-2.json", ".o.diff-swap.json")
# the files check.py writes for one source, by suffix after the source's stem
SIBLINGS = (".o", ".o.inputs.json", ".d", *OLDER_DIFFS, DIFF)


def source_rel(diff: Path, cache: Path) -> str:
    """The source, relative to src/ and in posix form, that check.py compiled into this cached diff."""
    return diff.relative_to(cache).as_posix()[:-len(DIFF)] + ".cpp"


def orphans(cache: Path, alive: Callable[[str], bool]) -> list[Path]:
    """The `.o.diff.json` paths under `cache` whose source (relative to src/) `alive` says is gone, sorted: of every
    source with a cached diff, the newest or an older one (a pruner that knew only the newest, a check.py of before the
    older diffs, left them behind without it; the path is then that of the missing newest)."""
    if not cache.is_dir():
        return []
    found = set()
    for suffix in (DIFF, *OLDER_DIFFS):
        for p in cache.rglob("*" + suffix):
            d = p.with_name(p.name[:-len(suffix)] + DIFF)
            if d not in found and not alive(source_rel(d, cache)):
                found.add(d)
    return sorted(found)


def siblings(diff: Path) -> list[Path]:
    """The diff and the other files check.py writes for the same source (those that exist, the diff too)."""
    stem = diff.name[:-len(DIFF)]
    return [q for q in (diff.with_name(stem + s) for s in SIBLINGS) if q.exists()]


def prune(cache: Path, diffs: Iterable[Path]) -> int:
    """Delete each orphan's files (siblings()); refuses any path outside `cache`. Returns the number of diffs pruned."""
    root = cache.resolve()
    n = 0
    for d in diffs:
        for q in siblings(d):
            if not q.resolve().is_relative_to(root):
                raise ValueError(f"{q} is outside {root}")
            q.unlink(missing_ok=True)
        n += 1
    return n


def _git(root: Path, *args: str) -> str | None:
    r = subprocess.run(["git", *args], cwd=root, capture_output=True, text=True, encoding="utf-8", errors="replace")
    return r.stdout if r.returncode == 0 else None


def worktrees(root: Path) -> list[Path] | None:
    """Every worktree of this repository (git worktree list), None when git cannot say."""
    out = _git(root, "worktree", "list", "--porcelain")
    if out is None:
        return None
    return [Path(line[len("worktree "):]) for line in out.splitlines() if line.startswith("worktree ")]


def tracked_at(root: Path, ref: str) -> set[str] | None:
    """The sources under src/ at `ref`, relative to src/; None when the ref cannot be read. Listed unquoted
    (tools/changed_paths.py, found in tools/, which every caller puts on sys.path): git's quoted form of a
    non-ASCII name matched no `src/` prefix, so such a source counted as gone at `ref`."""
    import changed_paths
    try:
        listed = changed_paths.files(root, ref, ("src",))
    except RuntimeError:
        return None
    return {p[len("src/"):] for p in listed if p.startswith("src/") and p.endswith(".cpp")}


def liveness(root: Path, ref: str = "origin/main") -> Callable[[str], bool] | None:
    """alive(rel) for orphans(): the source exists in this checkout, at `ref`, or in any worktree on disk. None when
    git cannot list the worktrees or read `ref`: then nothing can be called an orphan safely."""
    trees = worktrees(root)
    at_ref = tracked_at(root, ref)
    if trees is None or at_ref is None:
        return None
    srcs = [root / "src"] + [t / "src" for t in trees]

    def alive(rel: str) -> bool:
        return rel in at_ref or any((s / rel).is_file() for s in srcs)
    return alive
