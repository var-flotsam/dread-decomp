#!/usr/bin/env python3
"""Merge main into a pull request's branch here, with the table driver; fast-forward the main checkout.

Two steps of .claude/skills/dread-merge/merge.sh that GitHub does badly or not at all (friction audit package 9: A03,
A14, B59).

  update N --expect SHA
      main merged into pull request N's branch in a scratch worktree, and the merge pushed (never forced). merge.sh
      used `gh pr update-branch`, and GitHub merges by line: two pull requests that add rows next to each other in a
      keyed table (data/class_members.csv, data/equivalence.csv, ...) conflict there, and a branch GitHub reports
      behind or DIRTY that way needed a merge by hand. Here git runs the clone's table driver (tools/table_merge.py;
      the tracked .gitattributes names the tables), which merges such a table row by row and fails closed on
      anything else. Only an open pull request on a claude/* branch of var-flotsam/dread-decomp, based on main,
      whose head is still SHA (the commit merge.sh decided on). The merge's subject is the one GitHub writes,
      `Merge branch 'main' into <branch>`. A conflict the driver cannot settle is left to the branch's own
      session: nothing is pushed, the files are named, exit 1. The session's own checkout is not touched; git runs
      the hooks as for any merge and push (no --no-verify), and a push the branch moved under is refused by git.
  fast-forward
      the main checkout (the clone's first worktree) moved to origin/main after a merge: desktop sessions load
      .claude/ from it, and on 2026-12-01 it was 1,864 commits behind. Only when it is on main, no tracked file in it
      is changed, and no run of tools/check.py or tools/verify.py of its own holds the cache lock
      (build/check/*/check.lock naming that checkout, tools/dread/runlock.py: a run reading a tree that moves under
      it could write wrong derived files); otherwise it says why, prints the command and changes nothing. `git merge
      --ff-only`, never a reset or a checkout.

Self-contained (the standard library, git and gh), so merge.sh can run origin/main's copy, as it runs
tools/merge_ready.py's: a branch cannot change which branch is updated, or when. The merge itself runs in a worktree
of the branch's head, and the clone's table driver and hooks are configured by relative paths
(`python tools/table_merge.py ...`, core.hooksPath tools/hooks), so git runs the branch's own copies of those there.
That is no way around a check: what is pushed is a new head, which every workflow checks again before a merge.

Usage:
  python tools/merge_main.py update N --expect SHA [--no-push]
  python tools/merge_main.py fast-forward
Exit status: 0 done, or nothing to do; 1 not done (a conflict, a refusal, a checkout not safe to move: the reason is
printed); 2 a usage or setup error.
"""

from __future__ import annotations

import argparse
import json
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

REPOSITORY = ("var-flotsam", "dread-decomp")
REPO = "/".join(REPOSITORY)
SHA = re.compile(r"^[0-9a-f]{40}$")
FIELDS = ("state,isDraft,headRefOid,headRefName,baseRefName,isCrossRepository,headRepositoryOwner,headRepository,"
          "number")
NO_PROMPT = {"GIT_TERMINAL_PROMPT": "0", "GCM_INTERACTIVE": "never", "GH_PROMPT_DISABLED": "1"}
LOCK = "check.lock"   # tools/dread/runlock.py's LOCK_NAME, in build/check/<version>/


class Stop(Exception):
    """Not done: the message says why (exit status 1)."""


class Setup(Exception):
    """A usage or setup error (exit status 2)."""


def git(cwd: Path, *args: str, check: bool = True) -> subprocess.CompletedProcess:
    """git, never waiting for input (no terminal prompt, standard input closed)."""
    r = subprocess.run(["git", "-c", "core.quotePath=false", *args], cwd=cwd, capture_output=True, text=True,
                       encoding="utf-8", errors="replace", stdin=subprocess.DEVNULL, env={**os.environ, **NO_PROMPT})
    if check and r.returncode:
        raise Setup(f"git {' '.join(args[:3])} failed: {(r.stderr or r.stdout).strip()[-400:]}")
    return r


def gh(*args: str) -> str:
    """gh's standard output (the tests put a stand-in here)."""
    try:
        r = subprocess.run(["gh", *args], capture_output=True, text=True, encoding="utf-8", errors="replace",
                           stdin=subprocess.DEVNULL, env={**os.environ, **NO_PROMPT})
    except OSError as e:
        raise Setup(f"gh cannot be run: {e}") from e
    if r.returncode:
        raise Setup(f"gh {' '.join(args[:3])} failed: {r.stderr.strip()[-400:]}")
    return r.stdout


def top(cwd: Path) -> Path:
    return Path(git(cwd, "rev-parse", "--show-toplevel").stdout.strip())


# ---------------------------------------------------------------------------------------------------------------
# update

def updatable(pr: dict, expect: str) -> str:
    """Why pull request `pr` (gh pr view --json FIELDS) may not have main merged into it here, or '' when it may."""
    if not isinstance(pr, dict):
        return "gh's answer is not an object"
    if str(pr.get("state") or "").upper() != "OPEN":
        return f"it is {str(pr.get('state') or 'of unknown state').lower()}"
    if pr.get("isDraft") is not False:
        return "it is a draft"
    branch = pr.get("headRefName")
    owner = (pr.get("headRepositoryOwner") or {}).get("login") if isinstance(pr.get("headRepositoryOwner"), dict) \
        else None
    repo = (pr.get("headRepository") or {}).get("name") if isinstance(pr.get("headRepository"), dict) else None
    if not isinstance(branch, str) or not re.fullmatch(r"claude/[A-Za-z0-9._/-]+", branch) or ".." in branch:
        return f"its head branch {branch!r} is not a claude/* branch"
    if pr.get("isCrossRepository") is not False or (owner, repo) != REPOSITORY:
        return f"its head is in {owner}/{repo}, not {REPO} (a fork's branch)"
    if pr.get("baseRefName") != "main":
        return f"its base is {pr.get('baseRefName')!r}, not main"
    sha = pr.get("headRefOid")
    if not isinstance(sha, str) or not SHA.match(sha):
        return f"its head {sha!r} is not a commit id"
    if sha != expect:
        return f"its head moved: {sha[:12]} now, {expect[:12]} decided on"
    return ""


def driver_note(root: Path) -> str | None:
    r = git(root, "config", "--get", "merge.table.driver", check=False)
    if r.returncode or "table_merge.py" not in r.stdout:
        return ("note: this clone has no merge.table.driver (python tools/table_merge.py --check): the keyed tables "
                "merge by line, as GitHub merges them")
    return None


def update(root: Path, number: int, expect: str, push: bool = True, pr: dict | None = None) -> str:
    """Merge origin's main into pull request `number`'s branch in a scratch worktree and push it; the line to print.
    Stop when it may not or cannot be done."""
    if not SHA.match(expect):
        raise Setup(f"--expect {expect!r} is not a 40-hex commit id")
    pr = pr if pr is not None else json.loads(gh("pr", "view", str(number), "-R", REPO, "--json", FIELDS))
    why = updatable(pr, expect)
    if why:
        raise Stop(f"#{number} is not updated: {why}")
    branch = pr["headRefName"]
    ref = f"refs/merge-main/{number}"
    git(root, "fetch", "--no-tags", "--quiet", "origin", "+refs/heads/main:refs/remotes/origin/main",
        f"+refs/heads/{branch}:{ref}")
    try:
        got = git(root, "rev-parse", f"{ref}^{{commit}}").stdout.strip()
        if got != expect:
            raise Stop(f"#{number} is not updated: {branch} is at {got[:12]} on origin, not {expect[:12]}")
        main = git(root, "rev-parse", "refs/remotes/origin/main^{commit}").stdout.strip()
        if git(root, "merge-base", "--is-ancestor", main, expect, check=False).returncode == 0:
            return f"merge_main: {branch} already holds main ({main[:12]}); nothing to merge"
        note = driver_note(root)
        if note:
            print(note)
        with tempfile.TemporaryDirectory(prefix="dread-merge-main-") as scratch:
            tree = Path(scratch) / "tree"
            git(root, "worktree", "add", "--quiet", "--detach", str(tree), expect)
            try:
                r = git(tree, "merge", "--no-ff", "--no-edit", "-m", f"Merge branch 'main' into {branch}", main,
                        check=False)
                if r.returncode:
                    unmerged = [p for p in git(tree, "diff", "--name-only", "--diff-filter=U", "-z",
                                               check=False).stdout.split("\0") if p]
                    git(tree, "merge", "--abort", check=False)
                    if unmerged:
                        shown = ", ".join(unmerged[:8]) + (f" and {len(unmerged) - 8} more" if len(unmerged) > 8
                                                           else "")
                        raise Stop(f"#{number}: merging main ({main[:12]}) into {branch} conflicts in {shown}; "
                                   "nothing was pushed: its session merges main and settles them")
                    tail = (r.stderr or r.stdout).strip().splitlines()
                    raise Stop(f"#{number}: git could not merge main into {branch}: {tail[-1][:300] if tail else ''}")
                merged = git(tree, "rev-parse", "HEAD").stdout.strip()
                if not push:
                    return (f"merge_main: main ({main[:12]}) merges into {branch} cleanly as {merged[:12]} "
                            "(--no-push: nothing pushed)")
                p = git(tree, "push", "--quiet", "origin", f"HEAD:refs/heads/{branch}", check=False)
                if p.returncode:
                    tail = (p.stderr or p.stdout).strip().splitlines()
                    raise Stop(f"#{number}: the push to {branch} was refused (the branch moved, or a hook refused "
                               f"it): {tail[-1][:300] if tail else ''}")
                return f"merge_main: pushed {merged[:12]} to {branch}: main ({main[:12]}) merged into {expect[:12]}"
            finally:
                git(root, "worktree", "remove", "--force", str(tree), check=False)
    finally:
        git(root, "update-ref", "-d", ref, check=False)


# ---------------------------------------------------------------------------------------------------------------
# fast-forward

def main_checkout(root: Path) -> Path:
    """The clone's main worktree: the first `worktree` line of `git worktree list --porcelain`."""
    for line in git(root, "worktree", "list", "--porcelain").stdout.splitlines():
        if line.startswith("worktree "):
            return Path(line[len("worktree "):])
    raise Setup("git worktree list named no worktree")


def same_path(a: str | Path, b: str | Path) -> bool:
    def norm(p) -> str:
        try:
            p = Path(p).resolve()
        except OSError:
            p = Path(p)
        return os.path.normcase(str(p))
    return norm(a) == norm(b)


def own_lock(checkout: Path) -> str:
    """Why a check.py (or verify.py) run of the checkout's own may hold its cache lock, or '' when none does: a
    lock under build/check/ naming that checkout, or one whose holder cannot be read."""
    for lock in sorted((checkout / "build" / "check").glob(f"*/{LOCK}")):
        try:
            holder = json.loads(lock.read_text(encoding="utf-8"))
            where, command = holder["worktree"], holder.get("command", "a run")
        except (OSError, ValueError, KeyError, TypeError):
            return f"{lock} exists and names no holder that can be read"
        if same_path(where, checkout):
            return f"{command} runs there ({lock}, pid {holder.get('pid', '?')})"
    return ""


def fast_forward(root: Path) -> tuple[bool, str]:
    """(moved or already there, the line to print)."""
    checkout = main_checkout(root)
    git(root, "fetch", "--no-tags", "--quiet", "origin", "+refs/heads/main:refs/remotes/origin/main")
    command = f"git -C {checkout.as_posix()} merge --ff-only origin/main"
    branch = git(checkout, "symbolic-ref", "--quiet", "--short", "HEAD", check=False).stdout.strip()
    if branch != "main":
        return False, f"merge_main: the main checkout is on {branch or 'a detached head'}, not main: not moved ({command})"
    changed = [ln[3:] for ln in git(checkout, "status", "--porcelain", "--untracked-files=no").stdout.splitlines()]
    if changed:
        shown = ", ".join(changed[:3]) + (f" and {len(changed) - 3} more" if len(changed) > 3 else "")
        return False, f"merge_main: the main checkout has changed tracked files ({shown}): not moved ({command})"
    held = own_lock(checkout)
    if held:
        return False, f"merge_main: {held}: the main checkout is not moved now ({command} once it ends)"
    before = git(checkout, "rev-parse", "HEAD").stdout.strip()
    r = git(checkout, "merge", "--ff-only", "--quiet", "refs/remotes/origin/main", check=False)
    if r.returncode:
        tail = (r.stderr or r.stdout).strip().splitlines()
        return False, f"merge_main: git could not fast-forward the main checkout: {tail[-1][:300] if tail else ''}"
    after = git(checkout, "rev-parse", "HEAD").stdout.strip()
    if after == before:
        return True, f"merge_main: the main checkout is at origin/main already ({after[:12]})"
    return True, f"merge_main: the main checkout moved from {before[:12]} to {after[:12]} (origin/main)"


def main(argv: list[str] | None = None) -> int:
    for s in (sys.stdout, sys.stderr):
        if hasattr(s, "reconfigure"):
            s.reconfigure(encoding="utf-8", errors="replace")
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    sub = ap.add_subparsers(dest="cmd", required=True)
    u = sub.add_parser("update", help="merge main into a pull request's branch with the table driver, and push it")
    u.add_argument("number", type=int)
    u.add_argument("--expect", required=True, metavar="SHA", help="the head commit the merge was decided on")
    u.add_argument("--no-push", action="store_true", help="merge in the scratch worktree only (a dry run)")
    sub.add_parser("fast-forward", help="move the main checkout to origin/main when that is safe")
    args = ap.parse_args(argv)
    try:
        root = top(Path.cwd())
        if args.cmd == "update":
            print(update(root, args.number, args.expect, push=not args.no_push))
            return 0
        ok, line = fast_forward(root)
        print(line)
        return 0 if ok else 1
    except Stop as e:
        print(f"merge_main: {e}")
        return 1
    except Setup as e:
        print(f"merge_main: {e}", file=sys.stderr)
        return 2


if __name__ == "__main__":
    sys.exit(main())
