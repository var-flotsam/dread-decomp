"""check.py's diff cache key (diff_inputs) covers everything every object's diff reads whole: the code that runs before
a diff is made (all of check.py but its verdicts and report, POST_DIFF and run() after diff_all, source_key; the
tools/ modules that code calls, DIFF_MODULES among them, and every tools/ module they import, transitively, derived from
the import graph, tools/dread/import_graph.py; issue #1173: the key left out tools/recon/image.py,
tools/dread/global_names.py and tools/dread/functions.py, which asmdiff.py loads; and of a module check.py imports but
never calls, what importing it runs, import_time), the reference ELF and its function sizes, the tables of data/ the
resolution reads (vtables, globals' names, the GOT's bounds), the special members' declarations, the recorded special
copies with their functions' statuses, the toolchain (data/toolchains.json, llvm-cxxfilt, pyelftools, capstone) and
--no-reloc. A change to any of them changes the key, so every object is diffed again (tools/tests/test_diff_reuse.py:
GlobalInputs); the names an object looks up are its own part of the key (test_diff_reuse.py: Names). No game data or
compiler."""

import ast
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
                  "dread/special_copies.py", "dread/runtime_symbols.py",
                  # what check.py runs before diff_all besides the diff: the compile (buildcfg), the lock (runlock)
                  "buildcfg.py", "dread/runlock.py", "dread/import_graph.py"):
            self.assertIn(m, code)
        self.assertNotIn("check.py", code)  # its code is digested apart (diff_source)
        # imported, but called by the verdicts and the report only: what importing them runs is in the key, the rest
        # of them is not (import_time)
        for m in ("equiv_test.py", "ref_check.py", "dread/check_orphans.py"):
            self.assertNotIn(m, code)

    def test_what_their_functions_import_is_in_the_key_too(self):
        # The key follows the imports a module makes inside its functions too; a module of it that imports another
        # tools/ module only inside a function names one the key already holds (or check.py, asmdiff.main's).
        code = set(check.diff_code())
        allowed = {(TOOLS / "check.py").resolve()}
        for p in sorted(code):
            self.assertEqual(sorted(q.relative_to(TOOLS).as_posix()
                                    for q in import_graph.function_imports(p, tools=TOOLS) - code - allowed), [],
                             f"{p.relative_to(TOOLS).as_posix()} imports these in a function, and the key's "
                             "closure (dread/import_graph.closure) missed them")

    def key(self, changed: str | None = None, root: Path = TOOLS, labels: str = "labels", rows=None,
            no_reloc: bool = False, edit: tuple[str, str] | None = None) -> str:
        """diff_inputs with the file `changed` (relative to `root`) read as other bytes, the labels' digest
        `labels`, data/functions/ `rows`, and check.py's text, wherever it is read, with `edit` (old, new) made."""
        real_digest, real_read = check.digest, Path.read_text
        this = Path(check.__file__).resolve()

        def digest(path):
            if changed is not None and Path(path).resolve() == (root / changed).resolve():
                return "changed"
            return real_digest(path)

        def read_text(path, *args, **kwargs):
            text = real_read(path, *args, **kwargs)
            if edit is not None and Path(path).resolve() == this:
                self.assertIn(edit[0], text)
                text = text.replace(edit[0], edit[1])
            return text
        found = mock.Mock()
        found.digest.return_value = labels
        recorded = {"_ZN4test1AC2Ev": (0x7100000100, "test::A::A")}
        # (llvm-cxxfilt stands at a file the test can name: its bytes are part of the key)
        with mock.patch.object(check.asmdiff, "cxxfilt", return_value=str(ROOT / "data" / "toolchains.json")), \
                mock.patch.object(check, "labels", return_value=found), \
                mock.patch.object(check.special_copies, "rows", return_value=recorded), \
                mock.patch.object(check, "_diff_source", None), \
                mock.patch.object(Path, "read_text", read_text), \
                mock.patch.object(check, "digest", side_effect=digest):
            return check.diff_inputs("2.1.0", rows or {}, no_reloc)

    def test_an_edit_of_check_py_s_diff_code_changes_the_key(self):
        base = self.key()
        self.assertNotEqual(base, self.key(edit=("defined = {f.symbol for f in functions}",
                                                 "defined = {f.symbol for f in functions if f.code}")))
        self.assertNotEqual(base, self.key(edit=("self.seen[name] = None if hits is None else list(hits)",
                                                 "self.seen[name] = None if hits is None else list(hits)[:1]")))

    def test_an_edit_of_the_verdicts_or_the_report_leaves_the_key(self):
        base = self.key()
        for old, new in (
                ('print("statuses written to data/functions/")', 'print("statuses written")'),   # run() after diff_all
                ("    verdict = row[\"verdict\"]\n        addr = f\"{a:#x}\"",                      # stale_verdicts
                 "    verdict = row[\"verdict\"].strip()\n        addr = f\"{a:#x}\""),
                ("names = named() if statics_uses or owned_found else frozenset()",                 # tree_verdicts
                 "names = named() if statics_uses else frozenset()"),
                ("failing = [p for p in problems if p.fails]", "failing = [p for p in problems]"),  # report_statics
                # a docstring and a comment of code in the key, and its layout
                ('"""The run itself, under the lock."""', '"""The run."""'),
                ("# This process's inputs are those of the key", "# This process's inputs are the key's"),
                ("    return all(table.get(name) == hits for name, hits in seen.items())",
                 "    return all(table.get(name) == hits\n               for name, hits in seen.items())")):
            self.assertEqual(base, self.key(edit=(old, new)), new)

    def test_a_statement_that_binds_no_name_changes_the_key(self):
        # Review of #1278: a key made of the definitions a diff names left out a top-level statement that binds no
        # name, though it changes what a diff computes (here: the diff modules' tables).
        base = self.key()
        anchor = "ROOT = Path(__file__).resolve().parent.parent\n"
        for stmt in ('asmdiff.MASKS.update({"x": 1})', 'setattr(asmdiff, "MASKS", {})', 'del asmdiff.MASKS["k"]',
                     'asmdiff.MASKS["k"] = 1', "if True:\n    asmdiff.MASKS = {}",
                     "with open(__file__):\n    asmdiff.MASKS = {}",
                     "try:\n    asmdiff.MASKS['k'] = 1\nexcept Exception:\n    pass"):
            self.assertNotEqual(base, self.key(edit=(anchor, anchor + stmt + "\n")), stmt)

    def test_what_runs_before_diff_all_changes_the_key(self):
        # Review of #1278: run() before diff_all, compile_all, sources and main run between loading what a diff reads
        # and the diff, and can change it (Diffing is frozen, not its members; the diff modules' tables are open).
        base = self.key()
        load = "    diffing = load_diffing(args.version, rows, args.no_reloc)\n"
        for old, new in (
                (load, load + "    diffing.by_name.clear()\n"),                                         # run()
                ("    with ThreadPoolExecutor(jobs) as pool:\n        built",                           # compile_all
                 "    asmdiff.MASKS.clear()\n    with ThreadPoolExecutor(jobs) as pool:\n        built"),
                ('    return sorted((ROOT / "src").rglob("*.cpp"))',                                    # sources
                 '    asmdiff.MASKS.clear()\n    return sorted((ROOT / "src").rglob("*.cpp"))'),
                ("    runlock.contain_children()",                                                       # main
                 "    asmdiff.MASKS.clear()\n    runlock.contain_children()"),
                ("    obj = object_path(version, src)\n    obj.parent.mkdir",                           # compile_source
                 "    asmdiff.MASKS.clear()\n    obj = object_path(version, src)\n    obj.parent.mkdir")):
            self.assertNotEqual(base, self.key(edit=(old, new)), new)

    def test_what_defining_a_verdict_runs_changes_the_key(self):
        # (a verdict's body runs after diff_all; its decorators and default values run when check.py is loaded)
        base = self.key()
        self.assertNotEqual(base, self.key(edit=("def stale_verdicts(", "@functools.lru_cache\ndef stale_verdicts(")))
        self.assertNotEqual(base, self.key(edit=("functional: set[str] | frozenset[str] = frozenset(),",
                                                 "functional: set[str] | frozenset[str] = frozenset({'0x0'}),")))
        self.assertEqual(base, self.key(edit=("def annotations(src: Path, functional: bool = False)",
                                              "def annotations(src: Path, functional: bool = True)")))   # a constant

    def test_a_tools_module_a_diff_function_imports_is_in_the_key(self):
        # (should-fix of the review of #1278: only modules a top-level import binds were followed)
        edit = ("    loaded = []\n    for src, obj, d in chunk:", "    import vtables\n    loaded = []\n"
                "    for src, obj, d in chunk:")
        self.assertNotEqual(self.key(edit=edit), self.key("vtables.py", edit=edit))
        self.assertIn("vtables.py", {p.name for p in self.edited_code(edit)})

    def edited_code(self, edit: tuple[str, str]) -> list[Path]:
        real_read = Path.read_text
        this = Path(check.__file__).resolve()

        def read_text(path, *args, **kwargs):
            text = real_read(path, *args, **kwargs)
            return text.replace(*edit) if Path(path).resolve() == this else text
        with mock.patch.object(check, "_diff_source", None), mock.patch.object(Path, "read_text", read_text):
            return check.diff_code()

    def test_an_edit_of_what_hands_a_diff_its_inputs_changes_the_key(self):
        # Review of #1278: the key had left out diff_all, the pool and run()'s loading, so an edit there that changed
        # what reached diff_chunk (here: --no-reloc taken as set) let the next run reuse the edited code's diffs.
        base = self.key()
        for old, new in (
                ("part = diff_chunk(chunk, diffing, cache)",                            # diff_all, in this process
                 "part = diff_chunk(chunk, dataclasses.replace(diffing, no_reloc=True), cache)"),
                ("return diff_chunk(chunk, _pool_state, keep_older)",                  # a worker of the pool
                 "return diff_chunk(chunk, dataclasses.replace(_pool_state, no_reloc=True), keep_older)"),
                ("_pool_state = setup.prepare()", "_pool_state = dataclasses.replace(setup.prepare(), no_reloc=True)"),
                ("diffing = load_diffing(self.version, rows, self.no_reloc)",          # DiffSetup.prepare
                 "diffing = load_diffing(self.version, rows, True)"),
                ("return Diffing(original, csv_by_name(rows), no_reloc, diff_inputs(version, rows, no_reloc))",
                 "return Diffing(original, csv_by_name(rows), True, diff_inputs(version, rows, no_reloc))"),
                ('for name in [r["name"], *asmdiff.name_aliases(r["name"])]:',     # csv_by_name, what it looks in
                 'for name in [r["name"]]:'),
                ("POOL_MIN = 256", "POOL_MIN = 512")):                                    # the scheduling too
            self.assertNotEqual(base, self.key(edit=(old, new)), new)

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
                     "data/global_names.csv",                     # the resolver's tables (the vtables': below)
                     "data/got_bounds.csv",                       # the bounds a GOT reference is held to
                     "data/toolchains.json"):                     # the toolchain pins (and llvm-cxxfilt's bytes)
            self.assertNotEqual(base, self.key(path, root=ROOT), path)
        self.assertNotEqual(base, self.key(labels="other labels"))     # the special members' declarations
        self.assertNotEqual(base, self.key(no_reloc=True))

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


def write_tree(case: unittest.TestCase, files: dict[str, str]) -> Path:
    d = Path(tempfile.mkdtemp()).resolve()
    case.addCleanup(lambda: __import__("shutil").rmtree(d, ignore_errors=True))
    for name, text in files.items():
        (d / name).parent.mkdir(parents=True, exist_ok=True)
        (d / name).write_text(textwrap.dedent(text), encoding="utf-8")
    return d


@unittest.skipUnless(check, "pyelftools missing")
class KeyedCode(unittest.TestCase):
    """What of a module's code a key holds (keyed_code, code_plan, source_key): every top-level statement, but of a
    definition named in the cut (POST_DIFF) only what defining it runs, and of the split function (run) its statements
    up to its call (diff_all); and when the cut or the split cannot hold, more."""

    MODULE = textwrap.dedent('''
        """The module's docstring."""
        from __future__ import annotations
        import json
        import os
        LIMIT = 3
        SHOWN = 4

        def helper(x):
            """A docstring."""
            return json.dumps(x)[:LIMIT]

        def diff(x):
            return helper(x)  # a comment

        def report(x, shown=SHOWN, mark=None):
            print(os.getcwd(), x, shown, mark)

        def run(x):
            y = diff(x)
            report(y)
            return y

        def main():
            return run(1)

        if __name__ == "__main__":
            main()
        ''')
    CUT = frozenset({"report"})
    SPLIT = ("run", "diff")

    def key(self, text: str, cut=CUT, split=SPLIT, writers=frozenset()) -> tuple[str, list[str]]:
        d = write_tree(self, {"mod.py": text})
        sha, _files, problems, _away = check.source_key(text, d / "mod.py", d, (), cut, split, (), writers)
        return sha, problems

    def test_every_statement_but_the_cut_bodies_and_the_rest_of_the_split_is_held(self):
        tree = check._parse(self.MODULE)
        kept, rest = check.keyed_code(tree, self.CUT, self.SPLIT)
        for stmt in tree.body:
            if getattr(stmt, "name", None) == "report":
                self.assertNotIn(stmt, kept)
                self.assertIn(stmt, rest)
            elif getattr(stmt, "name", None) == "run":
                self.assertEqual([ast.unparse(s) for s in rest if s in stmt.body], ["report(y)", "return y"])
            else:
                self.assertIn(stmt, kept)
        self.assertEqual(self.key(self.MODULE)[1], [])

    def test_an_edit_of_held_code_changes_the_key(self):
        base, _ = self.key(self.MODULE)
        for old, new in (("[:LIMIT]", "[:SHOWN]"), ("LIMIT = 3", "LIMIT = 5"), ("SHOWN = 4", "SHOWN = 6"),
                         ("return helper(x)", "return x"), ("    y = diff(x)", "    y = diff(x + 1)"),
                         ("return run(1)", "return run(2)"), ("    main()", "    main()\n    main()"),
                         ("import os\n", "import os\nos.environ.clear()\n"),     # a statement that binds no name
                         ("mark=None", "mark=os.getcwd()"),                     # what defining `report` runs
                         ("def report(", "@json.loads\ndef report(")):
            self.assertNotEqual(base, self.key(self.MODULE.replace(old, new))[0], new)

    def test_an_edit_of_what_the_key_leaves_out_leaves_it(self):
        base, _ = self.key(self.MODULE)
        for old, new in (("print(os.getcwd(), x, shown, mark)", "print(x)"), ("    report(y)\n", "    report([y])\n"),
                         ("return y", "return [y]"), ("mark=None", "mark=1"), ("x, shown=SHOWN", "x, shown=LIMIT"),
                         ('"""A docstring."""', '"""Another docstring."""'), ('"""The module\'s docstring."""', ""),
                         ("# a comment", "# other words"), ("return helper(x)", "return  helper( x )")):
            self.assertEqual(base, self.key(self.MODULE.replace(old, new))[0], new)

    def test_a_cut_function_that_code_held_reaches_is_held(self):
        text = self.MODULE.replace("return json.dumps(x)[:LIMIT]", "return report(json.dumps(x)[:LIMIT])")
        sha, problems = self.key(text)
        self.assertEqual(problems, ["report: in POST_DIFF, but code in the key reaches it"])
        self.assertNotEqual(sha, self.key(text.replace("print(os.getcwd(), x", "print(x"))[0])

    def test_code_left_out_that_reaches_a_diff_writer_leaves_nothing_out(self):
        text = self.MODULE.replace("print(os.getcwd(), x, shown, mark)", "print(diff(x))")
        writers = frozenset({"diff"})
        sha, problems = self.key(text, writers=writers)
        self.assertEqual(problems, ["code the key leaves out reaches diff, so nothing is left out"])
        self.assertNotEqual(sha, self.key(text.replace("print(diff(x))", "print(diff(x), 1)"), writers=writers)[0])
        self.assertNotEqual(sha, self.key(text.replace("return y", "return [y]"), writers=writers)[0])
        self.assertEqual(self.key(text)[1], [])   # (what it may reach is the caller's to say)

    def test_code_held_that_reaches_code_by_a_string_leaves_nothing_out(self):
        for stmt in ('globals()["report"](1)', "sys.modules[__name__].report(1)", 'eval("report(1)")',
                     'importlib.import_module("mod").report(1)'):
            text = self.MODULE.replace("def diff(x):\n", "def diff(x):\n    " + stmt + "\n")
            sha, problems = self.key(text)
            self.assertEqual(len(problems), 1, stmt)
            self.assertTrue(problems[0].endswith("so nothing is left out"), problems)
            self.assertNotEqual(sha, self.key(text.replace("print(os.getcwd(), x", "print(x"))[0], stmt)

    def test_code_held_that_imports_its_own_module_leaves_nothing_out(self):
        text = self.MODULE.replace("def diff(x):\n", "def diff(x):\n    import mod\n    mod.LIMIT\n")
        sha, problems = self.key(text)
        self.assertEqual(problems, ["code in the key imports mod, so nothing is left out"])
        self.assertNotEqual(sha, self.key(text.replace("print(os.getcwd(), x", "print(x"))[0])

    def test_a_split_or_a_cut_that_is_not_there_is_not_made(self):
        self.assertEqual(self.key(self.MODULE.replace("y = diff(x)", "y = x"))[1],
                         ["run: not one top-level function that calls diff, so not split",
                          "report: in POST_DIFF, but code in the key reaches it"])   # (all of run is held)
        self.assertEqual(self.key(self.MODULE, cut=frozenset({"report", "LIMIT", "missing"}))[1],
                         ["LIMIT: in POST_DIFF, but not one top-level function or class",
                          "missing: in POST_DIFF, but not one top-level function or class"])

    FILES = {
        "mod.py": '''
            import json
            import used
            import loaded
            from pkg import fromed

            def diff(x):
                import late
                return used.f(x) + late.g() + fromed.h() + json.dumps(x)

            def report(x):
                return loaded.k(x)

            def run(x):
                y = diff(x)
                report(y)
            ''',
        "used.py": "import deep\ndef f(x):\n    return x\n",
        "deep.py": "",
        "late.py": "def g():\n    import later\n",
        "later.py": "",
        "pkg/__init__.py": "",
        "pkg/fromed.py": "",
        "loaded.py": '''
            import re
            import beside
            PATTERN = re.compile("x")
            N = 3

            def k(x):
                return x

            def at_import():
                return 1

            VALUE = at_import()

            if __name__ == "__main__":
                k(1)
            ''',
        "beside.py": "N = 1\n",
    }

    def files(self) -> dict[str, str]:
        return {name: textwrap.dedent(text) for name, text in self.FILES.items()}

    def modules_key(self, files: dict[str, str]) -> tuple[str, set[str], list[str]]:
        d = write_tree(self, files)
        text = (d / "mod.py").read_text(encoding="utf-8")
        sha, found, problems, _away = check.source_key(text, d / "mod.py", d, (), self.CUT, ("run", "diff"))
        return sha, {p.relative_to(d).as_posix() for p in found}, problems

    def test_the_modules_code_in_the_key_calls_are_held_whole(self):
        sha, found, problems = self.modules_key(self.files())
        self.assertEqual(problems, [])
        # used (named), deep (what it imports), late (imported in a function) and later (in late's function), the
        # package of fromed and fromed; not loaded (called by report only), nor what loaded imports and never calls
        self.assertEqual(found, {"used.py", "deep.py", "late.py", "later.py", "pkg/__init__.py", "pkg/fromed.py"})
        for name, text in (("used.py", "import deep\ndef f(x):\n    return -x\n"), ("deep.py", "X = 1\n"),
                           ("later.py", "X = 1\n"), ("pkg/fromed.py", "X = 1\n")):
            # (source_key holds their names; their bytes are diff_inputs' part, check.digest: the key above)
            self.assertIn(name, self.modules_key({**self.files(), name: text})[1])

    def test_a_module_imported_and_never_called_is_held_as_far_as_importing_it_runs(self):
        base, _found, _ = self.modules_key(self.files())
        loaded = self.files()["loaded.py"]
        for old, new in (('PATTERN = re.compile("x")', 'PATTERN = re.compile("y")'),
                         ("    return 1", "    return 2"),                       # at_import runs when it is imported
                         ("import beside\n", "import beside\nre.purge()\n")):
            self.assertNotEqual(base, self.modules_key({**self.files(), "loaded.py": loaded.replace(old, new)})[0], new)
        self.assertNotEqual(base, self.modules_key({**self.files(), "beside.py": "N = len([])\n"})[0])
        for old, new in (("    return x", "    return -x"), ("N = 3", "N = 4"), ("    k(1)", "    k(2)")):
            self.assertEqual(base, self.modules_key({**self.files(), "loaded.py": loaded.replace(old, new)})[0], new)
        self.assertEqual(base, self.modules_key({**self.files(), "beside.py": "N = 2\n"})[0])

    def test_a_module_held_that_takes_a_cut_function_leaves_nothing_out(self):
        files = {**self.files(), "used.py": "import mod as m\ndef f(x):\n    return m.report(x)\n"}
        sha, _found, problems = self.modules_key(files)
        self.assertEqual(problems, ["report: left out of the key, but another module the key holds takes it from mod"])
        edited = files["mod.py"].replace("return loaded.k(x)", "return loaded.k(-x)")
        self.assertNotEqual(sha, self.modules_key({**files, "mod.py": edited})[0])


@unittest.skipUnless(check, "pyelftools missing")
class CheckPyKey(unittest.TestCase):
    """Of check.py the key leaves out the bodies of POST_DIFF and run() after diff_all, and nothing else: no code in the
    key reaches them, they reach nothing that makes, keeps or moves a cached diff, and every other statement is held."""

    def setUp(self):
        self.path = Path(check.__file__).resolve()
        self.tree = check._parse(self.path.read_text(encoding="utf-8"))

    def test_the_list_holds(self):
        text = self.path.read_text(encoding="utf-8")
        sha, files, problems, away = check.source_key(text, self.path, self.path.parent,
                                                      [Path(m.__file__) for m in check.DIFF_MODULES])
        self.assertEqual(problems, [])
        self.assertEqual(away, {})
        self.assertEqual((sha, files), check.diff_source())

    def test_every_statement_but_the_verdicts_and_the_report_is_held(self):
        kept, rest = check.keyed_code(self.tree, check.POST_DIFF, check.SPLIT)
        for stmt in self.tree.body:
            name = getattr(stmt, "name", None)
            if name in check.POST_DIFF:
                self.assertNotIn(stmt, kept)
            elif name == "run":
                head = next(k for k in kept if getattr(k, "name", None) == "run")
                self.assertIn("diff_all", check._named(head.body[-1]))
                self.assertFalse(any("diff_all" in check._named(s) for s in rest))
                self.assertIn("compile_all", check._names_in(head.body))
            else:
                self.assertIn(stmt, kept, ast.unparse(stmt)[:100])

    def test_nothing_that_runs_before_diff_all_reaches_a_verdict(self):
        binds = check._binds(self.tree.body)
        run = binds["run"][0]
        kept, rest = check.keyed_code(self.tree, check.POST_DIFF, check.SPLIT)
        before = check._reach(check._names_in(kept), binds, {id(run): check._split(run, "diff_all")[0]})
        self.assertEqual(sorted(before & check.POST_DIFF), [])
        for name in check.DIFF_WRITERS | {"diff_entries", "main", "run", "compile_all", "compile_source", "sources",
                                          "load_csv"}:
            self.assertIn(name, before)
        after = check._reach(check._names_in(rest), binds)
        self.assertEqual(sorted(after & check.DIFF_WRITERS), [])

    def test_another_tool_s_key_holds_what_it_calls(self):
        # (key_for: name_check's collection key; what it calls of the verdicts is held, the rest left out as here)
        edit = ("    verdict = row[\"verdict\"]\n", "    verdict = row[\"verdict\"].strip()\n")
        real_read = Path.read_text

        def key(names: set[str], edited: bool) -> list:
            def read_text(path, *args, **kwargs):
                text = real_read(path, *args, **kwargs)
                return text.replace(*edit) if edited and Path(path).resolve() == self.path else text
            with mock.patch.object(Path, "read_text", read_text):
                return check.key_for(names)
        self.assertEqual(key({"load_csv"}, False), key({"load_csv"}, True))
        self.assertNotEqual(key({"stale_verdicts"}, False), key({"stale_verdicts"}, True))
        self.assertNotEqual(key({check.EVERYTHING}, False), key({check.EVERYTHING}, True))
        self.assertEqual(key({"load_csv"}, False)[0], check.diff_source()[0])


if __name__ == "__main__":
    unittest.main()
