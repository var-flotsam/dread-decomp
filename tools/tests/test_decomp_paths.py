"""The self-hosted check's path filter (DECOMP_PATHS in .github/workflows/check-local.yml) covers what check.py
depends on: every tools/ module check.py imports, transitively, and every file under data/ those modules name.

A pull request that changes only paths outside DECOMP_PATHS skips the real check, which a required check counts
as passing; a dependency missing from the list is a change the check never sees (review of 2026-12-01, S3).
ABI_PATHS, the narrower filter of the job's tools/abi_facts.py --check-result-used step, covers the modules that
check loads, but for the helpers that only find files and take locks (ABI_NOT_WATCHED). tools/fnlist_check.py's
GENERATOR_INPUTS, the files whose change waives a moved row on a pull request, are the generator's inputs but for
data/names.csv.
"""

import ast
import re
import unittest
from pathlib import Path

from tools.tests import _path  # noqa: F401
from dread import import_graph
from dread.import_graph import imports  # noqa: F401  (tools/tests/test_equiv_audit_older_head.py reads it here)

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


def closure(*starts: Path, at_load: bool = False) -> set[Path]:
    """`starts` and every tools/ module they import, transitively (tools/dread/import_graph.py, which check.py's
    diff cache key uses too). `at_load`: only the imports a module makes when it is loaded."""
    return import_graph.closure(*starts, at_load=at_load, tools=TOOLS)


# What tools/abi_facts.py --check-result-used runs: abi_facts itself and the two modules its check mode imports
# inside functions (equiv_test.indirect_targets, which calls vtables.build).
ABI_STARTS = ("abi_facts.py", "equiv_test.py", "vtables.py")
# Loaded by those modules but left out of ABI_PATHS on purpose (friction audit A41, 2026-12-15): they find files and
# take locks, they decide no fact, and the nightly run always runs the step. The workflow itself is left out too.
ABI_NOT_WATCHED = {"tools/dread/paths.py", "tools/dread/runlock.py"}
# The generator's input that waives no moved row (friction audit B46): names only, never an address, a size or L.
NOT_A_GENERATOR_WAIVER = {"data/names.csv"}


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


def generator_inputs() -> set[str]:
    """The function list generator's inputs: tools/gen_functions_csv.py, the tools/ modules it loads (load time), and
    the data/ files they name, data/functions/ (its output) excepted."""
    mods = closure(TOOLS / "gen_functions_csv.py", at_load=True)
    paths = {p.relative_to(ROOT).as_posix() for p in mods}
    for p in mods:
        paths |= {d for d in data_files(p) if not d.startswith("data/functions/")}
    return paths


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
        # The modules abi_facts.py --check-result-used loads must run its CI step when they change (but for
        # ABI_NOT_WATCHED), and the check job itself must not be skipped for any of them.
        text = WORKFLOW.read_text(encoding="utf-8")
        abi, decomp = re.compile(decomp_paths(text, "ABI_PATHS")), re.compile(decomp_paths(text))
        paths = {p.relative_to(ROOT).as_posix() for p in closure(*(TOOLS / s for s in ABI_STARTS), at_load=True)}
        self.assertEqual(sorted(p for p in paths - ABI_NOT_WATCHED if not abi.search(p)), [],
                         "add these to ABI_PATHS in .github/workflows/check-local.yml")
        self.assertEqual(sorted(p for p in paths | {".github/workflows/check-local.yml"} if not decomp.search(p)), [],
                         "add these to DECOMP_PATHS in .github/workflows/check-local.yml")
        # (the ones left out are left out on purpose: a stale exclusion is removed with its reason)
        self.assertLessEqual(ABI_NOT_WATCHED, paths)
        self.assertEqual(sorted(p for p in ABI_NOT_WATCHED | {".github/workflows/check-local.yml"} if abi.search(p)),
                         [])

    def test_function_list_inputs(self):
        # The hosted check waives a denominator change for a change to a generator input (fnlist_check.
        # GENERATOR_INPUTS), so GENERATOR_INPUTS is exactly the generator's load-time closure and the data files it
        # names, data/names.csv apart (NOT_A_GENERATOR_WAIVER); the nightly run regenerates the list (--derived).
        # The check job, which runs tools/fnlist_check.py --version on every run, must run for each of them.
        import fnlist_check
        text = WORKFLOW.read_text(encoding="utf-8")
        decomp = re.compile(decomp_paths(text))
        generator = generator_inputs()
        self.assertIn("tools/dread/library.py", generator)
        self.assertLessEqual(NOT_A_GENERATOR_WAIVER, generator)
        self.assertEqual(sorted(fnlist_check.GENERATOR_INPUTS), sorted(generator - NOT_A_GENERATOR_WAIVER),
                         "tools/fnlist_check.py's GENERATOR_INPUTS must be the generator's inputs, exactly")
        checker = {p.relative_to(ROOT).as_posix() for p in closure(TOOLS / "fnlist_check.py", at_load=True)}
        paths = generator | checker | {"data/function_list_changes.csv"}
        self.assertEqual(sorted(p for p in paths if not decomp.search(p)), [],
                         "add these to DECOMP_PATHS in .github/workflows/check-local.yml")

    def test_a_generator_input_waives_only_with_a_regeneration(self):
        # The reviewer's change: 500 rows from U to L and one comment line in a Ghidra export script. The script is
        # not a generator input (it writes untracked files), so nothing is waived; a generator input waives only
        # where the self-hosted check regenerates the list.
        import fnlist_check as fc
        found = [(0x7100000000 + 16 * i, "status U -> L") for i in range(500)]
        self.assertEqual(fc.generator_inputs(["tools/ghidra/export.py", "data/functions/main_00.csv"]), [])
        ok, bad = fc.judge(found, fc.generator_inputs(["tools/ghidra/export.py"]), set(), set(), regenerated=True)
        self.assertEqual((len(ok), len(bad)), (0, 500))
        gen = fc.generator_inputs(["tools/gen_functions_csv.py"])
        self.assertEqual(gen, ["tools/gen_functions_csv.py"])
        self.assertEqual(len(fc.judge(found, gen, set(), set(), regenerated=False)[1]), 500)
        self.assertEqual(len(fc.judge(found, gen, set(), set(), regenerated=True)[0]), 500)

    def test_path_filters_list_paths_through_the_helper(self):
        # A path filter lists changed paths and tree contents with tools/changed_paths.py (NUL-separated, never
        # quoted, no rename detection so a file moved out of a watched path lists its old path too, a submodule
        # pointer always counted), never with a bare `git diff --name-only` or `git ls-tree` (tests/
        # test_changed_paths.py runs the helper). Every workflow is read, so a new filter cannot go back to them.
        for wf in sorted((ROOT / ".github" / "workflows").glob("*.yml")):
            text = wf.read_text(encoding="utf-8")
            code = [ln.strip() for ln in text.splitlines() if not ln.strip().startswith("#")]
            for ln in code:
                for banned in ("--name-only", "--name-status", "--numstat", "git ls-files", "git ls-tree",
                               "diff-tree", "git status"):
                    self.assertNotIn(banned, ln, f"{wf.name}: {ln}")
            self.assertFalse([ln for ln in code if "grep" in ln and "changed.txt" in ln], wf.name)
        for wf in ("check-local.yml", "build.yml"):
            text = (ROOT / ".github" / "workflows" / wf).read_text(encoding="utf-8")
            self.assertIn("tools/changed_paths.py list --range", text, wf)

    def test_every_module_the_changes_job_runs_is_in_decomp_paths(self):
        # The `changes` job decides whether the check runs; a change to what it runs (and to what that imports) must
        # run the check, or a broken filter would pass itself and every later pull request would skip silently.
        text = WORKFLOW.read_text(encoding="utf-8")
        lines = text.splitlines()
        start = next(i for i, ln in enumerate(lines) if ln == "  changes:")
        end = next(i for i in range(start + 1, len(lines)) if re.fullmatch(r"  [\w-]+:", lines[i]))
        job = [ln for ln in lines[start:end] if not ln.strip().startswith("#")]
        ran = sorted({m.group(1) for ln in job for m in re.finditer(r"\bpython3?\s+(tools/[\w/]+\.py)", ln)})
        self.assertIn("tools/changed_paths.py", ran)
        mods = closure(*(ROOT / r for r in ran))
        pattern = re.compile(decomp_paths(text))
        missing = sorted(p.relative_to(ROOT).as_posix() for p in mods if not pattern.search(p.relative_to(ROOT).as_posix()))
        self.assertEqual(missing, [], "add these to DECOMP_PATHS: the changes job runs them")


if __name__ == "__main__":
    unittest.main()
