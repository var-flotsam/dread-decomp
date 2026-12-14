"""The judgment cache of a full re-judge and its scheduler (tools/equiv_test.py --cache, tools/equiv_audit.py run
--cache, --parallel-gb): a fingerprint that moves with every input of a verdict, a store that fails open to judging,
and a cached run that reaches the verdicts a full one does (synthetic inputs, no game files)."""
import dataclasses
import datetime
import importlib.util
import json
import pickle
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest import mock

from tools.tests import _path  # noqa: F401
import equiv_audit
import equiv_test


def word(w: int) -> bytes:
    return w.to_bytes(4, "little")


ARGS = SimpleNamespace(budget=60.0, cross_check_memory=None)
MAIN = {"commit": "c0", "ref": equiv_audit.MAIN_REF, "event": "schedule"}
BRANCH = {"commit": "c1", "ref": "refs/heads/claude/x", "event": "workflow_dispatch"}
ROW = {"address": "0x1000", "file": "src/a.cpp", "digest": "a3:d", "kind": "regalloc", "similarity": 98.0,
       "size": 8}
COMMITTED = {"digest": "a3:d", "verdict": "proved", "rules": "14", "proof": "walk", "crosscheck": "agrees"}


def proved(a=0x1000, digest="a3:d", fp="f"):
    return {"address": f"{a:#x}", "file": "src/a.cpp", "digest": digest, "verdict": "proved",
            "rules": str(equiv_test.RULES), "proof": sorted(equiv_test.PROOFS)[0],
            "crosscheck": sorted(equiv_test.CROSSCHECKS)[0], "fingerprint": fp, "detail": "d"}


class Fingerprint(unittest.TestCase):
    def fp(self, row=ROW, committed=COMMITTED, text="int f();", ll="define i32 @f()", args=ARGS, any_kind=False):
        return equiv_test.row_fingerprint(row, committed, text, ll, args, any_kind)

    def test_the_same_inputs_give_the_same_fingerprint(self):
        self.assertEqual(self.fp(), self.fp())
        self.assertEqual(equiv_test.fingerprint({"a": {1, 2}, "b": [1]}),
                         equiv_test.fingerprint({"b": [1], "a": {2, 1}}))   # (order is not an input)

    def test_every_input_of_a_verdict_moves_it(self):
        base = self.fp()
        changed = [
            self.fp(row={**ROW, "digest": "a3:e"}), self.fp(row={**ROW, "kind": "other"}),
            self.fp(row={**ROW, "similarity": 97.0}), self.fp(row={**ROW, "file": "src/b.cpp"}),
            self.fp(committed={**COMMITTED, "verdict": "behaves"}), self.fp(committed={**COMMITTED, "rules": "13"}),
            self.fp(committed={**COMMITTED, "crosscheck": "x"}), self.fp(committed=None),
            self.fp(text="int f(); // header changed"), self.fp(ll="define i64 @f()"), self.fp(ll=None),
            self.fp(args=SimpleNamespace(budget=120.0, cross_check_memory=None)),
            self.fp(args=SimpleNamespace(budget=60.0, cross_check_memory=2048)), self.fp(any_kind=True)]
        with mock.patch.object(equiv_test, "RULES", equiv_test.RULES + 1):
            changed.append(self.fp())
        with mock.patch.object(equiv_test, "DIGEST", "a9"):
            changed.append(self.fp())
        with mock.patch.dict(equiv_test.SIGNATURES, {0x1000: ("i32", ("i32",))}):
            changed.append(self.fp())
        with mock.patch.dict(equiv_test.PARAMS, {0x1000: frozenset({"x0"})}):
            changed.append(self.fp())
        with mock.patch.dict(equiv_test.RESULT_SIZES, {0x1000: 16}):
            changed.append(self.fp())
        with mock.patch.object(equiv_test, "TCE", not equiv_test.TCE):
            changed.append(self.fp())
        with mock.patch.dict(equiv_test.ORIGINAL_PARTS, {0x1000: {"original": "x"}}):
            changed.append(self.fp())
        with mock.patch.object(equiv_test, "KILL", not equiv_test.KILL):
            changed.append(self.fp())
        with mock.patch.object(equiv_test, "RESOLVER", "another label or clone"):
            changed.append(self.fp())
        for i, fp in enumerate(changed):
            self.assertNotEqual(fp, base, i)
        self.assertEqual(len(set(changed)), len(changed))

    def test_a_dataclass_is_read_field_by_field(self):
        @dataclasses.dataclass
        class Facts:
            ret: int
            args: frozenset
        self.assertEqual(equiv_test.fingerprint(Facts(1, frozenset({1, 2}))),
                         equiv_test.fingerprint(Facts(1, frozenset({2, 1}))))
        self.assertNotEqual(equiv_test.fingerprint(Facts(1, frozenset({1}))),
                            equiv_test.fingerprint(Facts(2, frozenset({1}))))


class BranchTargets(unittest.TestCase):
    def test_direct_branches_out_of_the_function_are_its_callees(self):
        a = 0x1000
        code = b"".join([
            word(0x94000000 | 0x10),                 # BL +0x40 (out)
            word(0x17FFFFFF),                        # B -4 (in: the function's first word)
            word(0x54000000 | (0x20 << 5)),          # B.EQ +0x80 (out)
            word(0xB4000000 | (0x7FFFF << 5)),       # CBZ X0, -4 (in)
            word(0x36000000 | (0x3FFF << 5)),        # TBZ W0, #0, -4 (in)
            word(0x37000000 | (0x10 << 5)),          # TBNZ W0, #0, +0x40 (out)
            word(0xD65F03C0)])                       # RET
        self.assertEqual(equiv_test.branch_targets(code, a), sorted([a + 0x40, a + 8 + 0x80, a + 20 + 0x40]))


class ReadCache(unittest.TestCase):
    def test_a_file_that_cannot_be_read_or_parsed_is_empty(self):
        with tempfile.TemporaryDirectory() as tmp:
            p = Path(tmp) / "c.jsonl"
            self.assertEqual(equiv_test.read_cache(p), {})
            p.write_text("[not json", encoding="utf-8")
            self.assertEqual(equiv_test.read_cache(p), {})
            p.write_bytes(b"\xff\xfe\x00")
            self.assertEqual(equiv_test.read_cache(p), {})

    def test_an_entry_without_its_fields_is_left_out_and_a_half_line_skipped(self):
        with tempfile.TemporaryDirectory() as tmp:
            p = Path(tmp) / "c.jsonl"
            good = proved(0x10)
            p.write_text("\n".join([json.dumps(good), json.dumps({**proved(0x20), "fingerprint": ""}),
                                    json.dumps({**proved(0x30), "digest": None}), json.dumps(["x"]),
                                    json.dumps({**proved(0x40), "address": "zz"}), '{"address": "0x50", "fin']),
                         encoding="utf-8")
            self.assertEqual(equiv_test.read_cache(p), {0x10: good})


class CacheHit(unittest.TestCase):
    PART = {"original": "o", "pcode": "p", "snapshot": "s", "facts": "f"}

    def hit(self, entry, fp="f", digest="a3:d", part=PART, resolver="r"):
        with mock.patch.object(equiv_test, "CACHE", {0x1000: entry}), \
                mock.patch.object(equiv_test, "RESOLVER", resolver), \
                mock.patch.dict(equiv_test.ORIGINAL_PARTS, {0x1000: part} if part is not None else {}):
            if part is None:
                equiv_test.ORIGINAL_PARTS.pop(0x1000, None)
            return equiv_test.cache_hit(0x1000, fp, digest)

    def test_the_same_fingerprint_and_digest_take_the_verdict_marked_cached(self):
        got = self.hit({**proved(), "peak_mb": 900, "seconds": 3.0})
        self.assertTrue(got["cached"])
        self.assertEqual(got["verdict"], "proved")
        self.assertNotIn("peak_mb", got)

    def test_anything_else_is_judged(self):
        self.assertIsNone(self.hit(proved(), fp="g"))
        self.assertIsNone(self.hit(proved(), digest="a3:e"))
        self.assertIsNone(self.hit({**proved(), "limit": "time"}))
        self.assertIsNone(self.hit({**proved(), "prove_only": True}))
        self.assertIsNone(self.hit({**proved(), "rules": str(equiv_test.RULES - 1)}))   # (evidence_ok())
        self.assertIsNone(self.hit({**proved(), "proof": ""}))
        self.assertIsNone(self.hit({**proved(), "verdict": "inconclusive", "proof": "", "crosscheck": ""}))
        with mock.patch.object(equiv_test, "CACHE", None):
            self.assertIsNone(equiv_test.cache_hit(0x1000, "f", "a3:d"))

    def test_an_original_side_that_could_not_be_read_is_judged(self):
        self.assertIsNotNone(self.hit(proved()))
        self.assertIsNone(self.hit(proved(), part=None))                                  # (never prepared)
        self.assertIsNone(self.hit(proved(), part={**self.PART, "original": equiv_test.ABSENT}))
        self.assertIsNone(self.hit(proved(), part={**self.PART, "pcode": equiv_test.ABSENT}))
        self.assertIsNone(self.hit(proved(), part={"original": "o"}))
        self.assertIsNone(self.hit(proved(), resolver=equiv_test.ABSENT))


class MeterTest(unittest.TestCase):
    def test_each_function_gets_its_peak_and_seconds(self):
        held = [100 * 2 ** 20]
        now = [0.0]
        m = equiv_test.Meter(measure=lambda: held[0], poll=3600, clock=lambda: now[0])
        m.at(0x10)
        held[0] = 300 * 2 ** 20
        now[0] = 2.0
        m.at(0x20)
        held[0] = 50 * 2 ** 20
        now[0] = 2.5
        m.stop()
        self.assertEqual(m.of(0x10), {"peak_mb": 300, "seconds": 2.0})
        self.assertEqual(m.of(0x20), {"peak_mb": 300, "seconds": 0.5})   # (what was held when it started counts)
        self.assertEqual(m.of(0x30), {"peak_mb": 0, "seconds": 0})


A = 0x1000
CALLEE = A + 0x40      # (the BL below)
CODE = word(0x94000000 | 0x10) + word(0xD65F03C0)   # BL +0x40; RET


class Facts:
    """The ABI facts' complete table as cache_prepare() finds it: tables only, and a question that would compute."""

    def __init__(self, **tables):
        for k in ("_facts", "_ret", "_saved_ret", "_shape", "_main"):
            setattr(self, k, dict(tables.get(k, {})))

    def result_shape(self, a):   # (asking computes and fills a table, in an order: cache_prepare() never asks)
        raise AssertionError("asked")

    result_main = ret = facts = result_shape


class CachePrepare(unittest.TestCase):
    """cache_prepare(): the original's side of each fingerprint, from a synthetic context, P-code cache and
    snapshots (no game files)."""

    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.t = Path(self.tmp.name)
        self.snaps = self.t / "snaps"
        self.snaps.mkdir()
        (self.snaps / f"fn_{A:x}.snap").write_bytes(b"s1")
        self.pcode = self.t / "pcode.pickle"
        self.db = {"ops": {0x94000010: ["CALL"], 0xD65F03C0: ["RETURN"], 0x12345678: ["COPY"]},
                   "userops": ["u"], "registers": {"x0": 0}, "opcodes": ["o"]}
        self.write_pcode(self.db)
        self.code = {A: CODE}
        self.af = Facts(_facts={A: "fa", CALLEE: "fc", 0x9000: "fu"}, _ret={CALLEE: 8})
        self.patches = [mock.patch.object(equiv_test, "RESOLVER", equiv_test.ABSENT),
                        mock.patch.dict(equiv_test.ORIGINAL_PARTS, {}, clear=True)]
        for x in self.patches:
            x.start()

    def tearDown(self):
        for x in reversed(self.patches):
            x.stop()
        self.tmp.cleanup()

    def write_pcode(self, db):
        with self.pcode.open("wb") as fh:
            pickle.dump(db, fh)

    def function(self, a):
        if a not in self.code:
            raise KeyError(a)
        return self.code[a]

    def part(self, resolver="r", targets=(A,)):
        ctx = SimpleNamespace(af=self.af, orig=SimpleNamespace(function=self.function))
        equiv_test.cache_prepare(ctx, targets, self.pcode, self.snaps, resolver=lambda: resolver)
        return dict(equiv_test.ORIGINAL_PARTS.get(A, {}))

    def test_the_same_inputs_give_the_same_part_and_the_tables_are_not_asked_or_changed(self):
        before = {k: dict(getattr(self.af, k)) for k in ("_facts", "_ret", "_saved_ret", "_shape", "_main")}
        base = self.part()
        self.assertEqual(self.part(), base)
        self.assertEqual(equiv_test.RESOLVER, "r")
        self.assertEqual({k: getattr(self.af, k) for k in before}, before)
        self.assertNotIn(equiv_test.ABSENT, base.values())

    def test_each_input_of_the_original_side_moves_its_part(self):
        base = self.part()
        self.code[A] = CODE + word(0xD503201F)                          # (the original's bytes)
        self.assertNotEqual(self.part()["original"], base["original"])
        self.code[A] = CODE
        self.af._ret[CALLEE] = 16                                       # (a callee's facts)
        self.assertNotEqual(self.part()["facts"], base["facts"])
        self.af._ret[CALLEE] = 8
        self.af._facts[0x9000] = "changed"                              # (a function it does not branch to: no)
        self.assertEqual(self.part(), base)
        self.write_pcode({**self.db, "ops": {**self.db["ops"], 0xD65F03C0: ["RETURN", "x"]}})   # (its words' P-code)
        self.assertNotEqual(self.part()["pcode"], base["pcode"])
        self.write_pcode({**self.db, "ops": {**self.db["ops"], 0x12345678: ["MOVE"]}})    # (another word's: no)
        self.assertEqual(self.part(), base)
        self.write_pcode({**self.db, "registers": {"x0": 1}})                             # (the global tables)
        self.assertNotEqual(self.part()["pcode"], base["pcode"])
        self.write_pcode(self.db)
        (self.snaps / f"fn_{A:x}.snap").write_bytes(b"s2")                               # (its snapshot)
        self.assertNotEqual(self.part()["snapshot"], base["snapshot"])

    def test_what_cannot_be_read_never_hits(self):
        ok = self.part()
        entry = {**proved(A, fp="fp")}
        with mock.patch.object(equiv_test, "CACHE", {A: entry}):
            self.assertIsNotNone(equiv_test.cache_hit(A, "fp", "a3:d"))
            for broken in ("garbage", "missing", "no ops"):
                if broken == "garbage":
                    self.pcode.write_bytes(b"not a pickle")
                elif broken == "missing":
                    self.pcode.unlink()
                else:
                    self.write_pcode({"userops": []})
                self.assertEqual(self.part()["pcode"], equiv_test.ABSENT, broken)
                self.assertIsNone(equiv_test.cache_hit(A, "fp", "a3:d"), broken)
            self.write_pcode(self.db)
            self.assertEqual(self.part(), ok)
            del self.code[A]                                            # (the original's bytes cannot be read)
            self.assertEqual(self.part(), {"original": equiv_test.ABSENT})
            self.assertIsNone(equiv_test.cache_hit(A, "fp", "a3:d"))
            self.code[A] = CODE
            self.part(resolver=equiv_test.ABSENT)                       # (the names across the tree)
            self.assertIsNone(equiv_test.cache_hit(A, "fp", "a3:d"))

    @unittest.skipUnless(importlib.util.find_spec("elftools"), "needs pyelftools (tools/check.py)")
    def test_the_tree_s_resolver_is_the_same_twice(self):
        self.assertEqual(equiv_test.resolver_part(), equiv_test.resolver_part())


def git(cwd, *args):
    subprocess.run(["git", *args], cwd=cwd, check=True, capture_output=True)


class Context(unittest.TestCase):
    """cache_context(): the half of every fingerprint the run shares."""

    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.root = Path(self.tmp.name)
        for rel, text in {"tools/equiv_test.py": "x = 1\n", "tools/other.py": "y\n", "src/a.cpp": "int a;\n",
                          "data/equivalence.csv": "address\n", "README.md": "r\n",
                          "data/functions/f.csv": "address,size,name,status\n0x10,8,f,nonmatching\n"}.items():
            (self.root / rel).parent.mkdir(parents=True, exist_ok=True)
            (self.root / rel).write_text(text, encoding="utf-8")
        git(self.root, "init", "-q")
        git(self.root, "add", "-A")
        self.inputs = equiv_audit.re.compile(r"^(?:tools/|src/|data/)")

    def tearDown(self):
        self.tmp.cleanup()

    def context(self):
        return equiv_audit.cache_context("2.1.0", self.root, self.inputs)

    def edit(self, rel, text):
        (self.root / rel).write_text(text, encoding="utf-8")

    def test_a_verdict_input_moves_it_and_the_rest_does_not(self):
        base = self.context()
        self.assertIsNotNone(base)
        self.assertEqual(self.context(), base)
        self.edit("src/a.cpp", "int b;\n")            # (each row's own half covers its code)
        self.edit("data/equivalence.csv", "address,verdict\n")
        self.edit("README.md", "changed\n")           # (not a verdict input)
        self.edit("data/functions/f.csv", "address,size,name,status\n0x10,8,f,matching\n")   # (status: not read)
        self.assertEqual(self.context(), base)
        for rel, text in (("tools/other.py", "z\n"),
                          ("data/functions/f.csv", "address,size,name,status\n0x10,8,g,matching\n")):
            old = (self.root / rel).read_text(encoding="utf-8")
            self.edit(rel, text)
            self.assertNotEqual(self.context(), base, rel)
            self.edit(rel, old)
        self.assertEqual(self.context(), base)

    def test_the_original_and_the_abi_facts_move_it(self):
        base = self.context()
        main = self.root / "orig" / "2.1.0" / "exefs" / "main"
        main.parent.mkdir(parents=True)
        main.write_bytes(b"\x01")
        with_orig = self.context()
        self.assertNotEqual(with_orig, base)
        facts = self.root / "build" / "port" / "abi_facts_v9.pickle"
        facts.parent.mkdir(parents=True)
        facts.write_bytes(b"\x02")
        self.assertNotEqual(self.context(), with_orig)

    def test_the_machine_s_python_packages_and_ghidra_move_it(self):
        base = self.context()
        with mock.patch.object(equiv_audit.platform, "python_version", lambda: "3.0.0"):
            self.assertNotEqual(self.context(), base)
        with mock.patch.object(equiv_audit, "installed_packages", lambda: "another set"):
            self.assertNotEqual(self.context(), base)
        with mock.patch.object(equiv_audit, "ghidra_version", lambda: "11.9"):
            self.assertNotEqual(self.context(), base)
        self.assertEqual(self.context(), base)

    def test_ghidra_s_version_is_its_application_properties(self):
        props = self.root / "ghidra" / "Ghidra" / "application.properties"
        props.parent.mkdir(parents=True)
        props.write_text("application.version=11.1\n", encoding="utf-8")
        with mock.patch.dict(equiv_audit.os.environ, {"GHIDRA_INSTALL_DIR": str(self.root / "ghidra")}):
            v1 = equiv_audit.ghidra_version()
            props.write_text("application.version=11.2\n", encoding="utf-8")
            self.assertNotEqual(equiv_audit.ghidra_version(), v1)
        with mock.patch.dict(equiv_audit.os.environ, {"GHIDRA_INSTALL_DIR": str(self.root / "none")}):
            self.assertEqual(equiv_audit.ghidra_version(), "(absent)")

    def test_the_workflow_s_inputs_move_it(self):
        """With the workflow's own lists: data/unflippable_branches.csv and a submodule's commit."""
        self.inputs = equiv_audit.verdict_inputs(
            (equiv_audit.ROOT / ".github" / "workflows" / equiv_audit.WORKFLOW).read_text(encoding="utf-8"))
        (self.root / "data" / "unflippable_branches.csv").write_text("address\n", encoding="utf-8")
        git(self.root, "add", "-A")
        git(self.root, "update-index", "--add", "--cacheinfo", f"160000,{'1' * 40},lib/sub")
        base = self.context()
        self.edit("data/unflippable_branches.csv", "address\n0x10\n")
        self.assertNotEqual(self.context(), base)
        self.edit("data/unflippable_branches.csv", "address\n")
        self.assertEqual(self.context(), base)
        git(self.root, "update-index", "--cacheinfo", f"160000,{'2' * 40},lib/sub")
        self.assertNotEqual(self.context(), base)

    def test_no_git_or_no_workflow_is_no_context(self):
        with mock.patch.object(equiv_audit, "git_ok", side_effect=RuntimeError("no git")):
            self.assertIsNone(self.context())
        self.assertIsNone(equiv_audit.cache_context("2.1.0", self.root))   # (no workflow to read the inputs from)


def finding(a, outcome, stale=False):
    return equiv_audit.Finding(a, "proved", "proved", outcome, stale)


class Store(unittest.TestCase):
    def test_a_missing_or_malformed_store_is_empty(self):
        with tempfile.TemporaryDirectory() as tmp:
            p = Path(tmp) / "s.json"
            empty = {"store": equiv_audit.CACHE_STORE, "entries": {}, "peaks": {}}
            with mock.patch("builtins.print"):
                self.assertEqual(equiv_audit.read_store(p), empty)
                for text in ("{", "[]", json.dumps({"store": 99, "entries": {}, "peaks": {}}),
                             json.dumps({"store": equiv_audit.CACHE_STORE, "entries": [], "peaks": {}})):
                    p.write_text(text, encoding="utf-8")
                    self.assertEqual(equiv_audit.read_store(p), empty, text)
            store = {**empty, "entries": {"0x10": {"a": 1}}}
            equiv_audit.write_store(p, store)
            self.assertEqual(equiv_audit.read_store(p), store)
            self.assertEqual([x.name for x in Path(tmp).iterdir()], ["s.json"])

    def test_only_a_well_formed_entry_of_this_context_and_recent_enough_is_usable(self):
        day = 800000
        on = datetime.date.fromordinal(day).isoformat()
        old = datetime.date.fromordinal(day - equiv_audit.CACHE_DAYS - 1).isoformat()

        def e(a, **k):
            return {**proved(a), "context": "C", "judged": on, "written_by": MAIN, **k}
        store = {"entries": {"0x1": e(1), "0x2": e(2, context="D"), "0x3": e(3, judged=old), "0x4": e(4, judged="x"),
                             "0x5": e(5, fingerprint=None), "0x6": e(6, address="0x7"), "0x8": "junk",
                             "0x9": e(9, judged=datetime.date.fromordinal(day + 1)
                                      .isoformat())}}
        got = equiv_audit.usable_entries(store, "C", [1, 2, 3, 4, 5, 6, 8, 9, 10], day)
        self.assertEqual([x["address"] for x in got], ["0x1"])

    def test_a_run_keeps_its_successful_judgments_only(self):
        table = {a: {"address": f"{a:#x}", "digest": "a3:d", "verdict": "proved"} for a in range(1, 8)}
        fresh = {1: {**proved(1), "peak_mb": 500, "seconds": 2.0},                      # agrees: kept
                 2: {**proved(2), "cached": True, "judged": "2026-12-01", "context": "old"},   # carried forward
                 3: {**proved(3), "verdict": "inconclusive", "peak_mb": 1},           # not reproduced: dropped
                 4: {**proved(4), "limit": "time"},                                     # a limit: not kept
                 5: {**proved(5, digest="a3:e")},                                       # stale: not kept
                 6: {**proved(6), "fingerprint": None}}                                 # no fingerprint
        findings = [finding(1, "agrees"), finding(2, "agrees"), finding(3, "not reproduced"), finding(4, "agrees"),
                    finding(5, "agrees", stale=True), finding(6, "agrees"), finding(7, "not reproduced")]
        store = {"entries": {f"{a:#x}": {"old": True} for a in range(1, 8)}, "peaks": {}}
        fresh[2]["written_by"] = MAIN
        kept, dropped = equiv_audit.update_store(store, "C", table, fresh, findings, "2026-12-13", BRANCH)
        self.assertEqual((kept, dropped), (2, 5))
        self.assertEqual(store["entries"]["0x1"]["written_by"], BRANCH)   # (who reached it)
        self.assertEqual(store["entries"]["0x2"]["written_by"], MAIN)     # (a carried one keeps its writer)
        self.assertEqual(sorted(store["entries"]), ["0x1", "0x2"])
        self.assertEqual(store["entries"]["0x1"]["judged"], "2026-12-13")
        self.assertEqual(store["entries"]["0x2"]["judged"], "2026-12-01")
        self.assertEqual(store["entries"]["0x2"]["context"], "C")
        self.assertNotIn("cached", store["entries"]["0x2"])
        self.assertNotIn("peak_mb", store["entries"]["0x1"])
        self.assertEqual(store["peaks"]["0x1"], {"peak_mb": 500, "seconds": 2.0, "on": "2026-12-13"})
        self.assertEqual(store["peaks"]["0x4"], {"limit": "time", "on": "2026-12-13"})
        self.assertNotIn("0x2", store["peaks"])   # (a cached verdict measured nothing)


class Provenance(unittest.TestCase):
    """The review of #1246: only a run on main fills the store others read; a branch's run writes apart."""

    def test_a_run_s_identity(self):
        env = {"GITHUB_ACTIONS": "true", "GITHUB_SHA": "abc", "GITHUB_REF": "refs/heads/main",
               "GITHUB_EVENT_NAME": "schedule"}
        self.assertEqual(equiv_audit.run_identity(env=env, root=Path(".")),
                         {"commit": "abc", "ref": "refs/heads/main", "event": "schedule"})
        # (without a root, the times file's identity: ref and event only, as #1248 records them)
        self.assertEqual(equiv_audit.run_identity(env=env), {"ref": "refs/heads/main", "event": "schedule"})
        self.assertEqual(equiv_audit.run_identity(env={}), {"ref": "", "event": "local"})
        with tempfile.TemporaryDirectory() as tmp:
            git(tmp, "init", "-q", "-b", "work")
            git(tmp, "-c", "user.name=t", "-c", "user.email=t@t", "commit", "-q", "--allow-empty", "-m", "x")
            got = equiv_audit.run_identity(env={}, root=Path(tmp))
            self.assertEqual((got["ref"], got["event"], len(got["commit"])), ("refs/heads/work", "local", 40))
            git(tmp, "checkout", "-q", "--detach")
            self.assertEqual(equiv_audit.run_identity(env={}, root=Path(tmp))["ref"], "(detached)")

    def test_only_a_scheduled_or_dispatched_run_on_main_fills_the_store(self):
        self.assertTrue(equiv_audit.fills_main_store(MAIN))
        self.assertTrue(equiv_audit.fills_main_store({**MAIN, "event": "workflow_dispatch"}))
        for other in ({**MAIN, "event": "push"}, {**MAIN, "event": "pull_request"}, {**MAIN, "event": "local"},
                      BRANCH, {**BRANCH, "event": "schedule"}, {**MAIN, "ref": "refs/pull/1/merge"}, {}):
            self.assertFalse(equiv_audit.fills_main_store(other), other)

    def test_an_entry_is_taken_only_from_a_run_on_main(self):
        day = 800000
        on = datetime.date.fromordinal(day).isoformat()
        store = {"entries": {f"{a:#x}": {**proved(a), "context": "C", "judged": on, "written_by": w}
                             for a, w in ((1, MAIN), (2, BRANCH), (3, {**MAIN, "event": "push"}),
                                          (4, {**MAIN, "event": "local"}), (5, "main"))}}
        store["entries"]["0x6"] = {**proved(6), "context": "C", "judged": on}    # (no writer: an older entry)
        claims = [1, 2, 3, 4, 5, 6]
        self.assertEqual([x["address"] for x in equiv_audit.usable_entries(store, "C", claims, day)], ["0x1"])
        local = equiv_audit.usable_entries(store, "C", claims, day, local=True)
        self.assertEqual([x["address"] for x in local], ["0x4"])   # (--cache-local: this machine's runs only)

    def test_one_provenance_rule_for_the_cache_and_the_times_file(self):
        # trusted_writer() decides for both: main's scheduled or dispatched runs are relied on by each; a pull
        # request's earlier run counts against its own later runs in the times file (counts_against()), but its
        # judgments are never taken from the cache, which has no reader's pull request.
        pr = {"ref": "refs/pull/7/merge", "event": "pull_request"}
        for w in (MAIN, {**MAIN, "event": "workflow_dispatch"}):
            self.assertTrue(equiv_audit.trusted_writer(w))
            self.assertTrue(equiv_audit.trusted_writer(w, reader=pr))
            self.assertTrue(equiv_audit.trusted_entry({"written_by": w}, local=False))
            self.assertTrue(equiv_audit.counts_against(equiv_audit.Timing(1.0, "agrees", 1, w["ref"], w["event"]),
                                                       pr))
        self.assertTrue(equiv_audit.trusted_writer({"ref": "refs/pull/7/head", "event": "pull_request"}, reader=pr))
        self.assertFalse(equiv_audit.trusted_writer({"ref": "refs/pull/8/merge", "event": "pull_request"},
                                                    reader=pr))
        self.assertFalse(equiv_audit.trusted_writer(pr))
        self.assertFalse(equiv_audit.trusted_entry({"written_by": pr}, local=False))
        self.assertTrue(equiv_audit.counts_against(equiv_audit.Timing(None, "DISAGREES", 1, pr["ref"], pr["event"]),
                                                   {"ref": "refs/pull/7/head", "event": "pull_request"}))
        # --cache-local: this machine's runs only, never main's
        self.assertTrue(equiv_audit.trusted_writer({"ref": "", "event": "local"}, local=True))
        self.assertFalse(equiv_audit.trusted_writer(MAIN, local=True))
        self.assertFalse(equiv_audit.trusted_writer({"ref": "", "event": "local"}))
        for bad in (None, "main", {}):
            self.assertFalse(equiv_audit.trusted_writer(bad))
            self.assertFalse(equiv_audit.trusted_entry({"written_by": bad}, local=False))

    def test_a_run_that_does_not_fill_the_store_writes_its_ref_s_own(self):
        cache = Path("c") / "judgments.json"
        self.assertEqual(equiv_audit.write_path(cache, MAIN, False), cache)
        self.assertEqual(equiv_audit.write_path(cache, BRANCH, True), cache)   # (--cache-local: its own store)
        mine = equiv_audit.write_path(cache, BRANCH, False)
        other = equiv_audit.write_path(cache, {**BRANCH, "ref": "refs/heads/claude/y"}, False)
        self.assertEqual(mine.parent, cache.parent / equiv_audit.BRANCH_STORES)
        self.assertNotEqual(mine, other)
        self.assertNotEqual(equiv_audit.write_path(cache, {**MAIN, "event": "push"}, False), cache)

    def test_cache_take_takes_the_same_share_each_time(self):
        claims = range(1, 2001)
        half = [a for a in claims if equiv_audit.take_share(a, 50)]
        self.assertEqual(half, [a for a in claims if equiv_audit.take_share(a, 50)])
        self.assertTrue(800 < len(half) < 1200, len(half))
        self.assertEqual(sum(equiv_audit.take_share(a, 100) for a in claims), 2000)
        self.assertEqual(sum(equiv_audit.take_share(a, 0) for a in claims), 0)


class Schedule(unittest.TestCase):
    def peaks(self, **mb):
        return {f"0x{k[1:]}": {"peak_mb": v, "seconds": int(k[1:], 16)} for k, v in mb.items()}

    def test_small_claims_go_at_once_within_the_memory_and_the_rest_one_at_a_time(self):
        peaks = self.peaks(a1=1000, a2=3000, a3=2048, a4=2049, a5=10)
        peaks["0x6"] = {"limit": "memory"}
        peaks["0x7"] = {"peak_mb": 0}
        groups, rest = equiv_audit.schedule([1, 2, 3, 4, 5, 6, 7, 8], peaks, 8, 4)   # 2048 MB each
        self.assertEqual(sorted(a for g in groups for a in g), [1, 3, 5])
        self.assertEqual(rest, [2, 4, 6, 7, 8])
        self.assertLessEqual(len(groups), 4)
        for g in groups:
            self.assertLessEqual(sum(peaks[f"{a:#x}"]["peak_mb"] for a in g) / len(g), 2048)

    def test_groups_are_balanced_by_seconds(self):
        peaks = {f"{a:#x}": {"peak_mb": 10, "seconds": s} for a, s in ((1, 100), (2, 60), (3, 50), (4, 10))}
        groups, rest = equiv_audit.schedule([1, 2, 3, 4], peaks, 1, 2)
        self.assertEqual(rest, [])
        self.assertEqual(sorted(groups), [[1, 4], [2, 3]])   # (110 seconds each)

    def test_without_parallel_memory_or_jobs_nothing_goes_at_once(self):
        peaks = self.peaks(a1=10, a2=10)
        self.assertEqual(equiv_audit.schedule([1, 2], peaks, 0, 4), ([], [1, 2]))
        self.assertEqual(equiv_audit.schedule([1, 2], peaks, 8, 1), ([], [1, 2]))
        self.assertEqual(equiv_audit.schedule([1, 2], self.peaks(a1=10), 8, 4), ([], [1, 2]))


# A stand-in for equiv_test.py --rejudge --cache: each function's verdict is a function of its "code" in a JSON
# file (address -> [verdict, version of its inputs]); a function takes the --cache entry whose fingerprint (here
# the version of its inputs) is today's, and counts a judgment in the folder judged/ otherwise.
FAKE = r'''
import json, os, sys, time
from pathlib import Path
a = sys.argv
only = Path(a[a.index("--only") + 1][1:]).read_text().split()
out = Path(a[a.index("--json") + 1])
code = json.loads(Path(sys.argv[1]).read_text())
shard = a[a.index("--shard") + 1].split("/") if "--shard" in a else None
cache = {}
if "--cache" in a:
    for line in Path(a[a.index("--cache") + 1]).read_text().splitlines():
        o = json.loads(line)
        cache[o["address"]] = o
mine = sorted(only, key=lambda x: int(x, 16))
if shard:
    mine = mine[int(shard[0]) - 1::int(shard[1])]
res = []
for x in mine:
    verdict, version = code[x]
    fp = f"{x}:{version}"
    c = cache.get(x)
    if c and c["fingerprint"] == fp:
        res.append({**c, "cached": True})
        continue
    # (one file per judgment: processes judging at once lose no line, as appends to one file can on Windows)
    d = Path(sys.argv[1]).with_name("judged")
    d.mkdir(exist_ok=True)
    (d / f"{x}-{os.getpid()}-{time.time_ns()}").write_text(x)
    print(f"  {x}: judged in 1 s", flush=True)   # (equiv_test.py's time line, which equiv_audit.py's --times reads)
    o = {"file": "src/x.cpp", "address": x, "digest": "a3:d", "verdict": verdict, "detail": "d", "fingerprint": fp,
         "peak_mb": int(x, 16) * 100, "seconds": 1.0}
    if verdict == "proved":
        o.update(proof="walk", crosscheck="agrees")
    res.append(o)
out.write_text(json.dumps(res))
'''


class CachedRun(unittest.TestCase):
    """run --cache with a stand-in for equiv_test.py: a cached run reaches the comparison a full run does."""

    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.t = Path(self.tmp.name)
        self.table = self.t / "eq.csv"
        self.table.write_text("address,digest,verdict,rules,detail\n" + "".join(
            f"{a:#x},a3:d,{v},14,\n" for a, v in ((1, "proved"), (2, "behaves"), (3, "tested"), (4, "proved"))),
            encoding="utf-8")
        self.code = self.t / "code.json"
        self.script = self.t / "fake.py"
        self.script.write_text(FAKE, encoding="utf-8")
        self.set_code({"0x1": ["proved", 1], "0x2": ["behaves", 1], "0x3": ["tested", 1], "0x4": ["proved", 1]})
        self.store = self.t / "cache" / "judgments.json"
        self.day = "2026-12-13"

    def tearDown(self):
        self.tmp.cleanup()

    def set_code(self, code):
        self.code.write_text(json.dumps(code), encoding="utf-8")

    def command(self, version, only, work, json_path, budget, shard, python=sys.executable, limit=None, cache=None):
        cmd = [python, str(self.script), str(self.code), "--only", f"@{only}", "--json", str(json_path)]
        if shard:
            cmd += ["--shard", f"{shard[0]}/{shard[1]}"]
        if cache is not None:
            cmd += ["--cache", str(cache)]
        return cmd

    def run_audit(self, cache=True, refresh=False, parallel_gb=0.0, jobs=2, context="C", shards=2, ident=MAIN,
                  work="work", take=100.0, times=None):
        judged = self.t / "judged"
        for f in judged.glob("*"):
            f.unlink()
        with mock.patch.object(equiv_audit, "rejudge_command", self.command), mock.patch("builtins.print"), \
                mock.patch.object(equiv_audit, "missing_inputs", lambda version: []), \
                mock.patch.object(equiv_audit, "cache_context", lambda version: context), \
                mock.patch.object(equiv_audit, "run_identity", lambda env=None, root=None: ident), \
                mock.patch.object(equiv_audit, "cache_today", lambda: self.day):
            bad = equiv_audit.run("2.1.0", self.table, None, shards, self.t / work, equiv_audit.BUDGET,
                                  cache=self.store if cache else None, refresh=refresh, parallel_gb=parallel_gb,
                                  jobs=jobs, take=take, times=times)
        n = sorted(f.read_text() for f in judged.glob("*"))
        return bad, n

    def test_an_unchanged_function_is_not_judged_again_and_a_changed_one_is(self):
        self.assertEqual(self.run_audit(), (0, ["0x1", "0x2", "0x3", "0x4"]))
        self.assertEqual(self.run_audit(), (0, []))
        self.set_code({"0x1": ["proved", 1], "0x2": ["inconclusive", 2], "0x3": ["tested", 1], "0x4": ["fail", 2]})
        bad, judged = self.run_audit()
        self.assertEqual(judged, ["0x2", "0x2", "0x4"])   # (0x2 again in pass 2: not reproduced)
        self.assertEqual(bad, 2)                           # the same as a run without the cache:
        self.assertEqual(self.run_audit(cache=False), (2, ["0x1", "0x2", "0x2", "0x3", "0x4"]))
        store = json.loads(self.store.read_text())
        self.assertEqual(sorted(store["entries"]), ["0x1", "0x3"])   # (a disagreement keeps no judgment)

    def test_the_times_file_records_only_the_rows_judged(self):
        # (#1248's times file and the cache in one run: a verdict taken from the cache printed no time, so it adds
        # no entry; the judged rows' entries are marked with main's run, so they may pass a row over)
        times = self.t / "times.csv"
        self.assertEqual(self.run_audit(times=times)[0], 0)
        first = equiv_audit.read_times(times)
        self.assertEqual(sorted(first), [1, 2, 3, 4])
        self.assertTrue(all(len(e) == 1 and e[0].seconds == 1.0 and e[0].ref == equiv_audit.MAIN_REF
                            and e[0].event == "schedule" for e in first.values()))
        self.set_code({"0x1": ["proved", 1], "0x2": ["behaves", 1], "0x3": ["tested", 2], "0x4": ["proved", 1]})
        self.assertEqual(self.run_audit(times=times), (0, ["0x3"]))
        after = equiv_audit.read_times(times)
        self.assertEqual({a: len(e) for a, e in after.items()}, {1: 1, 2: 1, 3: 2, 4: 1})

    def test_another_context_refresh_or_age_judges_everything(self):
        self.run_audit()
        self.assertEqual(self.run_audit(context="D")[1], ["0x1", "0x2", "0x3", "0x4"])
        self.assertEqual(self.run_audit(context="D", refresh=True)[1], ["0x1", "0x2", "0x3", "0x4"])
        self.assertEqual(self.run_audit(context="D")[1], [])
        self.day = "2026-12-30"   # (past CACHE_DAYS since the judgments were made)
        self.assertEqual(self.run_audit(context="D")[1], ["0x1", "0x2", "0x3", "0x4"])

    def test_no_context_judges_everything_and_keeps_the_store(self):
        self.run_audit()
        before = self.store.read_text()
        self.assertEqual(self.run_audit(context=None)[1], ["0x1", "0x2", "0x3", "0x4"])
        self.assertEqual(self.store.read_text(), before)

    def test_a_corrupt_store_judges_everything(self):
        self.run_audit()
        self.store.write_text("{corrupt", encoding="utf-8")
        self.assertEqual(self.run_audit(), (0, ["0x1", "0x2", "0x3", "0x4"]))
        self.assertEqual(self.run_audit(), (0, []))

    def test_a_branch_takes_main_s_judgments_and_writes_apart(self):
        self.run_audit()                                                   # (main fills the store)
        main_store = self.store.read_text()
        self.set_code({"0x1": ["proved", 1], "0x2": ["behaves", 2], "0x3": ["tested", 1], "0x4": ["proved", 1]})
        self.assertEqual(self.run_audit(ident=BRANCH), (0, ["0x2"]))      # (main's taken; its change judged)
        self.assertEqual(self.store.read_text(), main_store)               # (main's store untouched)
        mine = equiv_audit.write_path(self.store, BRANCH, False)
        self.assertIn("0x2", json.loads(mine.read_text())["entries"])
        self.assertEqual(self.run_audit(ident=BRANCH)[1], ["0x2"])         # (its own store is never read, even by it)
        other = {**BRANCH, "ref": "refs/heads/claude/y"}
        self.assertEqual(self.run_audit(ident=other)[1], ["0x2"])
        self.assertEqual(self.run_audit(ident={**MAIN, "event": "push"})[1], ["0x2"])
        self.assertEqual(self.store.read_text(), main_store)
        self.assertEqual(self.run_audit()[1], ["0x2"])                     # (main judges it itself, then keeps it)
        self.assertEqual(self.run_audit(ident=BRANCH)[1], [])

    def test_an_entry_in_main_s_store_not_written_by_main_is_not_taken(self):
        self.run_audit()
        store = json.loads(self.store.read_text())
        store["entries"]["0x1"]["written_by"] = BRANCH                     # (a branch's, however it got there)
        del store["entries"]["0x3"]["written_by"]
        self.store.write_text(json.dumps(store), encoding="utf-8")
        self.assertEqual(self.run_audit()[1], ["0x1", "0x3"])

    def test_the_order_check_compares_a_partly_cached_run_with_one_from_scratch(self):
        self.run_audit(refresh=True, work="scratch")
        bad, judged = self.run_audit(take=50, work="cached")
        self.assertTrue(0 < len(judged) < 4, judged)                       # (some taken, some judged)
        self.assertEqual(equiv_audit.same(self.t / "scratch", self.t / "cached"), [])

    def test_the_parallel_schedule_judges_the_same_rows_to_the_same_verdicts(self):
        self.run_audit(refresh=True)   # (records the peaks: 0x1 100 MB ... 0x4 400 MB)
        self.set_code({"0x1": ["proved", 2], "0x2": ["behaves", 2], "0x3": ["inconclusive", 2], "0x4": ["fail", 2]})
        parallel = self.run_audit(refresh=True, parallel_gb=0.5, jobs=2)   # 256 MB each: 0x1 and 0x2 at once
        self.assertTrue((self.t / "work" / "pass1_p1.json").is_file())
        self.assertTrue((self.t / "work" / "pass1_p2.json").is_file())
        self.assertEqual(parallel, self.run_audit(refresh=True))
        self.assertEqual(parallel[0], 2)


class Same(unittest.TestCase):
    def write(self, work, name, rows):
        work.mkdir(parents=True, exist_ok=True)
        (work / name).write_text(json.dumps(rows), encoding="utf-8")

    def test_final_verdicts_are_compared_pass_two_over_pass_one(self):
        with tempfile.TemporaryDirectory() as tmp:
            a, b = Path(tmp) / "a", Path(tmp) / "b"
            self.write(a, "pass1_1.json", [proved(1), {**proved(2), "verdict": "inconclusive"}])
            self.write(a, "pass1_p1.json", [proved(3)])
            self.write(a, "pass2.json", [proved(2)])
            self.write(b, "pass1_1.json", [proved(1), proved(2), {**proved(3), "cached": True, "detail": "other"}])
            self.assertEqual(equiv_audit.same(a, b), [])           # (pass 2 wins; detail and "cached" are no verdict)
            self.write(b, "pass1_2.json", [{**proved(4)}, {**proved(1), "proof": "other"}])
            got = equiv_audit.same(a, b)
            self.assertEqual(len(got), 2)
            self.assertTrue(got[0].startswith("0x1: proof"), got)
            self.assertTrue(got[1].startswith("0x4: a verdict in"), got)
            for argv, code in ((["same", str(a), str(a)], 0), (["same", str(a), str(b)], 1),
                               (["same", str(a), str(Path(tmp) / "none")], 1)):
                with mock.patch.object(sys, "argv", ["equiv_audit.py", *argv]), mock.patch("builtins.print"):
                    self.assertEqual(equiv_audit.main(), code, argv)


class Command(unittest.TestCase):
    def test_the_cache_is_passed_on_only_when_given(self):
        cmd = equiv_audit.rejudge_command("2.1.0", Path("o.txt"), Path("w"), Path("j.json"), 60.0, (1, 2))
        self.assertNotIn("--cache", cmd)
        cmd = equiv_audit.rejudge_command("2.1.0", Path("o.txt"), Path("w"), Path("j.json"), 60.0, None,
                                          cache=Path("c.jsonl"))
        self.assertEqual(cmd[-2:], ["--cache", "c.jsonl"])

    def test_run_takes_the_cache_flags_only_with_cache(self):
        with tempfile.TemporaryDirectory() as tmp:
            table = Path(tmp) / "eq.csv"
            table.write_text("address,digest,verdict,rules,detail\n0x10,a3:d,proved,14,\n", encoding="utf-8")
            seen = []
            for extra in ([], ["--cache", str(Path(tmp) / "s.json"), "--refresh", "--parallel-gb", "8"]):
                with mock.patch.object(equiv_audit, "run", lambda *a, **k: seen.append(k) or 0), \
                        mock.patch("builtins.print"), mock.patch.object(sys, "argv", [
                            "equiv_audit.py", "run", "--version", "2.1.0", "--table", str(table), *extra]):
                    self.assertEqual(equiv_audit.main(), 0)
            with mock.patch.object(equiv_audit, "run", lambda *a, **k: seen.append(k) or 0), \
                    mock.patch("builtins.print"), mock.patch.dict(equiv_audit.os.environ, {"GITHUB_ACTIONS": ""}), \
                    mock.patch.object(sys, "argv", ["equiv_audit.py", "run", "--version", "2.1.0", "--table",
                                                    str(table), "--cache", "--cache-local", "--cache-take", "50"]):
                self.assertEqual(equiv_audit.main(), 0)
            for bad, env in ((["--refresh"], ""), (["--parallel-gb", "8"], ""), (["--cache-local"], ""),
                             (["--cache-take", "50"], ""), (["--cache", "--cache-take", "101"], ""),
                             (["--cache", "--cache-local"], "true")):
                with mock.patch.object(sys, "argv", ["equiv_audit.py", "run", "--version", "2.1.0", *bad]), \
                        mock.patch.dict(equiv_audit.os.environ, {"GITHUB_ACTIONS": env}), \
                        mock.patch("sys.stderr"), self.assertRaises(SystemExit):
                    equiv_audit.main()
        self.assertEqual(seen[0], {})   # (without --cache, run() is called as before)
        self.assertEqual(seen[1], {"cache": (Path(tmp) / "s.json").resolve(), "refresh": True, "parallel_gb": 8.0,
                                   "jobs": equiv_audit.JOBS, "local": False, "take": 100.0})
        self.assertEqual(seen[2], {"cache": equiv_audit.LOCAL_STORE, "refresh": False, "parallel_gb": 0.0,
                                   "jobs": equiv_audit.JOBS, "local": True, "take": 50.0})

    def test_a_cache_goes_with_a_dry_rejudge_only(self):
        for extra in (["--write"], ["--prove-only"], []):
            with self.subTest(extra=extra), mock.patch.object(sys, "argv", ["equiv_test.py", "--cache", "c.jsonl",
                                                                            *(["--rejudge"] if extra else []),
                                                                            *extra]), \
                    mock.patch("sys.stderr"), self.assertRaises(SystemExit) as e:
                equiv_test.main()
            self.assertEqual(e.exception.code, 2)


if __name__ == "__main__":
    unittest.main()
