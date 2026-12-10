#!/usr/bin/env python3
"""Judge the committed verdicts of data/equivalence.csv again and compare (the review of 2026-12-01, V3).

A `proved`, `tested` or `behaves` row is a claim tools/check.py takes on trust: it checks only the row's rules and
digest. This tool has tools/equiv_test.py judge the rows again (--rejudge, a dry run: nothing is written) and
compares each fresh verdict with the committed one. The self-hosted check (.github/workflows/check-local.yml) runs
it in two halves, each switched on by its own repository variable (the second review's R2-4, 2026-12-10):
  - a pull request (SELF_HOSTED_EQUIV_PR): the claims it adds or changes, at most CAP; and when it changes a proof
    tool, SAMPLE more of the claims it did not change, by a seed (its head commit), so that a tool change is tried
    on rows it did not touch without judging the whole table inside a pull request's check;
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

  changed    the claim rows a pull request adds or changes (BASE and HEAD tables), at most --cap of them: past the
             cap, a deterministic sample (ordered by the sha256 of the address); with --tools-changed, --sample more
             of the unchanged claims, seeded by --seed
  compare    fresh verdicts (equiv_test.py --json files or their .jsonl companions) against the table
  run        pass 1 (sequential --shard parts, one equiv_test.py process at a time), compare, pass 2 with twice the
             budget for the rows not reproduced, the final comparison; exit 1 on a disagreement

Usage:
  python tools/equiv_audit.py changed --base BASE.csv --head data/equivalence.csv --out build/equiv-ci/rows.txt
  python tools/equiv_audit.py compare --json build/v3/rj_1.json --shard 1/4    # a dry --rejudge --shard 1/4 run
  python tools/equiv_audit.py changed --base B.csv --head data/equivalence.csv --tools-changed --seed SHA --out R.txt
  python tools/equiv_audit.py run --version 2.1.0 --rotate 7 --work build/equiv-nightly    # tonight's seventh
  python tools/equiv_audit.py run --version 2.1.0 --shards 4 --work build/equiv-full    # every claim (by hand)
  python tools/equiv_audit.py run --version 2.1.0 --only @build/equiv-ci/rows.txt --work build/equiv-ci   # a PR's
"""

from __future__ import annotations

import argparse
import csv
import hashlib
import json
import subprocess
import sys
from dataclasses import dataclass
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
TABLE = ROOT / "data" / "equivalence.csv"
CLAIMS = ("proved", "tested", "behaves")
RANK = {"proved": 3, "tested": 2, "behaves": 2, "inconclusive": 1, "fail": 0}
CAP = 40              # the rows a pull request's run judges at most, of those it adds or changes
SAMPLE = 12           # unchanged rows a pull request that changes a proof tool judges as well (unchanged_sample())
BUDGET = 60.0         # equiv_test.py's default --budget, seconds per function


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


def changed(base: dict[int, dict], head: dict[int, dict], cap: int = CAP) -> tuple[list[int], int]:
    """(the claim rows of `head` that `base` lacks or holds otherwise, at most `cap` of them, how many there were).
    Past the cap, the first `cap` by the sha256 of the address: the same sample on every run."""
    rows = [a for a, r in head.items() if r["verdict"] in CLAIMS and base.get(a) != r]
    sample = sorted(rows, key=lambda a: hashlib.sha256(f"{a:#x}".encode()).hexdigest())[:cap]
    return sorted(sample), len(rows)


def unchanged_sample(head: dict[int, dict], base: dict[int, dict], n: int, seed: str) -> list[int]:
    """`n` claim rows of `head` that `base` holds alike, chosen by the sha256 of the seed and the address: for a pull
    request that changes a proof tool, which may change any row's verdict without changing the row, a bounded sample
    of the rows it did not change, beside those it did (2026-12-10, the second review's R2-4: never the whole table
    inside a pull request's check). The seed is the pull request's head commit, so each push samples anew."""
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
            python: str = sys.executable) -> None:
    """One dry equiv_test.py --rejudge process (waited for: one at a time); its output to a log under `work`."""
    work.mkdir(parents=True, exist_ok=True)
    cmd = [python, str(ROOT / "tools" / "equiv_test.py"), "--version", version, "--rejudge", "--only", f"@{only}",
           "--work", str(work), "--json", str(json_path), "--budget", f"{budget:g}"]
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


def run(version: str, table_path: Path, only: set[int] | None, shards: int, work: Path, budget: float) -> int:
    """`run`: pass 1 in `shards` sequential parts, the comparison, pass 2 (twice the budget) for the rows not
    reproduced, the final comparison. The number of disagreements (a missing input counts as one)."""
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
        rejudge(version, listed, work / f"pass1_{k}", path, budget, (k, shards) if shards > 1 else None)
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
    rejudge(version, retry, work / "pass2", path, 2 * budget, None)
    fresh.update(read_fresh([path]))
    final = compare(table, fresh, again, final=True)
    return bad + report(final, "pass 2")


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    c = sub.add_parser("changed", help="the claim rows HEAD adds or changes against BASE, capped")
    c.add_argument("--base", type=Path, required=True, help="the base branch's table (absent: empty)")
    c.add_argument("--head", type=Path, default=TABLE)
    c.add_argument("--cap", type=int, default=CAP)
    c.add_argument("--out", type=Path, help="write the addresses here, one per line")
    c.add_argument("--tools-changed", action="store_true",
                   help="the pull request changes a proof tool: add a sample of the claim rows it did not change "
                        "(--sample, seeded by --seed)")
    c.add_argument("--sample", type=int, default=SAMPLE, help=f"rows of that sample (default {SAMPLE})")
    c.add_argument("--seed", default="", help="the sample's seed (the pull request's head commit)")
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
    args = ap.parse_args()
    if args.cmd == "changed":
        base, head = read_table(args.base), read_table(args.head)
        rows, n = changed(base, head, args.cap)
        if n > len(rows):
            print(f"equiv_audit: {n} claim rows added or changed; judging a sample of {len(rows)}")
        else:
            print(f"equiv_audit: {n} claim rows added or changed")
        if args.tools_changed:
            if not args.seed:
                ap.error("--tools-changed needs --seed")
            more = unchanged_sample(head, base, args.sample, args.seed)
            print(f"equiv_audit: a proof tool changed: {len(more)} unchanged claim rows sampled as well")
            rows = sorted(set(rows) | set(more))
        if args.out:
            write_addresses(args.out, rows)
        print(" ".join(f"{a:#x}" for a in rows))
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
    return 1 if run(args.version, args.table, only, args.shards, args.work.resolve(), args.budget) else 0


if __name__ == "__main__":
    sys.exit(main())
