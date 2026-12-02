"""The self-hosted check's path filter (DECOMP_PATHS in .github/workflows/check-local.yml) covers what check.py
depends on: every tools/ module check.py imports, transitively, and every file under data/ those modules name.

A pull request that changes only paths outside DECOMP_PATHS skips the real check, which a required check counts
as passing; a dependency missing from the list is a change the check never sees (review of 2026-12-01, S3).
ABI_PATHS, the narrower filter of the job's tools/abi_facts.py --check-result-used step, covers the modules that
check loads; FNLIST_PATHS, the filter of the function list's regeneration (tools/fnlist_check.py --derived), covers
the modules it and the generator load and the tracked files that decide a row's address, size or L flag.
"""

import ast
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
TOOLS = ROOT / "tools"
WORKFLOW = ROOT / ".github" / "workflows" / "check-local.yml"


def decomp_paths(text: str, key: str = "DECOMP_PATHS") -> str:
    """The `key` regular expression of the workflow's text (DECOMP_PATHS, or ABI_PATHS): the folded scalar under
    `<key>: >-` (one line, as the workflow writes it; a folded scalar would join several with spaces, which grep
    would then require)."""
    lines = text.splitlines()
    for i, line in enumerate(lines):
        if re.fullmatch(rf"\s*{key}:\s*>-\s*", line):
            indent = len(line) - len(line.lstrip())
            body = []
            for nxt in lines[i + 1:]:
                if nxt.strip() and len(nxt) - len(nxt.lstrip()) <= indent:
                    break
                if nxt.strip():
                    body.append(nxt.strip())
            if len(body) != 1:
                raise ValueError(f"{key} spans {len(body)} lines; keep it on one")
            return body[0]
    raise ValueError(f"no `{key}: >-` in the workflow")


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


def load_time(tree: ast.Module) -> ast.Module:
    """The statements a module runs when it is imported: its body without function and class definitions."""
    return ast.Module(body=[n for n in tree.body
                            if not isinstance(n, (ast.FunctionDef, ast.AsyncFunctionDef, ast.ClassDef))],
                      type_ignores=[])


def closure(*starts: Path, at_load: bool = False) -> set[Path]:
    """`starts` and every tools/ module they import, transitively. The search roots are tools/ (each tool puts it
    on sys.path) and whatever directory a module of the closure adds. `at_load`: only the imports a module makes
    when it is loaded, not those inside its functions."""
    roots = [TOOLS]
    trees: dict[Path, ast.AST] = {}
    more = {s.resolve() for s in starts}
    while more:  # until nothing changes: a root added late may resolve an import an earlier module made
        for q in more:
            trees[q] = ast.parse(q.read_text(encoding="utf-8"), str(q))
            roots += sorted(path_roots(q, trees[q]) - set(roots))
        more = {q.resolve() for t in trees.values()
                for q in imports(load_time(t) if at_load else t, roots)} - trees.keys()
    return set(trees)


# What tools/abi_facts.py --check-result-used runs: abi_facts itself and the two modules its check mode imports
# inside functions (equiv_test.indirect_targets, which calls vtables.build).
ABI_STARTS = ("abi_facts.py", "equiv_test.py", "vtables.py")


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

    def test_reads_another_key(self):
        text = "env:\n  DECOMP_PATHS: >-\n    ^src/\n  # note\n  ABI_PATHS: >-\n    ^tools/a\\.py$\n\njobs:\n"
        self.assertEqual(decomp_paths(text), "^src/")
        self.assertEqual(decomp_paths(text, "ABI_PATHS"), "^tools/a\\.py$")

    def test_load_time_closure_skips_imports_in_functions(self):
        mods = {p.relative_to(ROOT).as_posix() for p in closure(TOOLS / "abi_facts.py", at_load=True)}
        self.assertIn("tools/callgraph.py", mods)
        self.assertNotIn("tools/equiv_test.py", mods)  # imported in main() only
        self.assertNotIn("tools/check.py", mods)

    def test_result_used_check_inputs_are_in_abi_paths(self):
        # The modules abi_facts.py --check-result-used loads must run its CI step when they change, and the check
        # job itself must not be skipped for them.
        text = WORKFLOW.read_text(encoding="utf-8")
        abi, decomp = re.compile(decomp_paths(text, "ABI_PATHS")), re.compile(decomp_paths(text))
        paths = {p.relative_to(ROOT).as_posix() for p in closure(*(TOOLS / s for s in ABI_STARTS), at_load=True)}
        paths.add(".github/workflows/check-local.yml")
        self.assertEqual(sorted(p for p in paths if not abi.search(p)), [],
                         "add these to ABI_PATHS in .github/workflows/check-local.yml")
        self.assertEqual(sorted(p for p in paths if not decomp.search(p)), [],
                         "add these to DECOMP_PATHS in .github/workflows/check-local.yml")

    def test_function_list_inputs_are_in_fnlist_paths(self):
        # What tools/fnlist_check.py and the generator it runs load, and the tracked files the generator's address,
        # size and L columns depend on, must regenerate the list when they change; the check job must run for them.
        text = WORKFLOW.read_text(encoding="utf-8")
        fnlist, decomp = re.compile(decomp_paths(text, "FNLIST_PATHS")), re.compile(decomp_paths(text))
        paths = {p.relative_to(ROOT).as_posix()
                 for p in closure(TOOLS / "fnlist_check.py", TOOLS / "gen_functions_csv.py", at_load=True)}
        paths |= {".github/workflows/check-local.yml", "data/library_symbols.csv", "data/function_list_changes.csv"}
        self.assertIn("tools/dread/library.py", paths)
        self.assertEqual(sorted(p for p in paths if not fnlist.search(p)), [],
                         "add these to FNLIST_PATHS in .github/workflows/check-local.yml")
        self.assertEqual(sorted(p for p in paths if not decomp.search(p)), [],
                         "add these to DECOMP_PATHS in .github/workflows/check-local.yml")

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
