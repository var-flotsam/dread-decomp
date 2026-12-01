"""The self-hosted check's path filter (DECOMP_PATHS in .github/workflows/check-local.yml) covers what check.py
depends on: every tools/ module check.py imports, transitively, and every file under data/ those modules name.

A pull request that changes only paths outside DECOMP_PATHS skips the real check, which a required check counts
as passing; a dependency missing from the list is a change the check never sees (review of 2026-12-01, S3).
"""

import ast
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
TOOLS = ROOT / "tools"
WORKFLOW = ROOT / ".github" / "workflows" / "check-local.yml"


def decomp_paths(text: str) -> str:
    """The DECOMP_PATHS regular expression of the workflow's text: the folded scalar under `DECOMP_PATHS: >-`
    (one line, as the workflow writes it; a folded scalar would join several with spaces, which grep would
    then require)."""
    lines = text.splitlines()
    for i, line in enumerate(lines):
        if re.fullmatch(r"\s*DECOMP_PATHS:\s*>-\s*", line):
            indent = len(line) - len(line.lstrip())
            body = []
            for nxt in lines[i + 1:]:
                if nxt.strip() and len(nxt) - len(nxt.lstrip()) <= indent:
                    break
                if nxt.strip():
                    body.append(nxt.strip())
            if len(body) != 1:
                raise ValueError(f"DECOMP_PATHS spans {len(body)} lines; keep it on one")
            return body[0]
    raise ValueError("no `DECOMP_PATHS: >-` in the workflow")


def module_files(name: str, roots: list[Path]) -> set[Path]:
    """<root>/<name>.py or <root>/<name>/__init__.py for a dotted module name under any search root; empty for
    the standard library and third-party packages."""
    found = set()
    for root in roots:
        base = root.joinpath(*name.split("."))
        for p in (base.with_suffix(".py"), base / "__init__.py"):
            if p.is_file():
                found.add(p)
    return found


def path_roots(path: Path, tree: ast.AST) -> set[Path]:
    """Directories a module puts on sys.path as `sys.path.insert(0, str(<its dir> / "name"))` (asmdiff.py adds
    tools/recon, whose image.py it imports as `image`)."""
    roots = set()
    for node in ast.walk(tree):
        if (isinstance(node, ast.Call) and isinstance(node.func, ast.Attribute) and node.func.attr == "insert"
                and ast.unparse(node.func.value) == "sys.path"):
            for c in ast.walk(node):
                if isinstance(c, ast.Constant) and isinstance(c.value, str) and (path.parent / c.value).is_dir():
                    roots.add((path.parent / c.value).resolve())
    return roots


def imports(tree: ast.AST, roots: list[Path]) -> set[Path]:
    """The tools/ modules one file imports, at any depth of the file: function-level imports count, since
    proving which functions check.py reaches is more than a path filter is worth."""
    found = set()
    for node in ast.walk(tree):
        if isinstance(node, ast.Import):
            for alias in node.names:
                parts = alias.name.split(".")
                for k in range(1, len(parts) + 1):  # `import a.b` loads a and a.b
                    found |= module_files(".".join(parts[:k]), roots)
        elif isinstance(node, ast.ImportFrom) and node.module and node.level == 0:
            parts = node.module.split(".")
            for k in range(1, len(parts) + 1):
                found |= module_files(".".join(parts[:k]), roots)
            for alias in node.names:  # `from dread import names` imports a submodule
                found |= module_files(f"{node.module}.{alias.name}", roots)
    return found


def closure(start: Path) -> set[Path]:
    """`start` and every tools/ module it imports, transitively. The search roots are tools/ (each tool puts it
    on sys.path) and whatever directory a module of the closure adds."""
    roots = [TOOLS]
    trees: dict[Path, ast.AST] = {}
    more = {start.resolve()}
    while more:  # until nothing changes: a root added late may resolve an import an earlier module made
        for q in more:
            trees[q] = ast.parse(q.read_text(encoding="utf-8"), str(q))
            roots += sorted(path_roots(q, trees[q]) - set(roots))
        more = {q.resolve() for t in trees.values() for q in imports(t, roots)} - trees.keys()
    return set(trees)


def data_files(path: Path) -> set[str]:
    """The data/ paths a module names as `DATA / "x"` or `ROOT / "data" / "x"` (the spellings tools/ use), as
    repository paths; a directory is given as one file inside it, the path the filter would see change."""
    found = set()
    for node in ast.walk(ast.parse(path.read_text(encoding="utf-8"), str(path))):
        if not (isinstance(node, ast.BinOp) and isinstance(node.op, ast.Div)
                and isinstance(node.right, ast.Constant) and isinstance(node.right.value, str)):
            continue
        left = node.left
        under_data = (isinstance(left, ast.Name) and left.id == "DATA") or (
            isinstance(left, ast.BinOp) and isinstance(left.op, ast.Div)
            and isinstance(left.right, ast.Constant) and left.right.value == "data"
            and isinstance(left.left, ast.Name) and left.left.id == "ROOT")
        if not under_data:
            continue
        target = ROOT / "data" / node.right.value
        if target.is_dir():
            inside = sorted(q for q in target.rglob("*") if q.is_file())
            if inside:
                found.add(inside[0].relative_to(ROOT).as_posix())
        else:
            found.add(f"data/{node.right.value}")
    return found


def check_inputs() -> set[str]:
    """check.py, the tools/ modules it imports transitively, and the data/ files they name."""
    mods = closure(TOOLS / "check.py")
    paths = {p.relative_to(ROOT).as_posix() for p in mods}
    for p in mods:
        paths |= data_files(p)
    return paths


class DecompPaths(unittest.TestCase):
    def test_reads_the_one_line_scalar(self):
        text = "env:\n  DECOMP_PATHS: >-\n    ^src/|^tools/x\\.py$\n\njobs:\n"
        self.assertEqual(decomp_paths(text), "^src/|^tools/x\\.py$")

    def test_closure_follows_submodules_and_function_imports(self):
        mods = {p.relative_to(ROOT).as_posix() for p in closure(TOOLS / "check.py")}
        # tools/check.py imports these at the top (`from dread import ...` names submodules).
        for m in ("tools/asmdiff.py", "tools/equiv_test.py", "tools/ref_check.py", "tools/dread/functions.py"):
            self.assertIn(m, mods)

    def test_every_input_of_check_is_in_decomp_paths(self):
        pattern = re.compile(decomp_paths(WORKFLOW.read_text(encoding="utf-8")))
        missing = sorted(p for p in check_inputs() | {".github/workflows/check-local.yml"} if not pattern.search(p))
        self.assertEqual(missing, [], "add these to DECOMP_PATHS in .github/workflows/check-local.yml: a change to "
                                      "them would skip the self-hosted check")

    def test_path_filter_diffs_without_rename_detection(self):
        # A file moved out of a watched path (src/ to drafts/) must show its old path too.
        for wf in ("check-local.yml", "build.yml"):
            text = (ROOT / ".github" / "workflows" / wf).read_text(encoding="utf-8")
            diffs = [ln.strip() for ln in text.splitlines()
                     if "git diff" in ln and "--name-only" in ln and not ln.strip().startswith("#")]
            self.assertTrue(diffs, wf)
            for d in diffs:
                self.assertIn("--no-renames", d, f"{wf}: {d}")


if __name__ == "__main__":
    unittest.main()
