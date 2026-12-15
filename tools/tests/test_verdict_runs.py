"""tools/verdict_runs.py and tools/dread/verdict_runs.py (#1171): a verdict row is accepted only with a record of the
run of tools/equiv_test.py that wrote it. In temporary git repositories with a made-up table, a stand-in
tools/equiv_test.py (its RULES line only) and a source: a row edited by hand fails the policy check, a row written by
equiv_test.py's own writer (record(), with a stamp taken as the judging run takes it) passes, and each way of
dressing a hand-made row up fails with its reason. No game data, no compiler."""
import contextlib
import io
import os
import subprocess
import tempfile
import unittest
from pathlib import Path

from tools.tests import _path  # noqa: F401
import equiv_test
import verdict_runs as cli
from dread import verdict_runs as vr

A1, A2, A3 = "0x7100000100", "0x7100000200", "0x7100000300"
HEADER = ",".join(vr.TABLE_FIELDS) + "\n"
ROW1 = f"{A1},a3:{'1' * 32},tested,{equiv_test.RULES},tested; emulator,,\n"
ROW2 = f"{A2},a3:{'2' * 32},proved,{equiv_test.RULES},symbolic: same,symbolic,pass\n"


def git(root: Path, *args: str) -> str:
    env = {**os.environ, "GIT_AUTHOR_NAME": "t", "GIT_AUTHOR_EMAIL": "t@example.com", "GIT_COMMITTER_NAME": "t",
           "GIT_COMMITTER_EMAIL": "t@example.com", "GIT_CONFIG_NOSYSTEM": "1", "HOME": str(root)}
    return subprocess.run(["git", *args], cwd=root, env=env, check=True, capture_output=True, text=True).stdout


def source(n: int) -> str:
    """src/a.cpp's text: it names the three functions (#1256: a record's source must name its function)."""
    return f"int fn_{int(A1, 16):x}() {{ return {n}; }}\nint fn_{int(A2, 16):x}() {{ return 0; }}\n" \
           f"int fn_{int(A3, 16):x}() {{ return 0; }}\n"


def entry(address: str, digest: str, verdict: str = "tested", detail: str = "tested; emulator", **kw) -> dict:
    """A verdict entry as equiv_test.py's judging loop makes it (before the stamp)."""
    return {"file": "src/a.cpp", "address": address, "digest": digest, "verdict": verdict, "detail": detail,
            "rules": equiv_test.RULES, "proof": kw.get("proof", ""), "crosscheck": kw.get("crosscheck", "")}


class Repo:
    """A repository on branch main with the table (ROW1, ROW2), a stand-in tool (RULES = today's) and src/a.cpp;
    then a branch `pr`, where each test makes its change."""

    def __init__(self, tmp: Path):
        self.root = tmp
        git(tmp, "init", "-q", "-b", "main")
        (tmp / "data").mkdir()
        (tmp / "tools").mkdir()
        (tmp / "src").mkdir()
        # the repository's own line-ending rule: without it a Windows checkout (Git for Windows' core.autocrlf in its
        # system config, which git() here leaves out) stores CRLF text that `git hash-object --path` would not
        (tmp / ".gitattributes").write_bytes(b"* text=auto eol=lf\n")
        self.table.write_text(HEADER + ROW1 + ROW2, encoding="utf-8")
        self.tool.write_text(f"# stand-in\nRULES = {equiv_test.RULES}  # today's\n", encoding="utf-8")
        (tmp / "src" / "a.cpp").write_text(source(1), encoding="utf-8")
        self.commit("base")
        git(tmp, "checkout", "-q", "-b", "pr")
        vr._RUN = None

    @property
    def table(self) -> Path:
        return self.root / "data" / "equivalence.csv"

    @property
    def ledger(self) -> Path:
        return self.root / "data" / "verdict_runs.csv"

    @property
    def tool(self) -> Path:
        return self.root / "tools" / "equiv_test.py"

    def commit(self, message: str) -> None:
        git(self.root, "add", "-A")
        git(self.root, "commit", "-q", "-m", message)

    def stamp(self) -> dict:
        """What run_stamp() gives a verdict judged now on src/a.cpp, in this repository."""
        vr.begin(self.root)
        src = self.root / "src" / "a.cpp"
        return vr.stamp("src/a.cpp", vr.git_blob(src.read_bytes(), "src/a.cpp", self.root), self.root)

    def write(self, *entries: dict) -> None:
        """equiv_test.py --write's writer (record()) on this repository's table."""
        with contextlib.redirect_stdout(io.StringIO()):
            equiv_test.record(list(entries), path=self.table)

    def check(self, base: str | None = "main", strict: bool = False) -> tuple[int, str]:
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            code = cli.check(self.root, base, strict)
        return code, buf.getvalue()


class TestRecord(unittest.TestCase):
    def test_table_fields_are_equiv_tests(self):
        self.assertEqual(vr.TABLE_FIELDS, equiv_test.FIELDS)

    def test_row_hash_covers_every_field(self):
        row = dict(zip(vr.TABLE_FIELDS, ["0x1", "a3:x", "proved", "14", "d", "walk", "pass"]))
        seen = {vr.row_hash(row)}
        for f in vr.TABLE_FIELDS:
            seen.add(vr.row_hash({**row, f: row[f] + "x"}))
        self.assertEqual(len(seen), len(vr.TABLE_FIELDS) + 1)
        self.assertRegex(vr.row_hash(row), vr.ROW)

    def test_blob_id_is_gits(self):
        with tempfile.TemporaryDirectory() as t:
            p = Path(t) / "f"
            p.write_bytes(b"hello\n")
            self.assertEqual(vr.blob_id(b"hello\n"),
                             subprocess.run(["git", "hash-object", str(p)], capture_output=True, text=True).stdout.strip())

    def test_unstamped_entry(self):
        vr._RUN = None
        row = dict(zip(vr.TABLE_FIELDS, [A1, "a3:x", "tested", "14", "d", "", ""]))
        r = vr.record(row, "judge", None)
        self.assertEqual(r["mode"], "unstamped")
        self.assertEqual(r["source"], "")
        self.assertEqual(vr.form({1: r}), [])

    def test_form_refuses_a_second_record_and_bad_fields(self):
        text = ",".join(vr.FIELDS) + "\n" + f"{A1},r1:{'0' * 32},judge,{'a' * 12},2026-12-14T07:00Z,{'b' * 40},,,\n" \
            + f"{A1},r1:{'0' * 32},backfill,{'a' * 12},2026-12-14T07:00Z,{'b' * 40},,,\n"
        problems = vr.form(vr.parse(text))
        self.assertTrue(any("second record" in p for p in problems), problems)
        self.assertTrue(any("names no source" in p for p in problems), problems)


class TestPolicy(unittest.TestCase):
    def setUp(self):
        self._tmp = tempfile.TemporaryDirectory()
        self.repo = Repo(Path(self._tmp.name))

    def tearDown(self):
        vr._RUN = None
        self._tmp.cleanup()

    def test_nothing_changed_passes(self):
        code, out = self.repo.check()
        self.assertEqual(code, 0, out)
        self.assertIn("2 without", out)

    def test_hand_edited_row_fails(self):
        # the issue's case: a made-up row with the right fields, and an existing row's verdict edited
        r = self.repo
        r.table.write_text(HEADER + ROW1.replace("tested,", "proved,", 1) + ROW2
                           + f"{A3},a3:{'3' * 32},tested,{equiv_test.RULES},tested; emulator,,\n", encoding="utf-8")
        r.commit("by hand")
        code, out = r.check()
        self.assertEqual(code, 1)
        self.assertIn(f"{A1}: a row changed with no run record", out)
        self.assertIn(f"{A3}: a row added with no run record", out)

    def test_tool_written_row_passes(self):
        r = self.repo
        r.write({**entry(A3, f"a3:{'3' * 32}"), "run": r.stamp()},
                {**entry(A1, f"a3:{'1' * 32}", detail="tested; again"), "run": r.stamp()})
        r.commit("judged")
        code, out = r.check()
        self.assertEqual(code, 0, out)
        records = vr.read(r.ledger)
        self.assertEqual({records[int(A3, 16)]["mode"], records[int(A1, 16)]["mode"]}, {"judge"})
        self.assertEqual(records[int(A3, 16)]["source"], "src/a.cpp")
        # and the tree itself: every record describes its row
        self.assertEqual(r.check(base=None)[0], 0)

    def test_row_edited_after_the_run_fails(self):
        r = self.repo
        r.write({**entry(A3, f"a3:{'3' * 32}"), "run": r.stamp()})
        r.table.write_text(r.table.read_text(encoding="utf-8").replace(f"{A3},a3:{'3' * 32},tested",
                                                                     f"{A3},a3:{'3' * 32},proved"), encoding="utf-8")
        r.commit("judged, then edited")
        code, out = r.check()
        self.assertEqual(code, 1)
        self.assertIn(f"{A3}: a row added, and its record (judge", out)
        self.assertIn("does not describe", r.check(base=None)[1])

    def test_record_forged_with_a_tool_that_never_was(self):
        r = self.repo
        stamp = {**r.stamp(), "tool": "f" * 40}
        r.write({**entry(A3, f"a3:{'3' * 32}"), "run": stamp})
        r.commit("forged tool")
        code, out = r.check()
        self.assertEqual(code, 1)
        self.assertIn("no version of it reachable from HEAD", out)

    def test_rules_the_tool_did_not_have(self):
        r = self.repo
        stamp = r.stamp()   # (the tool of the base: today's RULES)
        r.tool.write_text(f"RULES = {equiv_test.RULES + 1}\n", encoding="utf-8")
        r.commit("a later tool")
        vr._RUN = None
        later = r.stamp()
        r.write({**entry(A3, f"a3:{'3' * 32}"), "run": later})
        r.commit("judged under the later tool, row says today's rules")
        code, out = r.check()
        self.assertEqual(code, 1)
        self.assertIn(f"the row says rules {equiv_test.RULES}, the tool its record names has RULES "
                      f"{equiv_test.RULES + 1}", out)
        r.write({**entry(A3, f"a3:{'3' * 32}"), "run": stamp})
        r.commit("judged under the base's tool")
        self.assertEqual(r.check()[0], 0)

    def test_source_never_committed_fails(self):
        r = self.repo
        stamp = {**r.stamp(), "source_blob": vr.blob_id(b"int f() { return 2; }\n")}
        r.write({**entry(A3, f"a3:{'3' * 32}"), "run": stamp})
        r.commit("judged on text never committed")
        code, out = r.check()
        self.assertEqual(code, 1)
        self.assertIn("is no version of that file", out)

    def test_source_committed_later_in_the_branch_passes(self):
        r = self.repo
        (r.root / "src" / "a.cpp").write_text(source(2), encoding="utf-8")
        stamp = r.stamp()
        r.commit("the source")
        (r.root / "src" / "a.cpp").write_text(source(3), encoding="utf-8")
        r.write({**entry(A3, f"a3:{'3' * 32}"), "run": stamp})
        r.commit("judged on the source of the commit before")
        self.assertEqual(r.check()[0], 0)

    def test_unstamped_write_fails(self):
        r = self.repo
        r.write(entry(A3, f"a3:{'3' * 32}"))   # (a --write-from of a file no run of today's tool wrote)
        r.commit("unstamped")
        code, out = r.check()
        self.assertEqual(code, 1)
        self.assertIn("says no run stamped its verdict", out)

    def test_record_of_the_base_does_not_cover_a_change(self):
        r = self.repo
        self._backfill()
        r.table.write_text(HEADER + ROW1.replace("tested; emulator", "tested; edited") + ROW2, encoding="utf-8")
        r.commit("edited")
        code, out = r.check()
        self.assertEqual(code, 1)
        self.assertIn(f"{A1}: a row changed, but its record is the merge base's", out)

    def _backfill(self) -> None:
        """The coordinator's backfill on main, merged; then the branch from there."""
        r = self.repo
        git(r.root, "checkout", "-q", "main")
        with contextlib.redirect_stdout(io.StringIO()):
            self.assertEqual(cli.backfill(r.root, write=True), 0)
        r.commit("backfill")
        git(r.root, "checkout", "-q", "pr")
        git(r.root, "merge", "-q", "main")

    def test_backfill_grandfathers_unchanged_rows_only(self):
        r = self.repo
        git(r.root, "checkout", "-q", "main")
        git(r.root, "checkout", "-q", "-b", "backfill")
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            self.assertEqual(cli.backfill(r.root, write=False), 0)
        self.assertIn("2 rows would be grandfathered", out.getvalue())
        self.assertFalse(r.ledger.exists())
        with contextlib.redirect_stdout(io.StringIO()):
            self.assertEqual(cli.backfill(r.root, write=True), 0)
        self.assertEqual({x["mode"] for x in vr.read(r.ledger).values()}, {"backfill"})
        r.commit("backfill")
        self.assertEqual(r.check()[0], 0)
        self.assertEqual(r.check(base=None, strict=True)[0], 0)
        # a row changed and given a backfill record in the same change
        r.table.write_text(HEADER + ROW1.replace("tested; emulator", "tested; edited") + ROW2, encoding="utf-8")
        with contextlib.redirect_stdout(io.StringIO()):
            self.assertEqual(cli.backfill(r.root, write=True), 1)   # (refused: the table differs from HEAD)
        records = vr.read(r.ledger)
        records[int(A1, 16)] = vr.record(vr.table_rows(r.table.read_text(encoding="utf-8"))[int(A1, 16)], "backfill",
                                         {"id": "a" * 12, "tool": records[int(A1, 16)]["tool"],
                                          "at": "2026-12-14T07:00Z"})
        vr.write(records, r.ledger)
        r.commit("edited, with a backfill record")
        code, out = r.check(base="main")
        self.assertEqual(code, 1)
        self.assertIn("a backfill grandfathers only rows the merge base already had", out)

    def test_strict_refuses_rows_without_a_record(self):
        self.assertEqual(self.repo.check(base=None, strict=True)[0], 1)

    def test_record_taken_out_while_its_row_stays(self):
        r = self.repo
        self._backfill()
        records = vr.read(r.ledger)
        del records[int(A2, 16)]
        vr.write(records, r.ledger)
        r.commit("a record dropped")
        code, out = r.check()
        self.assertEqual(code, 1)
        self.assertIn(f"{A2}: its record was taken out while its row stays", out)

    def test_restamp_and_evidence(self):
        r = self.repo
        self._backfill()
        table = vr.table_rows(r.table.read_text(encoding="utf-8"))
        a1, a2 = int(A1, 16), int(A2, 16)
        prior1, prior2 = dict(table[a1]), dict(table[a2])
        table[a1]["digest"] = f"a3:{'9' * 32}"
        table[a2]["crosscheck"] = "inconclusive"
        equiv_test.write_table(table, r.table)
        vr.sync(table, {**vr.record_for_rows({a1: table[a1]}, "restamp", {a1: prior1}),
                        **vr.record_for_rows({a2: table[a2]}, "evidence", {a2: prior2})}, r.ledger)
        r.commit("restamped, evidence filled")
        code, out = r.check()
        self.assertEqual(code, 0, out)
        # a restamp that also changed the verdict
        table[a1]["verdict"] = "proved"
        equiv_test.write_table(table, r.table)
        vr.sync(table, vr.record_for_rows({a1: table[a1]}, "restamp", {a1: prior1}), r.ledger)
        r.commit("a restamp that changed more")
        code, out = r.check()
        self.assertEqual(code, 1)
        self.assertIn(f"{A1}: a `restamp` record, but the row changed in verdict too", out)

    def _rewrite(self, address: str, mode: str, **fields: str) -> None:
        """equiv_test.py --restamp --write or --evidence-from --write on one row: the fields changed, the record of
        that mode naming the row before as its prior."""
        r = self.repo
        table = vr.table_rows(r.table.read_text(encoding="utf-8"))
        a = int(address, 16)
        prior = dict(table[a])
        table[a].update(fields)
        equiv_test.write_table(table, r.table)
        vr.sync(table, vr.record_for_rows({a: table[a]}, mode, {a: prior}), r.ledger)

    def test_restamp_and_evidence_of_a_row_the_branch_judged(self):
        # the branch judges A1 again (a changed row) and adds A3; main moves on and is merged in (its merge base is
        # now main's tip, which has neither judged row); then a restamp of both, then evidence on top of a restamp
        r = self.repo
        r.write({**entry(A1, f"a3:{'1' * 32}", detail="tested; again"), "run": r.stamp()},
                {**entry(A3, f"a3:{'3' * 32}", verdict="proved", detail="symbolic: same", proof="symbolic", crosscheck="pass"), "run": r.stamp()})
        r.commit("judged")
        git(r.root, "checkout", "-q", "main")
        (r.root / "src" / "b.cpp").write_bytes(b"int g() { return 1; }\n")
        r.commit("main moves on")
        git(r.root, "checkout", "-q", "pr")
        git(r.root, "merge", "-q", "main")
        self._rewrite(A1, "restamp", digest=f"a3:{'7' * 32}")
        self._rewrite(A3, "restamp", digest=f"a3:{'8' * 32}")
        r.commit("restamped after the merge")
        code, out = r.check()
        self.assertEqual(code, 0, out)
        self._rewrite(A3, "evidence", proof="walk", crosscheck="inconclusive")
        r.commit("evidence filled")
        code, out = r.check()
        self.assertEqual(code, 0, out)
        # a restamp of a judged row that changed more than the digest
        self._rewrite(A3, "restamp", digest=f"a3:{'9' * 32}", verdict="tested")
        r.commit("a restamp that changed more")
        code, out = r.check()
        self.assertEqual(code, 1)
        self.assertIn(f"{A3}: a `restamp` record, but the row changed in verdict too", out)

    def test_evidence_on_a_tested_row_fails(self):
        r = self.repo
        self._backfill()
        self._rewrite(A1, "evidence", proof="symbolic", crosscheck="pass")   # A1 is `tested`
        r.commit("evidence on a tested row")
        code, out = r.check()
        self.assertEqual(code, 1)
        self.assertIn(f"{A1}: an `evidence` record on a row whose prior verdict is 'tested'", out)

    def test_unstamped_record_on_an_unchanged_row_fails(self):
        # a branch pre-empting the backfill: a record of mode unstamped for a row it did not change, no record at base
        r = self.repo
        records = vr.read(r.ledger) if r.ledger.exists() else {}
        table = vr.table_rows(r.table.read_text(encoding="utf-8"))
        a1 = int(A1, 16)
        records[a1] = vr.record(table[a1], "unstamped", {"id": "a" * 12, "tool": "f" * 40, "at": "2026-12-14T07:00Z"})
        vr.write(records, r.ledger)
        r.commit("unstamped record on an unchanged row")
        code, out = r.check()
        self.assertEqual(code, 1)
        self.assertIn(f"{A1}: an `unstamped` record added for a row that did not change", out)

    def test_restamp_of_a_row_no_run_backs_fails(self):
        # an earlier commit of the branch adds A3 by hand with a made-up `backfill` record that describes it; a
        # restamp naming that row as its prior does not make it a judged row
        r = self.repo
        table = vr.table_rows(r.table.read_text(encoding="utf-8"))
        a3 = int(A3, 16)
        table[a3] = dict(zip(vr.TABLE_FIELDS, [A3, f"a3:{'3' * 32}", "proved", str(equiv_test.RULES), "by hand",
                                               "symbolic", "pass"]))
        equiv_test.write_table(table, r.table)
        vr.sync(table, {a3: vr.record(table[a3], "backfill")}, r.ledger)
        r.commit("by hand")
        self._rewrite(A3, "restamp", digest=f"a3:{'8' * 32}")
        r.commit("restamped")
        code, out = r.check()
        self.assertEqual(code, 1)
        self.assertIn(f"{A3}: a `restamp` record whose prior row, from earlier in this branch, no run backs", out)
        # and a prior that no commit of the branch had
        records = vr.read(r.ledger)
        records[a3]["prior"] = "r1:" + "0" * 32
        vr.write(records, r.ledger)
        r.commit("a made-up prior")
        code, out = r.check()
        self.assertEqual(code, 1)
        self.assertIn(f"{A3}: a `restamp` record whose prior row is neither the merge base's nor one recorded", out)

    def test_new_record_of_an_unchanged_row_is_checked_too(self):
        # after the backfill: a `judge` record put in place of a row's `backfill` record must hold up as one for a
        # changed row would; a real one passes, one naming a source blob that never was fails
        r = self.repo
        self._backfill()
        a1 = int(A1, 16)
        table = vr.table_rows(r.table.read_text(encoding="utf-8"))
        records = vr.read(r.ledger)
        records[a1] = vr.record(table[a1], "judge", r.stamp())
        vr.write(records, r.ledger)
        r.commit("judged the same")
        code, out = r.check()
        self.assertEqual(code, 0, out)
        records[a1] = vr.record(table[a1], "judge", {**r.stamp(), "source_blob": "f" * 40})
        vr.write(records, r.ledger)
        r.commit("a made-up source")
        code, out = r.check()
        self.assertEqual(code, 1)
        self.assertIn(f"{A1}: its record's source (src/a.cpp at ffffffffffff) is no version of that file", out)
        # and a record swapped for a `backfill` one
        records[a1] = vr.record(table[a1], "backfill", {"id": "b" * 12, "tool": records[a1]["tool"],
                                                        "at": "2026-12-14T09:00Z"})
        vr.write(records, r.ledger)
        r.commit("swapped for a backfill")
        code, out = r.check()
        self.assertEqual(code, 1)
        self.assertIn(f"{A1}: a `backfill` record in place of the merge base's record", out)

    def test_rows_taken_out_leave_records_over(self):
        r = self.repo
        self._backfill()
        r.table.write_text(HEADER + ROW2, encoding="utf-8")   # (--prune, permute.py: the ledger is not touched)
        r.commit("pruned")
        code, out = r.check()
        self.assertEqual(code, 0, out)
        self.assertIn("1 records left over", out)
        r.write({**entry(A3, f"a3:{'3' * 32}"), "run": r.stamp()})   # (the next writer drops the left-over record)
        self.assertNotIn(int(A1, 16), vr.read(r.ledger))

    def test_rejudge_drop_and_contradiction_drop_records(self):
        r = self.repo
        r.write({**entry(A3, f"a3:{'3' * 32}"), "run": r.stamp()})
        self.assertIn(int(A3, 16), vr.read(r.ledger))
        with contextlib.redirect_stdout(io.StringIO()):
            equiv_test.record([{**entry(A3, f"a3:{'3' * 32}"), "verdict": "contradiction"}], path=r.table)
        self.assertNotIn(int(A3, 16), vr.read(r.ledger))

    def test_no_ledger_when_nothing_is_recorded(self):
        r = self.repo
        with contextlib.redirect_stdout(io.StringIO()):
            equiv_test.record([{**entry(A1, f"a3:{'1' * 32}"), "verdict": "contradiction"}], path=r.table)
        self.assertFalse(r.ledger.exists())


class TestCompileAndName(unittest.TestCase):
    """#1256: a `judge` record names its compile (the object's hash and the function's digest in it), which must be
    the row's digest, and its source must name the function."""

    def setUp(self):
        self._tmp = tempfile.TemporaryDirectory()
        self.repo = Repo(Path(self._tmp.name))

    def tearDown(self):
        vr._RUN = None
        self._tmp.cleanup()

    def compiling_tool(self) -> None:
        """The stand-in tool becomes a version that records the compile (RECORDS_COMPILE), committed."""
        r = self.repo
        r.tool.write_text(f"# stand-in\nRULES = {equiv_test.RULES}  # today's\nRECORDS_COMPILE = True\n",
                          encoding="utf-8")
        r.commit("a tool that records the compile")
        vr._RUN = None

    def test_the_real_tool_records_the_compile(self):
        text = (Path(equiv_test.__file__)).read_bytes()
        self.assertRegex(text, vr.COMPILE_LINE)

    def test_compile_of_the_rows_digest_passes(self):
        self.compiling_tool()
        r = self.repo
        d = f"a3:{'3' * 32}"
        r.write({**entry(A3, d), "run": {**r.stamp(), "compile": vr.compile_id("f" * 64, d)}})
        r.commit("judged")
        code, out = r.check()
        self.assertEqual(code, 0, out)
        self.assertEqual(vr.read(r.ledger)[int(A3, 16)]["compile"], f"o1:{'f' * 32}@{d}")

    def test_no_compile_from_a_tool_that_records_one_fails(self):
        self.compiling_tool()
        r = self.repo
        r.write({**entry(A3, f"a3:{'3' * 32}"), "run": r.stamp()})
        r.commit("judged")
        code, out = r.check()
        self.assertEqual(code, 1)
        self.assertIn(f"{A3}: its record names no compile", out)

    def test_compile_of_another_digest_fails(self):
        self.compiling_tool()
        r = self.repo
        d = f"a3:{'3' * 32}"
        r.write({**entry(A3, d), "run": {**r.stamp(), "compile": vr.compile_id("f" * 64, d)}})
        records = vr.read(r.ledger)   # (the writer refuses such a stamp: the record is made by hand here)
        records[int(A3, 16)]["compile"] = vr.compile_id("f" * 64, f"a3:{'4' * 32}")
        vr.write(records, r.ledger)
        r.commit("judged on another build")
        code, out = r.check()
        self.assertEqual(code, 1)
        self.assertIn("not the row's", out)

    def test_a_malformed_compile_fails_the_form(self):
        rec = vr.record(dict(zip(vr.TABLE_FIELDS, [A1, "a3:x", "tested", "14", "d", "", ""])), "judge",
                        {"id": "c" * 12, "tool": "d" * 40, "at": "2026-12-14T07:00Z", "source": "src/a.cpp",
                         "source_blob": "e" * 40, "compile": "made up"})
        self.assertTrue(any("`compile` is not" in p for p in vr.form({int(A1, 16): rec})))

    def test_source_that_does_not_name_the_function_fails(self):
        r = self.repo
        (r.root / "src" / "b.cpp").write_text("int g() { return 1; }\n", encoding="utf-8")
        r.commit("an unrelated file")
        src = r.root / "src" / "b.cpp"
        stamp = vr.stamp("src/b.cpp", vr.git_blob(src.read_bytes(), "src/b.cpp", r.root), r.root)
        r.write({**entry(A3, f"a3:{'3' * 32}"), "file": "src/b.cpp", "run": stamp})
        r.commit("judged, naming an unrelated file")
        code, out = r.check()
        self.assertEqual(code, 1)
        self.assertIn(f"{A3}: its record's source (src/b.cpp", out)
        self.assertIn("does not name the function", out)

    def test_source_naming_the_function_by_its_name_passes(self):
        r = self.repo
        (r.root / "data" / "functions").mkdir()
        (r.root / "data" / "functions" / "main_00.csv").write_text(
            "address,size,name,name_source,subsystem,status\n"
            f"{A3},4,\"game::CThing<int>::~CThing\",rtti,game,M\n", encoding="utf-8")
        (r.root / "src" / "b.cpp").write_text("CThing::~CThing() {}\n", encoding="utf-8")
        r.commit("a named function")
        src = r.root / "src" / "b.cpp"
        stamp = vr.stamp("src/b.cpp", vr.git_blob(src.read_bytes(), "src/b.cpp", r.root), r.root)
        r.write({**entry(A3, f"a3:{'3' * 32}"), "file": "src/b.cpp", "run": stamp})
        r.commit("judged")
        code, out = r.check()
        self.assertEqual(code, 0, out)

    def test_a_ledger_of_the_older_header_is_the_same_records(self):
        # the base's ledger lacks `compile`; the head's, rewritten with today's header, holds the same records: no
        # record counts as new (same_record()), so nothing is checked again
        r = self.repo
        r.write({**entry(A3, f"a3:{'3' * 32}"), "run": r.stamp()})
        old = r.ledger.read_text(encoding="utf-8").splitlines()
        cut = [line.rsplit(",", 1)[0] for line in old]   # (the last column, compile, taken off)
        r.ledger.write_text("\n".join(cut) + "\n", encoding="utf-8")
        r.commit("judged, the ledger in the older header")
        git(r.root, "branch", "-f", "main", "HEAD")
        r.ledger.write_text("\n".join(old) + "\n", encoding="utf-8")
        r.commit("the same records, today's header")
        code, out = r.check()
        self.assertEqual(code, 0, out)

    def test_an_entry_edited_after_its_run_is_not_written(self):
        # beyond #1256: a --json entry whose stamp names another source, or a compile of another digest, was edited
        r = self.repo
        d = f"a3:{'3' * 32}"
        good = {**entry(A3, d), "run": {**r.stamp(), "compile": vr.compile_id("f" * 64, d)}}
        self.assertIsNone(equiv_test.stamp_mismatch(good))
        moved = {**good, "digest": f"a3:{'4' * 32}"}
        self.assertIn("compile is not of the entry's digest", equiv_test.stamp_mismatch(moved))
        other = {**good, "file": "src/b.cpp"}
        self.assertIn("names the source src/a.cpp", equiv_test.stamp_mismatch(other))
        with contextlib.redirect_stdout(io.StringIO()):
            self.assertEqual(equiv_test.record([moved], path=r.table), 1)
        self.assertNotIn(A3, r.table.read_text(encoding="utf-8"))

    def test_names_function(self):
        self.assertTrue(vr.names_function("void fn_7100000100() {}", 0x7100000100, None))
        self.assertFalse(vr.names_function("void fn_71000001000() {}", 0x7100000100, None))
        self.assertTrue(vr.names_function("void A::Run() {}", 0x7100000100, "ns::A<int>::Run"))
        self.assertFalse(vr.names_function("void A::Runner() {}", 0x7100000100, "ns::A::Run"))
        self.assertEqual(vr.unqualified("A::operator=="), "operator")
        self.assertEqual(vr.unqualified("ns::C<T<int>>::~C"), "C")
        self.assertEqual(vr.unqualified(""), "")


class TestStampTravels(unittest.TestCase):
    def test_stamp_survives_the_progress_file_and_resume(self):
        # the judging process's stamp goes into the .jsonl as the verdict is reached, and --resume takes it back
        with tempfile.TemporaryDirectory() as t:
            vr._RUN = None
            stamp = {"id": "c" * 12, "tool": "d" * 40, "at": "2026-12-14T07:00Z", "source": "src/a.cpp",
                     "source_blob": "e" * 40}
            p = Path(t) / "run.jsonl"
            equiv_test.append_verdict(p, {**entry(A1, "a3:x"), "run": stamp})
            got = equiv_test.read_resume([p])[int(A1, 16)]
            self.assertEqual(got["run"], stamp)
            row = dict(zip(vr.TABLE_FIELDS, [A1, "a3:x", "tested", "14", "d", "", ""]))
            r = vr.record(row, "judge", got["run"])
            self.assertEqual((r["mode"], r["run"], r["tool"], r["source_blob"]), ("judge", "c" * 12, "d" * 40, "e" * 40))


if __name__ == "__main__":
    unittest.main()
