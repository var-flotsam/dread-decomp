"""Repository locations the tools share. Machine-specific locations stay in tools/hostenv.py."""

from __future__ import annotations

from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent.parent
DATA = ROOT / "data"
FUNCTIONS = DATA / "functions"
SRC = ROOT / "src"
INCLUDE = ROOT / "include"
BUILD = ROOT / "build"


def orig(version: str) -> Path:
    """orig/<version>/: the user's dump as tools/setup.py lays it out (never tracked)."""
    return ROOT / "orig" / version


def worktree_scratch(name: str, root: Path = ROOT) -> Path:
    """build/<name>/<worktree>-<hash of its path>/: a generator's scratch folder of this checkout's own. build/ is
    often a junction every worktree shares, and a generator that compiles trial sources there under fixed names
    would otherwise read another checkout's sources or objects when two run at once (as
    tools/one_definition.py's default_objects does for its objects)."""
    import hashlib
    tag = hashlib.sha1(str(root.resolve()).lower().encode()).hexdigest()[:10]
    return root / "build" / name / f"{root.name}-{tag}"
