#!/usr/bin/env python3
"""The verifier files of a lean run: the code that decides whether a worker's text matches, and the check that a
worker did not edit it.

Which files. try.py grades by running tools/trymatch.py, and coord.py land grades again through try.py; this
module holds the check. The verifier files are those four and every tools/ module they import when they are
loaded (an import inside a function is not followed; check.py, which trymatch imports for its symbol mapping and
relocation checks, brings asmdiff.py, buildcfg.py and the rest of the grading path with it). The list is
derived from the code each time, so a new import is covered without editing a list here.

Why. Agents in another project, told to make a check pass, edited the script that ran it. A worker here could do
the same to try.py, trymatch.py or what they import, and its "match" would land. So coord.py land (before it
grades again and stages) and coord.py finish refuse while anything under tools/ differs from the commit checked
out (refusal(): `git status --porcelain -- tools/`), naming the files; land's regrade then runs the committed
tools. They refuse too when a commit of the branch changed tools/ since its merge base with origin/main
(committed()), so a worker that commits its edit gains nothing. A tool change that reached main is the run's to
use: a run may merge main and grade with the new tools, which are then inside the merge base (2026-12-15 audit,
A58; until then prepare.py recorded each verifier file's hash and try.py and land refused when one changed, which
stopped a run after every merge of main that touched the grading path). tools/policy_check.py --base fails
a pull request that changes a verifier file together with anything under src/ or drafts/ (mixed()).

closure() is the same walk from any starting files, optionally following imports inside functions too:
coord.py finish keys its proof verdicts by tools/equiv_test.py's own closure that way.

Standard library only (tools/policy_check.py imports it on the hosted runner).
"""
from __future__ import annotations

import ast
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
# Where the closure starts, relative to the repository root.
STARTS = ("tools/batch/lean/try.py", "tools/batch/lean/coord.py", "tools/batch/lean/verifiers.py",
          "tools/trymatch.py")
CONTENT = ("src/", "drafts/")   # what a pull request that changes a verifier file may not also change
GUARDED = "tools/"              # what land and finish refuse to run beside an uncommitted change of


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


def _names(node) -> list[str]:
    """The module names one import statement may load."""
    names = []
    if isinstance(node, ast.Import):
        for a in node.names:
            parts = a.name.split(".")
            names += [".".join(parts[:k]) for k in range(1, len(parts) + 1)]
    elif isinstance(node, ast.ImportFrom) and node.module and node.level == 0:
        parts = node.module.split(".")
        names += [".".join(parts[:k]) for k in range(1, len(parts) + 1)]
        names += [f"{node.module}.{a.name}" for a in node.names]
    return names


def _load_time_imports(tree: ast.Module) -> list[str]:
    """The module names a file imports when it is loaded: its top-level statements (inside `if` and `try` too),
    not the bodies of its functions and classes."""
    names = []
    todo = list(tree.body)
    while todo:
        node = todo.pop()
        if isinstance(node, (ast.FunctionDef, ast.AsyncFunctionDef, ast.ClassDef)):
            continue
        if isinstance(node, (ast.Import, ast.ImportFrom)):
            names += _names(node)
        else:
            todo += [c for c in ast.iter_child_nodes(node) if isinstance(c, ast.stmt)]
    return names


def _every_import(tree: ast.Module) -> list[str]:
    """The module names a file imports anywhere, inside its functions too."""
    return [n for node in ast.walk(tree) for n in _names(node)]


def closure(starts, root: Path = ROOT, every_import: bool = False) -> list[str]:
    """The files `starts` (repository-relative) load, themselves included, repository-relative with forward slashes,
    sorted: the imports run when each is loaded, or with `every_import` every import it has."""
    root = Path(root).resolve()
    tools = root / "tools"
    seen: dict[Path, None] = {}
    extra: list[Path] = []
    todo = [root / s for s in starts if (root / s).is_file()]
    while todo:
        p = todo.pop().resolve()
        if p in seen:
            continue
        seen[p] = None
        tree = ast.parse(p.read_text(encoding="utf-8"), str(p))
        extra += [r for r in _added_roots(p, tree) if r not in extra]
        roots = [p.parent, tools, *extra]
        for name in (_every_import if every_import else _load_time_imports)(tree):
            todo += _module_files(name, roots)
    return sorted(p.relative_to(root).as_posix() for p in seen)


def files(root: Path = ROOT) -> list[str]:
    """The verifier files, repository-relative with forward slashes, sorted."""
    return closure(STARTS, root)


def uncommitted(paths: list[str], root: Path = ROOT) -> list[str]:
    """The paths among `paths` (files or folders) whose working copy differs from the commit checked out
    (modified, staged, deleted or untracked), by `git status`, so line-ending conversion is not taken for a
    change."""
    if not paths:
        return []
    r = subprocess.run(["git", "status", "--porcelain", "--untracked-files=all", "--no-renames", "--", *paths],
                       cwd=root, capture_output=True, text=True)
    if r.returncode != 0:
        return [f"{p} (git status failed: {r.stderr.strip()[:120]})" for p in paths[:1]]
    return sorted({line[3:].strip().strip('"') for line in r.stdout.splitlines() if len(line) > 3})


def committed(base: str = "origin/main", root: Path = ROOT) -> list[str] | None:
    """The files under tools/ that a commit of this branch changed since its merge base with `base` (a merge of
    main brings main's changes inside the merge base, so they are not among them), sorted; None when git cannot
    tell (no merge base: `base` not fetched)."""
    def git(*args: str):
        return subprocess.run(["git", *args], cwd=root, capture_output=True, text=True, encoding="utf-8",
                              errors="replace")
    since = git("merge-base", base, "HEAD")
    if since.returncode != 0 or not since.stdout.strip():
        return None
    r = git("diff", "--name-only", "-z", "--no-renames", since.stdout.split()[0], "HEAD", "--", GUARDED)
    if r.returncode != 0:
        return None
    return sorted(p for p in r.stdout.split("\0") if p.strip())


def refusal(root: Path = ROOT, base: str = "origin/main") -> str | None:
    """Why landing is refused, or None: a file under tools/ that differs from the commit checked out (an edit a
    worker may have made to what grades its text), or that a commit of this branch changed since its merge base
    with `base`."""
    found = uncommitted([GUARDED], root)
    if found:
        return ("TOOLS CHANGED: nothing graded or landed. Files under tools/ differ from the commit checked out, and "
                "land grades with them:\n" + "\n".join(f"  {x}" for x in found) +
                "\nRestore them (git checkout -- <file>, or delete an untracked one) and land again; a change to the "
                "tools is its own pull request, which a run may merge and use once it is on main.")
    mine = committed(base, root)
    if mine is None:
        return (f"TOOLS CHANGED: nothing graded or landed. The merge base of HEAD with {base} is not known, so whether "
                f"a commit of this branch changed tools/ is not known: fetch {base} (git fetch) and land again.")
    if mine:
        return (f"TOOLS CHANGED: nothing graded or landed. Commits of this branch changed files under tools/ since "
                f"its merge base with {base}, and land grades with them:\n" + "\n".join(f"  {x}" for x in mine) +
                "\nA change to the tools is its own pull request: once it is on main, merge main into this branch "
                "(its changes are then inside the merge base) and land again.")
    return None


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
