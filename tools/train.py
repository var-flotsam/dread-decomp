#!/usr/bin/env python3
"""Land several ready pull requests with one run of the checks: a train.

The problem. The ruleset wants a branch up to date with main before it merges, and the self-hosted check has one
runner. So every merge sends each waiting pull request back for a merge of main and another run, and N waiting
pull requests cost about N * N / 2 runs. GitHub's merge queue, which exists for this, is not offered on a user
account.

A train does by hand what a queue does. The merging session cuts a branch claude/train-<date>-<k> from main and
merges the head of every ready pull request into it, each with the subject GitHub itself would write ("Merge pull
request #N from <owner>/<branch>"), opens one pull request for that branch and merges it the usual way
(.claude/skills/dread-merge/merge.sh: policy, compile and check on the train's head, CLEAN, a merge commit). The
branch is cut from main, so it is up to date by construction and the checks run once for all of it. When the train
merges, each member's head commit is in main, and GitHub marks a pull request whose head reached its base as merged,
with its description and discussion as they were. `status` checks that this happened.

What boards (`plan`, and `build` before it merges anything). A pull request that is open, not a draft, on a claude/*
branch of this repository, based on main, with no conflict against main, no unresolved review thread (the ruleset
requires them resolved, and a train would otherwise carry one past that rule), and whose policy finished SUCCESS on
its current head; compile and check need not have run or finished there, since the train runs both on the whole
(friction audit A05, 2026-12-15: one check.py on the final tree), but one that finished in anything but SUCCESS or
SKIPPED keeps it behind; no review that requests changes (reviewDecision CHANGES_REQUESTED); and whose head contains
the head of no other
open pull request that is not boarding too (carried(): landing it would land that one's work, unreviewed in this
train; checked again after the lane, the size and each conflict take members off). It need not be up to date with
main: that is the wait a train removes. Anything else stays behind with its reason.

Lanes. A pull request that changes a tool the check runs (tools/ci_records.py proof_tool(): the tools/ and .github/
files DECOMP_PATHS or EQUIV_TOOLS match, and EQUIV_TOOLS' data files, by main's copy of the workflow) is in the
`tools` lane; every other one is in `matching`. A train takes one lane (`--lane`), because a changed check tool
makes every recorded verdict stale: a train that mixed the two would judge every verdict row of its matching
members again in one run, and past 12 rows that run fails closed (tools/equiv_audit.py CAP). A matching train's
rows were judged in their own pull requests' runs, which the runner's ledger remembers (tools/ci_records.py), so
its run judges only what none of them did. `--lane all` mixes them when the operator knows the rows are few.

Building (`build`). In a scratch worktree, never the session's own: fetch main and each member's head (the head
GitHub reported: a branch pushed since is refused), then merge them in order of number, a head that another
member's head contains first. A member whose merge conflicts is taken off again (`git merge --abort`) and stays
behind; tables with `merge=table` in .gitattributes merge row by row when the clone has the driver
(tools/table_merge.py), so two members that add rows to one table both board. The result is the local branch;
`--push` pushes it (a claude/* branch, as every session may), `--open` also opens its pull request with a body that
lists the members: both from inside this program (git push and gh pr create), not as commands the session types.
Nothing else is pushed, and nothing is ever forced. `build` refuses while merge.sh's lock (dread-merge.lock in the
git common directory) exists or another train's pull request is open.

While a train is open, merge nothing else into main: a merge would put the train behind, and merge.sh would
then update it and wait for a second run. A member that changes more verdict rows than the cap (12) has no ledger
records for most of them: its own check failed closed at pr-rows, or with the over-cap label judged only a sample. The
train's check counts the cap over the rows no record covers, so it fails closed the same way; such a member boards
once its rows were recorded, which may happen in steps across its pushes (the owner, 2026-12-14: the cap is about
time only), or it lands on its own. If the train's check fails, close its pull request, leave out the member
the failure names and build the next one (a new name; a train branch is never rewritten).

The journal. tools/journal_sync.py reads main's first-parent merges; a train is one of them, so it asks
members_of() for the member merges on the train's own line and writes one entry for each member, none for the
train itself.

  plan [N ...]      what would board and what stays behind, by lane; changes nothing (reads GitHub through gh)
  build [N ...]     build the train of the boardable pull requests among N ... (all open ones when none is named)
  members COMMIT    the member pull requests of a train's merge commit on main (or of a train branch's tip)
  status N          the train pull request N and its members: merged, closed and not merged, or why not

Usage:
  python tools/train.py plan [--lane tools|matching|all] [N ...]
  python tools/train.py build --lane tools|matching|all [--max 15] [--name claude/train-YYYYMMDD-K] [--push] [--open] [N ...]
  python tools/train.py members <commit> [--base origin/main]
  python tools/train.py status <train pull request>
Exit status: 0; 1 when `build` boarded nothing or could not finish, or `status` finds a member not merged; 2 on a
usage or setup error.
"""

from __future__ import annotations

import argparse
import datetime
import json
import os
import re
import subprocess
import sys
import tempfile
from dataclasses import dataclass
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import merge_ready  # noqa: E402  (the required checks and what a branch of this repository is)

REPO = "/".join(merge_ready.REPOSITORY)
WORKFLOW = ".github/workflows/check-local.yml"
TRAIN = re.compile(r"^claude/train-(\d{8})-(\d+)$")
MERGE_SUBJECT = re.compile(r"^Merge pull request #(\d+) from ([^/\s]+)/(\S+)$")
SHA = re.compile(r"^[0-9a-f]{40}$")
FIELDS = merge_ready.FIELDS + ",number,title,baseRefName,reviewDecision"
LOCK = "dread-merge.lock"   # .claude/skills/dread-merge/merge.sh's lock, in the git common directory
LANES = ("tools", "matching")
DEFAULT_MAX = 15
THREADS_QUERY = ("query($owner:String!,$name:String!,$number:Int!){repository(owner:$owner,name:$name){"
                 "pullRequest(number:$number){reviewThreads(first:100){nodes{isResolved}}}}}")


NO_PROMPT_VARS = {"GIT_TERMINAL_PROMPT": "0", "GCM_INTERACTIVE": "never", "GH_PROMPT_DISABLED": "1"}


def no_prompt() -> dict:
    """The environment for git and gh: this one, with every prompt turned off."""
    return {**os.environ, **NO_PROMPT_VARS}


class Stop(Exception):
    """A usage or setup error: the message is printed and the exit status is 2."""


def git(cwd: Path, *args: str, check: bool = True) -> subprocess.CompletedProcess:
    # (never waits for input: no terminal prompt, standard input closed)
    r = subprocess.run(["git", "-c", "core.quotePath=false", *args], cwd=cwd, capture_output=True, text=True,
                       encoding="utf-8", errors="replace", stdin=subprocess.DEVNULL, env=no_prompt())
    if check and r.returncode:
        raise Stop(f"git {' '.join(args[:3])} failed: {(r.stderr or r.stdout).strip()[-400:]}")
    return r


def gh(*args: str) -> str:
    """gh's standard output; Stop when it fails (the tests put a stand-in here)."""
    try:
        r = subprocess.run(["gh", *args], capture_output=True, text=True, encoding="utf-8", errors="replace",
                           stdin=subprocess.DEVNULL, env=no_prompt())
    except OSError as e:
        raise Stop(f"gh cannot be run: {e}") from e
    if r.returncode:
        raise Stop(f"gh {' '.join(args[:3])} failed: {r.stderr.strip()[-400:]}")
    return r.stdout


# ---------------------------------------------------------------------------------------------------------------
# What GitHub says

def pull(number: int) -> dict:
    return json.loads(gh("pr", "view", str(number), "-R", REPO, "--json", FIELDS))


def open_pulls() -> dict[int, dict]:
    """number -> {headRefName, headRefOid} of every open pull request (at most 200: more is a Stop, since a head
    this cannot see could be one a member carries)."""
    rows = json.loads(gh("pr", "list", "-R", REPO, "--state", "open", "--limit", "201", "--json",
                         "number,headRefName,headRefOid"))
    if len(rows) > 200:
        raise Stop("more than 200 open pull requests: too many to check what each member carries")
    return {int(r["number"]): r for r in rows}


def unresolved_threads(number: int) -> int | None:
    """How many review threads of the pull request are unresolved; None when that cannot be read (more than 100
    threads, a failed call, an answer in another shape): the pull request then stays behind."""
    owner, name = merge_ready.REPOSITORY
    try:
        data = json.loads(gh("api", "graphql", "-f", f"query={THREADS_QUERY}", "-F", f"owner={owner}",
                             "-F", f"name={name}", "-F", f"number={number}"))
        nodes = data["data"]["repository"]["pullRequest"]["reviewThreads"]["nodes"]
        if len(nodes) >= 100:
            return None
        return sum(1 for n in nodes if n["isResolved"] is not True)
    except (Stop, ValueError, KeyError, TypeError):
        return None


def boardable(pr: dict, threads: int | None) -> tuple[bool, str]:
    """(may board, why not). The rule of the module's docstring; anything unexpected stays behind."""
    if not isinstance(pr, dict):
        return False, "gh's answer is not an object"
    sha = pr.get("headRefOid")
    if not isinstance(sha, str) or not SHA.match(sha):
        return False, f"its head {sha!r} is not a commit id"
    if str(pr.get("state") or "").upper() != "OPEN":
        return False, f"it is {str(pr.get('state') or 'of unknown state').lower()}"
    merge_state = str(pr.get("mergeStateStatus") or "").upper()
    if pr.get("isDraft") is not False or merge_state == "DRAFT":
        return False, "it is a draft"
    ok, why = merge_ready.own_branch(pr)
    if not ok:
        return False, why
    if pr.get("baseRefName") != "main":
        return False, f"its base is {pr.get('baseRefName')!r}, not main (a stacked pull request: land its base first)"
    if TRAIN.match(pr.get("headRefName") or ""):
        return False, "it is a train itself"
    if merge_state == "DIRTY":
        return False, (f"it conflicts with main by GitHub's line merge: python tools/merge_main.py update "
                       f"{pr.get('number', 'N')} --expect {sha} merges main into it with the table driver, or its "
                       "session settles the conflict")
    if str(pr.get("reviewDecision") or "").upper() == "CHANGES_REQUESTED":
        return False, "a review requests changes"
    try:
        runs = merge_ready.required_runs(pr.get("statusCheckRollup"))
    except merge_ready.Malformed as e:
        return False, f"its checks cannot be read: {e}"
    for name, r in runs.items():
        if name == "policy":
            # the one check a member must have passed itself: the train's own run does not judge its commits alone
            if r is None:
                return False, "no run of policy on its head"
            if r[0] != "COMPLETED":
                return False, "policy has not finished on its head"
            if r[1] != "SUCCESS":
                return False, f"policy finished {r[1] or 'with no conclusion'} on its head"
            continue
        # compile and check run on the train's whole tree (friction audit A05): not run, running or skipped on the
        # member's head is no reason to wait; a finished failure is
        if r is None or r[0] != "COMPLETED" or r[1] in ("SUCCESS", "SKIPPED"):
            continue
        return False, f"{name} finished {r[1] or 'with no conclusion'} on its head"
    if threads is None:
        return False, "its review threads could not be read"
    if threads:
        return False, f"{threads} unresolved review thread{'s' if threads != 1 else ''}"
    return True, ""


# ---------------------------------------------------------------------------------------------------------------
# Lanes

def lane_patterns(root: Path, base: str) -> dict[str, re.Pattern]:
    """The workflow's path lists as `base` (main) has them: a branch cannot choose its own lane by editing them."""
    import ci_records
    return ci_records.patterns(root, base)


def lane_of(paths: list[str], pats: dict[str, re.Pattern]) -> str:
    import ci_records
    return "tools" if any(ci_records.proof_tool(p, pats) for p in paths) else "matching"


def changed_paths_of(root: Path, base: str, sha: str) -> list[str]:
    """The paths the pull request changes: its head against its merge base with main (`base...sha`), renames
    listed twice."""
    out = git(root, "diff", "--name-only", "-z", "--no-renames", f"{base}...{sha}").stdout
    return sorted({p for p in out.split("\0") if p})


# ---------------------------------------------------------------------------------------------------------------
# Building

@dataclass
class Member:
    number: int
    branch: str
    sha: str
    title: str
    lane: str = ""
    added: frozenset | None = None   # the commits its head adds to main (added()), once read


@dataclass
class Result:
    name: str
    boarded: list[Member]
    left: list[tuple[int, str]]      # (number, why)
    tip: str = ""


def fetch(root: Path, numbers: list[int], remote: str = "origin") -> None:
    """main and each pull request's head, the heads into refs/train/pull/<n> so that their objects stay."""
    specs = [f"+refs/pull/{n}/head:refs/train/pull/{n}" for n in numbers]
    git(root, "fetch", "--no-tags", "--quiet", remote, "+refs/heads/main:refs/remotes/origin/main", *specs)


def fetched_heads(root: Path, numbers: list[int]) -> dict[int, str]:
    """number -> the fetched head of each, in one git process."""
    out = git(root, "rev-parse", *[f"refs/train/pull/{n}^{{commit}}" for n in numbers]).stdout.split()
    if len(out) != len(numbers):
        raise Stop(f"git rev-parse gave {len(out)} commits for {len(numbers)} fetched heads")
    return dict(zip(numbers, out))


def is_ancestor(root: Path, a: str, b: str) -> bool:
    return git(root, "merge-base", "--is-ancestor", a, b, check=False).returncode == 0


def added(root: Path, sha: str, base: str = "origin/main") -> frozenset:
    """The commits `sha` has and `base` has not (empty: `sha` is in `base`)."""
    return frozenset(git(root, "rev-list", sha, f"^{base}").stdout.split())


def added_by(root: Path, m: Member, base: str = "origin/main") -> frozenset:
    if m.added is None:
        m.added = added(root, m.sha, base)
    return m.added


def carried(root: Path, sha: str, others: dict[int, str], base: str = "origin/main",
            commits: frozenset | None = None) -> list[int]:
    """The pull requests among `others` (number -> head) whose head `sha` contains and `base` does not: landing `sha`
    would land their commits too, unreviewed in this train. One `git rev-list` of what `sha` adds to `base` (or
    `commits`, that list read already), whatever the number of open pull requests (a head this clone has no object
    for is in no fetched head's history, so it is not in that list)."""
    wanted = {h: n for n, h in others.items() if isinstance(h, str) and SHA.match(h)}
    if not wanted:
        return []
    inside = commits if commits is not None else added(root, sha, base)
    return sorted(n for h, n in wanted.items() if h in inside)


def drop_carriers(root: Path, members: list[Member], heads: dict[int, str], base: str = "origin/main"
                  ) -> tuple[list[Member], list[tuple[int, str]]]:
    """(the members that carry no open pull request outside the train, the others with why). Repeated until nothing
    changes: a member left behind may be one another member carries."""
    kept, left = list(members), []
    while True:
        boarding = {m.number for m in kept}
        out = []
        for m in kept:
            c = carried(root, m.sha, {n: h for n, h in heads.items() if n not in boarding}, base,
                        added_by(root, m, base))
            if c:
                left.append((m.number, carry_reason(c)))
            else:
                out.append(m)
        if len(out) == len(kept):
            return kept, sorted(left)
        kept = out


def carry_reason(numbers: list[int]) -> str:
    named = ", ".join(f"#{n}" for n in numbers[:3]) + (f" and {len(numbers) - 3} more" if len(numbers) > 3 else "")
    return (f"its head contains the head of {named}, open and not boarding: it would land that work with it; board "
            "them together or land that one first")


def boarding_order(root: Path, members: list[Member]) -> list[Member]:
    """By number, except that a member whose head another member's head contains boards before it: merged after
    it, its merge would be empty ("already up to date") and it would have no merge commit of its own."""
    def inside(m: Member, o: Member) -> bool:
        if m.added is not None and o.added is not None:   # (read already: no git process)
            return bool(m.added) and m.sha in o.added
        return is_ancestor(root, m.sha, o.sha)
    out: list[Member] = []
    for m in sorted(members, key=lambda m: m.number):
        at = next((i for i, o in enumerate(out) if m.sha != o.sha and inside(m, o)), len(out))
        out.insert(at, m)
    return out


def next_name(root: Path, day: datetime.date | None = None, remote: str = "origin") -> str:
    """claude/train-<day>-<k> with the first k no local or remote branch has."""
    stem = f"claude/train-{(day or datetime.date.today()):%Y%m%d}-"
    taken = git(root, "for-each-ref", "--format=%(refname)", f"refs/heads/{stem}*",
                f"refs/remotes/{remote}/{stem}*").stdout.split()
    listed = git(root, "ls-remote", "--heads", remote, f"{stem}*", check=False)
    taken += [ln.split("\t")[1] for ln in listed.stdout.splitlines() if "\t" in ln]
    used = {int(m.group(1)) for t in taken if (m := re.search(r"-(\d+)$", t))}
    return f"{stem}{next(k for k in range(1, 10_000) if k not in used)}"


def build(root: Path, name: str, members: list[Member], base: str = "origin/main",
          owner: str = merge_ready.REPOSITORY[0], heads: dict[int, str] | None = None) -> Result:
    """Cut `name` from `base` in a scratch worktree and merge each member's head into it. The branch stays in the
    clone when at least one boarded; the worktree is always removed. `heads`: every open pull request's head
    (number -> commit); a member whose head contains one that has not boarded (another member taken off for a
    conflict, say) stays behind too (carried())."""
    if not TRAIN.match(name):
        raise Stop(f"{name!r} is not a train's name (claude/train-YYYYMMDD-K)")
    if git(root, "rev-parse", "--verify", "--quiet", f"refs/heads/{name}", check=False).returncode == 0:
        raise Stop(f"the branch {name} exists already; a train is never rewritten: pick the next name")
    result = Result(name, [], [])
    with tempfile.TemporaryDirectory(prefix="dread-train-") as scratch:
        tree = Path(scratch) / "tree"
        git(root, "worktree", "add", "--quiet", "-b", name, str(tree), base)
        try:
            for m in boarding_order(root, members):
                known = m.added is not None and all(b.added is not None for b in result.boarded)
                if (not m.added or any(m.sha == b.sha or m.sha in b.added for b in result.boarded)) if known \
                        else is_ancestor(tree, m.sha, "HEAD"):
                    result.left.append((m.number, "its head is already in the train or in main"))
                    continue
                boarded = {b.number for b in result.boarded}
                c = carried(tree, m.sha, {n: h for n, h in (heads or {}).items()
                                          if n != m.number and n not in boarded}, base, m.added)
                if c:
                    result.left.append((m.number, carry_reason(c)))
                    continue
                r = git(tree, "merge", "--no-ff", "--no-edit", "-m", f"Merge pull request #{m.number} from "
                        f"{owner}/{m.branch}", "-m", m.title.strip() or f"#{m.number}", m.sha, check=False)
                if r.returncode == 0:
                    result.boarded.append(m)
                    continue
                unmerged = [p for p in git(tree, "diff", "--name-only", "--diff-filter=U", "-z",
                                           check=False).stdout.split("\0") if p]
                git(tree, "merge", "--abort", check=False)
                if git(tree, "status", "--porcelain", "--untracked-files=no").stdout.strip():
                    raise Stop(f"the scratch worktree is not clean after taking #{m.number} off again; nothing "
                               "was kept")
                if unmerged:
                    shown = ", ".join(unmerged[:5]) + (f" and {len(unmerged) - 5} more" if len(unmerged) > 5 else "")
                    result.left.append((m.number, f"it conflicts with the train so far in {shown}"))
                else:
                    result.left.append((m.number, "git could not merge it: "
                                        + (r.stderr or r.stdout).strip().splitlines()[-1][:200]))
            result.tip = git(tree, "rev-parse", "HEAD").stdout.strip()
        except BaseException:
            git(root, "worktree", "remove", "--force", str(tree), check=False)
            git(root, "branch", "-D", name, check=False)
            raise
        git(root, "worktree", "remove", "--force", str(tree))
    if not result.boarded:
        git(root, "branch", "-D", name, check=False)
    return result


def title_of(name: str, result: Result, lane: str) -> str:
    day = TRAIN.match(name).group(1)
    n = len(result.boarded)
    return (f"Train {day[:4]}-{day[4:6]}-{day[6:]} no. {TRAIN.match(name).group(2)}: {n} pull request"
            f"{'s' if n != 1 else ''} ({lane})")


def body_of(result: Result) -> str:
    """The train's own description: the members by number and title. The numbers are plain (`#N`), so GitHub links
    them; titles are the members' own words and are quoted as code so that nothing in one is a mention or a link."""
    lines = ["## What this changes", "",
             f"A train (`tools/train.py`): {len(result.boarded)} pull requests landed together with one run of the "
             "checks. Each keeps its own description, and `tools/journal_sync.py` writes the journal entry of each "
             "member; this pull request has none of its own.", "",
             "| Pull request | Head | Title |", "|---|---|---|"]
    for m in result.boarded:
        title = m.title.replace("`", "'").replace("|", "/").strip()
        lines.append(f"| #{m.number} | `{m.sha[:12]}` | `{title}` |")
    if result.left:
        lines += ["", "Left behind:", ""] + [f"- #{n}: {why}" for n, why in result.left]
    lines += ["", "## Progress", "", "The members' own figures."]
    return "\n".join(lines) + "\n"


# ---------------------------------------------------------------------------------------------------------------
# Reading a train back

def train_branch(subject: str) -> str | None:
    """The train branch a first-parent merge subject on main names, or None when it is no train's merge."""
    m = MERGE_SUBJECT.match(subject.strip())
    return m.group(3) if m and TRAIN.match(m.group(3)) else None


def members_of(root: Path, tip: str, base: str) -> list[tuple[str, int, str]]:
    """(merge commit, pull request number, branch) of each member of the train whose tip is `tip`, cut from (or
    merged into) `base`, oldest first: the merges on the train's own first-parent line that `base` does not hold and
    that carry GitHub's merge subject. A merge of main into the train (merge.sh's tools/merge_main.py update, which
    writes GitHub's own subject for it, `Merge branch 'main' into <branch>`) is not one."""
    out = []
    log = git(root, "log", "--first-parent", "--reverse", "--merges", "--format=%H%x09%s", f"{base}..{tip}").stdout
    for line in log.splitlines():
        sha, _, subject = line.partition("\t")
        m = MERGE_SUBJECT.match(subject.strip())
        if m:
            out.append((sha, int(m.group(1)), m.group(3)))
    return out


def members_of_merge(root: Path, merge: str) -> list[tuple[str, int, str]]:
    """members_of() for a train's merge commit on main: its second parent against its first."""
    parents = git(root, "rev-list", "--parents", "-n1", merge).stdout.split()[1:]
    if len(parents) != 2:
        return []
    return members_of(root, parents[1], parents[0])


# ---------------------------------------------------------------------------------------------------------------
# Commands

def gather(root: Path, numbers: list[int], base: str = "origin/main", heads: dict[int, str] | None = None
           ) -> tuple[list[Member], list[tuple[int, str]]]:
    """(the boardable pull requests among `numbers` with their lanes, the others with why). `heads`: every open pull
    request's head (open_pulls(); read here when None): a pull request whose head contains the head of an open one
    that is not among the boardable stays behind (drop_carriers())."""
    if heads is None:
        heads = {n: str(r.get("headRefOid") or "") for n, r in open_pulls().items()}
    ready: list[Member] = []
    left: list[tuple[int, str]] = []
    pulls = {}
    for n in numbers:
        pr = pull(n)
        ok, why = boardable(pr, unresolved_threads(n) if isinstance(pr, dict) else None)
        if ok:
            pulls[n] = pr
        else:
            left.append((n, why))
    if not pulls:
        return ready, left
    fetch(root, sorted(pulls))
    pats = lane_patterns(root, base)
    fetched = fetched_heads(root, sorted(pulls))
    for n, pr in sorted(pulls.items()):
        got = fetched[n]
        if got != pr["headRefOid"]:
            left.append((n, f"its branch moved while this ran (checked {pr['headRefOid'][:12]}, fetched {got[:12]})"))
            continue
        commits = added(root, got, base)
        if not commits:
            left.append((n, "its head is already in main"))
            continue
        ready.append(Member(n, pr["headRefName"], got, str(pr.get("title") or ""),
                            lane_of(changed_paths_of(root, base, got), pats), commits))
    ready, carriers = drop_carriers(root, ready, heads, base)
    return ready, sorted(left + carriers)


def pick(ready: list[Member], lane: str, limit: int) -> tuple[list[Member], list[tuple[int, str]]]:
    """(the members of `lane`, at most `limit` by number; the others with why)."""
    mine = [m for m in ready if lane == "all" or m.lane == lane]
    left = [(m.number, f"it is in the {m.lane} lane") for m in ready if m not in mine]
    left += [(m.number, f"the train is full ({limit}); the next one") for m in mine[limit:]]
    return mine[:limit], sorted(left)


def show(ready: list[Member], left: list[tuple[int, str]]) -> None:
    for lane in LANES:
        mine = [m for m in ready if m.lane == lane]
        print(f"{lane} lane: {len(mine)} may board")
        for m in mine:
            print(f"  #{m.number}  {m.sha[:12]}  {m.branch}  {m.title}")
    if left:
        print(f"staying behind: {len(left)}")
        for n, why in left:
            print(f"  #{n}: {why}")


def driver_note(root: Path) -> str | None:
    r = git(root, "config", "--get", "merge.table.driver", check=False)
    if r.returncode or "table_merge.py" not in r.stdout:
        return ("note: this clone has no merge.table.driver (tools/table_merge.py --check): two members that add "
                "rows to one table will conflict, and the second stays behind")
    return None


def merge_lock(root: Path) -> Path | None:
    """merge.sh's lock folder when it exists (a merge run is going on, or a stale one was left), else None."""
    common = git(root, "rev-parse", "--path-format=absolute", "--git-common-dir").stdout.strip()
    lock = Path(common) / LOCK
    return lock if lock.exists() else None


def cmd_build(root: Path, args: argparse.Namespace) -> int:
    lock = merge_lock(root)
    if lock:
        raise Stop(f"{lock} exists: a merge run (.claude/skills/dread-merge/merge.sh) holds it, and a train built now "
                   "would be behind main once it lands; wait for it (or remove a stale lock by hand)")
    pulls = open_pulls()
    trains = sorted(n for n, r in pulls.items() if TRAIN.match(str(r.get("headRefName") or "")))
    if trains:
        raise Stop(f"the train #{trains[0]} is open: land or close it first (one train at a time; a second would be "
                   "behind main once the first lands)")
    heads = {n: str(r.get("headRefOid") or "") for n, r in pulls.items()}
    numbers = sorted(set(args.numbers)) or sorted(pulls)
    ready, left = gather(root, numbers, heads=heads)
    lanes = {m.lane for m in ready}
    if args.lane is None:
        if len(lanes) > 1:
            show(ready, left)
            raise Stop("these are of both lanes: name one with --lane tools or --lane matching (--lane all to mix "
                       "them, when the verdict rows are few: the module's docstring)")
        args.lane = next(iter(lanes), "all")
    members, more = pick(ready, args.lane, args.max)
    members, carriers = drop_carriers(root, members, heads)   # (one left out by lane or size may be carried)
    left = sorted(left + more + carriers)
    if not members:
        show(ready, left)
        print("train: nothing to board")
        return 1
    note = driver_note(root)
    if note:
        print(note)
    name = args.name or next_name(root)
    result = build(root, name, members, heads=heads)
    result.left = sorted(result.left + left)
    if not result.boarded:
        show([], result.left)
        print("train: nothing boarded")
        return 1
    print(f"train: {name} at {result.tip[:12]}, {len(result.boarded)} aboard:")
    for m in result.boarded:
        print(f"  #{m.number}  {m.sha[:12]}  {m.branch}  {m.title}")
    for n, why in result.left:
        print(f"  left behind #{n}: {why}")
    title, body = title_of(name, result, args.lane), body_of(result)
    if not (args.push or args.open):
        print(f"\nnot pushed (--push, --open). The branch {name} is in this clone; its pull request would be:\n")
        print(f"title: {title}\n\n{body}")
        return 0
    git(root, "push", "--quiet", "-u", "origin", f"refs/heads/{name}:refs/heads/{name}")
    print(f"train: pushed {name}")
    if args.open:
        with tempfile.TemporaryDirectory(prefix="dread-train-") as scratch:
            path = Path(scratch) / "body.md"
            path.write_text(body, encoding="utf-8", newline="\n")
            url = gh("pr", "create", "-R", REPO, "--base", "main", "--head", name, "--title", title,
                     "--body-file", str(path)).strip()
        print(f"train: opened {url}\nnext: bash .claude/skills/dread-merge/merge.sh <its number>, and merge nothing "
              "else into main until it lands")
    return 0


def cmd_status(root: Path, number: int) -> int:
    pr = json.loads(gh("pr", "view", str(number), "-R", REPO, "--json",
                       "state,headRefName,headRefOid,mergeCommit,number"))
    name = pr.get("headRefName") or ""
    if not TRAIN.match(name):
        raise Stop(f"#{number} is on {name!r}, which is no train branch")
    state = str(pr.get("state") or "").upper()
    git(root, "fetch", "--no-tags", "--quiet", "origin", "+refs/heads/main:refs/remotes/origin/main")
    merge = (pr.get("mergeCommit") or {}).get("oid") if state == "MERGED" else None
    if merge:
        members = members_of_merge(root, merge)
    else:
        git(root, "fetch", "--no-tags", "--quiet", "origin", pr["headRefOid"], check=False)
        members = members_of(root, pr["headRefOid"], "origin/main")
    said = "closed, not merged" if state == "CLOSED" else state.lower()
    print(f"train #{number} ({name}): {said}, {len(members)} members")
    bad = 0
    for sha, n, branch in members:
        boarded = git(root, "rev-parse", f"{sha}^2").stdout.strip()
        m = json.loads(gh("pr", "view", str(n), "-R", REPO, "--json", "state,headRefOid"))
        mstate = str(m.get("state") or "").upper()
        if mstate == "MERGED":
            print(f"  #{n}  merged  {branch}")
        elif mstate == "CLOSED":
            # (GitHub never marks a closed pull request merged, even when its head reaches main)
            if state == "MERGED":
                bad += 1
            print(f"  #{n}  closed, not merged  {branch}"
                  + ("  NOT MERGED: it was closed; its work is in main through the train, but the pull request "
                     "stays closed" if state == "MERGED" else ""))
        elif state != "MERGED":
            print(f"  #{n}  {mstate.lower()}  {branch}  (the train has not landed)")
        else:
            bad += 1
            moved = m.get("headRefOid") != boarded
            print(f"  #{n}  {mstate.lower()}  {branch}  NOT MERGED: "
                  + (f"its branch moved after it boarded ({boarded[:12]} boarded, {str(m.get('headRefOid'))[:12]} "
                     "now): what was pushed since is still open" if moved else
                     "its head is in main; GitHub may not have caught up, look again in a minute"))
    return 1 if bad else 0


def main(argv: list[str] | None = None) -> int:
    for s in (sys.stdout, sys.stderr):
        if hasattr(s, "reconfigure"):
            s.reconfigure(encoding="utf-8", errors="replace")
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("plan", help="what would board, by lane; changes nothing")
    p.add_argument("numbers", nargs="*", type=int, metavar="N")
    p.add_argument("--lane", choices=LANES + ("all",))
    b = sub.add_parser("build", help="build the train")
    b.add_argument("numbers", nargs="*", type=int, metavar="N")
    b.add_argument("--lane", choices=LANES + ("all",))
    b.add_argument("--max", type=int, default=DEFAULT_MAX, help=f"members at most (default {DEFAULT_MAX})")
    b.add_argument("--name", help="the train's branch (default: claude/train-<today>-<first free k>)")
    b.add_argument("--push", action="store_true", help="push the branch")
    b.add_argument("--open", action="store_true", help="push it and open its pull request")
    m = sub.add_parser("members", help="the members of a train's merge commit, or of a train branch's tip")
    m.add_argument("commit")
    m.add_argument("--base", help="for a tip that has not merged: the branch it was cut from (origin/main)")
    s = sub.add_parser("status", help="a train's pull request and its members")
    s.add_argument("number", type=int)
    args = ap.parse_args(argv)
    try:
        if args.cmd == "plan":
            heads = {n: str(r.get("headRefOid") or "") for n, r in open_pulls().items()}
            ready, left = gather(ROOT, sorted(set(args.numbers)) or sorted(heads), heads=heads)
            if args.lane:
                ready, more = pick(ready, args.lane, len(ready))
                ready, carriers = drop_carriers(ROOT, ready, heads)
                left = sorted(left + more + carriers)
            show(ready, left)
            return 0
        if args.cmd == "build":
            if args.max < 1:
                raise Stop("--max: at least 1")
            return cmd_build(ROOT, args)
        if args.cmd == "members":
            found = (members_of(ROOT, args.commit, args.base) if args.base
                     else members_of_merge(ROOT, args.commit))
            for sha, n, branch in found:
                print(f"#{n}\t{sha}\t{branch}")
            return 0
        return cmd_status(ROOT, args.number)
    except Stop as e:
        print(f"train: {e}", file=sys.stderr)
        return 2


if __name__ == "__main__":
    sys.exit(main())
