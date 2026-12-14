"""port_lift.Oracle.check's verdict over its inputs: a pass needs an input the original ended on
without a fault (two runs crashing alike were compared only up to the crash), and a bound-only difference
leaves the function inconclusive without hiding a later input's failure. No game data: the
oracle's runs are hand-made. Skipped when pyelftools or capstone is not installed (port_lift's
imports)."""

import types
import unittest

from tools.tests import _path  # noqa: F401

try:
    import port_lift
except ImportError:  # pyelftools or capstone missing
    port_lift = None

ADDR = 0x7100000000


def original(end: str, cut=None):
    return types.SimpleNamespace(visited={1}, cut=cut, noret_call=None, call_log=[], events=[(("end", end), ())],
                                 small_outs={})


@unittest.skipIf(port_lift is None, "pyelftools or capstone is not installed")
class CrashAgreements(unittest.TestCase):
    def check(self, ends, verdict="", exact=False):
        """`exact`: the lift's events equal the original's, the crash included (the pre-round-10
        standard); otherwise compare's loose both-fault agreement (a register the callee is not
        passed differs), events not equal."""
        o = port_lift.Oracle.__new__(port_lift.Oracle)
        o.preset_orig, o.dicts = {}, {ADDR: ()}
        o.originals = lambda addr: [(n, {}, original(e)) for n, e in enumerate(ends)]
        lift_events = [(("end", "fault"), ())] if exact else [(("call", 1, (), ((0, 1),)), ()), (("end", "fault"), ())]
        o.machine = lambda *a, **k: types.SimpleNamespace(run=lambda start: None, events=lift_events)
        lo = types.SimpleNamespace(functions={ADDR: (0x70C0000000, 16)}, unresolved={},
                                   text=(0x70C0000000, 0x70C0000010), guards=())
        emu = port_lift.pcode_emu
        saved = emu.compare
        emu.compare = lambda a, b, ret: verdict
        try:
            return o.check(ADDR, lo, "x32")
        finally:
            emu.compare = saved

    def test_only_crash_agreements_are_inconclusive(self):
        """Every input faults in both runs, agreeing only by compare's loose both-fault rule: the
        result and the stores after the crash were never compared."""
        v = self.check(["fault"] * 8)
        self.assertEqual(v[0], "inconclusive")
        self.assertIn("only crash agreements", v[1])

    def test_exact_crash_agreements_pass(self):
        """Every input faults in both runs with exactly the same events, the crash included: the
        standard functions passed on before round 10 (179 of lifted_all12's accepts, lost to the
        crash-only rule)."""
        v = self.check(["fault"] * 8, exact=True)
        self.assertEqual((v[0], v[2]), ("pass", 8))

    def test_one_ended_agreement_passes(self):
        v = self.check(["fault"] * 7 + ["return"])
        self.assertEqual((v[0], v[2]), ("pass", 8))

    def test_ended_agreements_pass(self):
        self.assertEqual(self.check(["return", "noreturn"])[0], "pass")


def tagged(tag: str, end: str = "return", cut=None):
    """An original's run whose comparison the stubbed compare answers by `tag` (BoundOnly.verdicts)."""
    run = original(end, cut)
    run.tag = tag
    return run


@unittest.skipIf(port_lift is None, "pyelftools or capstone is not installed")
class BoundOnly(unittest.TestCase):
    """An input on which the two runs differ only in a register a callee's facts bound and do not estimate
    (pcode_emu.BOUND_ONLY) leaves the function inconclusive, but the inputs after it are still compared: a `fail`
    on a later one is the verdict (#1170: the first such input used to end the comparison and hide it)."""

    def check(self, tags, retried=None, stops=False):
        """Oracle.check over originals tagged `tags`: "agree", "fail", "bound<n>" (a bound-only difference, n in its
        detail) or "cut" (an ordinary skip on a run cut off, taken again at RETRY_SCALE as a run tagged
        `retried`). `stops`: Oracle.bound_stops, as the mutation gate sets it."""
        emu = port_lift.pcode_emu
        o = port_lift.Oracle.__new__(port_lift.Oracle)
        o.bound_stops = stops
        o.preset_orig, o.dicts, o.retry_runs, o.last = {}, {ADDR: ()}, {}, None
        o.originals = lambda addr: [(n, {}, tagged(t, cut="steps" if t == "cut" else None))
                                    for n, t in enumerate(tags)]
        o.out_of_time = lambda phase: False
        self.retried = []

        def run_original(addr, seed, ovr, scale=1):
            self.retried.append(seed)
            return tagged(retried() if callable(retried) else retried)
        o.run_original = run_original
        o.machine = lambda *a, **k: types.SimpleNamespace(run=lambda start: None, events=[])
        lo = types.SimpleNamespace(functions={ADDR: (0x70C0000000, 16)}, unresolved={},
                                   text=(0x70C0000000, 0x70C0000010), guards=())

        def compare(mo, ml, ret):
            if mo.tag.startswith("bound"):
                return f"skip: {emu.BOUND_ONLY}: call {mo.tag[5:]} to 0x7100000100: argument register x1 (1 vs 2)"
            return {"agree": "", "fail": "x0 differs", "cut": "skip: the original was cut off"}[mo.tag]
        saved = emu.compare
        emu.compare = compare
        try:
            return o.check(ADDR, lo, "x32")
        finally:
            emu.compare = saved

    def test_a_later_failure_is_not_hidden(self):
        v = self.check(["agree", "bound1", "agree", "fail", "agree"])
        self.assertEqual(v[0], "fail")
        self.assertIn("input 3: x0 differs", v[1])

    def test_a_failure_before_is_the_verdict_as_before(self):
        self.assertEqual(self.check(["fail", "bound1"])[0], "fail")

    def test_no_failure_leaves_it_inconclusive_with_the_first_such_input(self):
        """Every other input agreed and ended without a fault: still no pass, and the detail is the first
        bound-only input's, as when the comparison stopped there."""
        v = self.check(["agree", "bound1", "agree", "bound2", "agree"])
        self.assertEqual((v[0], v[2]), ("inconclusive", 0))
        self.assertTrue(v[1].startswith(f"{port_lift.pcode_emu.BOUND_ONLY}: call 1 "), v[1])

    def test_a_bound_only_input_alone(self):
        v = self.check(["bound1"])
        self.assertEqual(v[0], "inconclusive")
        self.assertTrue(v[1].startswith(port_lift.pcode_emu.BOUND_ONLY), v[1])

    def test_no_retry_after_a_bound_only_input(self):
        """No agreement ended, but after a bound-only input nothing can make the function pass: its cut-off input is
        not taken again at RETRY_SCALE (the longest runs; they were not before #1170 either)."""
        v = self.check(["bound1", "cut"], retried="fail")
        self.assertEqual(v[0], "inconclusive")
        self.assertTrue(v[1].startswith(f"{port_lift.pcode_emu.BOUND_ONLY}: call 1 "), v[1])
        self.assertEqual(self.retried, [])
        v = self.check(["cut", "bound1", "fail"], retried="agree")
        self.assertEqual(v[0], "fail")
        self.assertEqual(self.retried, [])

    def test_a_failure_on_a_retried_input_without_a_bound_only_one(self):
        v = self.check(["cut"], retried="fail")
        self.assertEqual(v[0], "fail")
        self.assertEqual(self.retried, [0])

    def test_the_mutation_gate_stops_at_the_first_bound_only_input(self):
        """bound_stops (equiv_test.gate_judging): a mutant's judgment ends at its first bound-only input, unjudged,
        as before #1170, even when a later input would fail; the gate's counts are unchanged."""
        v = self.check(["agree", "bound1", "fail"], stops=True)
        self.assertEqual((v[0], v[2]), ("inconclusive", 0))
        self.assertTrue(v[1].startswith(f"{port_lift.pcode_emu.BOUND_ONLY}: call 1 "), v[1])
        self.assertEqual(self.check(["fail", "bound1"], stops=True)[0], "fail")

    def test_the_mutation_gate_stops_at_a_bound_only_retry_too(self):
        """bound_stops in the retry phase: no agreement ended, the cut-off inputs are taken again at RETRY_SCALE,
        and the first meets a bound-only difference: the mutant is unjudged there, as before #1170, though a later
        retry fails (without bound_stops that later `fail` is the verdict)."""
        tags = ["cut", "cut"]
        retried = iter(["bound4", "fail"])
        v = self.check(tags, retried=lambda: next(retried), stops=True)
        self.assertEqual((v[0], v[2]), ("inconclusive", 0))
        self.assertTrue(v[1].startswith(f"{port_lift.pcode_emu.BOUND_ONLY}: call 4 "), v[1])
        self.assertEqual(self.retried, [0])
        retried = iter(["bound4", "fail"])
        v = self.check(tags, retried=lambda: next(retried))
        self.assertEqual(v[0], "fail")
        self.assertEqual(self.retried, [0, 1])

    def test_a_bound_only_retry_leaves_it_inconclusive(self):
        v = self.check(["cut", "agree"], retried="bound7")
        self.assertEqual(v[0], "pass")   # (an agreement ended: no retry, as before)
        v = self.check(["cut"], retried="bound7")
        self.assertEqual(v[0], "inconclusive")
        self.assertTrue(v[1].startswith(f"{port_lift.pcode_emu.BOUND_ONLY}: call 7 "), v[1])


if __name__ == "__main__":
    unittest.main()
