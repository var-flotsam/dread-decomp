"""The cost line of issue #1186: usage.py session prices any session's transcript, says what the tree bought, and
tools/daily.py adds the lines of merged pull requests up by week and kind. Made-up transcripts and a made-up
repository only: no real transcript is read, none is committed."""
import contextlib
import datetime as dt
import importlib.util
import io
import json
import os
import re
import subprocess
import tempfile
import unittest
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401

import daily  # noqa: E402
from dread import cost_line as shared  # noqa: E402

KIT = Path(__file__).resolve().parents[1] / "batch" / "lean"
spec = importlib.util.spec_from_file_location("lean_usage_session", KIT / "usage.py")
usage = importlib.util.module_from_spec(spec)
spec.loader.exec_module(usage)

OPUS = {"input_tokens": 10, "cache_creation_input_tokens": 20_000, "cache_read_input_tokens": 0, "output_tokens": 500}
SONNET = {"input_tokens": 2, "cache_creation_input_tokens": 0, "cache_read_input_tokens": 40_000, "output_tokens": 100}
T0 = 1_800_000_000   # a made-up start time (seconds since the epoch)
START = (T0 - 1, "branch created")   # a branch start before every made-up request


def stamp(t):
    return dt.datetime.fromtimestamp(t, dt.timezone.utc).isoformat().replace("+00:00", "Z")


def write_transcript(path: Path, requests, cwd="/work/dread-decomp", first="Please fix the build"):
    """A made-up transcript as Claude Code writes it: one line per content block, each repeating the request's
    usage. `requests`: (message id, model, usage, number of blocks[, time]); a request without a time is at T0 plus
    its place."""
    path.parent.mkdir(parents=True, exist_ok=True)
    lines = [{"type": "user", "cwd": cwd, "timestamp": stamp(T0), "message": {"role": "user", "content": first}}]
    for i, (mid, model, use, blocks, *at) in enumerate(requests):
        when = at[0] if at else T0 + 1 + i
        for _ in range(blocks):
            msg = {"id": mid, "usage": use, "content": [{"type": "text"}]}
            if model is not None:
                msg["model"] = model
            lines.append({"type": "assistant", "cwd": cwd, "timestamp": stamp(when), "message": msg})
    path.write_text("\n".join(json.dumps(x) for x in lines) + "\n", encoding="utf-8")
    return path


def price(model, use):
    return usage.dollars({"model": model, "requests": [use]})["total"]


class Sessions(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.projects = Path(tmp.name) / "projects"
        self.root = Path(tmp.name) / "work" / "dread-decomp"
        self.root.mkdir(parents=True)
        self.folder = self.projects / usage.project_folder(self.root)

    def test_a_session_is_priced_with_its_subagents_each_request_once(self):
        main = write_transcript(self.folder / "s1.jsonl", [("m1", "claude-opus-5-5", OPUS, 3),
                                                            ("<x>", "<synthetic>", OPUS, 1)])
        write_transcript(self.folder / "s1" / "subagents" / "agent-a.jsonl",
                         [("m2", "claude-sonnet-5-5", SONNET, 2), ("m1", "claude-opus-5-5", OPUS, 1)])
        p = usage.price_session([main], start=START)
        self.assertEqual((p["files"], p["requests"]), (2, 2))
        self.assertEqual(list(p["models"]), ["opus-5-5", "sonnet-5-5"])
        self.assertEqual(p["unpriced"], [])
        self.assertAlmostEqual(p["usd"], price("claude-opus-5-5", OPUS) + price("claude-sonnet-5-5", SONNET))

    def test_a_subagent_s_own_transcript_is_priced_alone(self):
        write_transcript(self.folder / "s1.jsonl", [("m1", "claude-opus-5-5", OPUS, 1)])
        sub = write_transcript(self.folder / "s1" / "subagents" / "agent-a.jsonl",
                               [("m2", "claude-sonnet-5-5", SONNET, 1)])
        self.assertEqual(usage.session_files(sub), [sub])
        self.assertAlmostEqual(usage.price_session([sub])["usd"], price("claude-sonnet-5-5", SONNET))

    def test_an_unknown_or_missing_model_is_priced_at_the_dearest_rate_and_marked(self):
        t = write_transcript(self.folder / "s1.jsonl", [("m1", "claude-haiku-5-5", OPUS, 1), ("m2", None, OPUS, 1),
                                                         ("m3", "claude-opus-5-5", OPUS, 1)])
        p = usage.price_session([t], start=START)
        dearest = max(usage.PRICES.values(), key=lambda r: r["output"])
        self.assertAlmostEqual(p["models"]["haiku-5-5"], usage.dollars({"model": None, "requests": [OPUS]},
                                                                        dearest)["total"])
        self.assertEqual(p["unpriced"], ["haiku-5-5", usage.NO_MODEL])
        line = usage.cost_line(p, None, "tools")
        self.assertIn("haiku-5-5 $", line)
        self.assertIn(f"haiku-5-5 ${p['models']['haiku-5-5']:.2f} (unpriced model, priced at the dearest rate)",
                      line)
        self.assertIn(f"{usage.NO_MODEL} ${p['models'][usage.NO_MODEL]:.2f} (unpriced model", line)
        self.assertNotIn(f"opus-5-5 ${p['models']['opus-5-5']:.2f} (unpriced", line)
        self.assertEqual(usage.rates_of("claude-opus-5-5"), (usage.PRICES["claude-opus-5-5"], True))

    def test_this_session_is_the_one_its_id_names_else_the_newest_of_the_repository(self):
        old = write_transcript(self.folder / "old.jsonl", [("m1", "claude-opus-5-5", OPUS, 1)], cwd=str(self.root))
        new = write_transcript(self.folder / "new.jsonl", [("m2", "claude-opus-5-5", OPUS, 1)])
        os.utime(old, (1_000, 1_000))
        find = lambda args=(), env=None: usage.find_sessions(list(args), self.root, self.projects, env or {},  # noqa
                                                             self.root)
        self.assertEqual(find(), [new])
        self.assertEqual(find(env={"CLAUDE_CODE_SESSION_ID": "old"}), [old])
        self.assertEqual(find(["old"]), [old])
        self.assertEqual(find([str(new)]), [new])
        with self.assertRaises(SystemExit):
            find(["missing"])

    def test_a_subagent_never_prices_its_parent_by_the_shared_session_id(self):
        parent = self.projects / "parent-folder"
        write_transcript(parent / "p1.jsonl", [("m1", "claude-opus-5-5", OPUS, 1)], cwd=str(self.root.parent / "x"))
        env = {"CLAUDE_CODE_SESSION_ID": "p1"}
        with self.assertRaises(usage.NotThisSession) as e:
            usage.find_sessions([], self.root, self.projects, env, self.root)
        self.assertIn("--list", str(e.exception.code))
        with contextlib.redirect_stderr(io.StringIO()) as err:
            line = usage.session_cost_line([], None, "origin/main", self.root, self.projects, env, self.root,
                                           ledger=self.root / "ledger.json")
        self.assertTrue(line.startswith("Cost: not known (this shell's session is another's"), line)
        self.assertIn("--list", err.getvalue())
        self.assertIsNone(shared.read("## Cost\n\n" + line))
        self.assertFalse((self.root / "ledger.json").exists())
        # the session itself, in its own folder, is priced
        here = self.root.parent / "x"
        self.assertEqual(usage.find_sessions([], here, self.projects, env, here), [parent / "p1.jsonl"])
        # a subfolder of the parent's folder (a worker's worktree there) is refused too
        (here / "sub").mkdir(parents=True)
        for root, cwd in ((here / "sub", here / "sub"), (here, here / "sub"), (here / "sub", here)):
            with self.assertRaises(usage.NotThisSession):
                usage.find_sessions([], root, self.projects, env, cwd)

    def test_a_subfolder_of_the_parent_s_work_tree_is_the_parent_s(self):
        repo = self.root.parent / "repo"
        (repo / "tools").mkdir(parents=True)
        git(repo, "init", "-q")
        write_transcript(self.projects / "pf" / "p1.jsonl", [("m1", "claude-opus-5-5", OPUS, 1)], cwd=str(repo))
        env = {"CLAUDE_CODE_SESSION_ID": "p1"}
        self.assertEqual(usage.find_sessions([], repo, self.projects, env, repo / "tools"),
                         [self.projects / "pf" / "p1.jsonl"])

    def test_a_worker_finds_its_own_transcript_in_the_list(self):
        mine = write_transcript(self.projects / "elsewhere" / "p1" / "subagents" / "agent-a.jsonl",
                                [("m1", "claude-opus-5-5", OPUS, 1)], cwd="/the/parent",
                                first=f"Fix it in the worktree {self.root.as_posix()}; push.")
        inside = write_transcript(self.projects / "elsewhere" / "p2" / "subagents" / "agent-b.jsonl",
                                  [("m2", "claude-opus-5-5", OPUS, 1)], cwd=str(self.root / "tools"))
        sibling = write_transcript(self.projects / "other" / "p3" / "subagents" / "agent-c.jsonl",
                                   [("m3", "claude-opus-5-5", OPUS, 1)], cwd="/else", first="another job")
        write_transcript(self.projects / "other" / "p4" / "subagents" / "agent-d.jsonl",
                         [("m4", "claude-opus-5-5", OPUS, 1)], cwd="/else", first="unrelated")
        write_transcript(self.projects / "other" / "p5" / "subagents" / "agent-e.jsonl",
                         [("m5", "claude-opus-5-5", OPUS, 1)], cwd="/else",
                         first=f"Work in {self.root.as_posix()}2 and {self.root.as_posix()}-old; "
                               f"see x{self.root.as_posix()}.")
        got = usage.worker_transcripts(self.root, self.projects, {"CLAUDE_CODE_SESSION_ID": "p3"})
        self.assertEqual(set(got), {mine, inside, sibling})
        self.assertEqual(set(usage.list_transcripts(self.root, self.projects, {})), {mine, inside})
        self.assertTrue(usage.names_folder(f"in `{self.root}`.", self.root))
        self.assertTrue(usage.names_folder(f"see {self.root.as_posix()}/tools", self.root))

    def test_another_folder_counts_when_its_transcripts_work_inside_the_repository(self):
        inside = write_transcript(self.projects / "elsewhere" / "a.jsonl", [("m1", "claude-opus-5-5", OPUS, 1)],
                                  cwd=str(self.root / "tools"))
        write_transcript(self.projects / "other" / "b.jsonl", [("m2", "claude-opus-5-5", OPUS, 1)], cwd="/else")
        self.assertEqual(usage.repository_transcripts(self.root, self.projects), [inside])

    def test_no_transcript_still_gives_a_line_that_says_so(self):
        with contextlib.redirect_stderr(io.StringIO()):
            line = usage.session_cost_line([], root=self.root, projects=self.projects, env={})
        self.assertTrue(line.startswith("Cost: not known (no transcript for this session)"), line)
        self.assertIsNone(usage.COST_LINE.search(line))

    def test_the_line_of_a_session_in_a_folder_with_no_base(self):
        write_transcript(self.folder / "s1.jsonl", [("m1", "claude-opus-5-5", OPUS, 1)])
        line = usage.session_cost_line([], "tools", "origin/main", self.root, self.projects, {},
                                       ledger=self.root / "ledger.json", start=START)
        self.assertTrue(line.startswith("Cost: $"), line)
        self.assertIn("(kind: tools; opus-5-5 $", line)
        self.assertIn("Bought: not known", line)

    def test_no_not_known_line_names_a_path(self):
        """A "not known" line goes into a public pull request body: a short fixed reason, the details on stderr."""
        s1 = write_transcript(self.folder / "s1.jsonl", [("m1", "claude-opus-5-5", OPUS, 1)])
        bad = self.root / "bad" / "ledger.json"
        bad.parent.mkdir()
        bad.write_text("{not json", encoding="utf-8")
        write_transcript(self.projects / "pf" / "p1.jsonl", [("m1", "claude-opus-5-5", OPUS, 1)],
                         cwd=str(self.root.parent / "elsewhere"))

        held = f"lock held by a run in {self.root}"

        class Busy:
            def __init__(self, *a, **k):
                pass

            def __enter__(self):
                raise usage.runlock.Busy(held)

            def __exit__(self, *a):
                return False
        ledger = self.root / "ledger.json"
        line = lambda *a, **k: usage.session_cost_line(*a, **k)   # noqa: E731
        lines = {}
        with contextlib.redirect_stderr(io.StringIO()) as err:
            lines["no transcript"] = line([], root=self.root, projects=self.projects / "none", env={})
            lines["missing id"] = line(["no-such-session"], root=self.root, projects=self.projects, env={})
            lines["parent"] = line([], root=self.root, projects=self.projects, env={"CLAUDE_CODE_SESSION_ID": "p1"},
                                   here=self.root)
            lines["unreadable"] = line([str(s1)], root=self.root, projects=self.projects, env={}, ledger=bad,
                                       start=START)
            lines["no start"] = line([str(s1)], root=self.root, projects=self.projects, env={}, ledger=ledger,
                                     start=None)
            with mock.patch.object(usage.runlock, "RunLock", Busy):
                lines["busy"] = line([str(s1)], root=self.root, projects=self.projects, env={}, ledger=ledger,
                                     start=START)
        self.assertIn(str(self.projects), err.getvalue())   # the details are on stderr
        for why, text in lines.items():
            self.assertTrue(text.startswith("Cost: not known ("), (why, text))
            self.assertIsNone(re.search(r"[\\/~]|users|home|projects|\.jsonl", text.lower()), (why, text))
        self.assertIn("(no branch start)", lines["no start"])
        self.assertIn("(ledger busy)", lines["busy"])
        self.assertIn("(ledger unreadable)", lines["unreadable"])


class Ledger(unittest.TestCase):
    """Each request is priced in one line only, so the merged lines add up to the true cost."""

    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.dir = Path(tmp.name)
        self.ledger = self.dir / "build" / "cost_line" / "ledger.json"
        self.folder = self.dir / "projects" / "f"

    def line(self, paths, owner, kind="matching"):
        """The figures and the body of a pull request with this line, as usage.py session would price it for
        `owner` (the made-up folder is no git repository: the branch's start is START)."""
        p = usage.priced_line(paths, root=self.dir, ledger=self.ledger, owner=owner, start=START)
        return p, f"## What this changes\n\nx\n\n## Cost\n\n{usage.cost_line(p, None, kind)}\n\n## Checklist\n"

    def weekly_sum(self, bodies):
        pulls = [{"number": n, "merged": "2027-01-05", "body": b} for n, b in enumerate(bodies)]
        return daily.weekly(pulls, ["2027-01-04"], say=lambda m: None)["2027-01-04"]["usd"]

    def test_two_pull_requests_of_one_session_count_each_request_once(self):
        s = self.folder / "s1.jsonl"
        sub = self.folder / "s1" / "subagents" / "agent-a.jsonl"
        first = [("m1", "claude-opus-5-5", OPUS, 2), ("m2", "claude-opus-5-5", OPUS, 1)]
        write_transcript(s, first)
        write_transcript(sub, [("w1", "claude-sonnet-5-5", SONNET, 1, T0 + 1)])
        a, body_a = self.line([s], "claude/pr-a")
        self.assertEqual(a["requests"], 3)
        again, _ = self.line([s], "claude/pr-a")   # run again on the same branch: the same line
        self.assertAlmostEqual(again["usd"], a["usd"])
        # the session goes on: a second pull request
        write_transcript(s, first + [("m3", "claude-opus-5-5", OPUS, 1), ("m4", "claude-sonnet-5-5", SONNET, 1)])
        write_transcript(sub, [("w1", "claude-sonnet-5-5", SONNET, 1, T0 + 1),
                               ("w2", "claude-sonnet-5-5", SONNET, 1, T0 + 5)])
        b, body_b = self.line([s], "claude/pr-b")
        self.assertEqual(b["requests"], 3)
        self.assertEqual(b["left_out"], {"another line": 3})
        self.assertIsNotNone(b["since"])
        self.assertIn(" since ", usage.cost_line(b, None))
        true = 3 * price("claude-opus-5-5", OPUS) + 3 * price("claude-sonnet-5-5", SONNET)
        self.assertAlmostEqual(a["usd"] + b["usd"], true)
        self.assertAlmostEqual(self.weekly_sum([body_a, body_b]), true, delta=0.02)
        b2, _ = self.line([s], "claude/pr-b")
        self.assertAlmostEqual(b2["usd"], b["usd"])

    def test_a_coordinator_leaves_out_what_its_worker_priced(self):
        coord = self.folder / "c1.jsonl"
        worker = self.folder / "c1" / "subagents" / "agent-w.jsonl"
        write_transcript(coord, [("c1", "claude-opus-5-5", OPUS, 1)])
        write_transcript(worker, [("w1", "claude-sonnet-5-5", SONNET, 1), ("w2", "claude-sonnet-5-5", SONNET, 1)])
        w, body_w = self.line([worker], "claude/worker-pr")
        self.assertEqual((w["requests"], w["since"]), (2, None))
        # the worker reports after its line; the coordinator goes on
        write_transcript(worker, [("w1", "claude-sonnet-5-5", SONNET, 1), ("w2", "claude-sonnet-5-5", SONNET, 1),
                                  ("w3", "claude-sonnet-5-5", SONNET, 1)])
        write_transcript(coord, [("c1", "claude-opus-5-5", OPUS, 1), ("c2", "claude-opus-5-5", OPUS, 1)])
        c, body_c = self.line([coord], "claude/coordinator-pr")
        self.assertEqual(c["requests"], 3)   # c1, c2 and the worker's w3
        true = 2 * price("claude-opus-5-5", OPUS) + 3 * price("claude-sonnet-5-5", SONNET)
        self.assertAlmostEqual(w["usd"] + c["usd"], true)
        self.assertAlmostEqual(self.weekly_sum([body_w, body_c]), true, delta=0.02)
        led = json.loads(self.ledger.read_text(encoding="utf-8"))["owners"]
        self.assertEqual(led["claude/worker-pr"]["keys"], ["w1", "w2"])
        self.assertEqual(sorted(led["claude/coordinator-pr"]["transcripts"]), sorted([str(usage.canonical(coord)),
                                                                                str(usage.canonical(worker))]))

    def test_a_fix_worker_s_line_is_the_branch_s_total(self):
        first = self.folder / "c1" / "subagents" / "agent-1.jsonl"
        fix = self.folder / "c1" / "subagents" / "agent-2.jsonl"
        write_transcript(first, [("w1", "claude-opus-5-5", OPUS, 1), ("w2", "claude-sonnet-5-5", SONNET, 1)])
        one, _ = self.line([first], "claude/pr")
        write_transcript(fix, [("f1", "claude-opus-5-5", OPUS, 1), ("f2", "claude-opus-5-5", OPUS, 1)])
        two, body = self.line([fix], "claude/pr")
        true = 3 * price("claude-opus-5-5", OPUS) + price("claude-sonnet-5-5", SONNET)
        self.assertAlmostEqual(two["usd"], true)
        self.assertEqual((two["requests"], two["files"]), (4, 2))
        self.assertAlmostEqual(self.weekly_sum([body]), true, delta=0.01)
        # the first worker's transcript is gone: its stored dollars still count
        first.unlink()
        three, _ = self.line([fix], "claude/pr")
        self.assertAlmostEqual(three["usd"], true)
        self.assertEqual((three["requests"], three["files"], three["stored"]), (4, 2, [str(usage.canonical(first))]))
        # another branch's line still leaves all of them out
        write_transcript(fix, [("f1", "claude-opus-5-5", OPUS, 1), ("f2", "claude-opus-5-5", OPUS, 1),
                               ("f3", "claude-sonnet-5-5", SONNET, 1)])
        other, _ = self.line([fix], "claude/other")
        self.assertAlmostEqual(other["usd"], price("claude-sonnet-5-5", SONNET))

    def test_a_transcript_typed_two_ways_is_one_transcript(self):
        worker = write_transcript(self.folder / "c1" / "subagents" / "agent-1.jsonl",
                                  [("w1", "claude-sonnet-5-5", SONNET, 1)])
        elsewhere = self.dir / "elsewhere"
        elsewhere.mkdir()
        here = os.getcwd()
        self.addCleanup(os.chdir, here)
        os.chdir(worker.parent)
        by_relative, _ = self.line([Path(worker.name)], "claude/pr")
        os.chdir(elsewhere)
        by_absolute, _ = self.line([worker], "claude/pr")
        typed_again, _ = self.line([Path("..") / "projects" / "f" / "c1" / "subagents" / worker.name], "claude/pr")
        self.assertAlmostEqual(by_relative["usd"], price("claude-sonnet-5-5", SONNET))
        self.assertAlmostEqual(by_absolute["usd"], by_relative["usd"])
        self.assertAlmostEqual(typed_again["usd"], by_relative["usd"])
        self.assertEqual(list(json.loads(self.ledger.read_text(encoding="utf-8"))["owners"]["claude/pr"]
                              ["transcripts"]), [str(usage.canonical(worker))])

    def test_a_relative_key_of_an_older_ledger_is_made_absolute_where_it_resolves(self):
        worker = write_transcript(self.folder / "c1" / "subagents" / "agent-1.jsonl",
                                  [("w1", "claude-sonnet-5-5", SONNET, 1)])
        fig = {"models": {"sonnet-5-5": price("claude-sonnet-5-5", SONNET)}, "requests": 1, "unpriced": []}
        gone = {"models": {"opus-5-5": 1.0}, "requests": 1, "unpriced": []}
        self.ledger.parent.mkdir(parents=True)
        self.ledger.write_text(json.dumps({"owners": {"claude/pr": {
            "keys": ["w1", "g1"], "transcripts": {worker.name: fig, "gone/agent-9.jsonl": gone}}}}),
            encoding="utf-8")
        here = os.getcwd()
        self.addCleanup(os.chdir, here)
        os.chdir(worker.parent)
        got = usage.read_ledger(self.ledger)["owners"]["claude/pr"]["transcripts"]
        self.assertEqual(set(got), {str(usage.canonical(worker)), "gone/agent-9.jsonl"})
        os.chdir(self.dir)
        p = usage.priced_line([worker], root=self.dir, ledger=self.ledger, owner="claude/pr", start=START,
                              write=False)
        # from another folder the relative key does not resolve, but it ends the path of a transcript being priced:
        # the worker counts once, by its file; the key that names no such transcript, by its stored dollars
        self.assertAlmostEqual(p["usd"], price("claude-sonnet-5-5", SONNET) + 1.0)
        self.assertEqual(p["stored"], ["gone/agent-9.jsonl"])
        os.chdir(worker.parent)
        p = usage.priced_line([worker], root=self.dir, ledger=self.ledger, owner="claude/pr", start=START,
                              write=False)
        self.assertAlmostEqual(p["usd"], price("claude-sonnet-5-5", SONNET) + 1.0)

    def test_an_unreadable_ledger_is_left_alone_and_nothing_is_priced(self):
        s = write_transcript(self.folder / "s1.jsonl", [("m1", "claude-opus-5-5", OPUS, 1)])
        self.ledger.parent.mkdir(parents=True)
        for text in ("{\"owners\": {", "[]", "{\"owners\": []}", "{\"owners\": {\"b\": {\"keys\": 3}}}"):
            self.ledger.write_text(text, encoding="utf-8")
            with self.assertRaises(usage.NotKnown) as e:
                usage.priced_line([s], root=self.dir, ledger=self.ledger, owner="claude/x", start=START)
            self.assertEqual(e.exception.short, "ledger unreadable")
            self.assertIn("left as it is", str(e.exception))
            self.assertEqual(self.ledger.read_text(encoding="utf-8"), text)
            with contextlib.redirect_stderr(io.StringIO()) as err:
                line = usage.session_cost_line([str(s)], root=self.dir, env={}, ledger=self.ledger, start=START)
            self.assertTrue(line.startswith("Cost: not known (ledger unreadable)"), line)
            self.assertIn("unreadable", err.getvalue())
            self.assertEqual(self.ledger.read_text(encoding="utf-8"), text)

    def test_a_ledger_of_the_first_version_is_read(self):
        s = write_transcript(self.folder / "s1.jsonl", [("m1", "claude-opus-5-5", OPUS, 1)])
        self.ledger.parent.mkdir(parents=True)
        self.ledger.write_text(json.dumps({"owners": {"claude/x": {"keys": ["m1"], "transcripts": [str(s)]}}}),
                               encoding="utf-8")
        p = usage.priced_line([s], root=self.dir, ledger=self.ledger, owner="claude/x", start=START)
        self.assertAlmostEqual(p["usd"], price("claude-opus-5-5", OPUS))

    def test_a_first_line_starts_at_the_branch_and_since_overrides(self):
        s = write_transcript(self.folder / "s1.jsonl", [("m1", "claude-opus-5-5", OPUS, 1, T0 + 10),
                                                         ("m2", "claude-opus-5-5", OPUS, 1, T0 + 20)])
        p = usage.price_session([s], {}, "claude/x", None, (T0 + 15, "branch created"))
        self.assertEqual((p["requests"], p["left_out"]), (1, {"before": 1}))
        self.assertNotIn("first commit", usage.cost_line(p, None))
        p = usage.price_session([s], {}, "claude/x", None, (T0 + 15, "first commit"))
        self.assertIn(" since first commit (", usage.cost_line(p, None))
        p = usage.price_session([s], {}, "claude/x", T0 + 5, (T0 + 15, "branch created"))
        self.assertEqual(p["requests"], 2)
        with self.assertRaises(usage.NotKnown) as e:   # no start known: refused, not the whole session
            usage.price_session([s], {}, "claude/x", None, None)
        self.assertEqual(e.exception.short, "no branch start")
        # a subagent's transcript named alone needs no branch start
        sub = write_transcript(self.folder / "s1" / "subagents" / "agent-a.jsonl",
                               [("w1", "claude-opus-5-5", OPUS, 1, T0 + 10)])
        self.assertEqual(usage.price_session([sub], {}, "claude/x", None, None)["requests"], 1)

    def test_no_record_makes_no_folder_and_takes_no_lock(self):
        s = write_transcript(self.folder / "s1.jsonl", [("m1", "claude-opus-5-5", OPUS, 1)])
        with mock.patch.object(usage.runlock, "RunLock", side_effect=AssertionError("lock taken")):
            p = usage.priced_line([s], root=self.dir, ledger=self.ledger, owner="claude/x", write=False,
                                  start=START)
        self.assertEqual(p["requests"], 1)
        self.assertFalse(self.ledger.parent.exists())

    def test_the_branch_starts_at_its_reflog_entry_else_its_first_commit(self):
        root = self.dir / "repo"
        root.mkdir()
        old = dict(os.environ, GIT_AUTHOR_DATE="2001-01-01T00:00:00Z", GIT_COMMITTER_DATE="2001-01-01T00:00:00Z")
        for args in (("init", "-q", "-b", "main"), ("config", "user.email", "t@t"), ("config", "user.name", "t")):
            git(root, *args)
        subprocess.run(["git", "commit", "-q", "--allow-empty", "-m", "base"], cwd=root, check=True,
                       capture_output=True, env=old)
        git(root, "checkout", "-q", "-b", "claude/new")
        t, how = usage.branch_start(root, "main")
        self.assertEqual(how, "branch created")
        self.assertGreater(t, dt.datetime(2020, 1, 1, tzinfo=dt.timezone.utc).timestamp())   # not the commit's
        # no reflog: the first commit past the base, and the line says so
        git(root, "-c", "core.logAllRefUpdates=false", "checkout", "-q", "main")
        git(root, "-c", "core.logAllRefUpdates=false", "checkout", "-q", "-b", "claude/nolog")
        self.assertIsNone(usage.branch_start(root, "main"))   # no reflog, no commit past the base: refused
        later = dict(old, GIT_AUTHOR_DATE="2002-02-02T00:00:00Z", GIT_COMMITTER_DATE="2002-02-02T00:00:00Z")
        subprocess.run(["git", "-c", "core.logAllRefUpdates=false", "commit", "-q", "--allow-empty", "-m", "w"],
                       cwd=root, check=True, capture_output=True, env=later)
        t, how = usage.branch_start(root, "main")
        self.assertEqual((how, t), ("first commit", dt.datetime(2002, 2, 2, tzinfo=dt.timezone.utc).timestamp()))

    def test_the_owner_is_the_upstream_other_than_the_base_else_the_branch(self):
        root = self.dir / "repo"
        root.mkdir()
        for args in (("init", "-q", "-b", "main"), ("config", "user.email", "t@t"), ("config", "user.name", "t"),
                     ("remote", "add", "origin", "https://example.invalid/none.git"),
                     ("commit", "-q", "--allow-empty", "-m", "base"), ("update-ref", "refs/remotes/origin/main",
                                                                        "HEAD"),
                     ("update-ref", "refs/remotes/origin/claude/pr", "HEAD"),
                     ("checkout", "-q", "-b", "claude/local", "--track", "origin/main")):
            git(root, *args)
        self.assertEqual(usage.owner_of(root, "origin/main"), "claude/local")
        git(root, "branch", "-q", "--set-upstream-to", "origin/claude/pr")
        self.assertEqual(usage.owner_of(root, "origin/main"), "claude/pr")
        self.assertIsNotNone(usage.branch_start(root, "origin/main"))


def git(root, *args):
    subprocess.run(["git", *args], cwd=root, check=True, capture_output=True)


class Bought(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        git(self.root, "init", "-q")
        git(self.root, "config", "user.email", "t@t")
        git(self.root, "config", "user.name", "t")
        self.write("data/functions/main_00.csv", "address,size,name,name_source,subsystem,status\n"
                   "0x7100000100,512,fn_7100000100,unknown,game,U\n0x7100000200,256,Foo,rtti,game,O\n"
                   "0x7100000300,1024,fn_7100000300,unknown,game,M\n")
        self.write("data/family_reads.csv", "family,scope,generator_commit,date,sample_size,verdict,reader,notes,"
                   "failed,seed,seed_from\nf,s,c1,2026-12-01,20,pass,r,n,0,1,\n")
        self.write("data/member_names.csv", "path,struct,placeholder,name,class,offset,reflected_type,view_type,"
                   "evidence,note\ninclude/a.h,A,field_0x8,iCount,CA,0x8,int,s32,e,\n")
        self.write("data/class_members.csv", "class,offset,type,name,init,source,note\nCB,0x10,int,field_0x10,,s,n\n")
        self.write("data/names.csv", "address,name,name_source,reason\n0x7100000200,Foo,rtti,r\n")
        git(self.root, "add", "-A")
        git(self.root, "commit", "-qm", "base")

    def write(self, rel, text):
        p = self.root / rel
        p.parent.mkdir(parents=True, exist_ok=True)
        p.write_text(text, encoding="utf-8")

    def test_nothing_changed_bought_nothing(self):
        b = usage.bought("HEAD", self.root)
        self.assertEqual((b["kb_matched"], b["functions_read"], b["members_named"], b["functions_named"]),
                         (0, 0, 0, 0))
        self.assertEqual(usage.kind_of(b), "other")

    def test_a_changed_note_is_no_new_read(self):
        self.write("data/family_reads.csv", "family,scope,generator_commit,date,sample_size,verdict,reader,notes,"
                   "failed,seed,seed_from\nf,s,c1,2026-12-01,20,pass,another reader,a longer note,0,1,\n")
        self.assertEqual(usage.bought("HEAD", self.root)["functions_read"], 0)

    def test_the_working_tree_is_read_against_the_base(self):
        self.write("data/functions/main_00.csv", "address,size,name,name_source,subsystem,status\n"
                   "0x7100000100,512,Bar,inferred,game,O\n0x7100000200,256,Foo,rtti,game,O\n"
                   "0x7100000300,1024,fn_7100000300,unknown,game,m\n")
        with open(self.root / "data/family_reads.csv", "a", encoding="utf-8") as f:
            f.write("f,s,c2,2026-12-02,20,fail,r,n,3,2,\ng,s,c2,2026-12-02,20,pending,r,n,,3,\n")
        with open(self.root / "data/member_names.csv", "a", encoding="utf-8") as f:
            f.write("include/a.h,A,field_0x10,pOwner,CA,0x10,void*,void*,e,\n"
                    "include/a.h,A,field_0x18,unk_0x18,CA,0x18,void*,void*,e,\n")
        self.write("data/class_members.csv", "class,offset,type,name,init,source,note\nCB,0x10,int,iHealth,,s,n\n")
        with open(self.root / "data/names.csv", "a", encoding="utf-8") as f:
            f.write("0x7100000100,Bar,inferred,r\n")
        b = usage.bought("HEAD", self.root)
        self.assertEqual((b["functions_matched"], b["kb_matched"]), (1, 0.5))
        self.assertEqual((b["functions_read"], b["members_named"], b["functions_named"]), (20, 2, 1))
        self.assertEqual(usage.kind_of(b), "matching")
        self.assertEqual(usage.kind_of(dict(b, functions_matched=0)), "naming")
        self.assertEqual(usage.kind_of(dict(b, functions_matched=0, members_named=0, functions_named=0)), "reading")

    def test_a_base_that_cannot_be_read_buys_not_known(self):
        self.assertIsNone(usage.bought("no-such-branch", self.root))


class Line(unittest.TestCase):
    PRICE = {"files": 3, "requests": 40, "usd": 12.345, "models": {"opus-5-5": 11.8, "sonnet-5-5": 0.545}}
    BOUGHT = {"base": "origin/main", "kb_matched": 4.2, "functions_matched": 12, "functions_read": 20,
              "members_named": 9, "functions_named": 3}

    def test_the_line_says_what_was_spent_and_bought(self):
        line = usage.cost_line(self.PRICE, self.BOUGHT, "matching")
        self.assertEqual(line, "Cost: $12.35 API-equivalent (kind: matching; opus-5-5 $11.80, sonnet-5-5 $0.55; 40 "
                               "requests, 3 transcripts; usage.py session, no bill). Bought: 4.2 KB matched (12 "
                               "functions), 20 functions read, 9 members named, 3 functions named.")
        self.assertNotIn("\n", line)
        self.assertIn("Bought: not known", usage.cost_line(self.PRICE, None, "tools"))
        self.assertIn("(kind: other;", usage.cost_line(self.PRICE, None))
        since = usage.cost_line(dict(self.PRICE, since=T0), None, "tools")
        self.assertIn("40 requests since " + dt.datetime.fromtimestamp(T0, dt.timezone.utc).strftime(
            "%Y-%m-%d %H:%M UTC") + ", 3 transcripts", since)

    def test_one_copy_of_the_pattern_and_the_kinds(self):
        self.assertIs(usage.COST_LINE, shared.COST_LINE)
        self.assertIs(usage.KINDS, shared.KINDS)
        self.assertIs(daily.KINDS, shared.KINDS)

    def test_the_template_explains_every_kind(self):
        template = (Path(__file__).resolve().parents[2] / ".github" / "pull_request_template.md").read_text(
            encoding="utf-8")
        for kind in shared.KINDS:
            self.assertIn(kind, template.split("## Cost", 1)[1].split("## Checklist", 1)[0])

    def test_daily_reads_only_the_first_line_under_the_cost_heading(self):
        line = usage.cost_line(dict(self.PRICE, usd=1234.5), self.BOUGHT, "naming")
        body = ("## What this changes\n\nBefore: Cost: $5.00 API-equivalent (kind: matching; quoted)\n\n## Cost\n\n"
                "<!-- Cost: $9.99 API-equivalent (kind: docs -->\n" + line + "\n"
                "Cost: $2.00 API-equivalent (kind: tools; ...)\n\n## Checklist\n")
        self.assertEqual(daily.body_cost(body), (1234.5, "naming"))
        self.assertIsNone(daily.body_cost(None))
        self.assertIsNone(daily.body_cost("Cost: $5.00 API-equivalent (kind: matching; no heading)"))
        self.assertIsNone(daily.body_cost("## Cost\n\n## Checklist\nCost: $5.00 API-equivalent (kind: matching;"))
        self.assertIsNone(daily.body_cost("## Cost\n\nCost: not known (no transcript): TO FILL\n"))

    def test_an_unknown_kind_is_counted_as_other_with_a_warning(self):
        said = []
        got = daily.body_cost("## Cost\n\nCost: $2.00 API-equivalent (kind: weird; x)\n", 7, said.append)
        self.assertEqual(got, (2.0, "other"))
        self.assertEqual(len(said), 1)
        self.assertIn("#7", said[0])
        self.assertIn("'weird'", said[0])


class Weekly(unittest.TestCase):
    def test_weeks_run_monday_to_sunday(self):
        self.assertEqual(daily.week_of("2026-12-07"), "2026-12-07")
        self.assertEqual(daily.week_of("2026-12-13T23:59:00Z"), "2026-12-07")
        self.assertEqual(daily.week_of("2026-12-14"), "2026-12-14")
        early = dt.datetime(2026, 12, 14, 2, 0, tzinfo=dt.timezone.utc)   # Sunday evening west of Greenwich
        self.assertEqual(daily.utc_day(str(int(early.timestamp()))), "2026-12-14")

    def test_dollars_are_added_up_by_week_and_kind(self):
        line = lambda usd, kind: f"## Cost\n\nCost: ${usd} API-equivalent (kind: {kind}; x)"   # noqa: E731
        pulls = [{"merged": "2026-12-01", "body": line("10.00", "matching")},
                 {"merged": "2026-12-03", "body": line("5.50", "naming") + "\n" + line("1.00", "matching")},
                 {"merged": "2026-12-04", "body": "no line"},
                 {"merged": "2026-12-08", "body": line("2.00", "tools")},
                 {"merged": "2026-11-20", "body": line("99.00", "matching")}]
        w = daily.weekly(pulls, ["2026-11-30", "2026-12-07"])
        self.assertEqual((w["2026-11-30"]["usd"], w["2026-11-30"]["priced"], w["2026-11-30"]["merged"]),
                         (15.5, 2, 3))
        self.assertEqual(dict(w["2026-11-30"]["kinds"]), {"matching": 10.0, "naming": 5.5})
        table = daily.cost_table(w, {"before": 20.0, "2026-11-30": 21.5, "2026-12-07": None})
        self.assertIn("| Week of | Dollars | matching | naming | tools | Priced | Clean in form | Per point |", table)
        self.assertIn("| 2026-11-30 | $15.50 | $10.00 | $5.50 | $0.00 | 2 of 3 | +1.50 pt | $10 |", table)
        self.assertIn("| 2026-12-07 | $2.00 | $0.00 | $0.00 | $2.00 | 1 of 1 | n/a | n/a |", table)

    def test_merged_pulls_stop_at_the_first_page_updated_before_the_window(self):
        pages = {1: [{"number": n, "merged_at": f"2026-12-{d:02d}T10:00:00Z", "updated_at": f"2026-12-{d:02d}",
                      "body": "b"} for n, d in ((3, 9), (2, 5))] + [{"number": 9, "merged_at": None,
                                                                    "updated_at": "2026-12-05"}] * 98,
                 2: [{"number": 1, "merged_at": "2026-11-28T10:00:00Z", "updated_at": "2026-11-28", "body": "b"}],
                 3: []}
        asked = []

        def get(url):
            page = int(url.rsplit("page=", 1)[1])
            asked.append(page)
            return pages[page]
        got = daily.merged_pulls("2026-12-01", None, get)
        self.assertEqual([p["number"] for p in got], [3, 2])
        self.assertEqual(asked, [1, 2])

    def test_no_network_by_default(self):
        import sys
        from unittest import mock
        with mock.patch.object(sys, "argv", ["daily.py", "--days", "1"]), \
                mock.patch.object(daily, "history", lambda ref, days: []), \
                mock.patch.object(daily, "cost_report", side_effect=AssertionError("network")), \
                mock.patch("builtins.print"):
            self.assertEqual(daily.main(), 0)


if __name__ == "__main__":
    unittest.main()
