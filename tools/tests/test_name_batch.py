"""tools/name_batch.py: request building, bounded callers, verdict parsing, the budget stop, results out of
order and what apply chooses. Made-up sources and a fake client: no network, no key, no game data."""
import csv
import io
import json
import os
import re
import sys
import tempfile
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest import mock

from tools.tests import _path  # noqa: F401
import name_batch as nb
import name_prefix_check as npc


class FakeTree:
    """Tree's interface over a dict of made-up files."""

    def __init__(self, files, rev="origin/claude/test"):
        self.files, self.rev = files, rev

    def read(self, path):
        return self.files[path]

    def grep(self, word, paths=("src",), generated=False):
        pat = re.compile(rf"(?<!\w){re.escape(word)}(?!\w)")
        return sorted(p for p, t in self.files.items() if p.startswith(tuple(paths)) and pat.search(t)
                      and (generated or not p.startswith(nb.GENERATED)))

    def ls(self, directory):
        return sorted(p for p in self.files if p.startswith(directory + "/"))

    def dirs(self, directory="src"):
        out = set()
        for p in self.files:
            parts = p.split("/")[:-1]
            out |= {"/".join(parts[:i]) for i in range(2, len(parts) + 1)}
        return sorted(d for d in out if d.startswith(directory + "/"))


FOO = """\
// The foo unit.
#include "types.h"

struct UnkFoo {
    int count;  // 0x0
};

namespace {
int Helper(int x) { return x + 1; }
}

// Returns the count.
int CFoo_GetCount(UnkFoo* self) {
    if (self) {
        return self->count;
    }
    return 0;
}

#define GETTER(name, value) \\
    int name() { return value; }

GETTER(CFoo_GetSeven, 7)

int CFoo_Twice(UnkFoo* self) { return CFoo_GetCount(self) * 2; }
"""

BAR = """\
#include "types.h"
struct UnkFoo;
int CFoo_GetCount(UnkFoo* self);

__attribute__((flatten)) void CBar_Use(UnkFoo* foo) {
    int n = CFoo_GetCount(foo);
    (void)n;
}
"""


def members(cls):
    return f"{cls}: 0x10 bytes\n  0x0000  iCount  int" if cls == "CFoo" else ""


def items(*specs):
    return [{"address": a, "name": n, "lookup": n, "class": nb.class_of(n), "evidence": f"facts about {n} (reads iCount)",
             "rev": "r"} for a, n in specs]


class CppText(unittest.TestCase):
    def test_definition_body(self):
        s, e = nb.find_definition(FOO, "CFoo_GetCount")
        text = FOO[s:e]
        self.assertTrue(text.rstrip().endswith("}"))
        self.assertIn("return self->count;", text)
        self.assertEqual(text.count("{"), text.count("}"))

    def test_declaration_is_not_a_definition(self):
        self.assertIsNone(nb.find_definition(BAR, "CFoo_GetCount"))

    def test_macro_definition(self):
        s, e = nb.find_definition(FOO, "CFoo_GetSeven")
        self.assertEqual(FOO[s:e].strip(), "GETTER(CFoo_GetSeven, 7)")

    def test_namespace_definition(self):
        self.assertIsNotNone(nb.find_definition(FOO, "Helper"))

    def test_callers_are_whole_functions(self):
        spans = nb.callers_in(BAR, "CFoo_GetCount")
        self.assertEqual(len(spans), 1)
        text = BAR[spans[0][0]:spans[0][1]]
        self.assertTrue(text.rstrip().endswith("}"))
        self.assertEqual(nb.function_label(BAR, *spans[0]), "CBar_Use")

    def test_comment_braces_do_not_count(self):
        src = "// {\nint F() { /* } */ return G(); }\n"
        (s, e), = nb.callers_in(src, "G")
        self.assertIn("return G();", src[s:e])

    def test_class_of(self):
        self.assertEqual(nb.class_of("CFoo_GetCount"), "CFoo")
        self.assertEqual(nb.class_of("game::CFoo::Update"), "CFoo")
        self.assertEqual(nb.class_of("fn_7100000100", "src/game/CBar/fn_7100000100.cpp"), "CBar")


class BoundedCallers(unittest.TestCase):
    def tree(self, n_callers, long_caller=False):
        files = {"src/game/CFoo/CFoo.cpp": FOO}
        for i in range(n_callers):
            files[f"src/game/CUser{i}/u.cpp"] = f"int CUser{i}_Call(UnkFoo* f) {{\n    return CFoo_GetCount(f) + {i};\n}}\n"
        if long_caller:
            body = "    x += 1;\n" * (nb.CALLER_MAX // 10)
            files["src/game/CBig/big.cpp"] = f"void CBig_Run(UnkFoo* f) {{\n    int x = CFoo_GetCount(f);\n{body}}}\n"
        files["src/lifted/lifted_000.cpp"] = "void lifted() { CFoo_GetCount(0); }\n"
        return FakeTree(files)

    def test_at_most_six_and_notes(self):
        ctx = nb.gather(self.tree(8, long_caller=True), "CFoo_GetCount")
        self.assertEqual(ctx["def_path"], "src/game/CFoo/CFoo.cpp")
        self.assertTrue(ctx["def_whole"])
        self.assertEqual(len(ctx["callers"]), nb.MAX_CALLERS)
        self.assertEqual(ctx["callers_in_def_file"], 1)  # CFoo_Twice, shown with its file
        notes = " ".join(ctx["notes"])
        self.assertIn("2 more calling function(s) were left out", notes)
        self.assertIn("longer than", notes)
        self.assertIn("CBig_Run", notes)
        for c in ctx["callers"]:
            self.assertTrue(c["text"].rstrip().endswith("}"), c["label"])
            self.assertEqual(c["text"].count("{"), c["text"].count("}"))
        self.assertFalse(any(c["path"].startswith("src/lifted/") for c in ctx["callers"]))

    def test_long_defining_file_is_cut_to_the_function(self):
        files = {"src/game/CFoo/CFoo.cpp": FOO + "\n// padding\n" * (nb.DEF_FILE_MAX // 10)}
        ctx = nb.gather(FakeTree(files), "CFoo_GetCount")
        self.assertFalse(ctx["def_whole"])
        self.assertTrue(ctx["def_text"].startswith("// Returns the count."))
        self.assertIn("only the function itself is shown", " ".join(ctx["notes"]))


class Requests(unittest.TestCase):
    def build(self, kind="review", ttl="5m"):
        tree = FakeTree({"src/game/CFoo/CFoo.cpp": FOO, "src/game/CBar/CBar.cpp": BAR})
        its = items(("0x7100000300", "CFoo_Twice"), ("0x7100000200", "CBar_Use"), ("0x7100000100", "CFoo_GetCount"))
        return nb.build_requests(kind, its, lambda it: tree, members, ttl)

    def test_shape(self):
        reqs, meta = self.build()
        self.assertEqual([r["custom_id"] for r in reqs], ["rev-7100000200", "rev-7100000100", "rev-7100000300"])
        for r in reqs:
            p = r["params"]
            self.assertEqual(p["model"], "claude-opus-5-5")
            self.assertEqual(p["thinking"], {"type": "adaptive"})
            self.assertEqual(p["output_config"]["effort"], nb.EFFORT)
            self.assertEqual(p["output_config"]["format"]["type"], "json_schema")
            self.assertNotIn("tool_choice", p)
            self.assertNotIn("fallbacks", p)
            self.assertEqual(p["messages"][-1]["role"], "user")  # no assistant prefill
            self.assertEqual(len(p["messages"]), 1)
            self.assertIn("worse than keeping the placeholder", p["system"][0]["text"])
            self.assertIn("cache_control", p["system"][0])
            tail = p["messages"][0]["content"][-1]
            self.assertNotIn("cache_control", tail)  # what differs per function is after the last breakpoint
        # A class's requests are adjacent and share one cached block; a class of one gets no breakpoint.
        foo = [r for r in reqs if "CFoo" in r["params"]["messages"][0]["content"][1]["text"]]
        self.assertEqual(foo[0]["params"]["messages"][0]["content"][0], foo[1]["params"]["messages"][0]["content"][0])
        self.assertIn("cache_control", foo[0]["params"]["messages"][0]["content"][0])
        self.assertIn("iCount", foo[0]["params"]["messages"][0]["content"][0]["text"])
        bar = reqs[0]["params"]["messages"][0]["content"][0]
        self.assertNotIn("cache_control", bar)
        breakpoints = sum("cache_control" in b for b in reqs[1]["params"]["system"]
                          + reqs[1]["params"]["messages"][0]["content"])
        self.assertLessEqual(breakpoints, 4)
        self.assertEqual({m["custom_id"] for m in meta}, {r["custom_id"] for r in reqs})

    def test_review_sees_only_name_and_evidence(self):
        reqs, _ = self.build()
        tail = reqs[1]["params"]["messages"][0]["content"][-1]["text"]
        self.assertIn("Proposed name: CFoo_GetCount", tail)
        self.assertIn("Stated evidence: facts about CFoo_GetCount", tail)
        self.assertNotIn("verdict", tail.lower())

    def test_rules_name_the_fixed_role_verbs(self):
        # The first live propose run named destructors Dtor/DeletingDtor and initialisers StaticInit; the
        # project's names use Destroy, DestroyAndDelete, Construct and InitStatics.
        reqs, _ = self.build("propose")
        rules = reqs[0]["params"]["system"][0]["text"]
        for verb in ("_Construct", "_Destroy ", "_DestroyAndDelete", "_InitStatics"):
            self.assertIn(verb, rules)
        self.assertIn(nb.NAMING, nb.REVIEW_RULES)

    def test_propose_and_ttl(self):
        reqs, _ = self.build("propose", ttl="1h")
        p = reqs[1]["params"]
        self.assertEqual(p["output_config"]["format"]["schema"], nb.PROPOSE_SCHEMA)
        self.assertEqual(p["system"][0]["cache_control"], {"type": "ephemeral", "ttl": "1h"})
        self.assertIn("decline", p["messages"][0]["content"][-1]["text"])
        reqs, _ = self.build(ttl="off")
        self.assertFalse(any("cache_control" in json.dumps(r) for r in reqs))

    def test_estimate(self):
        reqs, _ = self.build()
        est = nb.estimate(reqs)
        self.assertEqual(est["requests"], 3)
        self.assertGreater(est["worst_dollars"], est["likely_dollars"])
        self.assertGreater(est["input_tokens"], 0)

    def test_max_tokens_sets_the_limit_and_the_worst_case(self):
        tree = FakeTree({"src/game/CFoo/CFoo.cpp": FOO})
        its = items(("0x7100000100", "CFoo_GetCount"))
        small, _ = nb.build_requests("review", its, lambda it: tree, members, max_tokens=4000)
        full, _ = nb.build_requests("review", its, lambda it: tree, members)
        self.assertEqual(small[0]["params"]["max_tokens"], 4000)
        self.assertEqual(full[0]["params"]["max_tokens"], nb.MAX_TOKENS)
        self.assertLess(nb.estimate(small)["worst_dollars"], nb.estimate(full)["worst_dollars"])


def succeeded(cid, payload, stop="end_turn", usage=None):
    return {"custom_id": cid, "result": {"type": "succeeded", "message": {
        "stop_reason": stop, "content": [{"type": "thinking", "thinking": ""},
                                         {"type": "text", "text": payload if isinstance(payload, str)
                                          else json.dumps(payload)}],
        "usage": usage or {"input_tokens": 100, "cache_creation_input_tokens": 0, "cache_read_input_tokens": 0,
                           "output_tokens": 50}}}}


class Parsing(unittest.TestCase):
    def test_ok(self):
        data, status = nb.parse_result(succeeded("a", {"verdict": "right", "evidence_true": True, "reason": "x"}),
                                       "review")
        self.assertEqual((data["verdict"], status), ("right", "ok"))

    def test_refusal_and_truncation_are_no_verdict(self):
        for stop in ("refusal", "max_tokens"):
            data, status = nb.parse_result(succeeded("a", '{"verdict": "ri', stop=stop), "review")
            self.assertIsNone(data)
            self.assertIn(stop, status)

    def test_errors_and_bad_answers(self):
        self.assertEqual(nb.parse_result({"custom_id": "a", "result": {"type": "errored", "error": {
            "type": "invalid_request"}}}, "review"), (None, "errored: invalid_request"))
        self.assertEqual(nb.parse_result({"custom_id": "a", "result": {"type": "expired"}}, "review")[1], "expired")
        self.assertIsNone(nb.parse_result(succeeded("a", "not json"), "review")[0])
        self.assertIsNone(nb.parse_result(succeeded("a", {"verdict": "maybe", "evidence_true": True,
                                                          "reason": ""}), "review")[0])
        self.assertEqual(nb.parse_result(succeeded("a", {"decision": "decline", "name": "", "evidence": "e",
                                                         "reason": "r"}), "propose")[1], "ok")


class FakeBatches:
    def __init__(self, results=(), status="ended"):
        self._results, self.status, self.created = list(results), status, []

    def create(self, requests):
        self.created.append(requests)
        return SimpleNamespace(id="msgbatch_test", processing_status="in_progress")

    def retrieve(self, bid):
        return SimpleNamespace(id=bid, processing_status=self.status, request_counts=SimpleNamespace(
            processing=0, succeeded=len(self._results), errored=0, canceled=0, expired=0))

    def results(self, bid):
        return iter(self._results)


def gate_ctx(files=None, wanted=(), callers=None, units=None):
    """A made-up tools/name_prefix_check.py context: CFoo (0x10 bytes) and CBar (0x40), no virtual tables."""
    cl = npc.load_classes([{"type": "CFoo", "kind": "class", "parent": "", "size": "0x10"},
                           {"type": "CBar", "kind": "class", "parent": "", "size": "0x40"}])
    units = units or {}
    return npc.Context(cl, npc.subclass_counts(cl), npc.Tables([], {}), npc.Sources(files or {}, set(wanted)), {},
                       lambda a: units.get(a), callers or {}, {})


def fake_client(batches):
    return SimpleNamespace(messages=SimpleNamespace(batches=batches))


class StateDir(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        state = Path(self.tmp.name) / "name_batch"
        self.patches = [mock.patch.object(nb, "STATE", state), mock.patch.object(nb, "LEDGER", state / "ledger.csv"),
                        mock.patch("sys.stdout", new_callable=io.StringIO)]
        for p in self.patches:
            p.start()

    def tearDown(self):
        for p in self.patches:
            p.stop()
        self.tmp.cleanup()

    def make_run(self, run, kind="review", n=3):
        tree = FakeTree({"src/game/CFoo/CFoo.cpp": FOO})
        its = items(*[(f"0x71000001{i:02x}", f"CFoo_Name{i}") for i in range(n)])
        reqs, meta = nb.build_requests(kind, its, lambda it: tree, members)
        return nb.write_run(run, kind, reqs, meta, {"ttl": "5m"})


class Budget(StateDir):
    def test_refuses_past_budget(self):
        self.make_run("r1")
        nb.LEDGER.parent.mkdir(parents=True, exist_ok=True)
        with nb.LEDGER.open("w", newline="", encoding="utf-8") as fh:
            w = csv.DictWriter(fh, fieldnames=nb.LEDGER_COLUMNS)
            w.writeheader()
            w.writerow({**{c: "0" for c in nb.LEDGER_COLUMNS}, "run": "old", "dollars": "179.99"})
        batches = FakeBatches()
        rc = nb.cmd_submit(SimpleNamespace(run="r1", budget=180.0), client=fake_client(batches))
        self.assertEqual(rc, 2)
        self.assertEqual(batches.created, [])
        self.assertFalse((nb.STATE / "r1" / "batch.json").exists())

    def test_pending_batches_count(self):
        self.make_run("r1")
        self.make_run("r2")
        batches = FakeBatches()
        self.assertEqual(nb.cmd_submit(SimpleNamespace(run="r1", budget=180.0), client=fake_client(batches)), 0)
        worst = json.loads((nb.STATE / "r1" / "batch.json").read_text())["worst_dollars"]
        rc = nb.cmd_submit(SimpleNamespace(run="r2", budget=worst * 1.5), client=fake_client(batches))
        self.assertEqual(rc, 2)
        self.assertEqual(len(batches.created), 1)
        sent = batches.created[0]
        self.assertEqual([r["custom_id"] for r in sent], [r["custom_id"] for r in
                                                          nb.read_jsonl(nb.STATE / "r1" / "requests.jsonl")])

    def test_no_double_submit(self):
        self.make_run("r1")
        batches = FakeBatches()
        nb.cmd_submit(SimpleNamespace(run="r1", budget=180.0), client=fake_client(batches))
        self.assertEqual(nb.cmd_submit(SimpleNamespace(run="r1", budget=180.0), client=fake_client(batches)), 1)


class FetchAndApply(StateDir):
    def fetch(self, results):
        nb.cmd_submit(SimpleNamespace(run="r1", budget=180.0), client=fake_client(FakeBatches()))
        return nb.cmd_fetch(SimpleNamespace(run="r1"), client=fake_client(FakeBatches(results)))

    def test_out_of_order_results(self):
        info = self.make_run("r1")
        ids = [m["custom_id"] for m in info["items"]]
        answers = {ids[0]: ("right", True), ids[1]: ("wrong", False), ids[2]: ("vague", True)}
        cached = {"input_tokens": 10, "cache_creation_input_tokens": 0, "cache_read_input_tokens": 900,
                  "output_tokens": 40}
        results = [succeeded(cid, {"verdict": v, "evidence_true": e, "reason": f"because {cid}"}, usage=cached)
                   for cid, (v, e) in reversed(list(answers.items()))]
        self.assertEqual(self.fetch(results), 0)
        with (nb.STATE / "r1" / "verdicts.csv").open(newline="", encoding="utf-8") as fh:
            rows = {r["custom_id"]: r for r in csv.DictReader(fh)}
        for cid, (v, e) in answers.items():
            self.assertEqual(rows[cid]["verdict"], v)
            self.assertEqual(rows[cid]["reason"], f"because {cid}")
            self.assertEqual(rows[cid]["evidence_true"], "yes" if e else "no")
        led = nb.ledger_rows()
        self.assertEqual(len(led), 1)
        self.assertEqual(led[0]["cache_reads_happened"], "yes")
        self.assertEqual(int(led[0]["cache_read_tokens"]), 2700)
        expect = 3 * (10 * 4.0 + 900 * 0.20 + 40 * 20.0) / 1e6 * 0.5
        self.assertAlmostEqual(float(led[0]["dollars"]), expect, places=4)

    def test_missing_and_refused(self):
        info = self.make_run("r1")
        ids = [m["custom_id"] for m in info["items"]]
        results = [succeeded(ids[2], "{", stop="refusal"),
                   succeeded(ids[0], {"verdict": "right", "evidence_true": True, "reason": "r"})]
        self.fetch(results)
        with (nb.STATE / "r1" / "verdicts.csv").open(newline="", encoding="utf-8") as fh:
            rows = {r["custom_id"]: r for r in csv.DictReader(fh)}
        self.assertEqual(rows[ids[0]]["verdict"], "right")
        self.assertEqual(rows[ids[1]]["status"], "missing from the results")
        self.assertIn("refusal", rows[ids[2]]["status"])
        self.assertEqual(rows[ids[2]]["verdict"], "")

    def test_apply_only_right_with_true_evidence(self):
        info = self.make_run("r1", n=4)
        ids = [m["custom_id"] for m in info["items"]]
        answers = [("right", True), ("right", False), ("vague", True), ("wrong", True)]
        self.fetch([succeeded(cid, {"verdict": v, "evidence_true": e, "reason": "r"})
                    for cid, (v, e) in zip(ids, answers)])
        calls = []

        def runner(addr, name, reason):
            calls.append((addr, name, reason))
            return SimpleNamespace(returncode=0, stdout="", stderr="")

        self.assertEqual(nb.cmd_apply(SimpleNamespace(run="r1"), runner=runner, gate=gate_ctx()), 0)
        first = info["items"][0]
        self.assertEqual(calls, [(first["address"], first["name"], first["evidence"])])
        report = (nb.STATE / "r1" / "apply.md").read_text(encoding="utf-8")
        self.assertIn("1 applied, 3 rejected", report)
        self.assertIn("per landed name", report)

    def test_empty_evidence_is_not_applied(self):
        # A live run had a proposal with an empty evidence line judged right and "true"; rename.py needs a reason.
        rows = [{"verdict": "right", "evidence_true": "yes", "stated_evidence": " "},
                {"verdict": "right", "evidence_true": "yes", "stated_evidence": "reads +0x10"}]
        applied, rejected, none = nb.choose(rows)
        self.assertEqual(applied, [rows[1]])
        self.assertEqual(rejected, [rows[0]])
        self.assertEqual(none, [])

    def test_proposals_feed_review(self):
        info = self.make_run("p1", kind="propose", n=2)
        ids = [m["custom_id"] for m in info["items"]]
        nb.cmd_submit(SimpleNamespace(run="p1", budget=180.0), client=fake_client(FakeBatches()))
        nb.cmd_fetch(SimpleNamespace(run="p1"), client=fake_client(FakeBatches([
            succeeded(ids[1], {"decision": "decline", "name": "", "evidence": "e", "reason": "r"}),
            succeeded(ids[0], {"decision": "name", "name": "CFoo_Count", "evidence": "reads iCount", "reason": "r"}),
        ])))
        trees = {}

        def factory(rev):
            return trees.setdefault(rev, FakeTree({"src/game/CFoo/CFoo.cpp": FOO}, rev))

        args = SimpleNamespace(run="r2", branch=None, proposals=str(nb.STATE / "p1" / "proposals.csv"),
                               dry_run=True, effort="high", cache_ttl="5m")
        self.assertEqual(nb.cmd_build_review(args, tree_factory=factory, members=members, gate=gate_ctx()), 0)
        reqs = nb.read_jsonl(nb.STATE / "r2" / "requests.jsonl")
        self.assertEqual(len(reqs), 1)
        tail = reqs[0]["params"]["messages"][0]["content"][-1]["text"]
        self.assertIn("Proposed name: CFoo_Count", tail)
        self.assertIn("Stated evidence: reads iCount", tail)
        self.assertNotIn("reason", tail.lower().replace("the reason", ""))
        meta = json.loads((nb.STATE / "r2" / "meta.json").read_text())
        self.assertEqual(meta["from_run"], "p1")


class Credentials(unittest.TestCase):
    def test_key_from_its_own_variable(self):
        seen = []
        client = nb.make_client({"DREAD_NAMES_API_KEY": "fake-test-value", "ANTHROPIC_API_KEY": "other"},
                                factory=lambda **kw: seen.append(kw) or "client")
        self.assertEqual(client, "client")
        self.assertEqual(seen, [{"api_key": "fake-test-value", "base_url": nb.OFFICIAL_BASE_URL}])

    def test_the_sdk_sees_none_of_its_own_variables_while_it_builds_the_client(self):
        seen = []
        others = {"ANTHROPIC_API_KEY": "fake-a", "ANTHROPIC_AUTH_TOKEN": "fake-b", "ANTHROPIC_PROFILE": "p",
                  "ANTHROPIC_CUSTOM_HEADERS": "X-Fake: 1", "ANTHROPIC_IDENTITY_TOKEN": "fake-c"}
        with mock.patch.dict(os.environ, {**others, "DREAD_NAMES_API_KEY": "fake-test-value"}):
            nb.make_client(factory=lambda **kw: seen.append(sorted(k for k in os.environ
                                                                    if k.startswith("ANTHROPIC_"))))
            after = {k: os.environ.get(k) for k in others}
        self.assertEqual(seen, [[]])
        self.assertEqual(after, others)           # put back once the client is built

    def test_no_fallback_and_value_not_shown(self):
        with self.assertRaises(SystemExit) as cm:
            nb.make_client({"ANTHROPIC_API_KEY": "fake-other-value"}, factory=lambda **kw: self.fail("built"))
        self.assertIn("DREAD_NAMES_API_KEY", str(cm.exception))
        self.assertNotIn("fake-other-value", str(cm.exception))


class Propose(StateDir):
    def test_unnamed_matched(self):
        files = {"src/game/CFoo/fn.cpp": "int fn_7100000100() { return fn_7100000200(); }\n"
                                         "int fn_7100000300() { return 1; }\nint fn_7100000400() { return 2; }\n",
                 "src/lifted/l.cpp": "void x() { fn_7100000400(); }\n"}
        statuses = {"fn_7100000100": "O", "fn_7100000200": "O", "fn_7100000300": "m", "fn_7100000400": "O"}
        found, skipped = nb.unnamed_matched("src/game/CFoo", FakeTree(files), statuses)
        self.assertEqual(found, ["fn_7100000100"])
        self.assertEqual(skipped, ["fn_7100000400"])

    POOL_FILES = {
        "src/game/CFoo/a.cpp": "int fn_7100000500() { return 1; }\n",
        "src/game/animtree/CNode/n.cpp": "int fn_7100000100() { return 1; }\n",
        "src/game/animtree/CNode/CSub/s.cpp": "int fn_7100000110() { return 1; }\n",
        "src/game/UnkThing/u.cpp": "int fn_7100000200() { return 1; }\n",
        "src/base/CRes/r.cpp": "int fn_7100000300() { return 1; }\nint fn_7100000310() { return 2; }\n",
        "src/base/UnkUnit7/x.cpp": "int fn_7100000400() { return 1; }\n",
        "src/game_lo/fn_7100000600.cpp": "int fn_7100000600() { return 1; }\n",
        "src/game_s1/UnkUnit9/y.cpp": "int fn_7100000700() { return 1; }\n",
        "src/lifted/CLift/l.cpp": "int fn_7100000800() { return 1; }\n",
    }

    def test_pool_directories(self):
        tree = FakeTree(self.POOL_FILES)
        self.assertEqual(nb.pool_directories(tree, 1),
                         ["src/game/CFoo", "src/game/animtree/CNode", "src/game/animtree/CNode/CSub"])
        self.assertEqual(nb.pool_directories(tree, 2), ["src/base/CRes"])
        self.assertEqual(nb.pool_directories(tree, 3),
                         ["src/base/UnkUnit7", "src/game/UnkThing", "src/game_lo", "src/game_s1",
                          "src/game_s1/UnkUnit9"])

    def test_pool_items_skip_limit_and_no_prefix(self):
        tree = FakeTree(self.POOL_FILES)
        statuses = {f"fn_7100000{a}": "O" for a in ("100", "110", "200", "300", "310", "400", "500", "600", "700")}
        items = nb.pool_items(tree, statuses, 1, 0, "r", skip={"0x7100000500"})
        # Each directory takes only its own files; the subdirectory is its own unit.
        self.assertEqual([(i["address"], i["class"]) for i in items],
                         [("0x7100000100", "CNode"), ("0x7100000110", "CSub")])
        items = nb.pool_items(tree, statuses, 2, 1, "r", skip=set())
        self.assertEqual(len(items), 2)  # a directory is never split by the limit, but the first is always taken
        items = nb.pool_items(tree, statuses, 3, 2, "r", skip=set())
        self.assertEqual([(i["address"], i["class"], i["unit"]) for i in items],
                         [("0x7100000200", "", "src/game/UnkThing"), ("0x7100000400", "", "src/base/UnkUnit7")])

    def test_unit_requests_ask_for_no_prefix(self):
        tree = FakeTree(self.POOL_FILES)
        it = {"address": "0x7100000600", "name": "fn_7100000600", "lookup": "fn_7100000600", "class": "",
              "unit": "src/game_lo", "rev": "r"}
        reqs, meta = nb.build_requests("propose", [it], lambda _: tree, members)
        content = reqs[0]["params"]["messages"][0]["content"]
        self.assertIn("Unit: src/game_lo", content[0]["text"])
        self.assertIn("with no class prefix", content[-1]["text"])
        self.assertEqual(meta[0]["unit"], "src/game_lo")
        rev = dict(it, name="CountLiveActors", evidence="counts entries")
        reqs, _ = nb.build_requests("review", [rev], lambda _: tree, members)
        self.assertIn("Unit: src/game_lo", reqs[0]["params"]["messages"][0]["content"][0]["text"])

    def test_build_propose_pool_skips_given_addresses(self):
        args = SimpleNamespace(run="pp", rev="r", pool=2, limit=0, classes=None, dry_run=True, effort="high",
                               cache_ttl="5m")
        statuses = {"fn_7100000300": "O", "fn_7100000310": "O"}
        self.assertEqual(nb.cmd_build_propose(args, tree_factory=lambda rev: FakeTree(self.POOL_FILES),
                                              members=members, statuses=statuses, skip={"0x7100000300"}), 0)
        meta = json.loads((nb.STATE / "pp" / "meta.json").read_text())
        self.assertEqual([m["address"] for m in meta["items"]], ["0x7100000310"])


class FixedVerbs(StateDir):
    def test_apply_holds_names_outside_the_fixed_verbs(self):
        for bad in ("CFoo_Dtor", "CFoo_DeletingDestructor", "CFoo_InitUnitStatics", "CFoo_StaticInit", "CFoo_Ctor"):
            self.assertTrue(nb.NOT_FIXED_VERB.search(bad), bad)
        for good in ("CFoo_Destroy", "CFoo_DestroyAndDelete", "CFoo_InitStatics", "CActor_Construct",
                     "CActorDef_FindPartById"):
            self.assertFalse(nb.NOT_FIXED_VERB.search(good), good)

    def test_unanchored_names(self):
        # No caller and only offsets: held. A string, a reflected member, a caller or a fixed role: not held.
        self.assertTrue(nb.unanchored("CFoo_ResetTimers", "clears +0x10 and +0x14", False, ["fTime"]))
        self.assertFalse(nb.unanchored("CFoo_ResetTimers", "clears fTime (+0x10)", False, ["fTime"]))
        self.assertFalse(nb.unanchored("CFoo_PlayIntro", 'sends "intro" to the timeline', False, []))
        self.assertFalse(nb.unanchored("CFoo_ResetTimers", "clears +0x10", True, []))
        self.assertFalse(nb.unanchored("CFoo_InitStatics", "sets +0x10", False, []))
        self.assertTrue(nb.unanchored("ResetTimerPair", "clears +0x10", False, []))


class Safety(StateDir):
    def write_ledger(self, *rows):
        nb.LEDGER.parent.mkdir(parents=True, exist_ok=True)
        with nb.LEDGER.open("w", newline="", encoding="utf-8") as fh:
            w = csv.DictWriter(fh, fieldnames=nb.LEDGER_COLUMNS)
            w.writeheader()
            for r in rows:
                w.writerow({**{c: "0" for c in nb.LEDGER_COLUMNS}, **r})

    def test_intent_is_written_before_create(self):
        self.make_run("r1")

        class Timeout(FakeBatches):
            def create(self, requests):
                raise TimeoutError("read timed out")

        with self.assertRaises(TimeoutError):
            nb.cmd_submit(SimpleNamespace(run="r1", budget=180.0), client=fake_client(Timeout()))
        self.assertTrue((nb.STATE / "r1" / "intent.json").exists())
        self.assertFalse((nb.STATE / "r1" / "batch.json").exists())
        worst = json.loads((nb.STATE / "r1" / "intent.json").read_text())["worst_dollars"]
        self.assertAlmostEqual(nb.committed_spend()[1], worst)   # still counted as pending
        self.assertEqual(nb.cmd_submit(SimpleNamespace(run="r1", budget=180.0),
                                       client=fake_client(FakeBatches())), 1)

    def test_reconcile_reports_unknown_batches(self):
        self.write_ledger({"run": "old", "batch_id": "msgbatch_known", "dollars": "1"})

        class Listing(FakeBatches):
            def list(self, limit=100):
                counts = SimpleNamespace(processing=0, succeeded=1, errored=0, canceled=0, expired=0)
                return iter([SimpleNamespace(id=i, processing_status="ended", request_counts=counts, created_at="t")
                             for i in ("msgbatch_known", "msgbatch_orphan")])

        out = io.StringIO()
        with mock.patch("sys.stdout", out):
            nb.cmd_reconcile(SimpleNamespace(), client=fake_client(Listing([succeeded("a", "{}")])))
        text = out.getvalue()
        self.assertIn("msgbatch_orphan", text)
        self.assertNotIn("not in the ledger: msgbatch_known", text)
        self.assertIn("1 not in the ledger", text)

    def test_lock_blocks_a_second_submit(self):
        self.make_run("r1")
        batches = FakeBatches()
        with nb.SubmitLock():
            with self.assertRaises(SystemExit):
                nb.cmd_submit(SimpleNamespace(run="r1", budget=180.0), client=fake_client(batches),
                              lock=nb.SubmitLock(wait=0))
        self.assertEqual(batches.created, [])
        self.assertFalse((nb.STATE / "submit.lock").exists())

    def test_reused_run_name_is_counted(self):
        self.write_ledger({"run": "r1", "batch_id": "msgbatch_first", "dollars": "5"})
        d = nb.STATE / "r1"
        d.mkdir(parents=True)
        (d / "batch.json").write_text(json.dumps({"id": "msgbatch_second", "worst_dollars": 7}))
        self.assertEqual(nb.committed_spend(), (5.0, 7.0))
        nb.append_ledger({**{c: "0" for c in nb.LEDGER_COLUMNS}, "run": "r1", "batch_id": "msgbatch_second",
                          "dollars": "3"})
        self.assertEqual(len(nb.ledger_rows()), 2)

    def test_member_cap_applies_here_too(self):
        self.make_run("m1")
        meta = nb.STATE / "m1" / "meta.json"
        info = json.loads(meta.read_text())
        info["kind"] = "member-propose"
        meta.write_text(json.dumps(info))
        self.write_ledger({"run": "mem-old", "kind": "member-propose", "batch_id": "b0", "dollars": "39.99"})
        batches = FakeBatches()
        self.assertEqual(nb.cmd_submit(SimpleNamespace(run="m1", budget=180.0), client=fake_client(batches)), 2)
        self.assertEqual(batches.created, [])

    def test_a_match_run_submitted_here_meets_its_pool_cap(self):
        self.make_run("match-a")
        meta = nb.STATE / "match-a" / "meta.json"
        meta.write_text(json.dumps({**json.loads(meta.read_text()), "kind": "match-clean"}))
        cap = nb.KIND_CAPS["match-clean"]
        self.write_ledger({"run": "match-old", "kind": "match-clean", "batch_id": "b0", "dollars": str(cap - 0.01)},
                          {"run": "fd-old", "kind": "match-first", "batch_id": "b1", "dollars": "1"})
        batches = FakeBatches()
        self.assertEqual(nb.cmd_submit(SimpleNamespace(run="match-a", budget=1000.0), client=fake_client(batches)), 2)
        self.assertEqual(batches.created, [])
        self.assertIn("over the match-clean cap", sys.stdout.getvalue())
        self.assertEqual(nb.kind_cap("match-first"), ("match-first", nb.KIND_CAPS["match-first"]))
        self.assertEqual(nb.kind_cap("member-review"), ("member", nb.MEMBER_CAP))
        self.assertIsNone(nb.kind_cap("review"))

    def test_the_submitted_check_is_made_under_the_lock(self):
        self.make_run("r1")
        batches = FakeBatches()

        class Racing:
            """Another process submits the run while this one waits for the lock."""
            def __enter__(self):
                (nb.STATE / "r1" / "batch.json").write_text(json.dumps({"id": "msgbatch_other", "worst_dollars": 1}))
                return self

            def __exit__(self, *exc):
                return False
        self.assertEqual(nb.cmd_submit(SimpleNamespace(run="r1", budget=180.0), client=fake_client(batches),
                                       lock=Racing()), 1)
        self.assertEqual(batches.created, [])

    def test_a_proposed_name_starting_with_a_dash_never_reaches_rename(self):
        tree = FakeTree({"src/game/CFoo/CFoo.cpp": FOO})
        its = items(("0x7100000100", "--revert"), ("0x7100000101", "CFoo_Name1"))
        reqs, meta = nb.build_requests("review", its, lambda it: tree, members)
        info = nb.write_run("r1", "review", reqs, meta, {"ttl": "5m"})
        nb.cmd_submit(SimpleNamespace(run="r1", budget=180.0), client=fake_client(FakeBatches()))
        nb.cmd_fetch(SimpleNamespace(run="r1"), client=fake_client(FakeBatches(
            [succeeded(m["custom_id"], {"verdict": "right", "evidence_true": True, "reason": "r"})
             for m in info["items"]])))
        calls = []

        def runner(addr, name, reason):
            calls.append(name)
            return SimpleNamespace(returncode=0, stdout="", stderr="")
        self.assertEqual(nb.cmd_apply(SimpleNamespace(run="r1"), runner=runner, named={}, gate=gate_ctx()), 0)
        self.assertEqual(calls, ["CFoo_Name1"])
        self.assertIn("the name starts with `-`", (nb.STATE / "r1" / "apply.md").read_text(encoding="utf-8"))

    def test_rename_command_keeps_the_name_and_the_reason_out_of_the_options(self):
        cmd = nb.rename_command("0x7100000100", "CFoo_Name", "-from a string")
        self.assertEqual(cmd[2:], ["--reason=-from a string", "--", "0x7100000100", "CFoo_Name"])

    def test_apply_refuses_edited_verdicts_and_holds_taken_addresses(self):
        info = self.make_run("r1", n=2)
        ids = [m["custom_id"] for m in info["items"]]
        nb.cmd_submit(SimpleNamespace(run="r1", budget=180.0), client=fake_client(FakeBatches()))
        nb.cmd_fetch(SimpleNamespace(run="r1"), client=fake_client(FakeBatches(
            [succeeded(cid, {"verdict": "right", "evidence_true": True, "reason": "r"}) for cid in ids])))
        calls = []

        def runner(addr, name, reason):
            calls.append(addr)
            return SimpleNamespace(returncode=0, stdout="", stderr="")

        # Another run approved the first address: held and listed.
        other = nb.STATE / "r0"
        other.mkdir()
        with (other / "verdicts.csv").open("w", newline="", encoding="utf-8") as fh:
            w = csv.DictWriter(fh, fieldnames=nb.VERDICT_COLUMNS)
            w.writeheader()
            w.writerow({**{c: "" for c in nb.VERDICT_COLUMNS}, "address": info["items"][0]["address"],
                        "name": "CFoo_Other", "verdict": "right", "evidence_true": "yes", "stated_evidence": "e"})
        self.assertEqual(nb.cmd_apply(SimpleNamespace(run="r1"), runner=runner, named={}, gate=gate_ctx()), 0)
        self.assertEqual(calls, [info["items"][1]["address"]])
        self.assertIn("approved by run `r0`", (nb.STATE / "r1" / "apply.md").read_text(encoding="utf-8"))
        # An edited verdicts.csv no longer matches results.jsonl: refused, nothing renamed.
        vpath = nb.STATE / "r1" / "verdicts.csv"
        vpath.write_text(vpath.read_text(encoding="utf-8").replace(",right,", ",wrong,", 1), encoding="utf-8")
        calls.clear()
        self.assertEqual(nb.cmd_apply(SimpleNamespace(run="r1"), runner=runner, named={}, gate=gate_ctx()), 1)
        self.assertEqual(calls, [])

    def test_qualified_lookup_does_not_take_another_class(self):
        text = ("void CBar::Update() { Tick(); }\n"
                "struct CFoo { void Update() { Tock(); } };\n"
                "void Run(CBar* b) { CBar::Update(); }\n")
        span = nb.find_definition(text, "CFoo::Update")
        self.assertIn("Tock", text[span[0]:span[1]])
        span = nb.find_definition(text, "CBar::Update")
        self.assertIn("Tick", text[span[0]:span[1]])
        self.assertIsNone(nb.find_definition("void CBar::Update() {}\n", "CFoo::Update"))
        self.assertEqual(nb.callers_in("void Run() { CBar::Update(); }\n", "CFoo::Update"), [])
        self.assertEqual(len(nb.callers_in("void Run() { CFoo::Update(); }\n", "CFoo::Update")), 1)

    def test_key_is_stripped_and_base_url_checked(self):
        seen = []
        nb.make_client({"DREAD_NAMES_API_KEY": "  fake-test-value\n"}, factory=lambda **kw: seen.append(kw))
        self.assertEqual(seen, [{"api_key": "fake-test-value", "base_url": nb.OFFICIAL_BASE_URL}])
        nb.make_client({"DREAD_NAMES_API_KEY": "k", "ANTHROPIC_BASE_URL": "https://api.anthropic.com/"},
                       factory=lambda **kw: "ok")
        with self.assertRaises(SystemExit) as cm:
            nb.make_client({"DREAD_NAMES_API_KEY": "fake-secret", "ANTHROPIC_BASE_URL": "https://proxy.example/v1"},
                           factory=lambda **kw: self.fail("built"))
        self.assertIn("proxy.example", str(cm.exception))
        self.assertNotIn("fake-secret", str(cm.exception))


# The class-prefix gate (Brief E): made-up sources whose placeholders give each evidence class.
GATED = """\
struct UnkView {
    int a;  // 0x0
    int b;  // 0x8
};
struct UnkList;

void fn_7100000100(CFoo* self) { self->field_0x8 = 0; }
void fn_7100000200(UnkList* list, int n) { (void)list; (void)n; }
void fn_7100000300(UnkView* self) { self->field_0x8 = 1; }
void fn_7100000400(UnkView* self) { self->field_0x4 = 2; }
"""
GATED_FILES = {"src/game/CFoo/CFoo.cpp": GATED}
PLACEHOLDERS = ("fn_7100000100", "fn_7100000200", "fn_7100000300", "fn_7100000400")


class PrefixGate(StateDir):
    def ctx(self):
        return gate_ctx(GATED_FILES, PLACEHOLDERS, callers={0x7100000300: [0x7100000900]},
                        units={0x7100000900: (12, None, ["CBar"])})

    def proposals(self, run, rows, second=False):
        d = nb.STATE / run
        d.mkdir(parents=True)
        with (d / "proposals.csv").open("w", newline="", encoding="utf-8") as fh:
            w = csv.DictWriter(fh, fieldnames=nb.PROPOSAL_COLUMNS, lineterminator="\n")
            w.writeheader()
            for addr, name in rows:
                w.writerow({"custom_id": f"prop-{addr[2:]}", "address": addr, "placeholder": f"fn_{addr[2:]}",
                            "class": "CFoo", "rev": "r", "decision": "name", "name": name,
                            "evidence": f"facts about {name} (reads iCount)", "reason": "r", "status": "ok",
                            "unit": ""})
        (d / "meta.json").write_text(json.dumps({"kind": "propose", "items": [],
                                                 **({"second_of": "r0"} if second else {})}))
        return d / "proposals.csv"

    def build(self, run, proposals):
        args = SimpleNamespace(run=run, branch=None, proposals=str(proposals), dry_run=True, effort="high",
                               cache_ttl="5m", version=None)
        return nb.cmd_build_review(args, tree_factory=lambda rev: FakeTree(GATED_FILES, rev), members=members,
                                   gate=self.ctx())

    ROWS = [("0x7100000100", "CFoo_ClearCount"),      # (b): typed CFoo*, reaches 0x9 of 0x10
            ("0x7100000200", "CFoo_ReserveEntries"),  # (d) with container-verb: rejected
            ("0x7100000300", "CFoo_SetFlag"),         # (d), view fits: evidence review
            ("0x7100000400", "SetViewWord")]          # no class prefix: reviewed as before

    def test_gate_of_each_class(self):
        row = lambda ev, *flags: npc.Row(0x10, "CFoo_X", "CFoo", ev, list(flags))
        self.assertEqual(nb.gate_of(None)[0], "none")
        for ev in ("a", "b", "c", "ab"):
            self.assertEqual(nb.gate_of(row(ev, "container-verb"))[0], "review")   # evidence outranks flags
        self.assertEqual(nb.gate_of(row("d", "view-fits"))[0], "evidence")
        self.assertEqual(nb.gate_of(row("d", "no-caller-in-unit(3)", "no-definition"))[0], "evidence")
        for flag in ("container-verb", "container-ctor", "view-unsized", "exceeds-class-size(0x20>0x10)",
                     "table-conflict:CBar", "typed-as:CBar", "more-tables-than-subclasses(3>1)", "ambiguous-class(2)"):
            gate, why = nb.gate_of(row("d", "in-table", flag))
            self.assertEqual(gate, "reject", flag)
            self.assertIn(flag, why)

    def test_proposals_are_classified_with_one_index_per_run(self):
        built = []

        def context(version, defined_as):
            built.append((version, defined_as))
            return self.ctx()

        args = SimpleNamespace(run="r1", branch=None, proposals=str(self.proposals("p1", self.ROWS)), dry_run=True,
                               effort="high", cache_ttl="5m", version="2.1.0")
        with mock.patch.object(nb, "gate_context", context):
            self.assertEqual(nb.cmd_build_review(args, tree_factory=lambda rev: FakeTree(GATED_FILES, rev),
                                                 members=members), 0)
        self.assertEqual(built, [("2.1.0", set(PLACEHOLDERS))])
        meta = json.loads((nb.STATE / "r1" / "meta.json").read_text())
        self.assertEqual({m["address"]: m["evidence_class"] for m in meta["items"]},
                         {"0x7100000100": "b", "0x7100000300": "d", "0x7100000400": "none"})
        self.assertEqual(meta["gate"], {"a": 0, "b": 1, "c": 0, "d": 2, "none": 1, "rejected": 1,
                                        "evidence_review": 1, "second_offered": 1})

    def test_a_proposal_without_version_is_refused(self):
        args = SimpleNamespace(run="r1", branch=None, proposals=str(self.proposals("p1", self.ROWS)), dry_run=True,
                               effort="high", cache_ttl="5m", version=None)
        with self.assertRaises(SystemExit):
            nb.cmd_build_review(args, tree_factory=lambda rev: FakeTree(GATED_FILES, rev), members=members)

    def test_rejected_before_review_recorded_and_offered_a_second_proposal(self):
        self.assertEqual(self.build("r1", self.proposals("p1", self.ROWS)), 0)
        reqs = nb.read_jsonl(nb.STATE / "r1" / "requests.jsonl")
        self.assertEqual(len(reqs), 3)
        self.assertNotIn("rev-7100000200", [r["custom_id"] for r in reqs])
        with (nb.STATE / "r1" / "gate.csv").open(newline="", encoding="utf-8") as fh:
            gate = {r["address"]: r for r in csv.DictReader(fh)}
        self.assertEqual(gate["0x7100000200"]["gate"], "reject")
        self.assertIn("container-verb", gate["0x7100000200"]["reason"])
        self.assertIn("offered a second proposal", gate["0x7100000200"]["reason"])
        self.assertEqual(gate["0x7100000300"]["gate"], "evidence")
        meta = json.loads((nb.STATE / "r1" / "meta.json").read_text())
        self.assertEqual(meta["second_run"], "r1-second")
        self.assertEqual([r["address"] for r in meta["rejected"]], ["0x7100000200"])
        second = nb.read_jsonl(nb.STATE / "r1-second" / "requests.jsonl")
        self.assertEqual([r["custom_id"] for r in second], ["prop-7100000200"])
        text = second[0]["params"]["messages"][0]["content"][-1]["text"]
        self.assertIn("A first proposal, CFoo_ReserveEntries, was rejected before review", text)
        self.assertIn("no class prefix", text)
        self.assertIn("container's own operation", text)
        self.assertIn("decline", text)
        smeta = json.loads((nb.STATE / "r1-second" / "meta.json").read_text())
        self.assertEqual((smeta["kind"], smeta["second_of"], smeta["first_run"]), ("propose", "r1", "p1"))

    def test_a_second_proposal_goes_through_the_same_gate_and_gets_no_third(self):
        rows = [("0x7100000200", "CFoo_ReserveSlots"), ("0x7100000400", "ReserveEntryList")]
        self.assertEqual(self.build("r2", self.proposals("r1-second", rows, second=True)), 0)
        meta = json.loads((nb.STATE / "r2" / "meta.json").read_text())
        self.assertEqual(meta["gate"]["rejected"], 1)
        self.assertEqual(meta["gate"]["second_offered"], 0)
        self.assertNotIn("second_run", meta)
        self.assertFalse((nb.STATE / "r2-second").exists())
        self.assertEqual([m["address"] for m in meta["items"]], ["0x7100000400"])
        self.assertTrue(meta["items"][0]["second"])
        self.assertIn("not offered again", (nb.STATE / "r2" / "gate.csv").read_text(encoding="utf-8"))

    def test_class_d_review_shows_the_evidence_and_asks_for_this(self):
        self.build("r1", self.proposals("p1", self.ROWS))
        reqs = {r["custom_id"]: r for r in nb.read_jsonl(nb.STATE / "r1" / "requests.jsonl")}
        d = reqs["rev-7100000300"]["params"]
        text = d["messages"][0]["content"][-1]["text"]
        self.assertIn("Evidence check", text)
        self.assertIn("CFoo's reflected size: 0x10 bytes", text)
        self.assertIn("`UnkView *`; its view shows offsets up to 0x9", text)
        self.assertIn("1 direct caller(s), in unit 12 (CBar)", text)
        self.assertIn("flags: view-fits", text)
        self.assertIn("say in `about_this`", text)
        schema = d["output_config"]["format"]["schema"]
        self.assertEqual(sorted(schema["properties"])[0], "about_this")   # first, even with the keys sorted
        self.assertEqual(list(schema["properties"])[0], "about_this")
        self.assertIn("about_this", schema["required"])
        # Classes (a) to (c), and a name with no class prefix, are reviewed as before.
        for cid in ("rev-7100000100", "rev-7100000400"):
            p = reqs[cid]["params"]
            self.assertNotIn("Evidence check", p["messages"][0]["content"][-1]["text"])
            self.assertEqual(p["output_config"]["format"]["schema"], nb.REVIEW_SCHEMA)

    def test_right_without_this_counts_as_vague(self):
        self.build("r1", self.proposals("p1", self.ROWS))
        nb.cmd_submit(SimpleNamespace(run="r1", budget=180.0), client=fake_client(FakeBatches()))
        nb.cmd_fetch(SimpleNamespace(run="r1"), client=fake_client(FakeBatches([
            succeeded("rev-7100000300", {"about_this": "  ", "verdict": "right", "evidence_true": True, "reason": "ok"}),
            succeeded("rev-7100000100", {"verdict": "right", "evidence_true": True, "reason": "ok"}),
            succeeded("rev-7100000400", {"verdict": "right", "evidence_true": True, "reason": "ok"}),
        ])))
        with (nb.STATE / "r1" / "verdicts.csv").open(newline="", encoding="utf-8") as fh:
            rows = {r["address"]: r for r in csv.DictReader(fh)}
        self.assertEqual(rows["0x7100000300"]["verdict"], "vague")
        self.assertIn("without saying what `this` is", rows["0x7100000300"]["reason"])
        self.assertEqual(rows["0x7100000100"]["verdict"], "right")   # not class d: no statement needed
        info = json.loads((nb.STATE / "r1" / "meta.json").read_text())
        good = [succeeded("rev-7100000300", {"about_this": "a CFoo: callers pass their CFoo", "verdict": "right",
                                             "evidence_true": True, "reason": "ok"})]
        self.assertEqual(nb.rows_from_results(info, good, "review")[0][1]["verdict"], "right")

    def test_apply_refuses_a_name_in_the_reject_set_whatever_the_verdict(self):
        reqs, meta = nb.build_requests("review", [
            {"address": "0x7100000100", "name": "CFoo_ClearCount", "lookup": "fn_7100000100", "class": "CFoo",
             "evidence": "clears iCount", "rev": "r"},
            {"address": "0x7100000200", "name": "CFoo_ReserveEntries", "lookup": "fn_7100000200", "class": "CFoo",
             "evidence": "reserves iCount entries", "rev": "r", "second": True}],
            lambda it: FakeTree(GATED_FILES), members)
        nb.write_run("r1", "review", reqs, meta, {"ttl": "5m", "gate": {"a": 0, "b": 1, "c": 0, "d": 1, "none": 0,
                                                                       "rejected": 0, "second_offered": 0}})
        nb.cmd_submit(SimpleNamespace(run="r1", budget=180.0), client=fake_client(FakeBatches()))
        nb.cmd_fetch(SimpleNamespace(run="r1"), client=fake_client(FakeBatches([
            succeeded(m["custom_id"], {"verdict": "right", "evidence_true": True, "reason": "ok"}) for m in meta])))
        calls = []

        def runner(addr, name, reason):
            calls.append(name)
            return SimpleNamespace(returncode=0, stdout="", stderr="")

        self.assertEqual(nb.cmd_apply(SimpleNamespace(run="r1"), runner=runner, named={}, gate=self.ctx()), 0)
        self.assertEqual(calls, ["CFoo_ClearCount"])
        report = (nb.STATE / "r1" / "apply.md").read_text(encoding="utf-8")
        self.assertIn("refused by the class-prefix gate at apply", report)
        self.assertIn("`CFoo_ReserveEntries`: no evidence", report)
        self.assertIn("Class-prefix gate: a 0, b 1, c 0, d 1, none 0", report)
        applied = json.loads((nb.STATE / "r1" / "applied.json").read_text())
        self.assertEqual(applied, {"landed": 1, "second_landed": 0, "refused_by_gate": 1})

    def test_apply_without_version_is_refused(self):
        self.make_run("r1", n=1)
        info = json.loads((nb.STATE / "r1" / "meta.json").read_text())
        nb.cmd_submit(SimpleNamespace(run="r1", budget=180.0), client=fake_client(FakeBatches()))
        nb.cmd_fetch(SimpleNamespace(run="r1"), client=fake_client(FakeBatches([
            succeeded(info["items"][0]["custom_id"], {"verdict": "right", "evidence_true": True, "reason": "r"})])))
        with self.assertRaises(SystemExit):
            nb.cmd_apply(SimpleNamespace(run="r1"), runner=lambda *a: self.fail("renamed"), named={})

    def test_cost_and_summaries_count_classes_rejections_and_landed_seconds(self):
        self.build("r1", self.proposals("p1", self.ROWS))
        out = sys.stdout.getvalue()
        self.assertIn("gate: a 0, b 1, c 0, d 2, none 1; rejected before review 1, evidence review 1, second "
                      "proposals offered 1", out)
        (nb.STATE / "r1" / "applied.json").write_text(json.dumps({"landed": 2, "second_landed": 1}))
        nb.append_ledger({**{c: "0" for c in nb.LEDGER_COLUMNS}, "run": "r1", "kind": "review", "batch_id": "b1"})
        sys.stdout.seek(0)
        sys.stdout.truncate()
        nb.cmd_cost(SimpleNamespace())
        self.assertIn("gate: a 0, b 1, c 0, d 2, none 1; rejected before review 1, second proposals offered 1, "
                      "second proposals landed 1", sys.stdout.getvalue())


if __name__ == "__main__":
    unittest.main()
