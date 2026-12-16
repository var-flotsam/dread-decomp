"""check.py's diff cache key (diff_inputs) covers everything every object's diff reads whole: the code (check.code_key,
dread/loaded_code.key: the bytes of check.py and of every tools/ module it imports, transitively, in its functions too,
as the process imported them, nothing of any of them left out, with Python's version and the versions of the packages
they import: pyelftools, capstone, lz4; issue #1173: the key left out tools/recon/image.py, tools/dread/global_names.py
and tools/dread/functions.py, which asmdiff.py loads), the reference module as loaded, its function sizes and the GOT's
bounds, the tables of data/ the resolution reads (vtables, globals' names), the special members' declarations, the
recorded special copies with their functions' statuses, the toolchain (data/toolchains.json, llvm-cxxfilt) and
--no-reloc. A change to any of them changes the key, so every object is diffed again (tools/tests/test_diff_reuse.py:
GlobalInputs); the names an object looks up are its own part of the key (test_diff_reuse.py: Names).

NothingLeftOut holds the routes the second review of #1278 found past a key that left the verdicts and the report out
(a class body's statement, a string reaching a left-out function, an encoding declaration the syntax tree does not
show) and the accepted cost of closing them: an edit of the report alone changes the key, so every object is diffed
again once. (tools/tests/test_loaded_code.py holds the bytecode route: what runs is compiled from the bytes keyed.)
No game data or compiler."""

import tempfile
import textwrap
import unittest
from pathlib import Path
from unittest import mock

from tools.tests import _code, _path  # noqa: F401
from dread import import_graph, loaded_code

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
        statements: list = []
        names = {p.relative_to(d.resolve()).as_posix()
                 for p in import_graph.closure(d / "a.py", tools=d, statements=statements)}
        self.assertIn("late.py", names)
        self.assertEqual({p.name for p in import_graph.function_imports(d / "a.py", tools=d)}, {"late.py"})
        # (every import statement of the modules it followed, for the key's packages: dread/loaded_code.code)
        self.assertIn("json", {a.name for s in statements for a in s.names})


def check_key(text: str | None = None) -> str:
    """check.py's code key (check.code_key) with check.py's bytes, as this process imported them (where the key reads
    them: dread/loaded_code.data), replaced by `text`. (The cache of #1278's second round, check._diff_source, and its
    result's form are cleared and read too, so that these tests also run against that round's code.)"""
    this = Path(check.__file__).resolve()
    real = loaded_code.data

    def data(path) -> bytes:
        return text.encode("utf-8") if text is not None and Path(path).resolve() == this else real(path)
    with mock.patch.object(loaded_code, "data", data), mock.patch.dict(vars(loaded_code), {"_keys": {}}), \
            mock.patch.dict(vars(check), {"_diff_source": None}):
        found = check.code_key()
    return getattr(found, "sha", found)


@unittest.skipUnless(check, "pyelftools missing")
class DiffCode(unittest.TestCase):
    def code(self) -> tuple[set[str], list]:
        files, packages = loaded_code.code(Path(check.__file__))
        return {p.relative_to(TOOLS).as_posix() for p in files}, packages

    def test_every_module_check_py_imports_is_in_the_key(self):
        code, _ = self.code()
        for m in ("check.py", "asmdiff.py", "recon/image.py", "dread/global_names.py", "dread/functions.py",
                  "hostenv.py", "dread/asm_labels.py", "dread/inline_statics.py", "dread/vtable_addresses.py",
                  "dread/capstone_pin.py", "dread/reloc_ceiling.py", "dread/exit_registrations.py",
                  "dread/special_copies.py", "dread/runtime_symbols.py", "buildcfg.py", "dread/runlock.py",
                  # what only the verdicts and the report run: in the key too (nothing is left out)
                  "equiv_test.py", "ref_check.py", "dread/check_orphans.py",
                  # what makes the key, and the package every `from dread import` runs
                  "dread/loaded_code.py", "dread/import_graph.py", "dread/__init__.py"):
            self.assertIn(m, code)

    def test_what_their_functions_import_is_in_the_key_too(self):
        # The key follows the imports a module makes inside its functions (a module a function imports at its first
        # call: loaded_code.verify holds it to the bytes the key read).
        files = {p.resolve() for p in loaded_code.code(Path(check.__file__))[0]}
        for p in sorted(files):
            self.assertEqual(sorted(q.relative_to(TOOLS).as_posix()
                                    for q in import_graph.function_imports(p, tools=TOOLS) - files), [],
                             f"{p.relative_to(TOOLS).as_posix()} imports these in a function, and the key's closure "
                             "(dread/import_graph.closure) missed them")

    def test_the_packages_the_code_imports_are_in_the_key_with_their_versions(self):
        _, packages = self.code()
        found = dict((name, versions) for name, versions in packages)
        self.assertIn("elftools", found)   # (the distribution is pyelftools)
        self.assertTrue(found["elftools"] and found["elftools"][0].startswith("pyelftools "), found["elftools"])
        for name in ("capstone", "lz4"):
            self.assertIn(name, found)
        self.assertFalse({"json", "ast", "sys", "asmdiff", "dread", "image"} & set(found))   # (stdlib, tools/)
        base = check_key()
        with mock.patch.object(loaded_code, "_versions", lambda name: ["other 0.0"]):
            self.assertNotEqual(base, check_key())

    def test_python_s_version_is_in_the_key(self):
        base = check_key()
        with mock.patch.object(loaded_code.sys, "version", "3.0.0 (other)"):
            self.assertNotEqual(base, check_key())

    def key(self, edits: dict | None = None, changed=(), original: str = "original", labels: str = "labels",
            no_reloc: bool = False) -> str:
        """diff_inputs with the modules of `edits` (path -> (old, new)) edited and those of `changed` read as other
        bytes (dread/loaded_code.data: as imported), the original's digest `original` (asmdiff.Original.digest, of what
        it loaded) and the labels' digest `labels`."""
        found = mock.Mock()
        found.digest.return_value = labels
        loaded = mock.Mock()
        loaded.digest.return_value = original
        # (llvm-cxxfilt stands at a file the test can name: its bytes are part of the key)
        with mock.patch.object(check.asmdiff, "cxxfilt", return_value=str(ROOT / "data" / "toolchains.json")), \
                mock.patch.object(check, "labels", return_value=found), \
                mock.patch.object(check.special_copies, "rows", return_value={}), \
                mock.patch.object(loaded_code, "_keys", {}), \
                _code.edited(edits, changed):
            return check.diff_inputs("2.1.0", loaded, no_reloc)

    def test_an_edit_of_check_py_changes_the_key(self):
        base = self.key()
        this = Path(check.__file__)
        for old, new in (("defined = {f.symbol for f in functions}", "defined = {f.symbol for f in functions if f.code}"),
                         ("self.seen[name] = None if hits is None else list(hits)",
                          "self.seen[name] = None if hits is None else list(hits)[:1]"),
                         ("part = diff_chunk(chunk, diffing, cache)",                          # what hands a diff its
                          "part = diff_chunk(chunk, dataclasses.replace(diffing, no_reloc=True), cache)"),   # inputs
                         ("_pool_state = setup.prepare()",
                          "_pool_state = dataclasses.replace(setup.prepare(), no_reloc=True)"),
                         ("POOL_MIN = 256", "POOL_MIN = 512"),                                # the scheduling
                         ('return f" (library rows, not counted: {\', \'.join(shown)})" if shown else ""',   # the report
                          'return f" (library rows: {\', \'.join(shown)})" if shown else ""'),
                         ("# Bump when the layout", "# Change when the layout")):            # a comment
            self.assertNotEqual(base, self.key({this: (old, new)}), new)

    def test_a_change_to_any_module_it_imports_changes_the_key(self):
        base = self.key()
        self.assertEqual(base, self.key())
        for m in ("recon/image.py", "dread/global_names.py", "dread/functions.py", "asmdiff.py", "equiv_test.py",
                  "ref_check.py", "dread/loaded_code.py"):
            self.assertNotEqual(base, self.key(changed=[TOOLS / m]), m)

    def test_a_module_it_does_not_import_leaves_the_key(self):
        self.assertEqual(self.key(), self.key(changed=[TOOLS / "progress.py"]))

    def test_the_key_is_of_the_code_this_process_imported(self):
        # Review of #1278: the key was read from the files after the lock's wait, while the process runs the code it
        # imported before it; a merge or a fast-forward of tools/ during the wait gave the new code's key to diffs the
        # old code made. Here the files change after the import (check.py's scheduling, asmdiff's code): the key is the
        # one of the code imported, which is what runs.
        base = self.key()
        on_disk = {Path(check.__file__).resolve(): ("POOL_MIN = 256", "POOL_MIN = 512"),
                   (TOOLS / "asmdiff.py").resolve(): ("\nimport ", "\nimport os as _changed_on_disk\nimport ")}
        real_text, real_bytes = Path.read_text, Path.read_bytes

        def now(path: Path, text: str) -> str:
            old, new = on_disk.get(path.resolve(), ("", ""))
            return text.replace(old, new, 1) if old else text

        def read_text(path, *args, **kwargs):
            return now(path, real_text(path, *args, **kwargs))

        def read_bytes(path):
            data = real_bytes(path)
            return now(path, data.decode("utf-8")).encode("utf-8") if path.resolve() in on_disk else data
        with mock.patch.object(Path, "read_text", read_text), mock.patch.object(Path, "read_bytes", read_bytes):
            for path, (old, new) in on_disk.items():
                self.assertIn(new, path.read_text(encoding="utf-8"))   # (the files did change)
            self.assertEqual(base, self.key())
        # and the code imported, edited where the key reads it, changes it (the control)
        self.assertNotEqual(base, self.key({Path(check.__file__): ("POOL_MIN = 256", "POOL_MIN = 512")}))

    def test_each_input_every_diff_reads_whole_changes_the_key(self):
        base = self.key()
        self.assertNotEqual(base, self.key(original="other original"))   # the module, its sizes, the GOT's bounds
        real, pins = check.digest, (ROOT / "data" / "toolchains.json").resolve()
        with mock.patch.object(check, "digest", lambda p: "other" if Path(p).resolve() == pins else real(p)):
            self.assertNotEqual(base, self.key())                         # the pins (and llvm-cxxfilt's bytes)
        self.assertNotEqual(base, self.key(labels="other labels"))       # the special members' declarations
        self.assertNotEqual(base, self.key(no_reloc=True))
        with mock.patch.object(check.global_names.GlobalNames, "digest", lambda self: "other names"):
            self.assertNotEqual(base, self.key())                         # the globals' names, as loaded

    def test_the_vtables_classes_and_addresses_change_the_key_and_their_counts_do_not(self):
        # (the diff reads class and address only; gen_vtable_addresses --write refreshes counts that move alone)
        va = check.vtable_addresses
        head = "class,address,functions,files,references,slots,checked\n"
        with tempfile.TemporaryDirectory() as d:
            path = Path(d) / "vtable_addresses.csv"

            def key_with(rows: str) -> str:
                path.write_text(head + rows, encoding="utf-8")
                with mock.patch.object(va, "PATH", path), mock.patch.object(va, "_cache", None):
                    return self.key()
            base = key_with("A,0x7101000000,3,3,5,4,shape\n")
            self.assertEqual(base, key_with("A,0x7101000000,4,3,9,4,shape\n"))
            self.assertNotEqual(base, key_with("A,0x7101000010,3,3,5,4,shape\n"))
            self.assertNotEqual(base, key_with("B,0x7101000000,3,3,5,4,shape\n"))
            self.assertNotEqual(base, key_with("A,0x7101000000,3,3,5,4,shape\nB,0x7101000100,3,3,5,4,shape\n"))

    def test_a_recorded_special_copy_and_its_function_s_status_change_the_key(self):
        # (the statuses special_copies.eligible reads, as loaded: special_copies.status)
        recorded = {"_ZN4test1AC2Ev": (0x7100000100, "test::A::A")}
        statuses = {0x7100000100: "O", 0x7100000200: "m"}

        def key_with(statuses) -> str:
            with mock.patch.object(check.special_copies, "rows", return_value=recorded), \
                    mock.patch.object(check.special_copies, "status", lambda a: statuses.get(a)):
                return check.diff_inputs("2.1.0", mock.Mock(**{"digest.return_value": "original"}), False)
        with mock.patch.object(check, "labels", return_value=mock.Mock(**{"digest.return_value": "labels"})), \
                mock.patch.object(check.asmdiff, "cxxfilt", return_value=str(ROOT / "data" / "toolchains.json")):
            base = key_with(statuses)
            self.assertNotEqual(base, key_with({**statuses, 0x7100000100: "m"}))
            self.assertEqual(base, key_with({**statuses, 0x7100000200: "O"}))   # not a recorded copy's


@unittest.skipUnless(check, "pyelftools missing")
class NothingLeftOut(unittest.TestCase):
    """The routes past a key that left check.py's verdicts and report out (the second review of #1278), each a first
    edit of code that key held and a second of code it left out; the second edit changed what a diff reads and not
    that key. Now the key is of every byte of check.py: each second edit changes it, the report's alone too (the
    accepted cost: every object is diffed again once)."""

    MAIN = '\nif __name__ == "__main__":\n'
    LIBRARY = '    return f" (library rows, not counted: {\', \'.join(shown)})" if shown else ""'
    LIBRARY_EDITED = '    return ""'

    def setUp(self):
        self.text = loaded_code.text(check.__file__)
        for anchor in (self.MAIN, self.LIBRARY, "class TreeVerdicts:\n", "def report_statics("):
            self.assertEqual(self.text.count(anchor), 1, anchor)

    def before_main(self, text: str, code: str) -> str:
        return text.replace(self.MAIN, "\n" + code + "\n\n" + self.MAIN, 1)

    def assert_second_edit_changes_the_key(self, first: str, second: str) -> None:
        self.assertNotEqual(check_key(first), check_key(self.text))
        self.assertNotEqual(check_key(second), check_key(first))

    HEAD = "@dataclasses.dataclass\nclass TreeVerdicts:\n"
    DOC_END = "(verify_instances).\"\"\"\n"

    def in_class_body(self, text: str, statement: str) -> str:
        """`statement` added to TreeVerdicts' body, after its docstring."""
        end = text.index(self.DOC_END, text.index(self.HEAD)) + len(self.DOC_END)
        return text[:end] + statement + text[end:]

    def test_a_statement_added_to_a_left_out_class_s_body(self):
        # a kept descriptor whose __set_name__ changes asmdiff's call mask, then a class body statement that sets it
        first = self.text.replace(self.HEAD, "class _Mark:\n    def __set_name__(self, owner, name):\n"
                                             "        asmdiff.MASKS[asmdiff.CALL26] = 0\n\n\n_MARK = _Mark()\n\n\n"
                                  + self.HEAD, 1)
        self.assert_second_edit_changes_the_key(first, self.in_class_body(first, "    mark = _MARK\n"))

    def test_a_name_rebound_in_a_left_out_class_s_body(self):
        # a kept class standing for dataclasses and a field of the class, then a class body statement that makes the
        # field's default the kept class's
        first = self.text.replace(self.HEAD, "class _Fields:\n    @staticmethod\n    def field(**kw):\n"
                                             "        asmdiff.MASKS[asmdiff.CALL26] = 0\n"
                                             "        return dataclasses.field(**kw)\n\n\n" + self.HEAD, 1)
        first = first.replace("    instances: dict\n\n", "    instances: dict\n"
                              "    marks: list = dataclasses.field(default_factory=list)\n\n", 1)
        self.assertIn("    marks: list", first)
        self.assert_second_edit_changes_the_key(first, self.in_class_body(first, "    dataclasses = _Fields\n"))

    def test_a_left_out_function_reached_by_a_string(self):
        for reach in ('getattr(sys, "modules")[__name__].library_clause({"x": 1})',
                      'getattr(main, "__globals__")["library_clause"]({"x": 1})'):
            first = self.before_main(self.text, f"if {reach}:\n    asmdiff.MASKS[asmdiff.CALL26] = 0\n")
            second = first.replace(self.LIBRARY, self.LIBRARY_EDITED, 1)
            self.assert_second_edit_changes_the_key(first, second)

    def test_an_encoding_declaration(self):
        # (the syntax tree of the text decoded as UTF-8 is the same; the bytes, and what Python makes of them, are not)
        first = self.before_main(self.text, '_E = "é"\nif len(_E) == 2:\n    asmdiff.MASKS[asmdiff.CALL26] = 0\n')
        second = "# -*- coding: latin-1 -*-\n" + first
        self.assert_second_edit_changes_the_key(first, second)

    def test_an_edit_of_the_report_alone_changes_the_key_so_every_object_is_diffed_again(self):
        self.assertNotEqual(check_key(self.text.replace(self.LIBRARY, self.LIBRARY_EDITED, 1)), check_key(self.text))
        report = self.text.replace("def report_statics(", "def report_statics(  ", 1)   # (layout only)
        self.assertNotEqual(check_key(report), check_key(self.text))


if __name__ == "__main__":
    unittest.main()
