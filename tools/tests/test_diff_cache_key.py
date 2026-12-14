"""check.py's diff cache key (diff_inputs) covers the code that decides a diff: DIFF_MODULES and every tools/ module
they load, derived from the import graph (tools/dread/import_graph.py; issue #1173: the key left out
tools/recon/image.py, tools/dread/global_names.py and tools/dread/functions.py, which asmdiff.py loads). No game data
or compiler."""

import tempfile
import textwrap
import unittest
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401
from dread import import_graph

try:
    import check
except ImportError:  # pyelftools missing
    check = None

TOOLS = Path(__file__).resolve().parents[1]


class ImportGraph(unittest.TestCase):
    def tree(self, files: dict[str, str]) -> Path:
        d = Path(tempfile.mkdtemp())
        self.addCleanup(lambda: __import__("shutil").rmtree(d, ignore_errors=True))
        for name, text in files.items():
            (d / name).parent.mkdir(parents=True, exist_ok=True)
            (d / name).write_text(textwrap.dedent(text), encoding="utf-8")
        return d

    def test_load_time_closure_follows_an_added_root_and_skips_function_imports(self):
        d = self.tree({
            "a.py": """
                import sys
                from pathlib import Path
                sys.path.insert(0, str(Path(__file__).resolve().parent / "sub"))
                import inner
                from pkg import mod
                def main():
                    import late
                """,
            "sub/inner.py": "import json\n",
            "pkg/__init__.py": "",
            "pkg/mod.py": "",
            "late.py": "",
        })
        names = {p.relative_to(d.resolve()).as_posix() for p in import_graph.closure(d / "a.py", at_load=True, tools=d)}
        self.assertEqual(names, {"a.py", "sub/inner.py", "pkg/__init__.py", "pkg/mod.py"})
        names = {p.relative_to(d.resolve()).as_posix() for p in import_graph.closure(d / "a.py", tools=d)}
        self.assertIn("late.py", names)
        self.assertEqual({p.name for p in import_graph.function_imports(d / "a.py", tools=d)}, {"late.py"})


@unittest.skipUnless(check, "pyelftools missing")
class DiffCode(unittest.TestCase):
    def code(self) -> set[str]:
        return {p.relative_to(TOOLS).as_posix() for p in check.diff_code()}

    def test_the_modules_asmdiff_loads_are_in_the_key(self):
        code = self.code()
        for m in ("asmdiff.py", "recon/image.py", "dread/global_names.py", "dread/functions.py", "hostenv.py",
                  "dread/asm_labels.py", "dread/inline_statics.py", "dread/vtable_addresses.py",
                  "dread/capstone_pin.py", "dread/reloc_ceiling.py", "dread/exit_registrations.py",
                  "dread/special_copies.py", "dread/runtime_symbols.py"):
            self.assertIn(m, code)
        self.assertNotIn("check.py", code)  # digested apart, first

    def test_what_their_functions_import_is_in_the_key_too(self):
        # The key is the load-time closure; a module of it that imports another tools/ module only inside a function
        # must name one the closure already holds (or check.py, asmdiff.main's), or the key misses code a diff runs.
        code = set(check.diff_code())
        allowed = {(TOOLS / "check.py").resolve()}
        for p in sorted(code):
            self.assertEqual(sorted(q.relative_to(TOOLS).as_posix()
                                    for q in import_graph.function_imports(p, tools=TOOLS) - code - allowed), [],
                             f"{p.relative_to(TOOLS).as_posix()} imports these in a function: add them to "
                             "check.DIFF_MODULES")

    def key(self, changed: str | None = None) -> str:
        real = check.digest

        def digest(path):
            if changed is not None and Path(path).resolve() == (TOOLS / changed).resolve():
                return "changed"
            return real(path)
        labels = mock.Mock()
        labels.digest.return_value = "labels"
        with mock.patch.object(check.asmdiff, "cxxfilt", return_value="llvm-cxxfilt"), \
                mock.patch.object(check, "labels", return_value=labels), \
                mock.patch.object(check.special_copies, "digest_rows", return_value="rows"), \
                mock.patch.object(check, "digest", side_effect=digest):
            return check.diff_inputs("2.1.0", {}, False)

    def test_a_change_to_a_module_asmdiff_loads_changes_the_key(self):
        base = self.key()
        self.assertEqual(base, self.key())
        for m in ("recon/image.py", "dread/global_names.py", "dread/functions.py", "asmdiff.py", "check.py"):
            self.assertNotEqual(base, self.key(m), m)

    def test_a_tool_the_diff_does_not_run_leaves_the_key(self):
        self.assertEqual(self.key(), self.key("equiv_test.py"))


if __name__ == "__main__":
    unittest.main()
