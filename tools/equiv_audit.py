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
    request OVER_CAP_LABEL (over_cap_accepted(): only with a successful full re-judge of the pull request's head,
    or since 2026-12-13 of an earlier commit of its history when no verdict input changed since: older_head_clean()).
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
             exit 1 past --cap (unless --over-cap-label and a successful full re-judge of --head, or of an earlier
             commit of it on --branch with no verdict input changed since, found by the gh CLI in --repo:
             over_cap_accepted()), and the sample (builds src/)
  compare    fresh verdicts (equiv_test.py --json files or their .jsonl companions) against the table
  run        pass 1 (sequential --shard parts, one equiv_test.py process at a time), compare, pass 2 with twice the
             budget for the rows not reproduced, the final comparison; exit 1 on a disagreement. With --cache, a
             claim whose fingerprint is unchanged since its last successful judgment by a run on main takes that
             judgment (the judgment cache's section; --refresh takes none; --cache-local: this machine's own
             store), and with --parallel-gb the claims of a small recorded peak memory are judged first, --jobs
             processes at once
  same       whether two runs' final verdicts agree (their --work folders): the order check of docs/maintaining.md

Usage:
  python tools/equiv_audit.py changed --base BASE.csv --head data/equivalence.csv --out R.txt --formats-out F.txt
  python tools/equiv_audit.py compare --json build/v3/rj_1.json --shard 1/4    # a dry --rejudge --shard 1/4 run
  python tools/equiv_audit.py changed --base B.csv --out R.txt --tools-changed --seed SHA:N --sample-out S.txt
  python tools/equiv_audit.py pr-rows --version 2.1.0 --rows R.txt --formats F.txt --sample S.txt --out J.txt
  python tools/equiv_audit.py run --version 2.1.0 --only @J.txt --budget 40 --limit 240 --work build/equiv-ci
  python tools/equiv_audit.py run --version 2.1.0 --rotate 7 --work build/equiv-nightly    # tonight's seventh
  python tools/equiv_audit.py run --version 2.1.0 --shards 4 --work build/equiv-full    # every claim (by hand)
  python tools/equiv_audit.py run --version 2.1.0 --shards 4 --cache --parallel-gb 24 --jobs 4    # the same, faster
  python tools/equiv_audit.py same build/rj-scratch build/rj-cached    # the order check
"""

from __future__ import annotations

import argparse
import csv
import datetime
import hashlib
import json
import os
import platform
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
WORKFLOW_PATH = ROOT / ".github" / "workflows" / WORKFLOW
# A full re-judge of an earlier commit of the branch counts for the head when the tree has changed since in no path a
# verdict depends on (the owner, 2026-12-13: "Build option 2"). Those paths are defined once, in the workflow:
# DECOMP_PATHS (what the matching build compiles and reads, check.py and every module it imports, and with it
# equiv_test.py's whole import closure and the data/ files they name; tools/tests/test_decomp_paths.py and
# test_equiv_audit.py keep it so) and EQUIV_TOOLS (the proofs, the emulator test and what feeds them, the P-code
# scripts run as a subprocess included). verdict_inputs() reads both from the head's copy of the workflow AND the base
# branch's (the review of #1228: a pull request cannot narrow the lists it is judged by), and uses their union.
INPUT_KEYS = ("DECOMP_PATHS", "EQUIV_TOOLS")
# Of what those match, the two files that decide how a full re-judge is run and compared and whether one is accepted.
# Each is a verdict input like any other UNLESS its whole change since the run's commit R came from the base branch
# (from_base()): its entry at the head is the base's, and its entry at R is the one at the merge base of R and the
# base. That is the update-branch case (main's own copy, reviewed when it merged there, replaces the one main had when
# R was made). Anything else, a copy weakened at R and restored at the head, or a push after the label that changes
# only these files, is code nobody reviewed for this run, and needs a new run (the review of #1228).
COMPARATOR = ("tools/equiv_audit.py", ".github/workflows/check-local.yml")
# A full re-judge's REJUDGE_JOB conclusions that are no evidence either way: a job cancelled (by hand, or a runner
# restart) or skipped (`rejudge` not ticked) judged nothing to the end, and an attempt with no such job at all (None:
# a run that failed to start, startup_failure, has no jobs) judged nothing either. Any other job conclusion than
# `success` (failure, timed_out, ...) is a failed re-judge, and one in an attempt newer than the accepted one, on the
# head or on a commit with the same verdict inputs, refuses (over_cap_accepted()).
NO_EVIDENCE = ("cancelled", "skipped", "neutral", "", None)


def workflow_pattern(text: str, key: str) -> str:
    """The `key` regular expression of the workflow's `env:` (DECOMP_PATHS, EQUIV_TOOLS): the folded scalar under
    `<key>: >-`, on one line as the workflow writes it (the parser of tools/tests/test_decomp_paths.py)."""
    lines = text.splitlines()
    for i, line in enumerate(lines):
        if re.fullmatch(rf"\s*{key}:\s*>-\s*", line):
            indent = len(line) - len(line.lstrip())
            body = []
            for nxt in lines[i + 1:]:
                if nxt.strip() and len(nxt) - len(nxt.lstrip()) <= indent:
                    break
                if nxt.strip():
                    body.append(nxt.strip())
            if len(body) != 1:
                raise ValueError(f"{key} spans {len(body)} lines in the workflow; keep it on one")
            return body[0]
    raise ValueError(f"no `{key}: >-` in the workflow")


def verdict_inputs(*texts: str) -> re.Pattern:
    """The paths a verdict depends on: what any of INPUT_KEYS matches in any of `texts` (copies of the workflow: the
    head's and the base branch's, so the union). verdict_input_paths() leaves COMPARATOR out. Raises ValueError when
    a copy lacks a list."""
    if not texts:
        raise ValueError("no copy of the workflow to read the verdict inputs from")
    return re.compile("|".join(f"(?:{workflow_pattern(t, k)})" for t in texts for k in INPUT_KEYS))


def verdict_input_paths(paths: list[str], inputs: re.Pattern) -> list[str]:
    """Those of `paths` (repository paths) a verdict depends on: matched by `inputs`, COMPARATOR excepted (from_base()
    judges those)."""
    return [p for p in paths if inputs.search(p) and p not in COMPARATOR]


# A graft file that can never exist (a path under this regular file): git() points GIT_GRAFT_FILE at it, so
# .git/info/grafts, which --no-replace-objects does not disable, cannot rewrite a history either.
NO_GRAFTS = Path(__file__).resolve() / "no-grafts"


def git(cwd: Path, *args: str, timeout: float = 900) -> subprocess.CompletedProcess:
    """git in `cwd`, independent of the checkout's configuration where an answer could depend on it: replace refs
    and grafts ignored (`--no-replace-objects`, GIT_GRAFT_FILE at NO_GRAFTS: either could fake an ancestry or a merge
    base), paths never quoted (`core.quotePath=false`; the callers use -z anyway), pathspecs literal
    (GIT_LITERAL_PATHSPECS), no pager or prompt. stdout is decoded as UTF-8 (git's own path encoding), never the
    locale's. A missing git or a timeout raises RuntimeError (the callers fail closed on it)."""
    env = {**os.environ, "GIT_LITERAL_PATHSPECS": "1", "GIT_PAGER": "cat", "GIT_TERMINAL_PROMPT": "0",
           "GIT_GRAFT_FILE": str(NO_GRAFTS)}
    try:
        r = subprocess.run(["git", "--no-replace-objects", "-c", "core.quotePath=false", *args], cwd=cwd, env=env,
                           capture_output=True, timeout=timeout)
    except (OSError, subprocess.TimeoutExpired) as e:
        raise RuntimeError(f"git {args[0]}: {e}") from e
    return subprocess.CompletedProcess(r.args, r.returncode, r.stdout.decode("utf-8", "surrogateescape"),
                                       r.stderr.decode("utf-8", "replace"))


def git_ok(cwd: Path, *args: str) -> str:
    """git's stdout, or RuntimeError when it fails."""
    r = git(cwd, *args)
    if r.returncode:
        raise RuntimeError(f"git {args[0]} failed: {r.stderr.strip()[:200]}")
    return r.stdout


def ensure_commits(cwd: Path, shas: list[str]) -> None:
    """Make `shas` and their whole history present in the checkout at `cwd`, fetching from `origin` when one is
    missing or the checkout is shallow (the check job's checkout is the merge commit alone, fetch-depth 1, so the
    head, the base and the run's commit are all absent there, and a shallow history could hide an ancestry or a
    merge base). Submodules are never fetched. Raises RuntimeError when git cannot."""
    missing = [s for s in shas if git(cwd, "cat-file", "-e", f"{s}^{{commit}}").returncode]
    shallow = git_ok(cwd, "rev-parse", "--is-shallow-repository").strip() == "true"
    if not missing and not shallow:
        return
    r = git(cwd, "fetch", "--no-tags", "--no-recurse-submodules", "--quiet", *(["--unshallow"] if shallow else []),
            "origin", *shas)
    if r.returncode:
        raise RuntimeError(f"git fetch of {', '.join(s[:12] for s in shas)} failed: {r.stderr.strip()[:200]}")
    still = [s for s in shas if git(cwd, "cat-file", "-e", f"{s}^{{commit}}").returncode]
    if still:
        raise RuntimeError(f"not in the checkout after a fetch: {', '.join(s[:12] for s in still)}")


def tree_changes(cwd: Path, a: str, b: str) -> list[str]:
    """Every path whose entry differs between the trees of commits `a` and `b`, recursively, as git stores it:
    `git diff-tree` (plumbing: no diff.* configuration), -z (no quoting: a non-ASCII path is itself),
    --no-renames (a move lists its old path too), --ignore-submodules=none (a submodule pointer counts whatever
    .gitmodules' `ignore` says), so a merge counts by its content."""
    out = git_ok(cwd, "diff-tree", "-r", "-z", "--no-renames", "--name-only", "--ignore-submodules=none", a, b)
    return sorted({p for p in out.split("\0") if p})


def tree_entry(cwd: Path, commit: str, path: str) -> str | None:
    """`path`'s mode and object at `commit` (None when absent); RuntimeError when git fails."""
    out = git_ok(cwd, "ls-tree", "-z", "--full-tree", commit, "--", path)
    for rec in out.split("\0"):
        meta, _, name = rec.partition("\t")
        if name == path:
            mode, _, oid = meta.split(" ")
            return f"{mode} {oid}"
    return None


def workflow_inputs(cwd: Path, *commits: str) -> re.Pattern:
    """verdict_inputs() of the workflow's copies at `commits` (`git cat-file blob`, no filters); RuntimeError or
    ValueError when one cannot be read."""
    rel = WORKFLOW_PATH.relative_to(ROOT).as_posix()
    return verdict_inputs(*(git_ok(cwd, "cat-file", "blob", f"{c}:{rel}") for c in commits))


def first_parents(cwd: Path, base: str) -> set[str]:
    """The commits of `base`'s first-parent chain: the base branch's own states (each a merge of a reviewed pull
    request, or a direct commit), not the side commits of the branches merged into it."""
    return set(git_ok(cwd, "rev-list", "--first-parent", base).split())


def from_base(cwd: Path, path: str, commit: str, head: str, base: str, chain: set[str] | None = None) -> bool:
    """Whether `path`'s whole change between `commit` and `head` came from the base branch: its entry at `head` is
    its entry at `base`, every merge base of `commit` and `base` lies on `base`'s first-parent chain (`chain`, from
    first_parents(); so it was a state of the base branch itself: pull requests merge with --merge, so a work in
    progress commit of a merged branch is reachable from the base though the base never had its tree; the second
    review of #1228), and `path`'s entry at `commit` is its entry at every such merge base (so the branch had not
    changed it either). A branch stacked on another unmerged branch fails this. RuntimeError when git cannot tell."""
    bases = git_ok(cwd, "merge-base", "--all", commit, base).split()
    if not bases:
        raise RuntimeError(f"{commit[:12]} and the base {base[:12]} have no merge base")
    if chain is None:
        chain = first_parents(cwd, base)
    if any(m not in chain for m in bases):
        return False
    at_run = tree_entry(cwd, commit, path)
    return (tree_entry(cwd, head, path) == tree_entry(cwd, base, path)
            and all(tree_entry(cwd, m, path) == at_run for m in bases))


def older_head_clean(commit: str, head: str, base: str, cwd: Path = ROOT) -> tuple[bool, str]:
    """Whether a full re-judge of `commit` stands for `head`, and why: `commit` is an ancestor of `head`
    (`git merge-base --is-ancestor`: a commit a force-push left out of the head's history never counts), and the
    tree diff between the two (tree_changes()) touches no verdict input (the union of the head's and `base`'s lists,
    workflow_inputs()) and no COMPARATOR file whose change did not wholly come from `base` (from_base()). Prints the
    paths it checked. Any doubt (git missing or failing, a commit not fetched, a copy of the lists unreadable)
    refuses."""
    for name, sha in (("run", commit), ("head", head), ("base", base)):
        if not re.fullmatch(r"[0-9a-f]{40}", sha or ""):
            return False, f"no {name} commit to compare ({sha!r})"
    try:
        ensure_commits(cwd, [commit, head, base])
        r = git(cwd, "merge-base", "--is-ancestor", commit, head)
        if r.returncode == 1:
            return False, f"{commit[:12]} is not in the history of the head {head[:12]}"
        if r.returncode:
            return False, f"git merge-base failed: {r.stderr.strip()[:200]}"
        inputs = workflow_inputs(cwd, head, base)
        paths = tree_changes(cwd, commit, head)
        bad = verdict_input_paths(paths, inputs)
        touched = [p for p in paths if p in COMPARATOR]
        chain = first_parents(cwd, base) if touched else set()
        unreviewed = [p for p in touched if not from_base(cwd, p, commit, head, base, chain)]
    except (OSError, RuntimeError, ValueError) as e:
        return False, f"cannot compare {commit[:12]} with the head ({e})"
    print(f"equiv_audit: {len(paths)} paths changed between {commit[:12]} and the head {head[:12]}:")
    for p in paths:
        mark = ("VERDICT INPUT" if p in bad else "COMPARATOR, NOT FROM THE BASE BRANCH" if p in unreviewed else
                "comparator, from the base branch" if p in COMPARATOR else "not a verdict input")
        print(f"  {p}  ({mark})")
    bad += unreviewed
    if bad:
        return False, (f"{len(bad)} verdict input(s) changed since {commit[:12]}: " + ", ".join(bad[:10])
                       + (" ..." if len(bad) > 10 else ""))
    return True, f"{len(paths)} paths changed since, none a verdict input"


def same_inputs(commit: str, head: str, base: str, cwd: Path = ROOT) -> tuple[bool, str]:
    """Whether `commit` has the verdict inputs `head` has (no path of the union of lists differs, the COMPARATOR
    files ignored, whatever the ancestry), for a failed full re-judge of `commit`: on the same inputs it refuses an
    older success. When git cannot tell, it counts as the same (fail closed)."""
    try:
        ensure_commits(cwd, [commit, head, base])
        bad = verdict_input_paths(tree_changes(cwd, commit, head), workflow_inputs(cwd, head, base))
    except (OSError, RuntimeError, ValueError) as e:
        return True, f"cannot compare it with the head ({e}), so taken as the same"
    if bad:
        return False, f"{len(bad)} verdict input(s) differ from the head's"
    return True, "the same verdict inputs as the head"


def run_key(r: dict) -> tuple[str, int, int]:
    """The order of attempts: by when the attempt started (`startedAt`; a re-run keeps the run's `createdAt`, which
    stands in only when no start is known), then by the run's id and the attempt's number."""
    try:
        n, k = int(r.get("databaseId") or 0), int(r.get("attempt") or 1)
    except (TypeError, ValueError):
        n, k = 0, 1
    return str(r.get("startedAt") or r.get("createdAt") or ""), n, k


def rejudge_conclusion(r: dict) -> str | None:
    """The conclusion of a run's REJUDGE_JOB job (None when it has none)."""
    for j in r.get("jobs") or ():
        if j.get("name") == REJUDGE_JOB:
            return j.get("conclusion")
    return None


def over_cap_accepted(head: str, labelled: bool, runs: list[dict], older=None, same=None) -> tuple[bool, str]:
    """Whether a pull request past the cap may pass, and why (the review of #1163: the label alone is tied to no
    commit). Only when the label OVER_CAP_LABEL is on it AND `runs` (dispatch_runs(): completed runs, any conclusion)
    holds a workflow_dispatch run of WORKFLOW that concluded `success`, whose REJUDGE_JOB job concluded `success`
    (not skipped: a dispatch without `rejudge` ticked skips it), on either
      - exactly `head`, the pull request's head commit; or
      - (since 2026-12-13, the owner's "Build option 2") an earlier commit for which `older(commit)` (in pr-rows:
        older_head_clean()) says yes: an ancestor of the head with no verdict input changed since, as when
        `gh pr update-branch` merges a main that brought in none.
    Each element of `runs` is one ATTEMPT of a run (dispatch_runs(): a re-run is another attempt of the same run, and
    `gh run view` without --attempt shows only the latest, so a failed attempt re-run and then cancelled would read as
    cancelled; the second review of #1228), ordered by the attempt's start (`startedAt`; a re-run does not change the
    run's `createdAt`). The newest such attempt counts, unless an attempt that started after it failed its
    REJUDGE_JOB (a job conclusion outside NO_EVIDENCE) on the head, or on a commit for which `same(commit)`
    (same_inputs()) says it has the head's verdict inputs, or a later attempt of the same run failed: then nothing is
    accepted (the review of #1228). A dispatch run not completed (a record whose `status` is not `completed`: queued
    or in progress, a re-run of a failed attempt included) refuses too while it lasts: on the head, any acceptance;
    on a commit with the head's verdict inputs, an earlier commit's run (an exact-head success waits only for a run
    on the head itself; the final review of #1228). A failure older than the accepted attempt does not count against
    it, as on one head before. With no `same`, a newer failure anywhere but on the head refuses too. A push that changes a verdict
    input after the run fails the check again until a full re-judge of a commit after it passes. What the run judged
    is still the maintainer's to read (docs/maintaining.md)."""
    if not labelled:
        return False, f"the pull request has no label {OVER_CAP_LABEL}"
    if not re.fullmatch(r"[0-9a-f]{40}", head or ""):
        return False, f"no head commit to tie the label to ({head!r})"

    def failed_rejudge(r: dict) -> bool:
        job = rejudge_conclusion(r)
        return job not in NO_EVIDENCE and job != "success"

    def name(r: dict) -> str:
        return f"run {r.get('databaseId')} attempt {r.get('attempt') or 1}"

    def running(r: dict) -> bool:
        return r.get("event") == "workflow_dispatch" and (r.get("status") or "completed") != "completed"
    pending = [r for r in runs if running(r)]
    refused, failed = [], []
    for r in sorted((r for r in runs if not running(r)), key=run_key, reverse=True):
        if r.get("event") != "workflow_dispatch":
            continue
        sha = r.get("headSha") or ""
        if failed_rejudge(r):
            failed.append(r)
            continue
        if rejudge_conclusion(r) != "success" or r.get("conclusion") != "success":
            continue
        if sha == head:
            why = f"{name(r)} re-judged every claim on {head[:12]} and passed"
        elif older is not None and re.fullmatch(r"[0-9a-f]{40}", sha):
            ok, detail = older(sha)
            if not ok:
                refused.append(f"{name(r)} on {sha[:12]}: {detail}")
                continue
            why = (f"{name(r)} re-judged every claim on {sha[:12]}, an earlier commit of the head {head[:12]}, and "
                   f"passed; {detail}")
        else:
            continue
        later = [x for x in runs if x.get("databaseId") == r.get("databaseId")
                 and int(x.get("attempt") or 1) > int(r.get("attempt") or 1) and failed_rejudge(x)]
        for f in later + failed:
            fsha = f.get("headSha") or ""
            if f.get("databaseId") == r.get("databaseId"):
                alike, detail = True, "a later attempt of the same run"
            elif fsha == head:
                alike, detail = True, "the head itself"
            elif same is None:
                alike, detail = True, "its inputs not compared"
            else:
                alike, detail = same(fsha)
            if alike:
                return False, (f"{name(f)} on {fsha[:12]}, newer than {name(r)}, concluded "
                               f"{rejudge_conclusion(f)} in {REJUDGE_JOB!r} ({detail}): a full re-judge of these "
                               "verdict inputs failed after the one that passed")
        # A dispatch run not completed (queued or running: a re-run of a failed attempt is one, and its finished
        # attempts are already above) may yet fail: on the head it refuses any acceptance; on another commit with the
        # head's verdict inputs it refuses an earlier commit's run (the final review of #1228).
        for p in pending:
            psha = p.get("headSha") or ""
            if psha == head:
                alike, detail = True, "the head itself"
            elif sha == head:
                continue                              # (an exact-head success: only a run on the head itself waits)
            elif same is None:
                alike, detail = True, "its inputs not compared"
            else:
                alike, detail = same(psha)
            if alike:
                return False, (f"{name(p)} on {psha[:12]} is {p.get('status')} ({detail}): a full re-judge is "
                               "still running: wait for it")
        return True, why
    return False, (f"no successful workflow_dispatch run of {WORKFLOW} on {head[:12]}, or on an earlier commit of its "
                   f"history with no verdict input changed since, whose job {REJUDGE_JOB!r} passed (dispatch it with "
                   "`rejudge` ticked on this branch)" + "".join(f"; {x}" for x in refused))


def dispatch_runs(repo: str, head: str, branch: str = "") -> list[dict]:
    """Every attempt of the workflow_dispatch runs of WORKFLOW in `repo`, of any status and conclusion (a failed full
    re-judge counts against an older success, and one still running may yet fail: over_cap_accepted()), on commit
    `head` and, with `branch`, on that branch (the pull request's head branch: runs of its earlier commits), by the
    gh CLI (GH_TOKEN with actions: read). One dict per finished attempt (`gh run view --attempt N`): the run's id,
    commit and event, with that attempt's number, conclusion, start (`startedAt`), jobs and `status` `completed`. A
    run not completed (a run's status is its latest attempt's: a queued or running re-run hides nothing here) gives
    its finished attempts and one more dict for the running one, with the run's `status`. Any failure gives none, so
    over_cap_accepted() refuses."""
    def gh(*args: str) -> object:
        out = subprocess.run(["gh", *args], capture_output=True, text=True, timeout=120)
        if out.returncode:
            raise RuntimeError(out.stderr.strip()[:200])
        return json.loads(out.stdout or "null")
    common = ("--repo", repo, "--workflow", WORKFLOW, "--event", "workflow_dispatch", "--limit", "50",
              "--json", "databaseId,headSha,headBranch,event,status,conclusion,createdAt,attempt")
    try:
        found = {}
        for where in (("--commit", head),) + ((("--branch", branch),) if branch else ()):
            for r in gh("run", "list", *where, *common) or []:
                found[r["databaseId"]] = r
        attempts = []
        for r in found.values():
            n = int(r["attempt"])
            if n < 1 or not r.get("status"):
                raise ValueError(f"run {r['databaseId']} has attempt {n}, status {r.get('status')!r}")
            done = n if r["status"] == "completed" else n - 1
            if done < n:
                attempts.append({**r, "attempt": n, "jobs": []})
            for k in range(1, done + 1):
                view = gh("run", "view", str(r["databaseId"]), "--repo", repo, "--attempt", str(k),
                          "--json", "attempt,conclusion,startedAt,jobs") or {}
                if int(view.get("attempt") or k) != k:
                    raise ValueError(f"run {r['databaseId']}: asked for attempt {k}, got {view.get('attempt')}")
                attempts.append({**r, "attempt": k, "status": "completed", "conclusion": view.get("conclusion"),
                                 "startedAt": view.get("startedAt") or "", "jobs": view.get("jobs") or []})
        return attempts
    except (OSError, RuntimeError, ValueError, KeyError, TypeError, subprocess.TimeoutExpired) as e:
        print(f"equiv_audit: the dispatch runs could not be read ({e}): none counted")
        return []


def over_cap_message(n: int, cap: int = CAP) -> str:
    return (f"equiv_audit: {n} claim rows added or changed, more than the {cap} a pull request's check judges: a full "
            f"re-judge is required. Run the workflow ({WORKFLOW}) by hand on this branch with `rejudge` ticked; when "
            f"it passes, a maintainer who has read that run adds the label {OVER_CAP_LABEL} and runs this check again; "
            "a later push that changes a verdict input needs a new run (docs/maintaining.md, \"The nightly "
            "re-judge\").")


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


def rejudge_command(version: str, only: Path, work: Path, json_path: Path, budget: float,
                    shard: tuple[int, int] | None, python: str = sys.executable, limit: float | None = None,
                    cache: Path | None = None) -> list[str]:
    """The command line of one dry equiv_test.py --rejudge process."""
    cmd = [python, str(ROOT / "tools" / "equiv_test.py"), "--version", version, "--rejudge", "--only", f"@{only}",
           "--work", str(work), "--json", str(json_path), "--budget", f"{budget:g}"]
    if limit:
        cmd += ["--max-seconds-per-function", f"{limit:g}"]
    if shard:
        cmd += ["--shard", f"{shard[0]}/{shard[1]}"]
    if cache is not None:
        cmd += ["--cache", str(cache)]
    return cmd


def rejudge_start(cmd: list[str], work: Path, json_path: Path) -> subprocess.Popen:
    """Start one equiv_test.py process, its output to a log beside its --json (an earlier run's verdicts removed)."""
    work.mkdir(parents=True, exist_ok=True)
    json_path.parent.mkdir(parents=True, exist_ok=True)
    for old in (json_path, json_path.with_suffix(".jsonl")):   # (an earlier run's verdicts are not this one's)
        old.unlink(missing_ok=True)
    with json_path.with_suffix(".log").open("w", encoding="utf-8") as fh:
        return subprocess.Popen(cmd, cwd=ROOT, stdout=fh, stderr=subprocess.STDOUT)


def rejudge_ended(rc: int, json_path: Path) -> None:
    # (1 is equiv_test.py's own word for a fail or a contradiction among its verdicts, which compare() reads)
    if rc not in (0, 1):
        print(f"  equiv_test.py exited {rc}; its output is in {json_path.with_suffix('.log')}", flush=True)


def rejudge(version: str, only: Path, work: Path, json_path: Path, budget: float, shard: tuple[int, int] | None,
            python: str = sys.executable, limit: float | None = None, cache: Path | None = None) -> None:
    """One dry equiv_test.py --rejudge process (waited for: one at a time); its output to a log under `work`.
    `limit`: each function stopped after that many seconds (--max-seconds-per-function; no verdict for it).
    `cache`: equiv_test.py --cache (the verdicts it may take for an unchanged fingerprint)."""
    cmd = rejudge_command(version, only, work, json_path, budget, shard, python, limit, cache)
    proc = rejudge_start(cmd, work, json_path)
    rejudge_ended(proc.wait(), json_path)


def rejudge_parallel(version: str, groups: list[Path], work: Path, budget: float, python: str = sys.executable,
                     cache: Path | None = None) -> list[Path]:
    """One dry equiv_test.py --rejudge process for each address file in `groups`, all at once, waited for; their
    --json paths. If this process is stopped, so are they."""
    procs = []
    try:
        for k, only in enumerate(groups, 1):
            path = work / f"pass1_p{k}.json"
            procs.append((rejudge_start(rejudge_command(version, only, work / f"pass1_p{k}", path, budget, None,
                                                        python, None, cache), work / f"pass1_p{k}", path), path))
        for proc, path in procs:
            rejudge_ended(proc.wait(), path)
    finally:
        for proc, _ in procs:
            if proc.poll() is None:
                proc.kill()
                proc.wait()
    return [path for _, path in procs]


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


# --- the judgment cache and the scheduler of a full re-judge (the owner's go-ahead of 2026-12-13) -----------------
# `run --cache` skips a claim whose fingerprint is the one its last successful judgment by a run on main was reached
# on (provenance: MAIN_REF's comment below).
# A fingerprint has two halves. This module's, cache_context(), is what every row of the run shares: the paths a
# verdict depends on as the workflow lists them (verdict_inputs(), DECOMP_PATHS and EQUIV_TOOLS: the same list a
# full re-judge of an earlier commit is accepted by, older_head_clean()), each file's content, except src/ and
# include/ (each row's half covers its own code, text, headers and IR), data/equivalence.csv (each row's half holds its
# committed row) and data/functions/, whose address, size and name columns only are read for a verdict (the status
# a match changes is not); a submodule by its recorded commit; and the files under orig/ and build/ that equiv_test.py
# reads besides (ORIGINAL_FILES), the Python version, the system, the installed Python packages (installed_packages())
# and Ghidra's version (ghidra_version()). equiv_test.py's half, row_fingerprint(), is the
# function's own: its code (the digest), source and headers, the unit's IR, its committed row, RULES, the budget, its
# original bytes, their P-code, its snapshot, and the ABI facts of the function and of what it branches to.
# A judgment is kept (CACHE_FILE, under build/, the runner's) only when it was successful: a claim, as good as the
# committed verdict (compare(): agrees or better), on today's digest, no limit reached. A row judged otherwise loses
# its entry. An entry is used only under today's context and for CACHE_DAYS after the judgment it carries was made
# (a cached verdict carried forward keeps its first date), so every claim is judged anew at least that often even if
# nothing changes; `--refresh` judges everything and records it (the nightly half: every row anew once a week). A
# missing, unreadable or malformed store, or an entry that is not well formed, is no entry: the row is judged.
# The scheduler: with --parallel-gb, the claims whose recorded peak memory (equiv_test.py --cache's "peak_mb", the
# most the judging process held while it proved and judged them) is at most GB / --jobs are judged first in --jobs
# equiv_test.py processes at once, so the processes together stay under GB; the others, and every claim with no
# recorded peak or one a memory limit stopped, then go one process at a time as before (--shards).
CACHE_FILE = ROOT / "build" / "equiv-cache" / "judgments.json"
CACHE_STORE = 1     # the store's format: a store of another is no store
CACHE_DAYS = 14     # days a judgment may be carried forward before the row is judged anew
JOBS = 4            # --jobs' default
# Read for a verdict besides the tracked inputs (equiv_test.py, asmdiff.py, callgraph.py, Context): the original, the
# recon and Ghidra exports, the port's address map and the ABI facts' table. {v}: the version.
ORIGINAL_FILES = ("orig/{v}/exefs/main", "orig/{v}/main.elf", "build/recon/{v}/main_eh_functions.json",
                  "build/ghidra_export/{v}/main_functions.jsonl", "build/port/addresses.json")
# Who may fill the store that others read (the review of #1246): a run of the workflow on main, scheduled or dispatched.
# A run on any other ref takes main's entries only and writes its own into a store of its ref's (BRANCH_STORES under
# the store's folder) that no run reads. A run outside GitHub Actions with --cache-local uses a store of its machine's
# own (LOCAL_STORE), never the runner's job's. Each entry records the commit, ref and event that wrote it
# ("written_by", run_identity()). This keeps a branch's judgments, made under its own tools, out of main's and other
# branches' runs; it cannot stop code a branch runs on the shared runner from writing any file it likes.
# A known limit (docs/maintaining.md): equiv_test.py computes some facts lazily during a run, and which rows a run
# skips changes the order they are computed in; `same` compares a cached run with one from scratch.
MAIN_REF = "refs/heads/main"
TRUSTED_EVENTS = ("schedule", "workflow_dispatch")
BRANCH_STORES = "branches"
LOCAL_STORE = ROOT / "build" / "equiv-cache" / "local.json"


def in_actions(env=None) -> bool:
    return (os.environ if env is None else env).get("GITHUB_ACTIONS") == "true"


def run_identity(root: Path = ROOT, env=None) -> dict:
    """{"commit", "ref", "event"} of this run: in GitHub Actions its GITHUB_SHA, GITHUB_REF and GITHUB_EVENT_NAME;
    elsewhere the checkout's HEAD, its branch's ref ("(detached)" when none) and "local"."""
    env = os.environ if env is None else env
    if in_actions(env):
        return {"commit": env.get("GITHUB_SHA", ""), "ref": env.get("GITHUB_REF", ""),
                "event": env.get("GITHUB_EVENT_NAME", "")}
    try:
        commit = git_ok(root, "rev-parse", "HEAD").strip()
        r = git(root, "symbolic-ref", "-q", "HEAD")
        ref = r.stdout.strip() if r.returncode == 0 and r.stdout.strip() else "(detached)"
    except RuntimeError:
        commit, ref = "", "(detached)"
    return {"commit": commit, "ref": ref, "event": "local"}


def fills_main_store(ident: dict) -> bool:
    """Whether a run of this identity writes the store others read: a scheduled or dispatched run on main."""
    return ident.get("ref") == MAIN_REF and ident.get("event") in TRUSTED_EVENTS


def trusted_entry(e: dict, local: bool) -> bool:
    """Whether an entry may be taken: written by a scheduled or dispatched run on main, or with --cache-local by a
    run of this machine (the local store holds no other)."""
    w = e.get("written_by")
    if not isinstance(w, dict):
        return False
    return w.get("event") == "local" if local else fills_main_store(w)


def write_path(cache: Path, ident: dict, local: bool) -> Path:
    """Where a run writes: the store itself for a run that fills it (fills_main_store(), or any run with
    --cache-local); otherwise a store of its ref's own, BRANCH_STORES/<sha256 of the ref>.json beside it, which no
    run reads."""
    if local or fills_main_store(ident):
        return cache
    return cache.parent / BRANCH_STORES / f"{hashlib.sha256(ident.get('ref', '').encode()).hexdigest()[:16]}.json"


def take_share(a: int, percent: float) -> bool:
    """--cache-take: whether a claim is among the `percent` of usable entries taken, by the sha256 of its address
    (the same claims every time), so a run judges the rest with some rows skipped (the order check)."""
    return int(hashlib.sha256(f"{a:#x}".encode()).hexdigest()[:8], 16) % 10000 < percent * 100


def installed_packages() -> str:
    """The Python distributions installed, by name and version (the interpreter's pip freeze)."""
    import importlib.metadata as md
    seen = sorted({(str(d.metadata.get("Name") or "").lower(), d.version) for d in md.distributions()})
    return hashlib.sha256(json.dumps(seen).encode()).hexdigest()


def ghidra_version() -> str:
    """The installed Ghidra's application.properties (its version and release), as tools/ghidra/common.py finds it;
    "(absent)" when it finds none."""
    import importlib.util
    try:
        spec = importlib.util.spec_from_file_location("_ghidra_common", ROOT / "tools" / "ghidra" / "common.py")
        mod = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(mod)
        return file_sha256(mod.find_ghidra() / "Ghidra" / "application.properties")
    except (SystemExit, Exception):
        return "(absent)"


def file_sha256(path: Path) -> str:
    if not path.is_file():
        return "(absent)"
    h = hashlib.sha256()
    with path.open("rb") as fh:
        for block in iter(lambda: fh.read(1 << 20), b""):
            h.update(block)
    return h.hexdigest()


def function_list_digest(path: Path) -> str:
    """A data/functions/ file's address, size and name columns, the only ones a verdict reads."""
    if not path.is_file():
        return "(absent)"
    with path.open(newline="", encoding="utf-8") as fh:
        rows = [[r.get("address"), r.get("size"), r.get("name")] for r in csv.DictReader(fh)]
    return hashlib.sha256(json.dumps(rows).encode()).hexdigest()


def cache_context(version: str, root: Path = ROOT, inputs: re.Pattern | None = None) -> str | None:
    """The half of every row's fingerprint the run shares (the section's comment), or None when it cannot be read
    (no git, no workflow): then nothing is taken from the cache."""
    try:
        if inputs is None:
            inputs = verdict_inputs((root / ".github" / "workflows" / WORKFLOW).read_text(encoding="utf-8"))
        listing = git_ok(root, "ls-files", "-s", "-z")
    except (OSError, RuntimeError, ValueError):
        return None
    h = hashlib.sha256()

    def add(*parts: str) -> None:
        h.update(("\0".join(parts) + "\n").encode("utf-8", "surrogateescape"))
    add("store", str(CACHE_STORE), "python", platform.python_version(), platform.system())
    add("packages", installed_packages(), "ghidra", ghidra_version())
    for entry in sorted(e for e in listing.split("\0") if e):
        meta, path = entry.split("\t", 1)
        mode, oid = meta.split(" ")[:2]
        if not inputs.search(path) or path.startswith(("src/", "include/")) or path == "data/equivalence.csv":
            continue
        if mode == "160000":
            add(path, "submodule", oid)
        elif path.startswith("data/functions/") and path.endswith(".csv"):
            add(path, function_list_digest(root / path))
        else:
            add(path, file_sha256(root / path))
    for name in ORIGINAL_FILES:
        add(name, file_sha256(root / name.format(v=version)))
    for p in sorted((root / "build" / "port").glob("abi_facts_v*.pickle")):
        add(p.name, file_sha256(p))
    return h.hexdigest()


def read_store(path: Path) -> dict:
    """The cache's store ({"store", "entries": {address: verdict}, "peaks": {address: {...}}}); an empty one when the
    file is missing, unreadable or of another format (nothing is taken from it, and the run judges every row)."""
    empty = {"store": CACHE_STORE, "entries": {}, "peaks": {}}
    try:
        o = json.loads(path.read_text(encoding="utf-8"))
    except (OSError, UnicodeDecodeError, json.JSONDecodeError):
        if path.exists():
            print(f"equiv_audit: {path} is not a readable cache: every claim is judged", flush=True)
        return empty
    if not isinstance(o, dict) or o.get("store") != CACHE_STORE or not isinstance(o.get("entries"), dict) \
            or not isinstance(o.get("peaks"), dict):
        print(f"equiv_audit: {path} is not a cache of this format: every claim is judged", flush=True)
        return empty
    return o


def write_store(path: Path, store: dict) -> None:
    """The store, replaced in one step (a stopped write leaves the old one)."""
    path.parent.mkdir(parents=True, exist_ok=True)
    tmp = path.with_name(f"{path.name}.{os.getpid()}.tmp")
    tmp.write_text(json.dumps(store, indent=0, sort_keys=True), encoding="utf-8")
    os.replace(tmp, path)


def entry_day(e: dict) -> int | None:
    try:
        return datetime.date.fromisoformat(e["judged"]).toordinal()
    except (KeyError, TypeError, ValueError):
        return None


def usable_entries(store: dict, context: str, claims: list[int], today: int, local: bool = False,
                   take: float = 100.0) -> list[dict]:
    """The store's entries for `claims` that may be taken: well formed, written by a run that may fill the store
    (trusted_entry()), of today's context, judged within CACHE_DAYS, and among `take` percent of the claims
    (take_share()). equiv_test.py takes one only for the same fingerprint."""
    out = []
    for a in claims:
        e = store["entries"].get(f"{a:#x}")
        if not isinstance(e, dict) or e.get("context") != context or e.get("address") != f"{a:#x}":
            continue
        if not trusted_entry(e, local) or not take_share(a, take):
            continue
        day = entry_day(e)
        if day is None or not 0 <= today - day <= CACHE_DAYS:
            continue
        if not all(isinstance(e.get(k), str) and e.get(k) for k in ("fingerprint", "digest", "verdict")):
            continue
        out.append(e)
    return out


def recorded_peak(peaks: dict, a: int) -> int | None:
    """The MB a claim's last judgment peaked at, or None: none recorded, none measured, or a limit stopped it."""
    p = peaks.get(f"{a:#x}")
    if not isinstance(p, dict) or p.get("limit") or not isinstance(p.get("peak_mb"), int) or p["peak_mb"] <= 0:
        return None
    return p["peak_mb"]


def schedule(claims: list[int], peaks: dict, parallel_gb: float, jobs: int) -> tuple[list[list[int]], list[int]]:
    """(the groups judged at once, one equiv_test.py process each; the claims judged after them one process at a
    time). A claim goes into a group when its recorded peak is at most parallel_gb / jobs: each process then holds at
    most that, and the processes together at most parallel_gb. Groups are balanced by recorded seconds (the longest
    first into the group with least). No parallel_gb, fewer than two jobs or fewer than two such claims: none."""
    if parallel_gb <= 0 or jobs < 2:
        return [], list(claims)
    each = parallel_gb * 1024 / jobs
    small = [a for a in claims if (p := recorded_peak(peaks, a)) is not None and p <= each]
    if len(small) < 2:
        return [], list(claims)

    def seconds(a: int) -> float:
        s = peaks.get(f"{a:#x}", {}).get("seconds")
        return float(s) if isinstance(s, (int, float)) and s >= 0 else 0.0
    groups: list[list[int]] = [[] for _ in range(min(jobs, len(small)))]
    load = [0.0] * len(groups)
    for a in sorted(small, key=lambda a: (-seconds(a), a)):
        k = min(range(len(groups)), key=lambda i: (load[i], i))
        groups[k].append(a)
        load[k] += seconds(a)
    chosen = set(small)
    return [sorted(g) for g in groups], [a for a in claims if a not in chosen]


def update_store(store: dict, context: str, table: dict[int, dict], fresh: dict[int, dict],
                 findings: list[Finding], today: str, writer: dict | None = None) -> tuple[int, int]:
    """The store after a run: each judged claim's peak and seconds; a successful judgment (a claim at least as good
    as the committed verdict, today's digest, no limit, a fingerprint) kept with today's context, dated today unless
    it was itself taken from the cache (then it keeps its date and writer), and marked written by `writer`
    (run_identity()); every other row the run judged loses its entry. (kept, dropped)."""
    kept = dropped = 0
    for f in findings:
        key = f"{f.address:#x}"
        o = fresh.get(f.address)
        if o is not None and not o.get("cached"):
            if o.get("limit"):
                store["peaks"][key] = {"limit": str(o["limit"]), "on": today}
            elif isinstance(o.get("peak_mb"), int):
                store["peaks"][key] = {"peak_mb": o["peak_mb"], "seconds": o.get("seconds"), "on": today}
        ok = (o is not None and f.outcome in ("agrees", "better") and not f.stale and o.get("verdict") in CLAIMS
              and isinstance(o.get("fingerprint"), str) and o.get("fingerprint") and not o.get("limit")
              and o.get("digest") == table[f.address]["digest"])
        if ok:
            carried = o.get("cached") and isinstance(o.get("judged"), str)
            judged = o["judged"] if carried else today
            # (who wrote it: the run that reached the judgment; a carried one keeps its writer)
            by = o.get("written_by") if carried and isinstance(o.get("written_by"), dict) else writer
            store["entries"][key] = {**{k: x for k, x in o.items() if k not in ("cached", "peak_mb", "seconds")},
                                     "context": context, "judged": judged, "written_by": by}
            kept += 1
        elif store["entries"].pop(key, None) is not None:
            dropped += 1
    return kept, dropped


def today() -> str:
    return datetime.date.today().isoformat()


def run(version: str, table_path: Path, only: set[int] | None, shards: int, work: Path, budget: float,
        limit: float | None = None, cache: Path | None = None, refresh: bool = False, parallel_gb: float = 0.0,
        jobs: int = JOBS, local: bool = False, take: float = 100.0) -> int:
    """`run`: pass 1 in `shards` sequential parts, the comparison, pass 2 (twice the budget, and twice `limit`) for
    the rows not reproduced, the final comparison. The number of disagreements (a missing input counts as one).
    `limit`: seconds per function before it is stopped with no verdict (not reproduced), pass 1.
    `cache`: the judgment cache's store (the section below): a claim whose fingerprint is unchanged since its last
    successful judgment takes that judgment (written by a run on main: the store's provenance, write_path());
    `refresh`: none is taken, every claim is judged and recorded; `local`: the store is this machine's own
    (--cache-local); `take`: only that percent of the usable entries is taken (--cache-take).
    `parallel_gb`, `jobs`: the claims whose recorded peak is at most parallel_gb / jobs are judged first, `jobs`
    processes at once (schedule()). Without `cache`, everything is as it was."""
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
    store = context = cache_in = ident = None
    if cache is not None:
        context = cache_context(version)
        if context is None:
            print("equiv_audit: the verdict inputs could not be read, so the cache is not used: every claim is judged",
                  flush=True)
        else:
            ident = run_identity()
            store = read_store(cache)
            day = datetime.date.fromisoformat(today()).toordinal()
            usable = [] if refresh else usable_entries(store, context, claims, day, local, take)
            cache_in = work / "cache_in.jsonl"
            cache_in.write_text("".join(json.dumps(e) + "\n" for e in usable), encoding="utf-8")
            print(f"equiv_audit: the cache holds a judgment for {len(usable)} of {len(claims)} claims"
                  + (" (--refresh: none is taken)" if refresh else "")
                  + " (taken when the function's fingerprint is unchanged)", flush=True)
    more = (lambda k: {**extra(k), "cache": cache_in}) if cache_in is not None else extra
    groups, rest = schedule(claims, store["peaks"], parallel_gb, jobs) if store is not None and not limit \
        else ([], claims)
    paths = []
    if groups:
        files = []
        for k, g in enumerate(groups, 1):
            files.append(work / f"claims_p{k}.txt")
            write_addresses(files[-1], g)
        print(f"equiv_audit: pass 1, {sum(map(len, groups))} claims in {len(groups)} processes at once "
              f"(recorded peak at most {parallel_gb * 1024 / jobs:.0f} MB each), --budget {budget:g}", flush=True)
        paths += rejudge_parallel(version, files, work, budget, cache=cache_in)
        print(f"  at once: {len(read_fresh(paths))} verdicts", flush=True)
    if rest:
        listed = work / "claims.txt"
        write_addresses(listed, rest)
        print(f"equiv_audit: pass 1, {len(rest)} claims in {shards} part(s), --budget {budget:g}", flush=True)
        for k in range(1, shards + 1):
            path = work / f"pass1_{k}.json"
            rejudge(version, listed, work / f"pass1_{k}", path, budget, (k, shards) if shards > 1 else None, **more(1))
            paths.append(path)
            print(f"  part {k} of {shards}: {len(read_fresh([path]))} verdicts", flush=True)
    fresh = read_fresh(paths)
    first = compare(table, fresh, claims)
    if cache_in is not None:
        print(f"equiv_audit: {sum(1 for o in fresh.values() if o.get('cached'))} verdicts taken from the cache",
              flush=True)
    bad = report(first, "pass 1")
    again = [f.address for f in first if f.outcome == "not reproduced"]
    findings = {f.address: f for f in first}
    if again:
        retry = work / "retry.txt"
        write_addresses(retry, again)
        print(f"equiv_audit: pass 2, {len(again)} rows not reproduced, --budget {2 * budget:g}", flush=True)
        path = work / "pass2.json"
        rejudge(version, retry, work / "pass2", path, 2 * budget, None, **more(2))
        fresh.update(read_fresh([path]))
        final = compare(table, fresh, again, final=True)
        findings.update({f.address: f for f in final})
        bad += report(final, "pass 2")
    if store is not None:
        target = write_path(cache, ident, local)
        mine = store if target == cache else read_store(target)
        kept, dropped = update_store(mine, context, table, fresh, list(findings.values()), today(), ident)
        write_store(target, mine)
        print(f"equiv_audit: the cache keeps {kept} judgments of this run ({dropped} dropped)"
              + ("" if target == cache else f" in this ref's own store, which no run reads (not a run on main)"),
              flush=True)
    return bad


VERDICT_FIELDS = ("verdict", "proof", "crosscheck")


def final_verdicts(work: Path) -> dict[int, dict]:
    """A run's last verdict for each claim, from its --work folder: pass 1's files, then pass 2's over them."""
    first = sorted(work.glob("pass1_*.json")) + sorted(p.with_suffix(".json") for p in work.glob("pass1_*.jsonl")
                                                       if not p.with_suffix(".json").is_file())
    return read_fresh(first + [work / "pass2.json"])


def same(a: Path, b: Path) -> list[str]:
    """`same`: where two runs' final verdicts differ (VERDICT_FIELDS, or a claim one of them has no verdict for), one
    line each; none when they agree. The order check of docs/maintaining.md: a run with --cache-take against one
    with --refresh on the same head."""
    x, y = final_verdicts(a), final_verdicts(b)
    out = []
    for addr in sorted(set(x) | set(y)):
        if addr not in x or addr not in y:
            out.append(f"{addr:#x}: a verdict in {b if addr in y else a} only")
            continue
        got = [(k, x[addr].get(k), y[addr].get(k)) for k in VERDICT_FIELDS if x[addr].get(k) != y[addr].get(k)]
        if got:
            out.append(f"{addr:#x}: " + ", ".join(f"{k} {p!r} against {q!r}" for k, p, q in got))
    return out


def safe_output(*streams) -> None:
    """Never fail on printing: a character the stream's encoding lacks (a non-ASCII path under the runner's
    PowerShell, cp1252) is written as a backslash escape instead of raising UnicodeEncodeError, which would end
    pr-rows with a traceback the step reports as an over-cap refusal (the second review of #1228)."""
    for s in streams or (sys.stdout, sys.stderr):
        try:
            s.reconfigure(errors="backslashreplace")
        except (AttributeError, ValueError, OSError):
            pass


def main() -> int:
    safe_output()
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
                        "re-judge of --head or of an earlier commit of it with no verdict input changed since "
                        "(over_cap_accepted()), judge a fixed sample of --cap rows instead of failing")
    p.add_argument("--head", default="", help="the pull request's head commit (the full re-judge must be of it, or "
                                              "of an earlier commit of its history: older_head_clean())")
    p.add_argument("--repo", default="", help="OWNER/NAME, where dispatch_runs() looks for that run")
    p.add_argument("--branch", default=os.environ.get("PR_BRANCH", ""),
                   help="the pull request's head branch, whose dispatch runs of earlier commits count too (default: "
                        "the environment's PR_BRANCH, which the workflow sets)")
    p.add_argument("--base-commit", default=os.environ.get("PR_BASE", ""),
                   help="the base branch's commit the pull request is checked against: its copy of the workflow's "
                        "lists joins the head's, and a comparator file may differ from the run's only as the base "
                        "changed it (default: the environment's PR_BASE, which the workflow sets)")
    p.add_argument("--out", type=Path, required=True, help="the rows to judge, one per line")
    m = sub.add_parser("compare", help="fresh verdicts against the table")
    m.add_argument("--json", type=Path, nargs="+", required=True, help="equiv_test.py --json files (or .jsonl)")
    m.add_argument("--table", type=Path, default=TABLE)
    m.add_argument("--only", nargs="+", metavar="ADDR", help="the rows the run was given (0x... or @FILE)")
    m.add_argument("--shard", type=lambda t: tuple(int(x) for x in t.split("/")), metavar="K/N",
                   help="the --shard the run was given")
    m.add_argument("--final", action="store_true", help="a row not reproduced is a disagreement")
    s = sub.add_parser("same", help="whether two runs' final verdicts agree (the order check): exit 1 if not")
    s.add_argument("work", type=Path, nargs=2, help="the two runs' --work folders")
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
    r.add_argument("--cache", type=Path, nargs="?", const=CACHE_FILE, metavar="STORE",
                   help="skip a claim whose fingerprint is the one its last successful judgment by a run on main "
                        "was reached on, taking that judgment (the judgment cache's section; STORE default "
                        "build/equiv-cache/judgments.json), and record this run's judgments there")
    r.add_argument("--refresh", action="store_true",
                   help="with --cache: take no judgment from it; judge every claim and record them")
    r.add_argument("--parallel-gb", type=float, default=0.0, metavar="GB",
                   help="with --cache: judge first, --jobs processes at once, the claims whose recorded peak memory "
                        "is at most GB / --jobs (schedule()); the rest as before")
    r.add_argument("--jobs", type=int, default=JOBS, help=f"with --parallel-gb: processes at once (default {JOBS})")
    r.add_argument("--cache-local", action="store_true",
                   help="outside GitHub Actions: use this machine's own store (build/equiv-cache/local.json; "
                        "--cache's STORE ignored), whose entries any local run may take")
    r.add_argument("--cache-take", type=float, default=100.0, metavar="PERCENT",
                   help="with --cache: take only this percent of the usable entries (the same claims each time), "
                        "so the run judges the rest with some rows skipped: the order check of docs/maintaining.md")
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
            runs = dispatch_runs(args.repo, args.head, args.branch) if args.over_cap_label and args.repo else []
            ok, why = over_cap_accepted(args.head, args.over_cap_label, runs,
                                        older=lambda sha: older_head_clean(sha, args.head, args.base_commit),
                                        same=lambda sha: same_inputs(sha, args.head, args.base_commit))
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
    if args.cmd == "same":
        a, b = args.work
        if not final_verdicts(a) or not final_verdicts(b):
            print(f"equiv_audit: no verdicts in {a if not final_verdicts(a) else b}")
            return 1
        diff = same(a, b)
        for line in diff:
            print(line)
        print(f"equiv_audit: {len(diff)} claims whose final verdicts differ"
              + ("" if diff else f" ({len(final_verdicts(a))} compared)"))
        return 1 if diff else 0
    if args.shards < 1:
        ap.error("--shards: at least 1")
    only = read_addresses(args.only) if args.only else None
    if args.rotate is not None:
        if args.rotate < 1 or args.only:
            ap.error("--rotate N: N at least 1, and not with --only")
        part = todays_part(args.rotate, args.day)
        only = rotation(read_table(args.table), part, args.rotate)
        print(f"equiv_audit: part {part + 1} of {args.rotate} of the rotation: {len(only)} claims")
    if (args.refresh or args.parallel_gb or args.cache_local or args.cache_take != 100.0) and args.cache is None:
        ap.error("--refresh, --parallel-gb, --cache-local and --cache-take go with --cache")
    if args.cache_local and in_actions():
        ap.error("--cache-local is for a machine's own runs, not GitHub Actions")
    if not 0 <= args.cache_take <= 100:
        ap.error("--cache-take: a percent, 0 to 100")
    if args.parallel_gb < 0 or args.jobs < 1:
        ap.error("--parallel-gb at least 0 and --jobs at least 1")
    cached = {} if args.cache is None else {
        "cache": LOCAL_STORE if args.cache_local else args.cache.resolve(), "refresh": args.refresh,
        "parallel_gb": args.parallel_gb, "jobs": args.jobs, "local": args.cache_local, "take": args.cache_take}
    return 1 if run(args.version, args.table, only, args.shards, args.work.resolve(), args.budget, args.limit,
                    **cached) else 0


if __name__ == "__main__":
    sys.exit(main())
