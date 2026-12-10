#!/usr/bin/env python3
"""Judge the committed verdicts of data/equivalence.csv again and compare (the review of 2026-12-01, V3).

A `proved`, `tested` or `behaves` row is a claim tools/check.py takes on trust: it checks only the row's rules and
digest. This tool has tools/equiv_test.py judge the rows again (--rejudge, a dry run: nothing is written) and
compares each fresh verdict with the committed one. The self-hosted check (.github/workflows/check-local.yml) runs
it in two halves, each switched on by its own repository variable (the second review's R2-4, 2026-12-10):
  - a pull request (SELF_HOSTED_EQUIV_PR): the claims it adds or changes, and when it changes a proof tool, SAMPLE
    more of the claims it did not change, by a seed (its merge base and number), so that a tool change is tried on
    rows it did not touch without judging the whole table inside a pull request's check. Past CAP changed rows it
    fails closed (pr-rows): a full re-judge by hand is required, and a maintainer who has read it labels the pull
    request OVER_CAP_LABEL (over_cap_accepted(): only with a successful full re-judge of the pull request's head).
    A row whose digest format alone changed (format_only(): its empty evidence columns may be filled, once; a
    changed proof or cross-check is a change) counts as changed unless pr-rows verifies on the code that the old
    digest is an older format's digest of it (restamp_verified());
    each function is stopped at PR_LIMIT seconds (--limit), so the worst case fits the job (CAP's comment);
  - nightly (SELF_HOSTED_EQUIV_NIGHTLY): one part in ROTATION of the claims, by the sha256 of the address and the
    day (rotation()), so every row is judged once a week at a seventh of a full pass's cost.
A full pass is by hand: workflow_dispatch with `rejudge` ticked.

The order of verdicts: proved > tested = behaves > inconclusive > fail (`contradiction`, `not registers` and any
other word rank with fail). `proved` with "cross-check not completed" in its detail is `proved`: the proof is what
counts. A fresh verdict at least as good as the committed one agrees; a worse one is a DISAGREEMENT and fails the
run, with two exceptions, which are "not reproduced" instead:
  - no fresh verdict at all for the row (the process stopped, ran out of memory, or the source no longer builds);
  - a committed `tested` or `behaves` row that comes back `inconclusive`: the emulator test ran out of budget or
    coverage this time (its inputs, coverage and mutants are bounded by --budget).
The rows not reproduced are judged once more, in the same job, with twice the budget (pass 2); a row still not
reproduced then is a disagreement. A committed `proved` row has no budget exception: both proofs (the renaming walk
and the symbolic proof) are deterministic and unbounded in time, run before the emulator, and a stopped
cross-check keeps the verdict `proved`, so a `proved` row that comes back anything else lost its proof.
A fresh digest other than the row's is printed as a note (the code changed since it was judged); failing that is
tools/check.py's business.

What reaches the log: addresses, source paths, verdict words and counts. equiv_test.py's own output, whose
details may quote values the emulator saw, goes to files under --work (build/, never uploaded).

  changed    the claim rows a pull request adds or changes (BASE and HEAD tables), the format-only ones apart; with
             --tools-changed, --sample of the unchanged claims, seeded by --seed (no game files)
  pr-rows    the rows a pull request's check judges: the changed ones and the format-only ones not verified,
             exit 1 past --cap (unless --over-cap-label and a successful full re-judge of --head, found by the gh
             CLI in --repo: over_cap_accepted()), and the sample (builds src/)
  compare    fresh verdicts (equiv_test.py --json files or their .jsonl companions) against the table
  run        pass 1 (sequential --shard parts, one equiv_test.py process at a time), compare, pass 2 with twice the
             budget for the rows not reproduced, the final comparison; exit 1 on a disagreement

Usage:
  python tools/equiv_audit.py changed --base BASE.csv --head data/equivalence.csv --out R.txt --formats-out F.txt
  python tools/equiv_audit.py compare --json build/v3/rj_1.json --shard 1/4    # a dry --rejudge --shard 1/4 run
  python tools/equiv_audit.py changed --base B.csv --out R.txt --tools-changed --seed SHA:N --sample-out S.txt
  python tools/equiv_audit.py pr-rows --version 2.1.0 --rows R.txt --formats F.txt --sample S.txt --out J.txt
  python tools/equiv_audit.py run --version 2.1.0 --only @J.txt --budget 40 --limit 240 --work build/equiv-ci
  python tools/equiv_audit.py run --version 2.1.0 --rotate 7 --work build/equiv-nightly    # tonight's seventh
  python tools/equiv_audit.py run --version 2.1.0 --shards 4 --work build/equiv-full    # every claim (by hand)
"""

from __future__ import annotations

import argparse
import csv
import hashlib
import json
import re
import subprocess
import sys
from dataclasses import dataclass
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
TABLE = ROOT / "data" / "equivalence.csv"
CLAIMS = ("proved", "tested", "behaves")
RANK = {"proved": 3, "tested": 2, "behaves": 2, "inconclusive": 1, "fail": 0}
# The pull-request half's bounds (the second review's R2-4 and the review of #1163). Its worst case must fit in the
# check job: CAP + SAMPLE = 16 rows, each stopped at PR_LIMIT seconds in pass 1 (--budget PR_BUDGET, whose
# cross-check stops at 5 x the budget, 200 s, before the limit) and at twice that in pass 2: 16 x (240 + 480) s =
# 11,520 s = 192 minutes, the step's timeout in check-local.yml with the restamp check's build before it.
CAP = 12              # the claim rows a pull request may add or change and be judged in its check; past it, it fails
SAMPLE = 4            # unchanged rows a pull request that changes a proof tool judges as well (unchanged_sample())
BUDGET = 60.0         # equiv_test.py's default --budget, seconds per function
PR_BUDGET = 40.0      # the pull-request half's --budget
PR_LIMIT = 240.0      # the pull-request half's --limit (equiv_test.py --max-seconds-per-function), pass 1


def rank(verdict: str) -> int:
    return RANK.get(verdict, 0)


def read_table(path: Path) -> dict[int, dict]:
    """address -> row of an equivalence table; an absent or empty file is an empty table."""
    if not path.is_file():
        return {}
    with path.open(newline="", encoding="utf-8") as fh:
        return {int(r["address"], 16): r for r in csv.DictReader(fh) if r.get("address")}


def read_fresh(paths: list[Path]) -> dict[int, dict]:
    """address -> fresh verdict, from equiv_test.py --json files or their .jsonl companions (for a --json path that
    was not written, its .jsonl; a line a stopped run left half written is skipped). A later file wins."""
    out: dict[int, dict] = {}
    for path in paths:
        if not path.is_file() and path.with_suffix(".jsonl").is_file():
            path = path.with_suffix(".jsonl")
        if not path.is_file():
            continue
        text = path.read_text(encoding="utf-8")
        if text.lstrip().startswith("["):
            objs = json.loads(text)
        else:
            objs = []
            for line in text.splitlines():
                try:
                    objs.append(json.loads(line))
                except json.JSONDecodeError:
                    pass
        for o in objs:
            if isinstance(o, dict) and o.get("address") and o.get("verdict"):
                out[int(o["address"], 16)] = o
    return out


def targets(table: dict[int, dict], only: set[int] | None = None, shard: tuple[int, int] | None = None) -> list[int]:
    """The rows a `--rejudge [--only ...] [--shard K/N]` run of equiv_test.py judges (its TARGETS), claims only."""
    rows = sorted(a for a in table if only is None or a in only)
    if shard:
        k, n = shard
        rows = rows[k - 1::n]
    return [a for a in rows if table[a]["verdict"] in CLAIMS]


@dataclass
class Finding:
    address: int
    committed: str
    fresh: str | None      # None: no fresh verdict
    outcome: str           # "agrees", "better", "not reproduced", "DISAGREES"
    stale: bool = False    # the fresh digest is not the row's
    file: str = ""


def compare(table: dict[int, dict], fresh: dict[int, dict], addresses: list[int], final: bool = False) -> list[Finding]:
    """One Finding per claim row in `addresses` (the module's docstring has the rule). `final`: a row not
    reproduced is a disagreement (pass 2)."""
    out = []
    for a in addresses:
        row = table[a]
        committed = row["verdict"]
        if committed not in CLAIMS:
            continue
        o = fresh.get(a)
        if o and o.get("limit"):   # (stopped at --limit: no verdict on the function, as a stopped process)
            o = None
        v = o["verdict"] if o else None
        if v is None or (committed in ("tested", "behaves") and v == "inconclusive"):
            outcome = "not reproduced"
        elif rank(v) > rank(committed):
            outcome = "better"
        elif rank(v) == rank(committed):
            outcome = "agrees"
        else:
            outcome = "DISAGREES"
        if final and outcome == "not reproduced":
            outcome = "DISAGREES"
        out.append(Finding(a, committed, v, outcome, bool(o) and o.get("digest") != row["digest"],
                           (o or {}).get("file", "")))
    return out


def report(findings: list[Finding], title: str) -> int:
    """Print the findings other than agreement, and a count line; the number of disagreements."""
    for f in findings:
        if f.outcome != "agrees" or f.stale:
            print(f"{f.outcome:15} {f.address:#x}  committed {f.committed}, fresh {f.fresh or '(none)'}"
                  + (f"  {f.file}" if f.file else "")
                  + ("  (note: the fresh digest is not the row's: the code changed since it was judged)" if f.stale else ""))
    counts = {k: sum(1 for f in findings if f.outcome == k) for k in ("agrees", "better", "not reproduced", "DISAGREES")}
    print(f"{title}: {len(findings)} claims; {counts['agrees']} agree, {counts['better']} better, "
          f"{counts['not reproduced']} not reproduced, {counts['DISAGREES']} disagree", flush=True)
    return counts["DISAGREES"]


FORMAT_ONLY = ("digest", "proof", "crosscheck")   # the columns a format-only change of a row may touch
EVIDENCE = ("proof", "crosscheck")                 # of them, those a format-only change may only fill


def format_only(b: dict | None, h: dict) -> bool:
    """Whether row `h` differs from its base `b` only in the format of its digest (another "aN:" prefix) and, once,
    in the evidence columns `proof` and `crosscheck`: the one-time fill of 2026-12-10, where the base row has both
    empty; verdict, rules, detail and every other column alike. A changed proof or cross-check of a row that had
    either is a changed row (the review of #1163). Such a row is not counted as changed for the cap only once
    restamp_verified() has verified, on the code src/ compiles to, that the base digest is an older format's digest
    of the code the head digest is of; until then (and when that fails) it is judged like a changed row."""
    if b is None or b.get("verdict") != h.get("verdict"):
        return False
    if h.get("verdict") != "proved" and any(h.get(k, "") for k in EVIDENCE):
        return False      # (the columns mean something on a `proved` row only: the third review of #1163)
    if any(b.get(k, "") != h.get(k, "") for k in set(b) | set(h) if k not in FORMAT_ONLY):
        return False
    if any(b.get(k, "") for k in EVIDENCE) and any(b.get(k, "") != h.get(k, "") for k in EVIDENCE):
        return False
    bd, hd = b.get("digest", ""), h.get("digest", "")
    return bd == hd or bd.split(":", 1)[0] != hd.split(":", 1)[0]


def changed(base: dict[int, dict], head: dict[int, dict]) -> tuple[list[int], list[int]]:
    """(the claim rows of `head` that `base` lacks or holds otherwise, those of them whose change is format_only()),
    each sorted and apart. Neither is capped here: past the cap the pull-request half fails (main())."""
    rows = [a for a, r in head.items() if r["verdict"] in CLAIMS and base.get(a) != r]
    formats = [a for a in rows if format_only(base.get(a), head[a])]
    return sorted(set(rows) - set(formats)), sorted(formats)


def over_cap_sample(rows: list[int], cap: int = CAP) -> list[int]:
    """`cap` of `rows` by the sha256 of the address: what a pull request past the cap whose full re-judge a
    maintainer has read (the label OVER_CAP_LABEL) still judges in its own check."""
    return sorted(sorted(rows, key=lambda a: hashlib.sha256(f"{a:#x}".encode()).hexdigest())[:cap])


OVER_CAP_LABEL = "equiv-full-rejudge-read"   # docs/maintaining.md, "The nightly re-judge": past the cap
WORKFLOW = "check-local.yml"                 # the workflow whose dispatch run with `rejudge` is the full re-judge
REJUDGE_JOB = "re-judge verdicts"            # its job that judges every claim (the `name:` of `rejudge`)


def over_cap_accepted(head: str, labelled: bool, runs: list[dict]) -> tuple[bool, str]:
    """Whether a pull request past the cap may pass, and why (the review of #1163: the label alone is tied to no
    commit). Only when the label OVER_CAP_LABEL is on it AND `runs` (dispatch_runs()) holds a workflow_dispatch run
    of WORKFLOW that concluded `success` on exactly `head`, the pull request's head commit, whose REJUDGE_JOB job
    concluded `success` (not skipped: a dispatch without `rejudge` ticked skips it). A push after the label changes
    the head, so the check fails again until a full re-judge of the new head passes. What the run judged is still
    the maintainer's to read (docs/maintaining.md)."""
    if not labelled:
        return False, f"the pull request has no label {OVER_CAP_LABEL}"
    if not re.fullmatch(r"[0-9a-f]{40}", head or ""):
        return False, f"no head commit to tie the label to ({head!r})"
    for r in runs:
        if r.get("headSha") != head or r.get("event") != "workflow_dispatch" or r.get("conclusion") != "success":
            continue
        if any(j.get("name") == REJUDGE_JOB and j.get("conclusion") == "success" for j in r.get("jobs") or ()):
            return True, f"run {r.get('databaseId')} re-judged every claim on {head[:12]} and passed"
    return False, (f"no successful workflow_dispatch run of {WORKFLOW} on {head[:12]} whose job {REJUDGE_JOB!r} "
                   "passed (dispatch it with `rejudge` ticked on this exact commit)")


def dispatch_runs(repo: str, head: str) -> list[dict]:
    """The successful workflow_dispatch runs of WORKFLOW on commit `head` of `repo`, each with its `jobs`, by the gh
    CLI (GH_TOKEN with actions: read). Any failure gives none, so over_cap_accepted() refuses."""
    def gh(*args: str) -> object:
        out = subprocess.run(["gh", *args], capture_output=True, text=True, timeout=120)
        if out.returncode:
            raise RuntimeError(out.stderr.strip()[:200])
        return json.loads(out.stdout or "null")
    try:
        runs = gh("run", "list", "--repo", repo, "--workflow", WORKFLOW, "--event", "workflow_dispatch",
                  "--commit", head, "--status", "success", "--limit", "20",
                  "--json", "databaseId,headSha,event,conclusion") or []
        for r in runs:
            r["jobs"] = (gh("run", "view", str(r["databaseId"]), "--repo", repo, "--json", "jobs") or {}).get("jobs", [])
        return runs
    except (OSError, RuntimeError, ValueError, KeyError, subprocess.TimeoutExpired) as e:
        print(f"equiv_audit: the dispatch runs could not be read ({e}): none counted")
        return []


def over_cap_message(n: int, cap: int = CAP) -> str:
    return (f"equiv_audit: {n} claim rows added or changed, more than the {cap} a pull request's check judges: a full "
            f"re-judge is required. Run the workflow ({WORKFLOW}) by hand on this branch's head commit with `rejudge` "
            f"ticked; when it passes, a maintainer who has read that run adds the label {OVER_CAP_LABEL} and runs this "
            "check again; a later push needs a new run (docs/maintaining.md, \"The nightly re-judge\").")


def restamp_verified(version: str, pairs: dict[int, str], head: dict[int, dict]) -> set[int]:
    """Of `pairs` (address -> its base digest), those whose base digest equiv_test.restamp_plan() finds to be an
    older format's digest of the code src/ compiles to now, and whose head digest is today's digest of that same
    code (or the two digests are equal and current). Compiles every file of src/ with a NON_MATCHING mark."""
    sys.path.insert(0, str(ROOT / "tools"))
    import asmdiff
    import equiv_test
    rows = {a: dict(head[a], digest=d) for a, d in pairs.items() if a in head}
    found = {a: [f for _, f in fs] for a, fs in
             equiv_test.table_functions(asmdiff.Original(version), rows, "restamped").items()}
    new, same, _ = equiv_test.restamp_plan(rows, found)
    return {a for a in rows if new.get(a) == head[a]["digest"] or (a in same and pairs[a] == head[a]["digest"])}


def unchanged_sample(head: dict[int, dict], base: dict[int, dict], n: int, seed: str) -> list[int]:
    """`n` claim rows of `head` that `base` holds alike, chosen by the sha256 of the seed and the address: for a pull
    request that changes a proof tool, which may change any row's verdict without changing the row, a bounded sample
    of the rows it did not change, beside those it did (2026-12-10, the second review's R2-4: never the whole table
    inside a pull request's check). The seed is the pull request's merge base and number, so a push of more
    commits does not draw it anew."""
    rows = [a for a, r in head.items() if r["verdict"] in CLAIMS and base.get(a) == r]
    return sorted(sorted(rows, key=lambda a: hashlib.sha256(f"{seed}:{a:#x}".encode()).hexdigest())[:n])


ROTATION = 7   # the nightly half judges one part in ROTATION of the claims (a night's part; every row once a week)


def rotation_part(address: int, parts: int = ROTATION) -> int:
    """The part (0 .. parts-1) of the nightly rotation a row belongs to, by the sha256 of its address: fixed, so
    every row is judged once in `parts` nights."""
    return int(hashlib.sha256(f"{address:#x}".encode()).hexdigest(), 16) % parts


def todays_part(parts: int = ROTATION, day: int | None = None) -> int:
    """The part of the rotation the night of `day` (a proleptic Gregorian ordinal, UTC; today's by default) judges."""
    import datetime
    if day is None:
        day = datetime.datetime.now(datetime.timezone.utc).date().toordinal()
    return day % parts


def rotation(table: dict[int, dict], part: int, parts: int = ROTATION) -> set[int]:
    """The claim rows of `table` in the rotation's part `part`."""
    return {a for a, r in table.items() if r["verdict"] in CLAIMS and rotation_part(a, parts) == part}


def write_addresses(path: Path, addresses: list[int]) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text("".join(f"{a:#x}\n" for a in addresses), encoding="utf-8")


def read_addresses(args: list[str]) -> set[int]:
    """Addresses given as 0x... words, or @FILE with one per line."""
    out = set()
    for x in args:
        words = Path(x[1:]).read_text(encoding="utf-8").split() if x.startswith("@") else [x]
        out |= {int(w, 16) for w in words if w.strip()}
    return out


def rejudge(version: str, only: Path, work: Path, json_path: Path, budget: float, shard: tuple[int, int] | None,
            python: str = sys.executable, limit: float | None = None) -> None:
    """One dry equiv_test.py --rejudge process (waited for: one at a time); its output to a log under `work`.
    `limit`: each function stopped after that many seconds (--max-seconds-per-function; no verdict for it)."""
    work.mkdir(parents=True, exist_ok=True)
    cmd = [python, str(ROOT / "tools" / "equiv_test.py"), "--version", version, "--rejudge", "--only", f"@{only}",
           "--work", str(work), "--json", str(json_path), "--budget", f"{budget:g}"]
    if limit:
        cmd += ["--max-seconds-per-function", f"{limit:g}"]
    if shard:
        cmd += ["--shard", f"{shard[0]}/{shard[1]}"]
    log = json_path.with_suffix(".log")
    for old in (json_path, json_path.with_suffix(".jsonl")):   # (an earlier run's verdicts are not this one's)
        old.unlink(missing_ok=True)
    with log.open("w", encoding="utf-8") as fh:
        rc = subprocess.run(cmd, cwd=ROOT, stdout=fh, stderr=subprocess.STDOUT).returncode
    # (1 is equiv_test.py's own word for a fail or a contradiction among its verdicts, which compare() reads)
    if rc not in (0, 1):
        print(f"  equiv_test.py exited {rc}; its output is in {log}", flush=True)


def missing_inputs(version: str) -> list[str]:
    """What equiv_test.py needs besides check.py's inputs and is not there: the P-code oracle's two caches, complete
    (without the ABI facts' table they would be computed lazily, in another order, and could judge otherwise)."""
    import pickle
    sys.path.insert(0, str(ROOT / "tools"))
    import abi_facts
    missing = []
    facts = ROOT / "build" / "port" / f"abi_facts_v{abi_facts.CACHE_VERSION}.pickle"
    try:
        with facts.open("rb") as fh:
            saved = pickle.load(fh)
        if saved.get("version") != abi_facts.CACHE_VERSION or not saved.get("complete"):
            missing.append(f"{facts.relative_to(ROOT).as_posix()} (not a complete table of this version)")
    except OSError:
        missing.append(f"{facts.relative_to(ROOT).as_posix()} (tools/worktree_setup.py --oracle copies it)")
    if not (ROOT / "build" / "port" / "pcode_cache.pickle").is_file():
        missing.append("build/port/pcode_cache.pickle (tools/worktree_setup.py --oracle copies it)")
    for p in (ROOT / "orig" / version / "exefs" / "main", ROOT / "build" / "recon" / version / "main_eh_functions.json"):
        if not p.is_file():
            missing.append(p.relative_to(ROOT).as_posix())
    return missing


def run(version: str, table_path: Path, only: set[int] | None, shards: int, work: Path, budget: float,
        limit: float | None = None) -> int:
    """`run`: pass 1 in `shards` sequential parts, the comparison, pass 2 (twice the budget, and twice `limit`) for
    the rows not reproduced, the final comparison. The number of disagreements (a missing input counts as one).
    `limit`: seconds per function before it is stopped with no verdict (not reproduced), pass 1."""
    extra = (lambda k: {"limit": k * limit}) if limit else (lambda k: {})
    table = read_table(table_path)
    claims = targets(table, only)
    if not claims:
        print("equiv_audit: no claim to judge again")
        return 0
    missing = missing_inputs(version)
    if missing:
        print("equiv_audit: missing, so nothing was judged: " + "; ".join(missing))
        return 1
    work.mkdir(parents=True, exist_ok=True)
    listed = work / "claims.txt"
    write_addresses(listed, claims)
    print(f"equiv_audit: pass 1, {len(claims)} claims in {shards} part(s), --budget {budget:g}", flush=True)
    paths = []
    for k in range(1, shards + 1):
        path = work / f"pass1_{k}.json"
        rejudge(version, listed, work / f"pass1_{k}", path, budget, (k, shards) if shards > 1 else None, **extra(1))
        paths.append(path)
        print(f"  part {k} of {shards}: {len(read_fresh([path]))} verdicts", flush=True)
    fresh = read_fresh(paths)
    first = compare(table, fresh, claims)
    bad = report(first, "pass 1")
    again = [f.address for f in first if f.outcome == "not reproduced"]
    if not again:
        return bad
    retry = work / "retry.txt"
    write_addresses(retry, again)
    print(f"equiv_audit: pass 2, {len(again)} rows not reproduced, --budget {2 * budget:g}", flush=True)
    path = work / "pass2.json"
    rejudge(version, retry, work / "pass2", path, 2 * budget, None, **extra(2))
    fresh.update(read_fresh([path]))
    final = compare(table, fresh, again, final=True)
    return bad + report(final, "pass 2")


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    c = sub.add_parser("changed", help="the claim rows HEAD adds or changes against BASE (no game files)")
    c.add_argument("--base", type=Path, required=True, help="the base branch's table (absent: empty)")
    c.add_argument("--head", type=Path, default=TABLE)
    c.add_argument("--out", type=Path, help="write the changed rows here, one per line (format-only ones apart)")
    c.add_argument("--formats-out", type=Path,
                   help="write the format-only changes here, `ADDRESS BASE_DIGEST` a line (pr-rows verifies them)")
    c.add_argument("--sample-out", type=Path, help="write the unchanged sample here (--tools-changed)")
    c.add_argument("--tools-changed", action="store_true",
                   help="the pull request changes a proof tool: a sample of the claim rows it did not change too "
                        "(--sample, seeded by --seed)")
    c.add_argument("--sample", type=int, default=SAMPLE, help=f"rows of that sample (default {SAMPLE})")
    c.add_argument("--seed", default="", help="the sample's seed (the pull request's merge base and number)")
    p = sub.add_parser("pr-rows", help="the rows a pull request's check judges, or exit 1 past the cap (builds src/)")
    p.add_argument("--version", required=True)
    p.add_argument("--table", type=Path, default=TABLE)
    p.add_argument("--rows", type=Path, required=True, help="`changed --out`")
    p.add_argument("--formats", type=Path, help="`changed --formats-out`: verified by restamp_verified()")
    p.add_argument("--sample", type=Path, help="`changed --sample-out`")
    p.add_argument("--cap", type=int, default=CAP)
    p.add_argument("--over-cap-label", action="store_true",
                   help=f"the pull request has the label {OVER_CAP_LABEL}: past the cap, with a successful full "
                        "re-judge of --head (over_cap_accepted()), judge a fixed sample of --cap rows instead of failing")
    p.add_argument("--head", default="", help="the pull request's head commit (the full re-judge must be of it)")
    p.add_argument("--repo", default="", help="OWNER/NAME, where dispatch_runs() looks for that run")
    p.add_argument("--out", type=Path, required=True, help="the rows to judge, one per line")
    m = sub.add_parser("compare", help="fresh verdicts against the table")
    m.add_argument("--json", type=Path, nargs="+", required=True, help="equiv_test.py --json files (or .jsonl)")
    m.add_argument("--table", type=Path, default=TABLE)
    m.add_argument("--only", nargs="+", metavar="ADDR", help="the rows the run was given (0x... or @FILE)")
    m.add_argument("--shard", type=lambda t: tuple(int(x) for x in t.split("/")), metavar="K/N",
                   help="the --shard the run was given")
    m.add_argument("--final", action="store_true", help="a row not reproduced is a disagreement")
    r = sub.add_parser("run", help="judge the claims again and compare (two passes)")
    r.add_argument("--version", required=True)
    r.add_argument("--table", type=Path, default=TABLE)
    r.add_argument("--only", nargs="+", metavar="ADDR", help="these rows only (0x... or @FILE); default every claim")
    r.add_argument("--rotate", type=int, metavar="N",
                   help="only tonight's part of N (rotation_part(): every row once in N nights; the nightly half "
                        "uses 7)")
    r.add_argument("--day", type=int, help=argparse.SUPPRESS)   # (a test's: the day --rotate takes, as an ordinal)
    r.add_argument("--shards", type=int, default=1, help="pass 1 in this many sequential parts (memory)")
    r.add_argument("--work", type=Path, default=ROOT / "build" / "equiv-audit")
    r.add_argument("--budget", type=float, default=BUDGET)
    r.add_argument("--limit", type=float, help="seconds per function in pass 1 (twice in pass 2), then no verdict")
    args = ap.parse_args()
    if args.cmd == "changed":
        base, head = read_table(args.base), read_table(args.head)
        if args.tools_changed and not args.seed:
            ap.error("--tools-changed needs --seed")
        rows, formats = changed(base, head)
        print(f"equiv_audit: {len(rows)} claim rows added or changed, and {len(formats)} whose digest format alone "
              "changed, empty evidence columns perhaps filled (counted as changed unless pr-rows verifies the restamp)")
        more = unchanged_sample(head, base, args.sample, args.seed) if args.tools_changed else []
        if more:
            print(f"equiv_audit: a proof tool changed: {len(more)} unchanged claim rows sampled as well")
        if args.out:
            write_addresses(args.out, rows)
        if args.formats_out:
            args.formats_out.parent.mkdir(parents=True, exist_ok=True)
            args.formats_out.write_text("".join(f"{a:#x} {base[a]['digest']}\n" for a in formats), encoding="utf-8")
        if args.sample_out:
            write_addresses(args.sample_out, more)
        print(" ".join(f"{a:#x}" for a in rows + more))
        return 0
    if args.cmd == "pr-rows":
        head = read_table(args.table)
        rows = set(read_addresses([f"@{args.rows}"])) if args.rows.is_file() else set()
        pairs = {}
        if args.formats and args.formats.is_file():
            for line in args.formats.read_text(encoding="utf-8").splitlines():
                if line.split():
                    a, d = line.split()
                    pairs[int(a, 16)] = d
        verified = restamp_verified(args.version, pairs, head) if pairs else set()
        unverified = set(pairs) - verified
        print(f"equiv_audit: {len(verified)} of {len(pairs)} format-only rows verified as a restamp of today's code; "
              f"{len(unverified)} counted as changed")
        rows |= unverified
        if len(rows) > args.cap:
            runs = dispatch_runs(args.repo, args.head) if args.over_cap_label and args.repo else []
            ok, why = over_cap_accepted(args.head, args.over_cap_label, runs)
            if not ok:
                print(over_cap_message(len(rows), args.cap))
                print(f"equiv_audit: not accepted: {why}")
                return 1
            print(f"equiv_audit: {len(rows)} claim rows changed, past the cap of {args.cap}; the label "
                  f"{OVER_CAP_LABEL} and {why}: judging a fixed sample of {args.cap} here")
            rows = set(over_cap_sample(sorted(rows), args.cap))
        sample = read_addresses([f"@{args.sample}"]) if args.sample and args.sample.is_file() else set()
        write_addresses(args.out, sorted(rows | sample))
        print(f"equiv_audit: {len(rows | sample)} rows to judge")
        return 0
    if args.cmd == "compare":
        table = read_table(args.table)
        addresses = targets(table, read_addresses(args.only) if args.only else None, args.shard)
        return 1 if report(compare(table, read_fresh(args.json), addresses, args.final), "compare") else 0
    if args.shards < 1:
        ap.error("--shards: at least 1")
    only = read_addresses(args.only) if args.only else None
    if args.rotate is not None:
        if args.rotate < 1 or args.only:
            ap.error("--rotate N: N at least 1, and not with --only")
        part = todays_part(args.rotate, args.day)
        only = rotation(read_table(args.table), part, args.rotate)
        print(f"equiv_audit: part {part + 1} of {args.rotate} of the rotation: {len(only)} claims")
    return 1 if run(args.version, args.table, only, args.shards, args.work.resolve(), args.budget, args.limit) else 0


if __name__ == "__main__":
    sys.exit(main())
