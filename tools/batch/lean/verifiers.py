#!/usr/bin/env python3
"""The verifier files of a lean run: the code that decides whether a worker's text matches, and the check that
none of it changed while the run was going.

Which files. try.py grades by running tools/trymatch.py, and coord.py land grades again through try.py; this
module holds the check. The verifier files are those four and every tools/ module they import when they are
loaded (an import inside a function is not followed; check.py, which trymatch imports for its symbol mapping and
relocation checks, brings asmdiff.py, buildcfg.py and the rest of the grading path with it). The list is
derived from the code each time, so a new import is covered without editing a list here.

Why. Agents in another project, told to make a check pass, edited the script that ran it. A worker here
could do the same to try.py, trymatch.py or what they import, and its "match" would land. So prepare.py records
a hash of each verifier file in build/lean/config.json, refusing to start from a tree where any of them differs
from the commit; try.py (before it grades) and coord.py land (before it stages) refuse when one differs from
the hash recorded or from the committed version, naming the file. tools/policy_check.py --base fails a pull
request that changes a verifier file together with anything under src/ or drafts/: tool changes and content
changes go in separate pull requests, unless a commit carries a `Verifier-Change: <reason>` trailer, which
policy_check then prints with the files for the reviewer.

Standard library only (tools/policy_check.py imports it on the hosted runner).
"""
from __future__ import annotations

import ast
import hashlib
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
# Where the closure starts, relative to the repository root.
STARTS = ("tools/batch/lean/try.py", "tools/batch/lean/coord.py", "tools/batch/lean/verifiers.py",
          "tools/trymatch.py")
CONTENT = ("src/", "drafts/")   # what a pull request that changes a verifier file may not also change


def _module_files(name: str, roots: list[Path]) -> list[Path]:
    """<root>/<a>/<b>.py or <root>/<a>/<b>/__init__.py for module a.b under each search root (nothing for the
    standard library and third-party packages)."""
    out = []
    for r in roots:
        base = r.joinpath(*name.split("."))
        for p in (base.with_suffix(".py"), base / "__init__.py"):
            if p.is_file():
                out.append(p)
    return out


def _added_roots(path: Path, tree: ast.Module) -> list[Path]:
    """Directories a module puts on sys.path by a string constant relative to its own folder (asmdiff.py adds
    tools/recon as `... / "recon"`)."""
    out = []
    for node in ast.walk(tree):
        if (isinstance(node, ast.Call) and isinstance(node.func, ast.Attribute) and node.func.attr == "insert"
                and ast.unparse(node.func.value) == "sys.path"):
            for c in ast.walk(node):
                if isinstance(c, ast.Constant) and isinstance(c.value, str) and c.value \
                        and (path.parent / c.value).is_dir():
                    out.append((path.parent / c.value).resolve())
    return out


def _load_time_imports(tree: ast.Module) -> list[str]:
    """The module names a file imports when it is loaded: its top-level statements (inside `if` and `try` too),
    not the bodies of its functions and classes."""
    names = []
    todo = list(tree.body)
    while todo:
        node = todo.pop()
        if isinstance(node, (ast.FunctionDef, ast.AsyncFunctionDef, ast.ClassDef)):
            continue
        if isinstance(node, ast.Import):
            for a in node.names:
                parts = a.name.split(".")
                names += [".".join(parts[:k]) for k in range(1, len(parts) + 1)]
        elif isinstance(node, ast.ImportFrom) and node.module and node.level == 0:
            parts = node.module.split(".")
            names += [".".join(parts[:k]) for k in range(1, len(parts) + 1)]
            names += [f"{node.module}.{a.name}" for a in node.names]
        else:
            todo += [c for c in ast.iter_child_nodes(node) if isinstance(c, ast.stmt)]
    return names


def files(root: Path = ROOT) -> list[str]:
    """The verifier files, repository-relative with forward slashes, sorted."""
    root = Path(root).resolve()
    tools = root / "tools"
    seen: dict[Path, None] = {}
    extra: list[Path] = []
    todo = [root / s for s in STARTS if (root / s).is_file()]
    while todo:
        p = todo.pop().resolve()
        if p in seen:
            continue
        seen[p] = None
        tree = ast.parse(p.read_text(encoding="utf-8"), str(p))
        extra += [r for r in _added_roots(p, tree) if r not in extra]
        roots = [p.parent, tools, *extra]
        for name in _load_time_imports(tree):
            todo += _module_files(name, roots)
    return sorted(p.relative_to(root).as_posix() for p in seen)


def digest(path: Path) -> str:
    """sha256 of a file's bytes, line endings as checked out."""
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def record(root: Path = ROOT) -> dict[str, str]:
    """{verifier file: its sha256}: what prepare.py writes into config.json."""
    return {f: digest(Path(root) / f) for f in files(root)}


def uncommitted(paths: list[str], root: Path = ROOT) -> list[str]:
    """The paths among `paths` whose working copy differs from the commit checked out (modified, staged, deleted
    or untracked), by `git status`, so line-ending conversion is not taken for a change."""
    if not paths:
        return []
    r = subprocess.run(["git", "status", "--porcelain", "--untracked-files=all", "--no-renames", "--", *paths],
                       cwd=root, capture_output=True, text=True)
    if r.returncode != 0:
        return [f"{p} (git status failed: {r.stderr.strip()[:120]})" for p in paths[:1]]
    return sorted({line[3:].strip().strip('"') for line in r.stdout.splitlines() if len(line) > 3})


def problems(recorded: dict[str, str], root: Path = ROOT) -> list[str]:
    """One line for each verifier file that is not as recorded at prepare time or not as committed."""
    root = Path(root)
    out = []
    now = files(root)
    for f in sorted(recorded):
        p = root / f
        if not p.is_file():
            out.append(f"{f}: missing (prepare.py recorded it)")
        elif digest(p) != recorded[f]:
            out.append(f"{f}: differs from the hash prepare.py recorded")
    for f in now:
        if f not in recorded:
            out.append(f"{f}: a verifier file prepare.py did not record (a new import)")
    for f in uncommitted(sorted(set(now) | set(recorded)), root):
        out.append(f"{f}: differs from the committed version")
    return out


def refusal(cfg: dict, root: Path = ROOT) -> str | None:
    """Why grading or landing is refused for the run whose config.json is `cfg`, or None."""
    recorded = cfg.get("verifiers")
    if not isinstance(recorded, dict) or not recorded:
        return ("VERIFIER CHECK: build/lean/config.json records no verifier hashes (a run prepared before the "
                "check, or the file was edited). Nothing graded. Run prepare.py again from a clean tree.")
    found = problems(recorded, root)
    if not found:
        return None
    return ("VERIFIER CHANGED: nothing graded or landed. A file that grades matches is not as it was when the run "
            "was prepared:\n" + "\n".join(f"  {x}" for x in found) +
            "\nRestore it (git checkout -- <file>) and grade again; a change to the verifier is its own pull "
            "request, and a run started after it is merged prepares again.")


def mixed(changed: list[str], verifier_files: list[str]) -> list[str]:
    """Policy lines for a change set that touches a verifier file and src/ or drafts/ together, else []."""
    tools = sorted(set(changed) & set(verifier_files))
    content = sorted(p for p in changed if p.startswith(CONTENT))
    if not tools or not content:
        return []
    more = f" and {len(content) - 3} more" if len(content) > 3 else ""
    return [f"{t}: a verifier file (tools/batch/lean/verifiers.py) changed in the same pull request as "
            f"{', '.join(content[:3])}{more}; tool changes and src/ or drafts/ changes go in separate pull "
            "requests" for t in tools]
