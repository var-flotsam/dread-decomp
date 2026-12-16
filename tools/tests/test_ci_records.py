"""tools/ci_records.py: the runner's ledger of slow steps that already passed with the inputs they have now.

Made-up repositories and tables; no game data, no network. The workflow's own path lists are read from the real
.github/workflows/check-local.yml, so the tests fail when a list this tool keys on is renamed or split.
"""

import datetime
import io
import os
import shutil
import subprocess
import tempfile
import unittest
from contextlib import redirect_stdout
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401
import ci_records
import equiv_audit

ROOT = Path(__file__).resolve().parents[2]
WF = ".github/workflows/check-local.yml"
WF_TEXT = (ROOT / WF).read_text(encoding="utf-8")
HEADER = "address,digest,verdict,rules,detail,proof,crosscheck\n"


def table(*rows: tuple[int, str, str]) -> str:
    return HEADER + "".join(f"{a:#x},{d},{v},14,detail,,\n" for a, d, v in rows)


class Repo:
    """A throwaway git repository whose HEAD the tool reads as the commit under test."""

    def __init__(self, path: Path, init: bool = True):
        self.path = path
        if init:
            path.mkdir(parents=True)
            self.git("init", "-q")

    def git(self, *args: str) -> str:
        env = {**os.environ, "GIT_TERMINAL_PROMPT": "0"}
        return subprocess.run(["git", "-c", "user.name=t", "-c", "user.email=t@example.com", "-c",
                               "core.autocrlf=false", *args], cwd=self.path, check=True, capture_output=True,
                              text=True, encoding="utf-8", stdin=subprocess.DEVNULL, env=env,
                              timeout=60).stdout.strip()

    def commit(self, files: dict[str, str | None], message: str = "c") -> str:
        for name, body in files.items():
            p = self.path / name
            if body is None:
                p.unlink()
                continue
            p.parent.mkdir(parents=True, exist_ok=True)
            p.write_text(body, encoding="utf-8", newline="\n")
        self.git("add", "-A")
        self.git("commit", "-qm", message)
        return self.git("rev-parse", "HEAD")


BASE = {WF: WF_TEXT, "tools/ci_records.py": "# records\n", "tools/abi_facts.py": "# abi\n",
        "tools/gen_functions_csv.py": "# gen\n", "tools/equiv_test.py": "# test\n", "tools/check.py": "# check\n",
        "tools/dread/symbolic.py": "# proof\n", "tools/journal_sync.py": "# journal\n",
        "data/unflippable_branches.csv": "address\n", "data/names.csv": "address,name\n",
        "data/functions/main_00.csv": "address\n", "src/a.cpp": "int a;\n", "include/a.h": "int a;\n",
        "src/t.cpp": "int t;\n",
        "docs/a.md": "a\n", "data/equivalence.csv": table((0x10, "a3:one", "proved"), (0x20, "a3:two", "tested"))}


_TEMPLATE: list = []   # (a TemporaryDirectory holding the base repository, made once and copied for each test)


def tearDownModule():
    for t in _TEMPLATE:
        t.cleanup()


def base_repo() -> Path:
    """The repository at BASE, made once per module (on Windows each git process costs about a tenth of a second)."""
    if not _TEMPLATE:
        _TEMPLATE.append(tempfile.TemporaryDirectory())
        Repo(Path(_TEMPLATE[0].name) / "repo").commit(BASE)
    return Path(_TEMPLATE[0].name) / "repo"


class Case(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        t = Path(self.tmp.name)
        shutil.copytree(base_repo(), t / "repo")
        self.repo = Repo(t / "repo", init=False)
        self.ledger = t / "runner" / "passed.tsv"
        self.env = mock.patch.dict(os.environ, {"DREAD_CI_RECORDS": str(self.ledger),
                                                "GITHUB_EVENT_NAME": "pull_request"})
        self.env.start()

    def tearDown(self):
        self.env.stop()
        self.tmp.cleanup()

    def record(self, kind: str) -> None:
        ci_records.append(self.ledger, [(ci_records.step_key(kind, self.repo.path), kind, "")])

    def have(self, kind: str, event: str | None = None) -> bool:
        return ci_records.have(kind, self.repo.path, event)[0]

    def table(self) -> dict[int, dict]:
        return equiv_audit.read_table(self.repo.path / "data" / "equivalence.csv")

    def record_rows(self, *addresses: int, source: str = "src/t.cpp") -> None:
        """Record the rows as `run --agreed-out` and `record verdict` would: each judged from `source`."""
        agreed = Path(self.tmp.name) / "agreed.txt"
        agreed.write_text("".join(f"{a:#x} {source}\n" for a in addresses), encoding="utf-8")
        ci_records.record_verdicts(self.repo.path / "data" / "equivalence.csv", agreed, self.repo.path)

    def known(self, *addresses: int) -> set[int]:
        return ci_records.known_rows(self.table(), addresses, ci_records.read(self.ledger), self.repo.path)


class Steps(Case):
    def test_no_record_means_the_step_runs(self):
        self.assertFalse(self.have("abi"))

    def test_only_the_result_used_step_keeps_records(self):
        # (the function list's regeneration runs on the nightly and manual runs only: friction audit A39)
        self.assertEqual(sorted(ci_records.STEPS), ["abi"])

    def test_a_recorded_step_is_skipped_while_its_inputs_stay(self):
        self.record("abi")
        self.assertTrue(self.have("abi"))
        # main moved in files the step does not read: a source, a status, a document, another tool
        self.repo.commit({"src/a.cpp": "int b;\n", "data/functions/main_00.csv": "address\n0x1\n",
                          "docs/a.md": "b\n", "tools/journal_sync.py": "# other\n",
                          "tools/gen_functions_csv.py": "# gen 2\n"})
        self.assertTrue(self.have("abi"))

    def test_a_changed_input_runs_the_step_again(self):
        self.record("abi")
        self.repo.commit({"tools/abi_facts.py": "# abi 2\n"})
        self.assertFalse(self.have("abi"))

    def test_a_reverted_input_finds_its_record_again(self):
        self.record("abi")
        self.repo.commit({"tools/abi_facts.py": "# abi 2\n"})
        self.assertFalse(self.have("abi"))
        self.repo.commit({"tools/abi_facts.py": "# abi\n"})
        self.assertTrue(self.have("abi"))

    def test_a_changed_copy_of_this_tool_or_of_the_workflow_reads_no_older_record(self):
        self.record("abi")
        self.repo.commit({"tools/ci_records.py": "# records 2\n"})
        self.assertFalse(self.have("abi"))
        self.repo.commit({"tools/ci_records.py": "# records\n", WF: WF_TEXT + "# a comment\n"})
        self.assertFalse(self.have("abi"))

    def test_nightly_and_manual_runs_never_skip(self):
        self.record("abi")
        for event in ("schedule", "workflow_dispatch", "", "merge_group"):
            self.assertFalse(self.have("abi", event), event)
        self.assertTrue(self.have("abi", "push"))
        with mock.patch.dict(os.environ):
            del os.environ["GITHUB_EVENT_NAME"]
            self.assertFalse(self.have("abi"))

    def test_an_old_record_does_not_count(self):
        k = ci_records.step_key("abi", self.repo.path)
        old = ci_records.now() - datetime.timedelta(days=ci_records.MAX_AGE_DAYS, minutes=1)
        ci_records.append(self.ledger, [(k, "abi", "")], at=old)
        self.assertFalse(self.have("abi"))
        ci_records.append(self.ledger, [(k, "abi", "")], at=ci_records.now() - datetime.timedelta(days=1))
        self.assertTrue(self.have("abi"))

    def test_a_damaged_ledger_is_an_empty_one(self):
        self.record("abi")
        good = self.ledger.read_text(encoding="utf-8")
        self.ledger.write_bytes(b"\xff\xfe garbage\n" + good.encode()[:40])   # a cut line
        self.assertFalse(self.have("abi"))
        self.ledger.write_bytes(b"not\ta\trecord\n\n" + good.encode() + b"half a li")
        self.assertTrue(self.have("abi"))

    def test_the_ledger_is_trimmed_to_its_newest_lines(self):
        with mock.patch.object(ci_records, "KEEP", 5):
            for i in range(12):
                ci_records.append(self.ledger, [(f"{i:064x}", "abi", "")])
            lines = self.ledger.read_text(encoding="utf-8").splitlines()
        self.assertLessEqual(len(lines), 10)
        self.assertTrue(lines[-1].startswith(f"{11:064x}"))
        self.assertIn(f"{11:064x}", ci_records.read(self.ledger))


# (a commit and two git processes a key, about a tenth of a second each on Windows: the hosted Windows job's 15
# minutes, #1260. The keys are the same on every system; the Linux tool tests of the compile job run this.)
HOSTED_WINDOWS = os.name == "nt" and os.environ.get("GITHUB_ACTIONS") == "true"


@unittest.skipIf(HOSTED_WINDOWS, "many git processes: the Linux tool tests run it (hosted Windows: 15 minutes)")
class Verdicts(Case):
    def test_a_recorded_row_is_known_until_the_row_changes(self):
        self.assertEqual(self.known(0x10, 0x20), set())
        self.record_rows(0x10)
        self.assertEqual(self.known(0x10, 0x20), {0x10})
        for changed in (table((0x10, "a3:other", "proved"), (0x20, "a3:two", "tested")),     # the code
                        table((0x10, "a3:one", "tested"), (0x20, "a3:two", "tested")),       # the verdict
                        table((0x10, "a3:one", "proved"), (0x20, "a3:two", "tested")).replace("14,detail", "13,detail", 1),
                        table((0x10, "a3:one", "proved"), (0x20, "a3:two", "tested")).replace("detail,,", "detail,walk,", 1)):
            self.repo.commit({"data/equivalence.csv": changed})
            self.assertEqual(self.known(0x10), set(), changed)
        self.repo.commit({"data/equivalence.csv": BASE["data/equivalence.csv"]})
        self.assertEqual(self.known(0x10), {0x10})

    def test_another_row_changing_leaves_the_record(self):
        self.record_rows(0x10)
        self.repo.commit({"data/equivalence.csv": table((0x10, "a3:one", "proved"), (0x20, "a3:new", "tested"),
                                                        (0x30, "a3:three", "behaves"))})
        self.assertEqual(self.known(0x10, 0x20, 0x30), {0x10})

    def test_sources_and_other_tables_are_not_proof_tools(self):
        self.record_rows(0x10, 0x20)
        self.repo.commit({"src/a.cpp": "int b;\n", "include/a.h": "int b;\n", "docs/a.md": "b\n",
                          "data/names.csv": "address,name\n0x1,x\n", "data/functions/main_00.csv": "address\n0x1\n",
                          "tools/journal_sync.py": "# other\n"})
        self.assertEqual(self.known(0x10, 0x20), {0x10, 0x20})

    def test_a_tested_or_behaves_row_is_judged_again_when_its_source_changes(self):
        # (the mutation gate mutates the source text: a source-only change, the same code, must run it again)
        self.repo.commit({"data/equivalence.csv": table((0x10, "a3:one", "proved"), (0x20, "a3:two", "tested"),
                                                        (0x30, "a3:three", "behaves"))})
        self.record_rows(0x10, 0x20, 0x30)
        self.assertEqual(self.known(0x10, 0x20, 0x30), {0x10, 0x20, 0x30})
        self.repo.commit({"src/a.cpp": "int b;\n"})                          # another source
        self.assertEqual(self.known(0x10, 0x20, 0x30), {0x10, 0x20, 0x30})
        self.repo.commit({"src/t.cpp": "int t; // a comment\n"})             # their own source
        self.assertEqual(self.known(0x10, 0x20, 0x30), {0x10})
        self.record_rows(0x20, 0x30)                                         # judged again on the new text
        self.assertEqual(self.known(0x10, 0x20, 0x30), {0x10, 0x20, 0x30})
        self.repo.commit({"src/t.cpp": None})                                # the source is gone
        self.assertEqual(self.known(0x20, 0x30), set())

    def test_a_tested_row_with_no_source_named_is_never_recorded(self):
        agreed = Path(self.tmp.name) / "agreed.txt"
        agreed.write_text("0x10\n0x20\n0x20 src/missing.cpp\n", encoding="utf-8")
        line = ci_records.record_verdicts(self.repo.path / "data" / "equivalence.csv", agreed, self.repo.path)
        self.assertIn("1 rows recorded", line)
        self.assertIn("1 tested or behaves rows with no tracked source", line)
        self.assertEqual(self.known(0x10, 0x20), {0x10})

    def test_a_changed_proof_tool_judges_every_row_again(self):
        # (tools/equiv_test.py: SampleAcrossPushes; this file and the workflow: Steps, a changed copy)
        for path, body in (("tools/dread/symbolic.py", "# proof 2\n"),          # EQUIV_TOOLS
                           ("data/unflippable_branches.csv", "address\n0x1\n"),   # EQUIV_TOOLS' data
                           ("tools/check.py", "# check 2\n")):                    # DECOMP_PATHS, under tools/
            self.record_rows(0x10)
            self.assertEqual(self.known(0x10), {0x10}, path)
            self.repo.commit({path: body})
            self.assertEqual(self.known(0x10), set(), path)

    def test_a_row_not_in_the_table_has_no_key(self):
        self.assertEqual(ci_records.verdict_keys(self.table(), [0x10, 0x999], self.repo.path).keys(), {0x10})

    def test_a_step_record_is_never_a_verdict_record(self):
        k = ci_records.verdict_keys(self.table(), [0x10], self.repo.path)[0x10]
        ci_records.append(self.ledger, [(k, "abi", "")])
        (self.repo.path / "rows.txt").write_text("0x10\n", encoding="ascii")
        ci_records.judged(self.repo.path / "data" / "equivalence.csv", [self.repo.path / "rows.txt"], self.repo.path)
        self.assertEqual((self.repo.path / "rows.txt").read_text(encoding="ascii"), "0x10\n")


class Lists(Case):
    """`judged`: the three lists of the verdicts step, as the workflow's PowerShell writes them."""

    def lists(self, rows: str, formats: str = "", sample: str = "") -> list[Path]:
        out = []
        for name, body in (("changed.txt", rows), ("formats.txt", formats), ("sample.txt", sample)):
            p = Path(self.tmp.name) / name
            p.write_bytes(body.replace("\n", "\r\n").encode("ascii"))   # Set-Content's line ends
            out.append(p)
        return out

    def judged(self, files: list[Path]) -> str:
        sample = files[2] if len(files) > 2 else None
        self.recorded = Path(self.tmp.name) / "sample_recorded.txt"
        return ci_records.judged(self.repo.path / "data" / "equivalence.csv", files[:2], self.repo.path, sample,
                                 self.recorded)

    def test_recorded_rows_leave_the_changed_lists_and_are_listed_from_the_sample(self):
        self.repo.commit({"data/equivalence.csv": table((0x10, "a3:one", "proved"), (0x20, "a3:two", "tested"),
                                                        (0x30, "a3:three", "behaves"), (0x40, "a3:four", "proved"))})
        self.record_rows(0x10, 0x30, 0x40)
        files = self.lists("0x10\n0x20\n", "0x30 a2:old\n", "0x40\n0x20\n")
        line = self.judged(files)
        self.assertIn("3 of 4 listed rows", line)
        # the sample's order stays whole: its recorded rows keep their place (pr-rows --recorded)
        self.assertEqual([f.read_text(encoding="ascii").split() for f in files], [["0x20"], [], ["0x40", "0x20"]])
        self.assertEqual(self.recorded.read_text(encoding="ascii").split(), ["0x40"])
        # what is left is what tools/equiv_audit.py pr-rows reads
        self.assertEqual(equiv_audit.read_addresses([f"@{files[0]}"]), {0x20})

    def test_an_earlier_runs_sample_list_is_emptied(self):
        stale = Path(self.tmp.name) / "sample_recorded.txt"
        stale.write_text("0x10\n", encoding="ascii")
        self.judged(self.lists("", "", "0x10\n"))
        self.assertEqual(self.recorded.read_text(encoding="ascii"), "")

    def test_nothing_recorded_leaves_the_lists_byte_for_byte(self):
        files = self.lists("0x10\n0x20\n", "0x10 a2:old\n")
        before = [f.read_bytes() for f in files]
        self.judged(files)
        self.assertEqual([f.read_bytes() for f in files], before)

    def test_empty_and_missing_lists(self):
        files = self.lists("", "", "")
        files[2].unlink()
        self.assertIn("no row listed", self.judged(files + [None]))

    def test_the_recorded_rows_leave_the_changed_list(self):
        rows = [(0x100 + 16 * i, f"a3:{i}", "proved") for i in range(30)]
        self.repo.commit({"data/equivalence.csv": table(*rows)})
        self.record_rows(*[a for a, _, _ in rows[:20]])
        files = self.lists("".join(f"{a:#x}\n" for a, _, _ in rows))
        self.judged(files)
        left = equiv_audit.read_addresses([f"@{files[0]}"])
        self.assertEqual(left, {a for a, _, _ in rows[20:]})

    def test_the_row_hash_reads_every_column_of_the_table_and_keeps_its_format(self):
        import equiv_test
        self.assertEqual(list(ci_records.ROW_FIELDS), equiv_test.FIELDS)
        row = {"address": "0x10", "digest": "a3:x", "verdict": "proved", "rules": "14", "detail": "d",
               "proof": "walk", "crosscheck": "pass"}
        got = ci_records.row_hash(row)
        self.assertRegex(got, r"^r1:[0-9a-f]{32}$")
        for field in ci_records.ROW_FIELDS:   # (a row changed in any column is another row)
            self.assertNotEqual(ci_records.row_hash({**row, field: row[field] + "!"}), got, field)
        self.assertEqual(ci_records.row_hash({**row, "proof": None}), ci_records.row_hash({**row, "proof": ""}))

    def test_record_verdict_writes_one_record_a_row(self):
        agreed = Path(self.tmp.name) / "agreed.txt"
        equiv_audit.write_addresses(agreed, [0x10, 0x999])     # 0x999 has no row: nothing to vouch for
        line = ci_records.record_verdicts(self.repo.path / "data" / "equivalence.csv", agreed, self.repo.path)
        self.assertIn("1 rows recorded", line)
        self.assertEqual(self.known(0x10, 0x20), {0x10})
        self.assertIn("nothing recorded",
                      ci_records.record_verdicts(self.repo.path / "data" / "equivalence.csv",
                                                 Path(self.tmp.name) / "none.txt", self.repo.path))


class SampleAcrossPushes(Case):
    """A tools pull request pushed several times: the sample is drawn again on every run, and rows a run already
    judged under the same proof tools must never leave it short (pr-rows refuses fewer rows than --sample-size)."""

    ORDER = [0x100 + 16 * i for i in range(16)]   # the sample's order: 4 sampled rows and 12 spares

    def setUp(self):
        super().setUp()
        self.repo.commit({"data/equivalence.csv": table(*[(a, f"a3:{a:x}", "proved") for a in self.ORDER])})
        self.dir = Path(self.tmp.name)
        day = equiv_audit.today()
        # main's nightly judged every spare near the limit, so pr-rows passes each of them over
        (self.dir / "times.csv").write_text(
            "address,seconds,outcome,day,ref,event\n"
            + "".join(f"{a:#x},230,agrees,{day},refs/heads/main,schedule\n" for a in self.ORDER[4:]), encoding="utf-8")
        p = mock.patch.dict(os.environ, {"GITHUB_ACTIONS": "true", "GITHUB_REF": "refs/pull/7/merge"})
        p.start()
        self.addCleanup(p.stop)

    def check(self, recorded: bool = True) -> tuple[int, list[str], str]:
        """One run of the verdicts step: judged, pr-rows, and the rows it judged recorded as reproduced."""
        d = self.dir
        (d / "changed.txt").write_text("", encoding="ascii")
        (d / "sample.txt").write_text("".join(f"{a:#x}\n" for a in self.ORDER), encoding="ascii")
        eq = self.repo.path / "data" / "equivalence.csv"
        if recorded:
            ci_records.judged(eq, [d / "changed.txt"], self.repo.path, d / "sample.txt", d / "sample_recorded.txt")
        else:   # (the old rule: recorded rows taken out of the sample's order itself)
            ci_records.filter_file(d / "sample.txt", ci_records.known_rows(
                self.table(), self.ORDER, ci_records.read(self.ledger), self.repo.path))
        argv = ["equiv_audit.py", "pr-rows", "--version", "2.1.0", "--table", str(eq), "--rows", str(d / "changed.txt"),
                "--sample", str(d / "sample.txt"), "--out", str(d / "rows.txt"), "--sampled-out",
                str(d / "sampled.txt"), "--times", str(d / "times.csv"), "--limit", "240"]
        if recorded:
            argv += ["--recorded", str(d / "sample_recorded.txt")]
        out = io.StringIO()
        with mock.patch("sys.argv", argv), redirect_stdout(out):
            rc = equiv_audit.main()
        if rc:
            return rc, [], out.getvalue()
        rows = (d / "rows.txt").read_text(encoding="utf-8").split()
        (d / "agreed.txt").write_text("".join(f"{a}\n" for a in rows), encoding="ascii")
        ci_records.record_verdicts(eq, d / "agreed.txt", self.repo.path)
        return rc, rows, out.getvalue()

    def test_recorded_rows_never_starve_the_sample(self):
        first = [f"{a:#x}" for a in self.ORDER[:4]]
        self.repo.commit({"tools/equiv_test.py": "# test 2\n"})          # push 1: the proof tool changes
        rc, rows, _ = self.check()
        self.assertEqual((rc, rows), (0, first))
        self.repo.commit({"docs/a.md": "review\n"})                      # push 2: a review fix in the docs
        rc, rows, text = self.check()
        self.assertEqual((rc, rows), (0, []))                            # the same 4 rows, judged already
        self.assertIn("4 of the 4 sampled rows were judged already", text)
        self.repo.commit({"docs/a.md": "review 2\n"})                    # push 3
        self.assertEqual(self.check()[:2], (0, []))
        self.repo.commit({"tools/equiv_test.py": "# test 3\n"})          # push 4: the tool again: judged again
        self.assertEqual(self.check()[:2], (0, first))

    def test_the_old_rule_starved_it(self):
        # (taking recorded rows out of the order leaves only spares near the limit: pr-rows refuses)
        self.repo.commit({"tools/equiv_test.py": "# test 2\n"})
        self.assertEqual(self.check()[0], 0)
        self.repo.commit({"docs/a.md": "review\n"})
        rc, _, text = self.check(recorded=False)
        self.assertEqual(rc, 1)
        self.assertIn("only 0 sampled rows left of the 4 asked for", text)


class CommandLine(Case):
    """The exit statuses the workflow's PowerShell reads: only `have` with a record may be 0-as-skip."""

    def run_main(self, *argv: str) -> tuple[int, str]:
        out = io.StringIO()
        with mock.patch.object(ci_records, "ROOT", self.repo.path), redirect_stdout(out):
            rc = ci_records.main(list(argv))
        return rc, out.getvalue()

    def test_have_and_record(self):
        self.assertEqual(self.run_main("have", "abi")[0], 1)
        rc, text = self.run_main("record", "abi")
        self.assertEqual(rc, 0)
        self.assertIn("recorded as passed", text)
        rc, text = self.run_main("have", "abi")
        self.assertEqual(rc, 0)
        self.assertIn("skipped", text)
        self.assertIn("abi", self.run_main("list")[1])

    def test_an_error_in_have_runs_the_step(self):
        with mock.patch.object(ci_records, "step_key", side_effect=RuntimeError("git is missing")):
            rc, text = self.run_main("have", "abi")
        self.assertEqual(rc, 1)
        self.assertIn("the step runs", text)

    def test_a_usage_error_is_never_a_skip(self):
        with mock.patch("sys.stderr", io.StringIO()):
            self.assertEqual(self.run_main("have", "verdict")[0], 2)
            self.assertEqual(self.run_main("have")[0], 2)

    def test_record_and_judged_never_fail_the_step(self):
        with mock.patch.object(ci_records, "step_key", side_effect=RuntimeError("no")):
            self.assertEqual(self.run_main("record", "abi")[0], 0)
        with mock.patch.object(ci_records, "proof_hash", side_effect=RuntimeError("no")):
            rows = Path(self.tmp.name) / "rows.txt"
            rows.write_text("0x10\n", encoding="ascii")
            rc, text = self.run_main("judged", "--rows", str(rows), "--table",
                                     str(self.repo.path / "data" / "equivalence.csv"))
            self.assertEqual(rc, 0)
            self.assertIn("nothing changed", text)
            self.assertEqual(rows.read_text(encoding="ascii"), "0x10\n")
        self.assertEqual(self.run_main("record", "verdict")[0], 0)

    def test_a_ledger_that_cannot_be_written_costs_a_run_only(self):
        blocker = Path(self.tmp.name) / "file"
        blocker.write_text("x", encoding="ascii")
        with mock.patch.dict(os.environ, {"DREAD_CI_RECORDS": str(blocker / "under-a-file" / "passed.tsv")}):
            self.assertEqual(self.run_main("record", "abi")[0], 0)
            self.assertEqual(self.run_main("have", "abi")[0], 1)


class Workflow(unittest.TestCase):
    """The workflow calls the tool the way the tool is written to be called."""

    def test_the_real_workflow_has_the_lists_the_keys_read(self):
        for k in ("DECOMP_PATHS", "EQUIV_TOOLS", *ci_records.STEPS.values()):
            self.assertTrue(equiv_audit.workflow_pattern(WF_TEXT, k), k)

    def test_this_tool_starts_the_check_when_it_changes(self):
        import re
        self.assertTrue(re.search(equiv_audit.workflow_pattern(WF_TEXT, "DECOMP_PATHS"), ci_records.SELF))

    def test_every_recording_step_asks_first_and_records_only_after_a_pass(self):
        for kind in ci_records.STEPS:
            self.assertEqual(WF_TEXT.count(f"tools/ci_records.py have {kind}"), 1, kind)
            self.assertEqual(WF_TEXT.count(f"if ($rc -eq 0) {{ & $py tools/ci_records.py record {kind} }}"), 1, kind)

    def test_the_verdicts_step_filters_before_pr_rows_and_records_what_run_reproduced(self):
        filt = WF_TEXT.index("tools/ci_records.py judged --rows")
        pick = WF_TEXT.index("tools/equiv_audit.py pr-rows --version")
        run = WF_TEXT.index("tools/equiv_audit.py run --version 2.1.0 --only '@build\\equiv-ci\\rows.txt'")
        rec = WF_TEXT.index("tools/ci_records.py record verdict --rows 'build\\equiv-ci\\agreed.txt'")
        self.assertLess(filt, pick)
        self.assertLess(pick, run)
        self.assertLess(run, rec)
        self.assertIn("--agreed-out 'build\\equiv-ci\\agreed.txt'", WF_TEXT[run:rec])
        # the persistent runner: an earlier run's list is removed before this run reads or writes it (#1216)
        self.assertIn("'rows.txt', 'sampled.txt', 'agreed.txt', 'sample_recorded.txt')", WF_TEXT)
        # the sample's recorded rows reach pr-rows, which keeps them in the sample unjudged
        self.assertIn("--sample-recorded 'build\\equiv-ci\\sample_recorded.txt'", WF_TEXT[filt:pick])
        self.assertIn("--recorded 'build\\equiv-ci\\sample_recorded.txt'", WF_TEXT[pick:run])


if __name__ == "__main__":
    unittest.main()
