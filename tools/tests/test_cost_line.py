"""The cost line of issue #1186: usage.py session prices any session's transcript, says what the tree bought, and
tools/daily.py adds the lines of merged pull requests up by week and kind. Made-up transcripts and a made-up
repository only: no real transcript is read, none is committed."""
import importlib.util
import json
import os
import subprocess
import tempfile
import unittest
from pathlib import Path

from tools.tests import _path  # noqa: F401

import daily  # noqa: E402

KIT = Path(__file__).resolve().parents[1] / "batch" / "lean"
spec = importlib.util.spec_from_file_location("lean_usage_session", KIT / "usage.py")
usage = importlib.util.module_from_spec(spec)
spec.loader.exec_module(usage)

OPUS = {"input_tokens": 10, "cache_creation_input_tokens": 20_000, "cache_read_input_tokens": 0, "output_tokens": 500}
SONNET = {"input_tokens": 2, "cache_creation_input_tokens": 0, "cache_read_input_tokens": 40_000, "output_tokens": 100}


def write_transcript(path: Path, requests, cwd="/work/dread-decomp", first="Please fix the build"):
    """A made-up transcript as Claude Code writes it: one line per content block, each repeating the request's
    usage. `requests`: (message id, model, usage, number of blocks)."""
    path.parent.mkdir(parents=True, exist_ok=True)
    lines = [{"type": "user", "cwd": cwd, "message": {"role": "user", "content": first}}]
    for mid, model, use, blocks in requests:
        for _ in range(blocks):
            lines.append({"type": "assistant", "cwd": cwd,
                          "message": {"id": mid, "model": model, "usage": use, "content": [{"type": "text"}]}})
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
        p = usage.price_session([main])
        self.assertEqual((p["files"], p["requests"]), (2, 2))
        self.assertEqual(list(p["models"]), ["opus-5-5", "sonnet-5-5"])
        self.assertAlmostEqual(p["usd"], price("claude-opus-5-5", OPUS) + price("claude-sonnet-5-5", SONNET))

    def test_a_subagent_s_own_transcript_is_priced_alone(self):
        write_transcript(self.folder / "s1.jsonl", [("m1", "claude-opus-5-5", OPUS, 1)])
        sub = write_transcript(self.folder / "s1" / "subagents" / "agent-a.jsonl",
                               [("m2", "claude-sonnet-5-5", SONNET, 1)])
        self.assertEqual(usage.session_files(sub), [sub])
        self.assertAlmostEqual(usage.price_session([sub])["usd"], price("claude-sonnet-5-5", SONNET))

    def test_an_unknown_model_is_priced_at_the_dearest_rates(self):
        t = write_transcript(self.folder / "s1.jsonl", [("m1", "claude-unknown-9", OPUS, 1)])
        self.assertGreaterEqual(usage.price_session([t])["usd"], price("claude-opus-5-5", OPUS))

    def test_this_session_is_the_one_its_id_names_else_the_newest_of_the_repository(self):
        old = write_transcript(self.folder / "old.jsonl", [("m1", "claude-opus-5-5", OPUS, 1)])
        new = write_transcript(self.folder / "new.jsonl", [("m2", "claude-opus-5-5", OPUS, 1)])
        os.utime(old, (1_000, 1_000))
        find = lambda args=(), env=None: usage.find_sessions(list(args), self.root, self.projects, env or {})  # noqa
        self.assertEqual(find(), [new])
        self.assertEqual(find(env={"CLAUDE_CODE_SESSION_ID": "old"}), [old])
        self.assertEqual(find(["old"]), [old])
        self.assertEqual(find([str(new)]), [new])
        with self.assertRaises(SystemExit):
            find(["missing"])

    def test_another_folder_counts_when_its_transcripts_work_inside_the_repository(self):
        inside = write_transcript(self.projects / "elsewhere" / "a.jsonl", [("m1", "claude-opus-5-5", OPUS, 1)],
                                  cwd=str(self.root / "tools"))
        write_transcript(self.projects / "other" / "b.jsonl", [("m2", "claude-opus-5-5", OPUS, 1)], cwd="/else")
        self.assertEqual(usage.repository_transcripts(self.root, self.projects), [inside])

    def test_no_transcript_still_gives_a_line_that_says_so(self):
        line = usage.session_cost_line([], root=self.root, projects=self.projects, env={})
        self.assertTrue(line.startswith("Cost: not known (usage.py session found no transcript"), line)
        self.assertIsNone(usage.COST_LINE.search(line))

    def test_the_line_of_a_session_in_a_folder_with_no_base(self):
        write_transcript(self.folder / "s1.jsonl", [("m1", "claude-opus-5-5", OPUS, 1)])
        line = usage.session_cost_line([], "tools", "origin/main", self.root, self.projects, {})
        self.assertTrue(line.startswith("Cost: $"), line)
        self.assertIn("(kind: tools; opus-5-5 $", line)
        self.assertIn("Bought: not known", line)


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

    def test_daily_reads_back_what_usage_writes(self):
        self.assertEqual(daily.COST_LINE.pattern, usage.COST_LINE.pattern)
        self.assertEqual(daily.KINDS, usage.KINDS)
        body = ("## What this changes\n\nx\n\n## Cost\n\n<!-- Cost: $9.99 API-equivalent (kind: docs -->\n"
                + usage.cost_line(dict(self.PRICE, usd=1234.5), self.BOUGHT, "naming") + "\n"
                "Cost: $2.00 API-equivalent (kind: weird; ...)\n")
        self.assertEqual(daily.cost_lines(body), [(1234.5, "naming"), (2.0, "other")])
        self.assertEqual(daily.cost_lines(None), [])


class Weekly(unittest.TestCase):
    def test_weeks_run_monday_to_sunday(self):
        self.assertEqual(daily.week_of("2026-12-07"), "2026-12-07")
        self.assertEqual(daily.week_of("2026-12-13T23:59:00Z"), "2026-12-07")
        self.assertEqual(daily.week_of("2026-12-14"), "2026-12-14")

    def test_dollars_are_added_up_by_week_and_kind(self):
        line = lambda usd, kind: f"Cost: ${usd} API-equivalent (kind: {kind}; x)"   # noqa: E731
        pulls = [{"merged": "2026-12-01", "body": line("10.00", "matching")},
                 {"merged": "2026-12-03", "body": line("5.50", "naming") + "\n" + line("1.00", "matching")},
                 {"merged": "2026-12-04", "body": "no line"},
                 {"merged": "2026-12-08", "body": line("2.00", "tools")},
                 {"merged": "2026-11-20", "body": line("99.00", "matching")}]
        w = daily.weekly(pulls, ["2026-11-30", "2026-12-07"])
        self.assertEqual((w["2026-11-30"]["usd"], w["2026-11-30"]["priced"], w["2026-11-30"]["merged"]),
                         (16.5, 2, 3))
        self.assertEqual(dict(w["2026-11-30"]["kinds"]), {"matching": 11.0, "naming": 5.5})
        table = daily.cost_table(w, {"before": 20.0, "2026-11-30": 21.5, "2026-12-07": None})
        self.assertIn("| Week of | Dollars | matching | naming | tools | Priced | Clean in form | Per point |", table)
        self.assertIn("| 2026-11-30 | $16.50 | $11.00 | $5.50 | $0.00 | 2 of 3 | +1.50 pt | $11 |", table)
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


if __name__ == "__main__":
    unittest.main()
