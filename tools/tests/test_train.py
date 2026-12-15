"""tools/train.py: several pull requests landed with one run of the checks, and tools/journal_sync.py reading a
train's members back.

Real git in throwaway repositories (a bare `origin` with refs/pull/<n>/head as GitHub keeps them, and a clone); gh
is a stand-in that answers from a table, so nothing here reaches the network. What only GitHub can show (that it
marks a member merged when its head reaches main) is not tested here: `train.py status` reports it after a real
train.
"""

import contextlib
import io
import json
import os
import shlex
import shutil
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401
import journal_sync
import merge_ready
import train

ROOT = Path(__file__).resolve().parents[2]
WF = ".github/workflows/check-local.yml"
INDEX = "data/equivalence.csv"   # a keyed table (tools/table_merge.py)
OWNER = merge_ready.REPOSITORY[0]


def run(name, c="SUCCESS", st="COMPLETED"):
    return {"__typename": "CheckRun", "name": name, "status": st, "conclusion": c,
            "startedAt": "2026-12-14T10:00:00Z", "completedAt": "2026-12-14T10:05:00Z"}


def pr(number=1, sha="a" * 40, branch="claude/a", **over):
    out = {"number": number, "title": f"Title {number}", "state": "OPEN", "isDraft": False,
           "mergeStateStatus": "BEHIND", "headRefOid": sha, "headRefName": branch, "baseRefName": "main",
           "isCrossRepository": False, "headRepositoryOwner": {"login": OWNER},
           "headRepository": {"name": merge_ready.REPOSITORY[1]},
           "statusCheckRollup": [run("policy"), run("compile"), run("check")]}
    out.update(over)
    return out


class Boardable(unittest.TestCase):
    def test_green_and_behind_main_boards(self):
        self.assertEqual(train.boardable(pr(), 0), (True, ""))
        self.assertTrue(train.boardable(pr(mergeStateStatus="CLEAN"), 0)[0])
        self.assertTrue(train.boardable(pr(mergeStateStatus="BLOCKED"), 0)[0])   # (behind main reads so too)

    def test_a_skipped_compile_or_check_boards_but_never_a_skipped_policy(self):
        for name, ok in (("compile", True), ("check", True), ("policy", False)):
            rollup = [run(n, "SKIPPED" if n == name else "SUCCESS") for n in ("policy", "compile", "check")]
            self.assertEqual(train.boardable(pr(statusCheckRollup=rollup), 0)[0], ok, name)

    def test_policy_green_boards_whatever_compile_and_check_have_not_done_yet(self):
        # (friction audit A05: the train's own compile and check run on the whole tree)
        for rollup in ([run("policy")],
                       [run("policy"), run("compile", "", "IN_PROGRESS"), run("check", "", "QUEUED")],
                       [run("policy"), run("compile"), run("check", "", "IN_PROGRESS")]):
            self.assertEqual(train.boardable(pr(statusCheckRollup=rollup), 0), (True, ""), rollup)

    def test_what_stays_behind(self):
        cases = {
            "closed": pr(state="CLOSED"),
            "merged": pr(state="MERGED"),
            "draft": pr(isDraft=True),
            "is a draft": pr(isDraft=None),
            "not a claude/* branch": pr(headRefName="feature/x"),
            "a fork's branch": pr(isCrossRepository=True),
            "not main": pr(baseRefName="claude/base"),
            "a train itself": pr(headRefName="claude/train-20261214-1"),
            "conflicts with main": pr(mergeStateStatus="DIRTY"),
            "check finished FAILURE": pr(statusCheckRollup=[run("policy"), run("compile"), run("check", "FAILURE")]),
            "compile finished CANCELLED": pr(statusCheckRollup=[run("policy"), run("compile", "CANCELLED"), run("check")]),
            "policy has not finished": pr(statusCheckRollup=[run("policy", "", "IN_PROGRESS"), run("compile"), run("check")]),
            "no run of policy": pr(statusCheckRollup=[run("compile"), run("check")]),
            "policy finished FAILURE": pr(statusCheckRollup=[run("policy", "FAILURE")]),
            "cannot be read": pr(statusCheckRollup="nothing"),
            "not a commit id": pr(sha="abc"),
        }
        for why, case in cases.items():
            ok, got = train.boardable(case, 0)
            self.assertFalse(ok, why)
            self.assertIn(why, got)
        self.assertIn(f"merge_main.py update 1 --expect {'a' * 40}", train.boardable(pr(mergeStateStatus="DIRTY"), 0)[1])
        self.assertFalse(train.boardable(None, 0)[0])
        self.assertFalse(train.boardable([], 0)[0])

    def test_a_rerun_that_failed_after_a_pass_stays_behind(self):
        late = dict(run("check", "FAILURE"), startedAt="2026-12-14T11:00:00Z")
        self.assertFalse(train.boardable(pr(statusCheckRollup=[run("policy"), run("compile"), run("check"), late]), 0)[0])

    def test_review_threads(self):
        self.assertIn("2 unresolved review threads", train.boardable(pr(), 2)[1])
        self.assertIn("1 unresolved review thread", train.boardable(pr(), 1)[1])
        self.assertIn("could not be read", train.boardable(pr(), None)[1])

    def test_unresolved_threads_reads_the_answer_or_gives_none(self):
        def answer(nodes):
            return json.dumps({"data": {"repository": {"pullRequest": {"reviewThreads": {"nodes": nodes}}}}})
        with mock.patch.object(train, "gh", lambda *a: answer([{"isResolved": True}, {"isResolved": False}])):
            self.assertEqual(train.unresolved_threads(7), 1)
        with mock.patch.object(train, "gh", lambda *a: answer([])):
            self.assertEqual(train.unresolved_threads(7), 0)
        for bad in (answer([{"isResolved": True}] * 100), "{}", "not json", json.dumps({"data": None})):
            with mock.patch.object(train, "gh", lambda *a, bad=bad: bad):
                self.assertIsNone(train.unresolved_threads(7), bad[:20])
        with mock.patch.object(train, "gh", side_effect=train.Stop("no")):
            self.assertIsNone(train.unresolved_threads(7))


GIT_TIMEOUT = 60   # seconds: a git process that waits on anything fails the test instead of the job's time limit
# The end-to-end classes start hundreds of git processes, about a tenth of a second each on Windows, which pushed
# the hosted Windows job past its 15 minutes (#1260). They run in the Linux tool tests of the compile job and on
# every machine outside GitHub Actions; on the hosted Windows runner `Build` stays, which covers the clone, the
# line ends (core.autocrlf=true there) and the table driver.
HOSTED_WINDOWS = os.name == "nt" and os.environ.get("GITHUB_ACTIONS") == "true"
SLOW = "hundreds of git processes: the Linux tool tests run it (hosted Windows: build.yml's 15 minutes)"


def quiet(cmd: list[str]) -> None:
    subprocess.run(cmd, check=True, capture_output=True, stdin=subprocess.DEVNULL, env=train.no_prompt(),
                   timeout=GIT_TIMEOUT)


def tearDownModule():
    if Repos._template is not None:
        Repos._template.cleanup()


class Git:
    def __init__(self, path: Path):
        self.path = path

    def __call__(self, *args: str) -> str:
        return subprocess.run(["git", "-c", "user.name=t", "-c", "user.email=t@example.com", "-c",
                               "core.autocrlf=false", *args], cwd=self.path, check=True, capture_output=True,
                              text=True, encoding="utf-8", stdin=subprocess.DEVNULL, env=train.no_prompt(),
                              timeout=GIT_TIMEOUT).stdout.strip()

    def write(self, files: dict[str, str]) -> None:
        for name, body in files.items():
            p = self.path / name
            p.parent.mkdir(parents=True, exist_ok=True)
            p.write_text(body, encoding="utf-8", newline="\n")

    def commit(self, files: dict[str, str], message: str = "c") -> str:
        self.write(files)
        self("add", "-A")
        self("commit", "-qm", message)
        return self("rev-parse", "HEAD")


BASE = {WF: (ROOT / WF).read_text(encoding="utf-8"), "tools/table_merge.py": (ROOT / "tools/table_merge.py").read_text(encoding="utf-8"),
        ".gitattributes": f"{INDEX} merge=table\n", INDEX: "address,file\n0x10,ten\n0x30,thirty\n",
        "src/shared.cpp": "int shared = 0;\n", "tools/equiv_test.py": "# test\n", "docs/JOURNAL.md": "# Journal\n"}


class Repos(unittest.TestCase):
    """origin (bare), `seed` (where the branches are made) and `clone` (the merging session's checkout)."""

    # (the three repositories are made once per module and copied for each test: on Windows every git process
    # costs about a tenth of a second, and making them took a dozen)
    _template: tempfile.TemporaryDirectory | None = None
    _main0 = ""

    @classmethod
    def template(cls) -> Path:
        if Repos._template is None:
            Repos._template = tempfile.TemporaryDirectory()
            t = Path(Repos._template.name)
            origin = t / "origin.git"
            quiet(["git", "init", "-q", "--bare", "-b", "main", str(origin)])
            seed = Git(t / "seed")
            quiet(["git", "init", "-q", "-b", "main", str(seed.path)])
            seed("config", "core.autocrlf", "false")
            seed("remote", "add", "origin", str(origin))
            Repos._main0 = seed.commit(BASE, "base")
            seed("push", "-q", "origin", "main")
            # (`-c` on clone writes core.autocrlf=false into the clone's own config, so train.py's git, which passes
            # no -c, and the scratch worktree it adds read it too: a machine with core.autocrlf=true globally would
            # otherwise check the fixture out with CRLF line ends and see every file as changed)
            quiet(["git", "clone", "-q", "-c", "core.autocrlf=false", str(origin), str(t / "clone")])
            clone = Git(t / "clone")
            for k, v in (("user.name", "merger"), ("user.email", "merger@example.com"),
                         ("merge.table.driver", f"{shlex.quote(sys.executable)} tools/table_merge.py %O %A %B %P")):
                clone("config", k, v)
            clone("checkout", "-q", "-b", "claude/session")
        return Path(Repos._template.name)

    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        t = Path(self.tmp.name) / "r"
        shutil.copytree(self.template(), t)
        self.origin = t / "origin.git"
        self.seed = Git(t / "seed")
        self.clone = Git(t / "clone")
        self.seed("remote", "set-url", "origin", str(self.origin))
        self.clone("remote", "set-url", "origin", str(self.origin))
        self.main0 = Repos._main0
        self.heads: dict[int, tuple[str, str]] = {}

    def tearDown(self):
        self.tmp.cleanup()

    def driver(self, on: bool) -> None:
        if on:
            self.clone("config", "merge.table.driver",
                       f"{shlex.quote(sys.executable)} tools/table_merge.py %O %A %B %P")
        else:
            self.clone("config", "--unset", "merge.table.driver")

    def branch(self, number: int, name: str, files: dict[str, str], start: str = "main") -> train.Member:
        """A pull request: a branch off `start` on origin, and refs/pull/<number>/head as GitHub keeps it. Written
        into origin by one `git fast-import` (a checkout, a commit and a push took six git processes)."""
        def data(text: str) -> bytes:
            raw = text.encode("utf-8")
            return b"data %d\n" % len(raw) + raw + b"\n"
        stream = (f"commit refs/heads/{name}\nmark :1\ncommitter t <t@example.com> 1765700000 +0000\n".encode()
                  + data(f"work of #{number}") + f"from refs/heads/{start}\n".encode()
                  + b"".join(f"M 100644 inline {path}\n".encode() + data(body) for path, body in files.items())
                  + f"reset refs/pull/{number}/head\nfrom :1\n\nget-mark :1\n".encode())
        r = subprocess.run(["git", "fast-import", "--quiet", "--force"], cwd=self.origin, input=stream,
                           capture_output=True, check=True, env=train.no_prompt(), timeout=GIT_TIMEOUT)
        sha = r.stdout.decode().strip()
        self.heads[number] = (name, sha)
        return train.Member(number, name, sha, f"Title {number}")

    def fetch(self) -> None:
        train.fetch(self.clone.path, sorted(self.heads))

    def subjects(self, rev: str) -> list[str]:
        return self.clone("log", "--first-parent", "--format=%s", f"origin/main..{rev}").splitlines()

    def land(self, name: str, number: int) -> str:
        """What GitHub does when the train's pull request merges: a merge commit on main with its subject."""
        self.seed("fetch", "-q", "origin")     # (seed stays on main: branch() writes into origin directly)
        self.seed("merge", "-q", "--no-ff", "-m", f"Merge pull request #{number} from {OWNER}/{name}",
                  f"origin/{name}")
        self.seed("push", "-q", "origin", "main")
        return self.seed("rev-parse", "HEAD")


class Build(Repos):
    NAME = "claude/train-20261214-1"

    def test_members_board_in_order_with_githubs_subject(self):
        a = self.branch(11, "claude/a", {"src/a.cpp": "int a;\n", INDEX: "address,file\n0x10,ten\n0x20,a\n0x30,thirty\n"})
        b = self.branch(12, "claude/b", {"src/b.cpp": "int b;\n", INDEX: "address,file\n0x10,ten\n0x25,b\n0x30,thirty\n"})
        self.fetch()
        before = (self.clone("rev-parse", "HEAD"), self.clone("status", "--porcelain"))
        result = train.build(self.clone.path, self.NAME, [b, a])
        self.assertEqual([m.number for m in result.boarded], [11, 12])
        self.assertEqual(result.left, [])
        self.assertEqual(self.subjects(self.NAME), [f"Merge pull request #12 from {OWNER}/claude/b",
                                                    f"Merge pull request #11 from {OWNER}/claude/a"])
        self.assertEqual(self.clone("log", "-1", "--format=%b", self.NAME), "Title 12")
        self.assertEqual(self.clone("rev-parse", f"{self.NAME}^2"), b.sha)          # each member's head is in it
        self.assertEqual(self.clone("rev-parse", f"{self.NAME}~1^2"), a.sha)
        # both rows, by the table driver: git's line merge would have stopped on the neighbouring lines
        self.assertEqual(self.clone("show", f"{self.NAME}:{INDEX}"), "address,file\n0x10,ten\n0x20,a\n0x25,b\n0x30,thirty")
        self.assertEqual(self.clone("rev-parse", self.NAME), result.tip)
        # the session's own checkout was not touched, and the scratch worktree is gone
        self.assertEqual((self.clone("rev-parse", "HEAD"), self.clone("status", "--porcelain")), before)
        self.assertEqual(self.clone("rev-parse", "--abbrev-ref", "HEAD"), "claude/session")
        self.assertEqual(len(self.clone("worktree", "list").splitlines()), 1)

    def test_a_member_that_conflicts_is_taken_off_again(self):
        a = self.branch(11, "claude/a", {"src/shared.cpp": "int shared = 1;\n"})
        d = self.branch(14, "claude/d", {"src/shared.cpp": "int shared = 2;\n"})
        c = self.branch(15, "claude/c", {"src/c.cpp": "int c;\n"})
        self.fetch()
        result = train.build(self.clone.path, self.NAME, [a, d, c])
        self.assertEqual([m.number for m in result.boarded], [11, 15])
        self.assertEqual(len(result.left), 1)
        self.assertEqual(result.left[0][0], 14)
        self.assertIn("src/shared.cpp", result.left[0][1])
        self.assertEqual(self.clone("show", f"{self.NAME}:src/shared.cpp"), "int shared = 1;")
        self.assertEqual(self.clone("show", f"{self.NAME}:src/c.cpp"), "int c;")
        self.assertEqual(len(self.clone("worktree", "list").splitlines()), 1)

    def test_without_the_table_driver_the_second_table_change_stays_behind(self):
        self.driver(False)
        a = self.branch(11, "claude/a", {INDEX: "address,file\n0x10,ten\n0x20,a\n0x30,thirty\n"})
        b = self.branch(12, "claude/b", {INDEX: "address,file\n0x10,ten\n0x25,b\n0x30,thirty\n"})
        self.fetch()
        self.assertIn("no merge.table.driver", train.driver_note(self.clone.path))
        result = train.build(self.clone.path, self.NAME, [a, b])
        self.assertEqual([m.number for m in result.boarded], [11])
        self.assertIn(INDEX, result.left[0][1])
        self.driver(True)
        self.assertIsNone(train.driver_note(self.clone.path))

    def test_a_head_inside_another_boards_first_and_keeps_its_own_merge(self):
        a = self.branch(21, "claude/a", {"src/a.cpp": "int a;\n"})
        e = self.branch(13, "claude/e", {"src/e.cpp": "int e;\n"}, start="claude/a")   # a lower number, stacked on #21
        self.fetch()
        result = train.build(self.clone.path, self.NAME, [e, a])
        self.assertEqual([m.number for m in result.boarded], [21, 13])
        self.assertEqual([n for _, n, _ in train.members_of(self.clone.path, self.NAME, "origin/main")], [21, 13])

    def test_a_head_already_in_main_does_not_board(self):
        a = self.branch(11, "claude/a", {"src/a.cpp": "int a;\n"})
        self.land("claude/a", 11)
        self.fetch()
        result = train.build(self.clone.path, self.NAME, [a])
        self.assertEqual(result.boarded, [])
        self.assertIn("already in the train or in main", result.left[0][1])
        self.assertNotIn(self.NAME, self.clone("branch", "--list", self.NAME))       # an empty train leaves no branch

    def test_a_train_is_never_rewritten_and_only_a_trains_name_is_taken(self):
        a = self.branch(11, "claude/a", {"src/a.cpp": "int a;\n"})
        self.fetch()
        train.build(self.clone.path, self.NAME, [a])
        tip = self.clone("rev-parse", self.NAME)
        with self.assertRaises(train.Stop):
            train.build(self.clone.path, self.NAME, [a])
        self.assertEqual(self.clone("rev-parse", self.NAME), tip)
        for name in ("main", "claude/x", "train-20261214-1", "claude/train-1", "claude/train-20261214-1/x"):
            with self.assertRaises(train.Stop):
                train.build(self.clone.path, name, [a])

    def test_the_next_free_name(self):
        import datetime
        day = datetime.date(2026, 12, 14)
        self.assertEqual(train.next_name(self.clone.path, day), "claude/train-20261214-1")
        self.clone("branch", "claude/train-20261214-1", "origin/main")                # local
        self.seed("push", "-q", "origin", "main:refs/heads/claude/train-20261214-2")  # only on origin, not fetched
        self.seed("push", "-q", "origin", "main:refs/heads/claude/train-20261213-7")  # another day
        self.assertEqual(train.next_name(self.clone.path, day), "claude/train-20261214-3")


@unittest.skipIf(HOSTED_WINDOWS, SLOW)
class Members(Repos):
    NAME = "claude/train-20261214-1"

    def train(self) -> str:
        a = self.branch(11, "claude/a", {"src/a.cpp": "int a;\n"})
        b = self.branch(12, "claude/b", {"src/b.cpp": "int b;\n", "docs/JOURNAL.md": "# Journal\n\nmine\n"})
        self.fetch()
        train.build(self.clone.path, self.NAME, [a, b])
        self.clone("push", "-q", "origin", f"{self.NAME}:{self.NAME}")
        return self.NAME

    def test_the_members_of_a_landed_train(self):
        name = self.train()
        # main moved while the train waited, and merge.sh (tools/merge_main.py update) merged it into the train
        self.seed.commit({"docs/other.md": "x\n"}, "Merge pull request #9 from x/claude/other")
        self.seed("push", "-q", "origin", "main")
        self.clone("fetch", "-q", "origin")
        self.clone("checkout", "-q", name)
        self.clone("merge", "-q", "--no-ff", "-m", f"Merge branch 'main' into {name}", "origin/main")
        self.clone("push", "-q", "origin", f"{name}:{name}")
        self.clone("checkout", "-q", "claude/session")
        merge = self.land(name, 30)
        self.clone("fetch", "-q", "origin")
        found = train.members_of_merge(self.clone.path, merge)
        self.assertEqual([(n, b) for _, n, b in found], [(11, "claude/a"), (12, "claude/b")])
        self.assertEqual(self.clone("rev-parse", f"{found[0][0]}^2"), self.heads[11][1])
        # before it lands, the same from the branch's tip
        self.assertEqual([n for _, n, _ in train.members_of(self.clone.path, f"origin/{name}", self.main0)], [11, 12])
        self.assertEqual(train.members_of_merge(self.clone.path, self.main0), [])     # not a merge

    def test_train_branch(self):
        self.assertEqual(train.train_branch(f"Merge pull request #30 from {OWNER}/claude/train-20261214-1"),
                         "claude/train-20261214-1")
        for subject in (f"Merge pull request #30 from {OWNER}/claude/retrain-20261214-1",
                        f"Merge pull request #30 from {OWNER}/claude/train-20261214-1-fix",
                        "Merge branch 'main' into claude/train-20261214-1", "work"):
            self.assertIsNone(train.train_branch(subject), subject)

    def test_the_journal_reads_each_member_and_puts_the_marker_on_main(self):
        self.branch(8, "claude/plain", {"src/p.cpp": "int p;\n"})
        plain = self.land("claude/plain", 8)
        merge = self.land(self.train(), 30)
        self.clone("fetch", "-q", "origin")
        with mock.patch("builtins.print") as printed:
            merges, through = journal_sync.merges_after(self.main0, "origin/main", self.clone.path)
        self.assertEqual([n for _, n, _ in merges], [8, 11, 12])       # the train's members, not #30 itself
        self.assertEqual(merges[0][0], plain)
        self.assertEqual(through, merge)                               # the marker: a commit of main's own line
        self.assertEqual(len({d for _, _, d in merges}), 1)            # dated by the merge into main
        self.assertIn("train #30: 2 pull requests", [c.args[0] for c in printed.call_args_list])
        # a member's own merge commit says what that member changed (journal_sync.touched_journal's range)
        with mock.patch.object(journal_sync, "ROOT", self.clone.path):
            self.assertEqual([journal_sync.touched_journal(sha) for sha, _, _ in merges], [False, False, True])
        # nothing new after the marker
        self.assertEqual(journal_sync.merges_after(merge, "origin/main", self.clone.path), ([], None))

    def test_a_trains_name_with_no_member_merge_is_an_ordinary_pull_request(self):
        self.branch(40, "claude/train-20261214-9", {"src/t.cpp": "int t;\n"})
        merge = self.land("claude/train-20261214-9", 40)
        self.clone("fetch", "-q", "origin")
        merges, through = journal_sync.merges_after(self.main0, "origin/main", self.clone.path)
        self.assertEqual(merges, [(merge, 40, merges[0][2])])
        self.assertEqual(through, merge)


@unittest.skipIf(HOSTED_WINDOWS, SLOW)
class Commands(Repos):
    """plan, build and status with gh answered from a table."""

    def setUp(self):
        super().setUp()
        self.pulls: dict[int, dict] = {}
        self.calls: list[tuple[str, ...]] = []
        self.created: list[dict] = []
        for p in (mock.patch.object(train, "gh", self.gh), mock.patch.object(train, "ROOT", self.clone.path)):
            p.start()
            self.addCleanup(p.stop)

    def gh(self, *args: str) -> str:
        self.calls.append(args)
        if args[:2] == ("pr", "view"):
            return json.dumps(self.pulls[int(args[2])])
        if args[:2] == ("pr", "list"):
            return json.dumps([{"number": n, "headRefName": p["headRefName"], "headRefOid": p["headRefOid"]}
                               for n, p in self.pulls.items() if p["state"] == "OPEN"])
        if args[:2] == ("api", "graphql"):
            return json.dumps({"data": {"repository": {"pullRequest": {"reviewThreads": {"nodes": []}}}}})
        if args[:2] == ("pr", "create"):
            opts = dict(zip(args[2::2], args[3::2]))
            opts["body"] = Path(opts["--body-file"]).read_text(encoding="utf-8")
            self.created.append(opts)
            return "https://github.invalid/pull/99\n"
        raise AssertionError(f"unexpected gh call: {args}")

    def add(self, number: int, name: str, files: dict[str, str], **over) -> train.Member:
        m = self.branch(number, name, files)
        self.pulls[number] = pr(number, m.sha, name, **over)
        return m

    def main(self, *argv: str) -> tuple[int, str]:
        out, err = io.StringIO(), io.StringIO()
        with contextlib.redirect_stdout(out), contextlib.redirect_stderr(err):
            rc = train.main(list(argv))
        return rc, out.getvalue() + err.getvalue()

    def fixture(self) -> None:
        self.add(11, "claude/a", {"src/a.cpp": "int a;\n"})
        self.add(12, "claude/b", {"src/b.cpp": "int b;\n", "tools/batch/lean/try.py": "# not a check tool\n"})
        self.add(13, "claude/tool", {"tools/equiv_test.py": "# test 2\n"})
        self.add(14, "claude/red", {"src/r.cpp": "int r;\n"},
                 statusCheckRollup=[run("policy"), run("compile"), run("check", "FAILURE")])
        self.add(15, "claude/docs", {"docs/x.md": "x\n"})

    def test_plan_and_build_by_lane(self):
        # (one fixture for plan, the refusal to mix lanes, a lane built locally and named numbers: each git process
        # costs about a tenth of a second on Windows)
        self.fixture()
        rc, text = self.main("plan")
        self.assertEqual(rc, 0)
        self.assertIn("tools lane: 1 may board", text)
        self.assertIn("matching lane: 3 may board", text)       # a tool the check does not run, and docs, ride here
        self.assertIn("#14: check finished FAILURE", text)
        self.assertEqual(self.clone("branch", "--list", "claude/train-*"), "")
        self.assertFalse(any(c[:2] == ("pr", "create") for c in self.calls))
        rc, text = self.main("plan", "--lane", "tools")
        self.assertIn("#11: it is in the matching lane", text)
        # build refuses to mix lanes unless told
        rc, text = self.main("build")
        self.assertEqual(rc, 2)
        self.assertIn("both lanes", text)
        self.assertEqual(self.clone("branch", "--list", "claude/train-*"), "")
        # named numbers only (the open list is still read: what a member carries is checked against every open one)
        self.calls.clear()
        rc, text = self.main("build", "--name", "claude/train-20261214-2", "11", "15")
        self.assertEqual(rc, 0, text)
        self.assertIn("2 aboard", text)
        self.assertEqual([n for _, n, _ in train.members_of(self.clone.path, "claude/train-20261214-2", "origin/main")],
                         [11, 15])
        self.assertFalse(any(c[:2] == ("pr", "view") and c[2] in ("12", "13", "14") for c in self.calls))
        # a lane, built locally
        rc, text = self.main("build", "--lane", "matching", "--name", "claude/train-20261214-1")
        self.assertEqual(rc, 0, text)
        self.assertIn("3 aboard", text)
        self.assertIn("not pushed", text)
        self.assertIn("left behind #13: it is in the tools lane", text)
        self.assertIn("left behind #14: check finished FAILURE", text)
        self.assertEqual([n for _, n, _ in train.members_of(self.clone.path, "claude/train-20261214-1", "origin/main")],
                         [11, 12, 15])
        self.assertEqual(self.clone("ls-remote", "--heads", str(self.origin), "claude/train-*"), "")

    def test_build_one_lane_needs_no_flag_and_open_pushes_and_opens(self):
        self.add(11, "claude/a", {"src/a.cpp": "int a;\n"})
        self.add(12, "claude/b", {"src/b.cpp": "int b;\n"}, title="Match `x` | and @someone")
        rc, text = self.main("build", "--name", "claude/train-20261214-1", "--open")
        self.assertEqual(rc, 0, text)
        tip = self.clone("rev-parse", "claude/train-20261214-1")
        listed = self.clone("ls-remote", "--heads", str(self.origin), "claude/train-20261214-1")
        self.assertTrue(listed.startswith(tip))
        (created,) = self.created
        self.assertEqual((created["--base"], created["--head"]), ("main", "claude/train-20261214-1"))
        self.assertEqual(created["--title"], "Train 2026-12-14 no. 1: 2 pull requests (matching)")
        self.assertIn(f"| #11 | `{self.heads[11][1][:12]}` | `Title 11` |", created["body"])
        self.assertIn("| #12 |", created["body"])
        self.assertIn("`Match 'x' / and @someone`", created["body"])    # a title cannot break the table or mention
        self.assertIn("## What this changes", created["body"])
        self.assertIn("merge nothing else into main", text)

    def test_the_full_train_takes_the_lowest_numbers(self):
        for n in range(11, 15):
            self.add(n, f"claude/m{n}", {f"src/m{n}.cpp": "int m;\n"})
        rc, text = self.main("build", "--lane", "matching", "--max", "2", "--name", "claude/train-20261214-1")
        self.assertEqual(rc, 0, text)
        self.assertIn("2 aboard", text)
        self.assertIn("left behind #13: the train is full (2)", text)

    def test_a_branch_pushed_since_gh_answered_stays_behind(self):
        self.add(11, "claude/a", {"src/a.cpp": "int a;\n"})
        self.pulls[11]["headRefOid"] = "b" * 40
        rc, text = self.main("build", "--lane", "matching")
        self.assertEqual(rc, 1)
        self.assertIn("#11: its branch moved while this ran", text)

    def stacked(self, number: int, name: str, files: dict[str, str], start: str, **over) -> train.Member:
        m = self.branch(number, name, files, start=start)
        self.pulls[number] = pr(number, m.sha, name, **over)
        return m

    def test_a_member_carrying_an_open_pull_request_that_is_not_boarding_stays_behind(self):
        self.add(11, "claude/a", {"src/a.cpp": "int a;\n"},
                 statusCheckRollup=[run("policy"), run("compile"), run("check", "FAILURE")])   # red: stays behind
        self.stacked(12, "claude/b", {"src/b.cpp": "int b;\n"}, "claude/a")                  # its head holds #11's
        self.add(13, "claude/c", {"src/c.cpp": "int c;\n"})
        rc, text = self.main("build", "--name", "claude/train-20261214-1")
        self.assertEqual(rc, 0, text)
        self.assertIn("left behind #12: its head contains the head of #11, open and not boarding", text)
        self.assertEqual([n for _, n, _ in train.members_of(self.clone.path, "claude/train-20261214-1", "origin/main")],
                         [13])
        rc, text = self.main("plan")
        self.assertIn("#12: its head contains the head of #11", text)

    def test_a_carried_pull_request_left_out_by_name_lane_or_size_keeps_its_carrier_behind(self):
        self.add(11, "claude/a", {"src/a.cpp": "int a;\n"})
        self.stacked(12, "claude/b", {"src/b.cpp": "int b;\n"}, "claude/a")
        rc, text = self.main("build", "--name", "claude/train-20261214-1", "12")          # #11 not named
        self.assertEqual(rc, 1, text)
        self.assertIn("#12: its head contains the head of #11", text)
        rc, text = self.main("build", "--name", "claude/train-20261214-2", "--max", "1")  # #11 boards, #12 is full
        self.assertEqual(rc, 0, text)
        self.assertIn("1 aboard", text)
        rc, text = self.main("build", "--name", "claude/train-20261214-3")                # both: they board together
        self.assertEqual(rc, 0, text)
        self.assertEqual([n for _, n, _ in train.members_of(self.clone.path, "claude/train-20261214-3", "origin/main")],
                         [11, 12])

    def test_a_carried_member_taken_off_for_a_conflict_takes_its_carrier_off_too(self):
        self.add(10, "claude/x", {"src/shared.cpp": "int shared = 1;\n"})
        self.add(11, "claude/a", {"src/shared.cpp": "int shared = 2;\n"})                 # conflicts with #10
        self.stacked(12, "claude/b", {"src/b.cpp": "int b;\n"}, "claude/a")
        rc, text = self.main("build", "--name", "claude/train-20261214-1")
        self.assertEqual(rc, 0, text)
        self.assertIn("left behind #11: it conflicts with the train so far", text)
        self.assertIn("left behind #12: its head contains the head of #11", text)
        self.assertEqual([n for _, n, _ in train.members_of(self.clone.path, "claude/train-20261214-1", "origin/main")],
                         [10])

    def test_a_review_requesting_changes_stays_behind(self):
        self.add(11, "claude/a", {"src/a.cpp": "int a;\n"}, reviewDecision="CHANGES_REQUESTED")
        self.add(12, "claude/b", {"src/b.cpp": "int b;\n"}, reviewDecision="APPROVED")
        rc, text = self.main("plan")
        self.assertIn("#11: a review requests changes", text)
        self.assertIn("matching lane: 1 may board", text)

    def test_build_refuses_while_the_merge_lock_is_held_or_a_train_is_open(self):
        self.add(11, "claude/a", {"src/a.cpp": "int a;\n"})
        lock = Path(self.clone("rev-parse", "--path-format=absolute", "--git-common-dir")) / "dread-merge.lock"
        lock.mkdir()
        rc, text = self.main("build", "--name", "claude/train-20261214-1")
        self.assertEqual(rc, 2)
        self.assertIn("dread-merge.lock exists", text)
        lock.rmdir()
        self.pulls[30] = pr(30, "d" * 40, "claude/train-20261213-1")
        rc, text = self.main("build", "--name", "claude/train-20261214-1")
        self.assertEqual(rc, 2)
        self.assertIn("the train #30 is open", text)
        self.assertEqual(self.clone("branch", "--list", "claude/train-20261214-*"), "")
        self.pulls[30]["state"] = "CLOSED"
        self.assertEqual(self.main("build", "--name", "claude/train-20261214-1")[0], 0)

    def test_status_before_and_after_landing(self):
        self.add(11, "claude/a", {"src/a.cpp": "int a;\n"})
        self.add(12, "claude/b", {"src/b.cpp": "int b;\n"})
        self.main("build", "--name", "claude/train-20261214-1", "--push")
        tip = self.clone("rev-parse", "claude/train-20261214-1")
        self.pulls[30] = {"number": 30, "state": "OPEN", "headRefName": "claude/train-20261214-1",
                          "headRefOid": tip, "mergeCommit": None}
        rc, text = self.main("status", "30")
        self.assertEqual(rc, 0, text)
        self.assertIn("2 members", text)
        self.assertIn("(the train has not landed)", text)
        merge = self.land("claude/train-20261214-1", 30)
        self.pulls[30].update(state="MERGED", mergeCommit={"oid": merge})
        self.pulls[11]["state"] = "MERGED"
        self.pulls[12]["headRefOid"] = "c" * 40                          # pushed after it boarded: still open
        rc, text = self.main("status", "30")
        self.assertEqual(rc, 1, text)
        self.assertIn("#11  merged", text)
        self.assertIn("#12  open", text)
        self.assertIn("its branch moved after it boarded", text)
        self.pulls[12].update(state="MERGED")
        self.assertEqual(self.main("status", "30")[0], 0)
        self.pulls[11]["headRefName"] = "claude/a"
        self.assertEqual(self.main("status", "11")[0], 2)                # not a train
        self.pulls[12]["state"] = "CLOSED"                               # closed by hand: GitHub never merges it
        rc, text = self.main("status", "30")
        self.assertEqual(rc, 1, text)
        self.assertIn("#12  closed, not merged", text)

    def test_status_of_a_closed_train_and_member(self):
        self.add(11, "claude/a", {"src/a.cpp": "int a;\n"})
        self.add(12, "claude/b", {"src/b.cpp": "int b;\n"})
        self.main("build", "--name", "claude/train-20261214-1", "--push")
        tip = self.clone("rev-parse", "claude/train-20261214-1")
        self.pulls[30] = {"number": 30, "state": "CLOSED", "headRefName": "claude/train-20261214-1",
                          "headRefOid": tip, "mergeCommit": None}
        self.pulls[12]["state"] = "CLOSED"
        rc, text = self.main("status", "30")
        self.assertEqual(rc, 0, text)                                    # (nothing landed, so nothing is missing)
        self.assertIn("train #30 (claude/train-20261214-1): closed, not merged, 2 members", text)
        self.assertIn("#12  closed, not merged", text)
        self.assertIn("#11  open", text)


class Text(unittest.TestCase):
    def test_lanes_by_the_real_workflow(self):
        import ci_records
        import equiv_audit
        text = (ROOT / WF).read_text(encoding="utf-8")
        import re
        pats = {k: re.compile(equiv_audit.workflow_pattern(text, k))
                for k in ("DECOMP_PATHS", "EQUIV_TOOLS", "ABI_PATHS")}
        self.assertTrue(ci_records.proof_tool("tools/check.py", pats))
        for paths, lane in ((["src/a.cpp", "include/a.h", "data/functions/main_00.csv", "drafts/index/0x7100000100.csv"], "matching"),
                            (["data/equivalence.csv", "data/names.csv", "docs/x.md"], "matching"),
                            (["tools/batch/lean/try.py", "tools/journal_sync.py", "tools/train.py"], "matching"),
                            (["src/a.cpp", "tools/equiv_test.py"], "tools"),
                            (["tools/dread/symbolic.py"], "tools"),
                            (["tools/ci_records.py"], "tools"),
                            ([WF], "tools"),
                            (["data/unflippable_branches.csv"], "tools"),
                            ([], "matching")):
            self.assertEqual(train.lane_of(paths, pats), lane, paths)

    def test_the_usage_names_every_command(self):
        for word in ("plan", "build", "members", "status"):
            self.assertIn(f"python tools/train.py {word}", train.__doc__)


if __name__ == "__main__":
    unittest.main()
