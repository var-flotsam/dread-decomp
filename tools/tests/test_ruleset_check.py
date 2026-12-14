"""tools/ruleset_check.py: the tracked ruleset of main against the live one (R2-11, issue #1173)."""

import copy
import json
import tempfile
import unittest
from pathlib import Path

from tools.tests import _path  # noqa: F401

import ruleset_check

ROOT = Path(__file__).resolve().parents[2]
TRACKED = json.loads((ROOT / ".github" / "rulesets" / "main.json").read_text(encoding="utf-8"))


def live_of(tracked: dict) -> dict:
    """The tracked file as the API answers it: with the fields about the ruleset itself."""
    live = copy.deepcopy(tracked)
    live.update({"id": 1, "node_id": "x", "source": "o/r", "source_type": "Repository", "created_at": "t",
                 "updated_at": "t", "current_user_can_bypass": "never", "_links": {}})
    return live


class Compare(unittest.TestCase):
    def test_the_same_ruleset_passes(self):
        self.assertEqual(ruleset_check.compare(TRACKED, live_of(TRACKED)), ([], []))

    def test_a_dropped_required_check_or_strict_rule_differs(self):
        live = live_of(TRACKED)
        checks = next(r for r in live["rules"] if r["type"] == "required_status_checks")["parameters"]
        checks["required_status_checks"] = [c for c in checks["required_status_checks"] if c["context"] != "check"]
        checks["strict_required_status_checks_policy"] = False
        diffs, _ = ruleset_check.compare(TRACKED, live)
        self.assertEqual(len(diffs), 2, diffs)
        self.assertTrue(all(d.startswith("rule required_status_checks: parameter") for d in diffs))

    def test_a_rule_added_or_removed_differs(self):
        live = live_of(TRACKED)
        live["rules"] = [r for r in live["rules"] if r["type"] != "deletion"] + [{"type": "required_signatures"}]
        diffs, _ = ruleset_check.compare(TRACKED, live)
        self.assertIn("rule deletion: tracked, not live", diffs)
        self.assertIn("rule required_signatures: live, not tracked", diffs)

    def test_enforcement_and_conditions_differ(self):
        live = live_of(TRACKED)
        live["enforcement"] = "evaluate"
        live["conditions"] = {"ref_name": {"include": [], "exclude": []}}
        diffs, _ = ruleset_check.compare(TRACKED, live)
        self.assertEqual([d.split(":")[0] for d in diffs], ["enforcement", "conditions"])

    def test_a_new_live_parameter_is_a_note(self):
        live = live_of(TRACKED)
        next(r for r in live["rules"] if r["type"] == "pull_request")["parameters"]["new_default"] = False
        diffs, notes = ruleset_check.compare(TRACKED, live)
        self.assertEqual(diffs, [])
        self.assertEqual(len(notes), 1)

    def test_bypass_actors_compared_only_when_shown(self):
        live = live_of(TRACKED)
        del live["bypass_actors"]
        diffs, notes = ruleset_check.compare(TRACKED, live)
        self.assertEqual(diffs, [])
        self.assertIn("not compared", notes[0])
        live = live_of(TRACKED)
        live["bypass_actors"] = []
        self.assertEqual(ruleset_check.compare(TRACKED, live)[0][0].split(":")[0], "bypass_actors")


class Main(unittest.TestCase):
    def test_exit_status(self):
        with tempfile.TemporaryDirectory() as tmp:
            same = Path(tmp) / "live.json"
            same.write_text(json.dumps(live_of(TRACKED)), encoding="utf-8")
            self.assertEqual(ruleset_check.main(["--live", str(same)]), 0)
            other = live_of(TRACKED)
            other["enforcement"] = "disabled"
            same.write_text(json.dumps(other), encoding="utf-8")
            self.assertEqual(ruleset_check.main(["--live", str(same)]), 1)
            same.write_text("not json", encoding="utf-8")
            self.assertEqual(ruleset_check.main(["--live", str(same)]), 2)


if __name__ == "__main__":
    unittest.main()
