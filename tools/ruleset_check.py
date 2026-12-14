#!/usr/bin/env python3
"""Compare the tracked ruleset of main (.github/rulesets/main.json) with the live one GitHub enforces.

The second review's R2-11 (issue #1173): the tracked file says what the ruleset is (docs/maintaining.md, "The `main`
ruleset"), but only the live ruleset is enforced, and nothing noticed when the two drifted apart. The nightly report
workflow (.github/workflows/nightly.yml) fetches the live ruleset with the repository's token
(`gh api repos/<repo>/rulesets/<id>`) and runs this; a difference fails the job, which opens or updates the issue
"CI failure on main".

Compared: name, target, enforcement, the conditions, and the rules by type (the set of rule types, then each
tracked rule's parameters, value for value). A parameter the live rule has and the tracked file lacks is listed as
a note, never a failure: GitHub adds parameters with their defaults over time. The bypass actors are compared only
when the live answer includes them (a token without admin rights is not shown them). Fields the API adds about the
ruleset itself (id, node_id, source, _links, dates, current_user_can_bypass) are not compared.

Usage:
  python tools/ruleset_check.py --live live.json [--tracked .github/rulesets/main.json]

Exit status: 0, the same; 1, they differ (each difference on its own line); 2, a file cannot be read as JSON.
Standard library only.
"""
from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
TRACKED = ROOT / ".github" / "rulesets" / "main.json"
TOP = ("name", "target", "enforcement", "conditions")


def rules_by_type(rules: list) -> dict[str, dict]:
    out: dict[str, dict] = {}
    for r in rules or []:
        out[r.get("type", "?")] = r.get("parameters") or {}
    return out


def actors(items: list | None) -> list:
    return sorted(json.dumps(a, sort_keys=True) for a in items or [])


def compare(tracked: dict, live: dict) -> tuple[list[str], list[str]]:
    """(differences, notes) between the tracked ruleset and the live one."""
    diffs: list[str] = []
    notes: list[str] = []
    for key in TOP:
        if tracked.get(key) != live.get(key):
            diffs.append(f"{key}: tracked {json.dumps(tracked.get(key), sort_keys=True)}, "
                         f"live {json.dumps(live.get(key), sort_keys=True)}")
    want, have = rules_by_type(tracked.get("rules")), rules_by_type(live.get("rules"))
    for t in sorted(set(want) - set(have)):
        diffs.append(f"rule {t}: tracked, not live")
    for t in sorted(set(have) - set(want)):
        diffs.append(f"rule {t}: live, not tracked")
    for t in sorted(set(want) & set(have)):
        for k, v in sorted(want[t].items()):
            if k not in have[t]:
                diffs.append(f"rule {t}: parameter {k}: tracked {json.dumps(v, sort_keys=True)}, not live")
            elif have[t][k] != v:
                diffs.append(f"rule {t}: parameter {k}: tracked {json.dumps(v, sort_keys=True)}, "
                             f"live {json.dumps(have[t][k], sort_keys=True)}")
        for k in sorted(set(have[t]) - set(want[t])):
            notes.append(f"rule {t}: parameter {k} is live ({json.dumps(have[t][k], sort_keys=True)}), not tracked")
    if "bypass_actors" in live:
        if actors(tracked.get("bypass_actors")) != actors(live.get("bypass_actors")):
            diffs.append(f"bypass_actors: tracked {actors(tracked.get('bypass_actors'))}, "
                         f"live {actors(live.get('bypass_actors'))}")
    else:
        notes.append("bypass_actors: not in the live answer (the token cannot see them), not compared")
    return diffs, notes


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--live", type=Path, required=True, help="the live ruleset, as `gh api .../rulesets/<id>` prints it")
    ap.add_argument("--tracked", type=Path, default=TRACKED, help="the tracked ruleset (default: %(default)s)")
    args = ap.parse_args(argv)
    try:
        tracked = json.loads(args.tracked.read_text(encoding="utf-8"))
        live = json.loads(args.live.read_text(encoding="utf-8"))
    except (OSError, ValueError) as e:
        print(f"ruleset_check: {e}", file=sys.stderr)
        return 2
    diffs, notes = compare(tracked, live)
    for n in notes:
        print(f"note: {n}")
    for d in diffs:
        print(f"DIFFERS {d}")
    print(f"ruleset_check: {len(diffs)} differences between the tracked and the live ruleset")
    return 1 if diffs else 0


if __name__ == "__main__":
    sys.exit(main())
