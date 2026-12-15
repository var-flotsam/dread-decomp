"""check.py's diff cache key (diff_inputs) covers everything every object's diff reads whole: the code that decides a
diff (DIFF_MODULES and every tools/ module they load, derived from the import graph, tools/dread/import_graph.py; issue
#1173: the key left out tools/recon/image.py, tools/dread/global_names.py and tools/dread/functions.py, which asmdiff.py
loads; and of check.py itself the definitions a diff runs, diff_closure), the reference ELF and its function sizes,
the tables of data/ the resolution reads (vtables, globals' names, the GOT's bounds), the special members'
declarations, the recorded special copies with their functions' statuses, the toolchain (data/toolchains.json,
llvm-cxxfilt, pyelftools, capstone) and --no-reloc. A change to any of them changes the key, so every object is diffed
again (tools/tests/test_diff_reuse.py: GlobalInputs); the names an object looks up are its own part of the key
(test_diff_reuse.py: Names). No game data or compiler."""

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
ROOT = TOOLS.parent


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
        self.assertNotIn("check.py", code)  # its diff code is digested apart (diff_source)
        self.assertNotIn("equiv_test.py", code)  # what the verdicts read, not the diffs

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

    def key(self, changed: str | None = None, root: Path = TOOLS, labels: str = "labels", rows=None,
            no_reloc: bool = False, edit: tuple[str, str] | None = None) -> str:
        """diff_inputs with the file `changed` (relative to `root`) read as other bytes, the labels' digest
        `labels`, data/functions/ `rows`, and check.py's text with `edit` (old, new) made (diff_source)."""
        real_digest, real_closure = check.digest, check.diff_closure

        def digest(path):
            if changed is not None and Path(path).resolve() == (root / changed).resolve():
                return "changed"
            return real_digest(path)

        def closure(text, roots=check.DIFF_ROOTS):
            if edit is not None:
                self.assertIn(edit[0], text)
                text = text.replace(edit[0], edit[1])
            return real_closure(text, roots)
        found = mock.Mock()
        found.digest.return_value = labels
        recorded = {"_ZN4test1AC2Ev": (0x7100000100, "test::A::A")}
        # (llvm-cxxfilt stands at a file the test can name: its bytes are part of the key)
        with mock.patch.object(check.asmdiff, "cxxfilt", return_value=str(ROOT / "data" / "toolchains.json")), \
                mock.patch.object(check, "labels", return_value=found), \
                mock.patch.object(check.special_copies, "rows", return_value=recorded), \
                mock.patch.object(check, "_diff_source", None), \
                mock.patch.object(check, "diff_closure", closure), \
                mock.patch.object(check, "digest", side_effect=digest):
            return check.diff_inputs("2.1.0", rows or {}, no_reloc)

    def test_an_edit_of_check_py_s_diff_code_changes_the_key(self):
        base = self.key()
        self.assertNotEqual(base, self.key(edit=("defined = {f.symbol for f in functions}",
                                                 "defined = {f.symbol for f in functions if f.code}")))
        self.assertNotEqual(base, self.key(edit=("self.seen[name] = None if hits is None else list(hits)",
                                                 "self.seen[name] = None if hits is None else list(hits)[:1]")))
        # its reporting, its verdicts and its scheduling are not diff code
        self.assertEqual(base, self.key(edit=("print(\"statuses written to data/functions/\")",
                                              "print(\"statuses written\")")))
        self.assertEqual(base, self.key(edit=("POOL_MIN = 256", "POOL_MIN = 512")))

    def test_a_change_to_a_module_asmdiff_loads_changes_the_key(self):
        base = self.key()
        self.assertEqual(base, self.key())
        for m in ("recon/image.py", "dread/global_names.py", "dread/functions.py", "asmdiff.py"):
            self.assertNotEqual(base, self.key(m), m)

    def test_a_tool_the_diff_does_not_run_leaves_the_key(self):
        self.assertEqual(self.key(), self.key("equiv_test.py"))
        self.assertEqual(self.key(), self.key("check.py"))   # the whole of check.py is not (diff_source is)

    def test_each_input_every_diff_reads_whole_changes_the_key(self):
        base = self.key()
        for path in ("orig/2.1.0/exefs/main",                    # the reference ELF
                     "build/recon/2.1.0/main_eh_functions.json",  # where its functions begin and end
                     "data/vtable_addresses.csv",                 # the resolver's tables
                     "data/global_names.csv",
                     "data/got_bounds.csv",                       # the bounds a GOT reference is held to
                     "data/toolchains.json"):                     # the toolchain pins (and llvm-cxxfilt's bytes)
            self.assertNotEqual(base, self.key(path, root=ROOT), path)
        self.assertNotEqual(base, self.key(labels="other labels"))     # the special members' declarations
        self.assertNotEqual(base, self.key(no_reloc=True))

    def test_a_recorded_special_copy_and_its_function_s_status_change_the_key(self):
        row = {"0x7100000100": {"address": "0x7100000100", "name": "test::A::A", "status": "O"}}
        base = self.key(rows=row)
        self.assertNotEqual(base, self.key(rows={"0x7100000100": {**row["0x7100000100"], "status": "m"}}))
        self.assertEqual(base, self.key(rows={**row, "0x7100000200": {"address": "0x7100000200", "name": "test::B",
                                                                       "status": "m"}}))   # not a recorded copy's

    def test_the_tools_that_read_an_object_are_in_the_key(self):
        import elftools
        base = self.key()
        with mock.patch.object(elftools, "__version__", "0.0-other"):
            self.assertNotEqual(base, self.key())
        try:
            import capstone
        except ImportError:
            return
        with mock.patch.object(capstone, "__version__", "0.0-other"):
            self.assertNotEqual(base, self.key())

    def test_the_names_are_not_in_the_key(self):
        # each object keeps the names it looked up instead (NameLookups; test_diff_reuse.py)
        a = {"0x7100000100": {"address": "0x7100000100", "name": "test::A", "status": "O"}}
        b = {"0x7100000100": {"address": "0x7100000100", "name": "test::B", "status": "O"}}
        self.assertEqual(self.key(rows=a), self.key(rows=b))


@unittest.skipUnless(check, "pyelftools missing")
class DiffClosure(unittest.TestCase):
    """Of check.py, the key digests what a diff runs: DIFF_ROOTS and every top-level definition they name."""

    MODULE = textwrap.dedent('''
        import json
        import os
        LIMIT = 3
        UNUSED = 4

        def helper(x):
            """A docstring."""
            return json.dumps(x)[:LIMIT]

        def root(x):
            return helper(x)  # a comment

        def report(x):
            print(os.getcwd(), x)
        ''')

    def code(self, text: str) -> tuple[list[str], set[str]]:
        return check.diff_closure(text, ("root",))

    def test_what_the_roots_reach(self):
        code, imported = self.code(self.MODULE)
        self.assertEqual(len(code), 4)   # import json, LIMIT, helper, root
        self.assertEqual(imported, {"json"})

    def test_an_edit_the_roots_reach_changes_it(self):
        base, _ = self.code(self.MODULE)
        for old, new in (("[:LIMIT]", "[:UNUSED]"), ("LIMIT = 3", "LIMIT = 5"), ("return helper(x)", "return x")):
            self.assertNotEqual(base, self.code(self.MODULE.replace(old, new))[0], new)

    def test_an_edit_they_do_not_reach_leaves_it(self):
        base, _ = self.code(self.MODULE)
        for old, new in (("print(os.getcwd(), x)", "print(x)"), ("UNUSED = 4", "UNUSED = 6"),
                         ('"""A docstring."""', '"""Another docstring."""'), ("# a comment", "# other words"),
                         ("return helper(x)", "return  helper( x )")):
            self.assertEqual(base, self.code(self.MODULE.replace(old, new))[0], new)

    def test_a_root_that_is_not_defined_is_refused(self):
        with self.assertRaises(ValueError):
            check.diff_closure(self.MODULE, ("missing",))

    def test_check_py_s_diff_code(self):
        text = (TOOLS / "check.py").read_text(encoding="utf-8")
        code, imported = check.diff_closure(text)
        import ast
        reached = {name for stmt in ast.parse(text).body if ast.dump(check._without_docstrings(stmt)) in code
                   for name in check._bound_names(stmt)}
        for name in ("diff_chunk", "diff_entries", "diff_with_targets", "target_resolver", "verified_copies",
                     "NameLookups", "store_diff", "read_slot", "slot_holds", "lookups_hold", "promote"):
            self.assertIn(name, reached)
        for name in ("run", "main", "diff_all", "tree_verdicts", "wrong_references", "unchecked_ratchet",
                     "stale_verdicts", "status_report", "diff_inputs"):
            self.assertNotIn(name, reached)
        self.assertIn("asmdiff", imported)
        self.assertNotIn("equiv_test", imported)


if __name__ == "__main__":
    unittest.main()
