#!/usr/bin/env python3
"""coord.py finish and coord.py body: the coordinator's steps after the workers, in one command.

  coord.py finish --tag T --all-workers-back [--from N] [--accept N] [--base REF]
                          runs steps 5 to 11 of COORDINATOR.md in order (land, file, the permuter, promote,
                          readability, declarations, the gates). Each step's commands and their full output go to
                          build/lean/finish/<NN>_<step>.log; the terminal gets one line a step. It stops at the first
                          step that needs a decision, prints that step's log path and the lines to look at. Run it
                          again after the fix: it starts at the step it stopped at (build/lean/finish.json).
                          --all-workers-back: every worker started has returned; steps 5 and 6 pass `--ended` to
                          coord.py land and file, which closes every job still open, so finish refuses to run them
                          without it.
                          --from N starts at step N: an earlier step, to run it again, or a later one only when
                          every step before N passed on the tree as it is now.
                          --accept N: a stop that lists findings to judge (fakematch.py --list forms at step 9,
                          hub_migrate.py LEFT files at step 10, each from a tool that ran to its summary) was judged
                          fine; recorded with its findings (the body lists them) when the tree is as it was at the
                          stop, then the run goes on at N+1. No other stop can be accepted.
                          When step 11 passes it writes build/lean/pr_body.md (below). --base: the branch the run
                          goes into (origin/main)
  coord.py body --tag T [--base REF]
                          writes build/lean/pr_body.md again: the pull request's description with the template's
                          headings, its figures from usage.py and coord.py stats (step 13), its cost line
                          (`usage.py session`: this session and its workers), and what finish recorded of steps 5
                          to 11. Only when steps 5 to 11 passed on the tree as it is now (a
                          commit of that tree changes nothing). The lines marked TO FILL are the coordinator's

Why: the coordinator's own session was about a quarter of a batch's cost, most of it spent reading the output of
steps 5 to 13 (issue #1185). A step that needs nothing from the coordinator now costs it one line.

finish is an unattended runner of gates, so it fails closed: an exit status a tool does not give on success, a
summary line it does not find, a git command that fails, output it cannot read, or a step that runs past its time
(60 minutes; the gates 150) stops the run with the step's log and the first error lines. A step's pass is never
taken on stale evidence. Each completed step records the tree by content: the tree id `git write-tree` gives for
the working tree (`git add -A` into a temporary index under build/lean/finish/; the fingerprint only reads the real index),
the submodules' commits and uncommitted changes, --base and what it names. A later run starts again
  - at step 5 when the tag, the branch, build/lean/config.json, or build/lean/queue.json as step 6 left it changed
    (land and file are safe to run again);
  - at step 9 when anything under src/, include/, tools/ or lib/ (the submodules too), the --base name or the merge
    base with it changed;
  - at step 10 when the commit --base names moved;
  - at step 11 when anything else in the tree changed.
A step that sees the tree change while it runs stops (rerun), path by path (`git diff-tree` of the two trees):
step 10 allows only the files hub_migrate.py reports writing, step 11 only what check.py --update and the prune
write (CHECK_WRITES), its mark taken before check.py. After a full pass on an unchanged tree (a commit of it
included), a run writes the body again and runs nothing. A finish.json that lists passes without a tree is ignored
(the run starts at step 5).

What stops a step:
  5 land          `coord.py land` fails (declaration problems, a changed verifier file), prints `MISSING <file>` (a
                  reported match whose file is gone), or a draft was not retired (the stop gives the commands for
                  each case). NOT A MATCH NOW lines are listed (step 6 files them). The last mile, below
  6 file          a draft did not compile when filed (FILING FAILED) or a worker's file was refused (REFUSED). IN SRC
                  lines are listed (the last mile restored those files at step 5)
  7 permute       tools/permute.py or drafts.py grade fails
  8 promote       drafts.py promote or tools/equiv_test.py fails, the moved lines do not add up to promote's own
                  count, or a moved file that does not match has no `proved` verdict (it goes back with
                  `drafts.py add --remove`, by hand). A draft promote holds is reported, not stopped on. The
                  registers-only drafts are judged by one equiv_test.py run before promote (--verdicts); a verdict
                  reached for the same text and tool release is reused, not judged again, so a rerun after a
                  timeout judges only what was not reached (build/lean/promote_verdicts.jsonl)
  9 readability   a read of a variable that is not set (`fakematch.py --unset --strict`, as CI runs it; never
                  accepted), then a form `fakematch.py --list` lists, in the run's sources (acceptable)
  10 declarations tools/hub_migrate.py leaves a file (LEFT: acceptable), or prints UNDONE, SKIP, BROKEN or ABORT, or
                  fails
  11 gates        any gate fails: the gates scoped to the run's own change, each also a per-PR CI gate (gates();
                  the whole-tree ones are CI's alone), check.py and name_check.py, policy_check.py --tree on the tree step 12 would commit (untracked
                  files included), and the claim rows of data/equivalence.csv against the pull-request cap (over it:
                  split the pull request); every gate runs, so one stop lists them all. EQUIV-PRUNE lines from
                  check.py are handled (equiv_test.py --prune --write, then check.py again)
The run's sources (step 9) are those under src/ added or changed since the merge base with --base, staged,
unstaged or untracked: a run commits nothing until step 12, and `fakematch.py --base` reads commits only.

The last mile (prepare.py --from-src): after land, step 5 puts the committed text back in this run's target files
that did not match (`git checkout -- <file>`, which writes the index's text: so only a file with nothing staged).
It restores a file only when it is under src/ and its bytes are the text try.py last graded for the function's last
job (`last_sha` in build/lean/attempts/<addr>.json, for that job of this run: its `started`); otherwise it stops and names the file (and the
record when there is none). At most once a run (config.json `started`), never once step 9 has started: the mark is
kept in build/lean/last_mile.json and in each queue entry (`last_mile_run`), so deleting either file, or
finish.json, does not repeat it.

One finish at a time per build/lean (build/lean/finish.lock, tools/dread/runlock.py: a dead holder's lock is taken
over). finish refuses to run while anything under tools/ (tracked or untracked) differs from HEAD's committed text,
and while a merge, rebase, cherry-pick or revert is in progress or a path is unmerged. Paths are read from git
with -z, and git runs with GIT_OPTIONAL_LOCKS=0 (`git status` never rewrites the real index). The real index's
entries and staged texts change only by the last mile's `git checkout`; a worktree `git diff` may still refresh the
stat data of a racily clean entry, so its bytes and mtime can change.

Not a verifier file: it grades nothing itself and runs `coord.py land` as a command.
"""
from __future__ import annotations

import csv
import hashlib
import io
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
import time
import traceback
from pathlib import Path

KIT = Path(__file__).resolve().parent
ROOT = KIT.parents[2]
VERSION = "2.1.0"
STEPS = (5, 6, 7, 8, 9, 10, 11)
NAMES = {5: "land", 6: "file", 7: "permute", 8: "promote", 9: "readability", 10: "declarations", 11: "gates"}
MINUTES = {11: 150}    # a step's time; the others DEFAULT_MINUTES
DEFAULT_MINUTES = 60
CHECK_WAIT = 60        # check.py --wait: minutes to wait for another worktree's run of the shared build/check
KILL_WAIT = 30         # seconds to wait for a killed command's process tree to go
SHOWN = 10             # attention lines printed at a stop
# Every tool a step runs, by name: the steps build their commands from this, and the guard refuses a run while any
# of them, or anything in GUARDED, differs from HEAD.
TOOLS = {name: f"tools/{name}.py" for name in (
    "permute", "drafts", "equiv_test", "fakematch", "decl_plan", "hub_migrate", "check", "decl_check",
    "struct_check", "name_check", "policy_check", "lost_matches", "fnlist_check", "ceiling_check", "source_debt",
    "family_read", "rename", "rename_global", "gen_vtable_addresses", "equiv_audit", "verdict_runs")}
TOOLS["coord"] = "tools/batch/lean/coord.py"
GUARDED = ("tools/",)   # every tool and what it imports, tracked or not, must be HEAD's (the guard)
SOURCES = ("src", "include", "tools", "lib")   # a change here (top-level entries) runs step 9 again
# What step 11's own commands write: check.py --update (data/functions/, the recorded statics, the relocation
# ceilings: check.py, tools/dread/inline_statics.py and reloc_ceiling.py) and equiv_test.py --prune --write.
CHECK_WRITES = ("data/functions/", "data/inline_statics.csv", "data/reloc_ceiling.csv", "data/equivalence.csv")
IN_PROGRESS = ("MERGE_HEAD", "CHERRY_PICK_HEAD", "REVERT_HEAD", "rebase-merge", "rebase-apply")
GENERATED = ("reflection", "reflection_types", "reflection_statics", "clones", "tables", "lifted")  # progress.py
HIT = re.compile(r"^src/\S+:\d+\s{2}\S")   # fakematch's `path:line  ...` lines (--list, --unset)
MOVED = re.compile(r"^moved\s+(0x[0-9a-fA-F]+)\s+(\S+)")
# the files hub_migrate.py says it wrote (or wrote and put back): its per-file lines and its header lines
HUB_WROTE = re.compile(r"^\s+(?:migrated|LEFT|MOVED|UNDONE|DROPPED)\s+(\S+)", re.M)
HUB_HEADER = re.compile(r"^\S+: (?:canonical )?header (\S+)", re.M)
VERDICTS = ("proved", "tested", "behaves", "fail", "inconclusive", "not registers", "contradiction", "not proved")
VERDICT = re.compile(r"^(" + "|".join(VERDICTS) + r")\s+(?:(0x[0-9a-fA-F]+)\s+)?(\S+)")
ERROR = re.compile(r"Traceback \(most recent call last\)|\berror\b|\bfailed\b|\bFAIL|REGRESSION|DUPLICATE|MISSING|"
                   r"REFUSED|\bLEFT\b|UNDONE|BROKEN|ABORT|not retired|declaration problems|refus|verifier|"
                   r"\[stderr\]|cannot|does not compile", re.I)
TRACEBACK = "Traceback (most recent call last)"


class Stop(Exception):
    """A step stops the run: its line and the lines to look at. `acceptable`: the lines are findings of a tool that
    ran to its summary, which the coordinator may judge fine (--accept); nothing else is."""

    def __init__(self, line: str, attention: list[str] | None = None, acceptable: bool = False):
        super().__init__(line)
        self.line, self.acceptable = line, acceptable
        self.attention = [a.rstrip() for a in attention or [] if a.strip()]


def kill_tree(p: subprocess.Popen):
    """Kill a command and everything it started; wait at most KILL_WAIT seconds for it to go."""
    if os.name == "nt":
        subprocess.run(["taskkill", "/T", "/F", "/PID", str(p.pid)], capture_output=True, timeout=KILL_WAIT)
    else:
        import signal
        try:
            os.killpg(p.pid, signal.SIGKILL)
        except OSError:
            p.kill()
    try:
        p.wait(timeout=KILL_WAIT)
    except subprocess.TimeoutExpired:
        pass


def run(cmd: list[str], root: Path, timeout: float | None = None, env: dict | None = None) -> tuple[int, str, str]:
    """One command in the worktree: (exit status, stdout, stderr). Output goes through files, not pipes, so a
    timeout that kills the command's process tree cannot hang on a pipe a grandchild holds; a timeout raises
    subprocess.TimeoutExpired, and an interrupt (Ctrl+C) kills the tree before it goes on up. git runs with
    GIT_OPTIONAL_LOCKS=0, so `git status` never refreshes the real index (a worktree `git diff` still may)."""
    if cmd and cmd[0] == "git":
        env = {**(os.environ if env is None else env), "GIT_OPTIONAL_LOCKS": "0"}
    with tempfile.TemporaryFile() as out, tempfile.TemporaryFile() as err:
        p = subprocess.Popen(cmd, cwd=root, stdout=out, stderr=err, stdin=subprocess.DEVNULL, env=env,
                             **({} if os.name == "nt" else {"start_new_session": True}))
        try:
            code = p.wait(timeout=timeout)
        except (subprocess.TimeoutExpired, KeyboardInterrupt):
            kill_tree(p)
            raise
        out.seek(0)
        err.seek(0)
        o, e = (x.read().decode("utf-8", errors="replace").replace("\r\n", "\n") for x in (out, err))
    return code, o, e


def call(runner, cmd: list[str], root: Path, timeout: float | None, env: dict | None = None) -> tuple[int, str, str]:
    """runner's answer as (exit, stdout, stderr); a runner may answer (exit, output) (the tests' stand-ins)."""
    r = runner(cmd, root, timeout=timeout, **({"env": env} if env else {}))
    return (r[0], r[1], r[2] if len(r) > 2 else "")


def first_error(text: str, n: int = SHOWN) -> list[str]:
    """The lines to show for a failed command: from the first line with an error marker, n lines; the last n lines
    when no line has one."""
    lines = [x for x in text.splitlines() if x.strip()]
    at = next((i for i, x in enumerate(lines) if ERROR.search(x)), None)
    return lines[at:at + n] if at is not None else lines[-n:]


def lines_with(text: str, *starts: str) -> list[str]:
    return [x.strip() for x in text.splitlines() if x.lstrip().startswith(starts)]


def plural(n: int, word: str, many: str | None = None) -> str:
    return f"{n} {word if n == 1 else (many or word + 's')}"


def sha_of(path: Path) -> str | None:
    try:
        return hashlib.sha256(path.read_bytes()).hexdigest()
    except OSError:
        return None


class Context:
    def __init__(self, root: Path, tag: str, base: str = "origin/main", runner=run, py: str | None = None,
                 version: str = VERSION):
        self.root, self.tag, self.base, self.runner = root, tag, base, runner
        self.py = py or sys.executable
        self.version = version
        self.out = root / "build" / "lean"
        self.merge_bases: dict = {}   # (base commit, HEAD commit) -> their merge base, within one invocation

    def tool(self, name: str) -> Path:
        return self.root / TOOLS[name]

    def rel(self, p: Path) -> str:
        return p.relative_to(self.root).as_posix()

    def json_file(self, name: str, default):
        path = self.out / name
        if not path.exists():
            return default
        try:
            return json.loads(path.read_text(encoding="utf-8"))
        except (OSError, ValueError) as e:
            raise Stop(f"build/lean/{name} cannot be read: {e}")

    def queue(self) -> list[dict]:
        return self.json_file("queue.json", [])

    def config(self) -> dict:
        return self.json_file("config.json", {})

    def git(self, *args: str, env: dict | None = None, timeout: float = 600) -> str:
        """A git command outside a step (the fingerprint, the guard, the body's figures): its stdout, or a Stop."""
        code, out, err = call(self.runner, ["git", *args], self.root, timeout, env)
        if code != 0:
            raise Stop(f"`git {' '.join(args)}` failed (exit {code})", first_error(err + "\n" + out))
        return out


class Step:
    """One step's context: what it ran (for its log), what it found, and whether it stops the run."""

    def __init__(self, ctx: Context, number: int, state: dict):
        self.ctx, self.number, self.state = ctx, number, state
        self.records: list[str] = []
        self.status = "done"
        self.line = ""
        self.attention: list[str] = []
        self.acceptable = False
        self.notes: list[str] = []   # lines shown under a step that did not stop (NOT A MATCH NOW, IN SRC)
        self.facts: dict = {}
        self.minutes = MINUTES.get(number, DEFAULT_MINUTES)
        self.deadline = time.monotonic() + self.minutes * 60
        self.before: dict = {}        # the tree as the step found it (the record of the step before)
        self.after: dict | None = None   # the tree after it, when the step took it itself
        self.wrote = False   # it ran a command that may write (a tool, git checkout): the tree is looked at again

    def run(self, cmd: list, ok: tuple[int, ...] | None = (0,), what: str | None = None) -> tuple[int, str]:
        """Run a command, logged: (exit, its output). A tool's output is stdout then its stderr (marked [stderr]);
        git's is stdout alone, its stderr logged and never parsed. An exit status not in `ok` stops the step with
        the first error lines (ok=None: the caller judges it). Past the step's time the command is killed and the
        step stops."""
        cmd = [str(x) for x in cmd]
        if cmd[0] != "git" or cmd[1:2] == ["checkout"]:
            self.wrote = True
        shown = " ".join(cmd).replace(str(self.ctx.py), "PY")
        left = self.deadline - time.monotonic()
        try:
            if left <= 0:
                raise subprocess.TimeoutExpired(cmd, 0)
            code, out, err = call(self.ctx.runner, cmd, self.ctx.root, left)
        except subprocess.TimeoutExpired:
            self.records.append(f"$ {shown}\n(killed: step {self.number}'s {self.minutes} minutes ran out)\n")
            raise Stop(f"step {self.number} ran past its {self.minutes} minutes in `{shown[:120]}`: the command was "
                       "stopped" + HALF_WRITTEN.get(self.number, "") + ". Find out why it was slow (another check.py "
                       "run, a large batch) and run finish again")
        text = out if cmd[0] == "git" else out + (("\n[stderr]\n" + err) if err.strip() else "")
        self.records.append(f"$ {shown}\n(exit {code})\n{out.rstrip()}\n" + (f"[stderr]\n{err.rstrip()}\n"
                                                                              if err.strip() else ""))
        if ok is not None and code not in ok:
            raise Stop(f"{what or shown[:60]} failed (exit {code})", first_error(text + "\n" + err))
        return code, text

    def git(self, *args: str) -> str:
        return self.run(["git", *args], what=f"git {args[0]}")[1]

    def summary(self, text: str, pattern: str, tool: str) -> re.Match:
        """The tool's summary line, or a stop: output without it was not read."""
        m = re.search(pattern, text, re.M)
        if not m:
            raise Stop(f"{tool} printed no summary line (looked for /{pattern}/): its output was not read, so "
                       "nothing of this step counts", first_error(text))
        return m

    def unchanged_since(self, mark: dict, allowed=lambda path: False) -> dict:
        """Stop when the tree changed while the step ran: any path that differs from `mark` (taken before the step,
        or after its own first writes) and is not one `allowed` says the step's own commands write. The fingerprint
        taken now is the step's record (self.after)."""
        now = fingerprint(self.ctx)
        changed = [p for p in tree_changes(self.ctx, mark, now) if not allowed(p)]
        if mark.get("subs") != now.get("subs"):
            changed += sub_changes(self.ctx, mark, now)
        if changed:
            raise Stop(f"the tree changed while step {self.number} ran (an edit or another command beside finish): "
                       "what it read is not what is there now; run finish again", changed)
        self.after = now
        return now


HALF_WRITTEN = {
    8: "; drafts.py promote and equiv_test.py may have left data/functions/, data/equivalence.csv, drafts/INDEX.csv "
       "or a moved file half-written: look at `git status`, and put back by hand what is (e.g. `git checkout -- "
       "data/functions`); finish does not",
    11: "; check.py --update may have left data/functions/ half-written: `git checkout -- data/functions` by hand "
        "puts it back (finish does not)",
}


# --- the steps --------------------------------------------------------------------------------------------------


def drafts_rows(c: Context) -> list[dict]:
    path = c.root / "drafts" / "INDEX.csv"
    if not path.exists():
        return []
    with path.open(encoding="utf-8", newline="") as fh:
        return list(csv.DictReader(fh))


def not_retired(c: Context, lines: list[str]) -> list[str]:
    """land's `draft not retired` lines, each with the commands that settle it."""
    rows = drafts_rows(c)
    landed = {int(e["addr"], 16) for e in c.queue() if e.get("landed_by") == c.tag}
    out = []
    for line in lines:
        m = re.match(r"draft not retired\s+(\S+):\s*(.*)", line)
        if not m:
            out.append(line)
            continue
        rel, why = m.groups()
        mine = [r for r in rows if r.get("file") == rel]
        here = [r["address"] for r in mine if int(r["address"], 16) in landed] or [r["address"] for r in mine]
        addr = here[0] if here else "<address>"
        out.append(line)
        if len(mine) > 1:
            out.append(f"  the draft also holds another function: delete only the row of {addr} from "
                       "drafts/INDEX.csv (the file stays), then run finish again")
        else:
            out.append(f"  the draft is this function alone: once the landed file is seen to define {addr}, "
                       f"`git rm {rel}` and delete its row from drafts/INDEX.csv, then run finish again")
    return out


def last_mile(s: Step) -> list[str]:
    """Step 5's restore of this run's last-mile targets that did not match; the notes it makes."""
    c = s.ctx
    queue = c.queue()
    targets = [e for e in queue if e.get("in_src") and e.get("file") and e.get("status") != "matched"
               and e.get("landed_by", c.tag) == c.tag]
    if not targets:
        return []
    run = c.config().get("started", "")
    done = c.json_file("last_mile.json", {})
    marked = [e for e in queue if e.get("last_mile_run") == run]
    if done.get("run") == run or marked:   # once a run: the mark is in last_mile.json and in queue.json
        return [f"last mile: not restored ({done.get('why') or 'done before'}; build/lean/last_mile.json and "
                "queue.json `last_mile_run`)"]
    problems, files = [], []
    for e in targets:
        f = e["file"]
        record = c.out / "attempts" / f"{e['addr']}.json"
        graded = last_graded(c, e)
        if not f.startswith("src/"):
            problems.append(f"{f}: not under src/")
        elif s.git("diff", "--cached", "--name-only", "-z", "--", f).strip("\0").strip():
            problems.append(f"{f}: has a staged text (`git checkout --` would write that, not the commit's)")
        elif not s.git("diff", "HEAD", "--name-only", "-z", "--", f).strip("\0").strip():
            continue   # the committed text already: nothing to put back
        elif graded is None:
            problems.append(f"{f}: no text try.py graded for its last job on record ({c.rel(record)} has no "
                            "`last_sha` for that job of this run, config.json `started`)")
        elif sha_of(c.root / f) != graded:
            problems.append(f"{f}: not the text try.py last graded for its job ({c.rel(record)}; changed since)")
        else:
            files.append(f)
    if problems:
        raise Stop(f"{plural(len(problems), 'last-mile target')} not restored: finish restores only a file under "
                   "src/ that holds the text try.py last graded for it; look at each and restore it by hand (`git "
                   "checkout HEAD -- <file>`) when the change is the worker's, then run finish again", problems)
    for e in queue:
        e["last_mile_run"] = run
    (c.out / "queue.json").write_text(json.dumps(queue, indent=1), encoding="utf-8")
    (c.out / "last_mile.json").write_text(json.dumps({"run": run, "why": "restored at step 5", "files": files}),
                                          encoding="utf-8")
    if files:
        s.run(["git", "checkout", "--", *files], what="git checkout")
    s.facts["restored_src"] = len(files)
    return []


def last_graded(c: Context, e: dict) -> str | None:
    """The sha256 of the text try.py last graded for the entry's last job (build/lean/attempts/<addr>.json, written
    by try.py: `job` the job's index, `last_sha` the bytes it graded last, `started` the run), or None when there is
    none on record for this run (a record without `started`, or of another run, is none)."""
    try:
        state = json.loads((c.out / "attempts" / f"{e['addr']}.json").read_text(encoding="utf-8"))
    except (OSError, ValueError):
        return None
    if state.get("job") != len(e.get("attempts") or []) - 1 or state.get("file") != e.get("file"):
        return None
    if "started" not in state or state["started"] != c.config().get("started"):   # another run's record
        return None
    return state.get("last_sha") or None


def step_land(s: Step):
    c = s.ctx
    code, text = s.run([c.py, c.tool("coord"), "land", "--tag", c.tag, "--ended"], ok=None)
    staged = re.search(r"^(\d+) matching files staged", text, re.M)
    nothing = re.search(r"^no matches to land", text, re.M)
    missing = lines_with(text, "MISSING")
    not_now = lines_with(text, "NOT A MATCH NOW")
    left = lines_with(text, "draft not retired")
    s.facts = {"staged": int(staged.group(1)) if staged else 0, "not_a_match_now": len(not_now),
               "skipped": len(lines_with(text, "SKIP "))}
    if code != 0 and not (code == 1 and staged and left and TRACEBACK not in text):
        problems = re.search(r"^declfile: (\d+) problems", text, re.M)
        if problems and int(problems.group(1)):   # declfile's problem lines come just before its count
            before = text[:problems.start()].splitlines()
            shown = [x for x in before if x.strip()][-int(problems.group(1)):] + lines_with(text, "declaration problems")
        else:
            shown = first_error(text)
        raise Stop(f"coord.py land failed (exit {code})", shown + [x for x in left + missing if x not in shown])
    if left:
        raise Stop(f"{plural(len(left), 'superseded draft')} not retired", not_retired(c, left))
    if not (staged or nothing):
        s.summary(text, r"^(\d+ matching files staged|no matches to land)", "coord.py land")
    if missing:
        raise Stop(f"{plural(len(missing), 'reported match')} whose file is gone (MISSING): land recorded each as "
                   "failed; find out why the file went (a match lost) before running finish again, which goes on "
                   "with them as failed", missing + not_now)
    s.notes = not_now + last_mile(s)
    s.line = f"{s.facts['staged']} matching files staged" + \
        (f"; {len(not_now)} no longer match (filed at step 6)" if not_now else "") + \
        (f"; committed text restored in {plural(s.facts['restored_src'], 'last-mile file')}"
         if s.facts.get("restored_src") else "")


def step_file(s: Step):
    c = s.ctx
    code, text = s.run([c.py, c.tool("coord"), "file", "--tag", c.tag, "--ended"], ok=None)
    failed = lines_with(text, "FILING FAILED")
    refused = lines_with(text, "REFUSED")
    differs = lines_with(text, "FILED GRADE DIFFERS")
    in_src = lines_with(text, "IN SRC")
    if refused:
        raise Stop(f"{plural(len(refused), 'worker file')} refused (outside the job's folder or not named for its "
                   "address): look before filing them by hand", refused)
    if code == 1 and failed and TRACEBACK not in text:
        raise Stop(f"{plural(len(failed), 'draft')} did not compile when filed", failed)
    if code != 0:
        raise Stop(f"coord.py file failed (exit {code})", first_error(text))
    done = s.summary(text, r"^(\d+) drafts filed \([^)]*\); (\d+) registers-only", "coord.py file")
    s.facts = {"filed": int(done.group(1)), "registers": int(done.group(2)), "filed_grade_differs": len(differs),
               "no_draft": len(lines_with(text, "NO DRAFT")), "in_src": len(in_src)}
    s.notes = in_src
    s.line = f"{s.facts['filed']} drafts filed, {s.facts['registers']} registers-only" + \
        (f"; {len(differs)} filed with another grade than the worker's" if differs else "") + \
        (f"; {len(in_src)} last-mile functions left in src/ (IN SRC)" if in_src else "")


def step_permute(s: Step):
    c = s.ctx
    listed = c.out / "registers.txt"
    if not listed.exists():
        raise Stop("build/lean/registers.txt is missing: step 6 (coord.py file) writes it; run finish --from 6")
    try:
        files = [x.strip() for x in listed.read_text(encoding="utf-8").splitlines() if x.strip()]
    except (OSError, UnicodeError) as e:
        raise Stop(f"build/lean/registers.txt cannot be read: {e}")
    if not files:
        s.status, s.line = "skipped", "no registers-only draft"
        return
    _, text = s.run([c.py, c.tool("permute"), "--version", c.version, *files, "--write"], what="tools/permute.py")
    won = s.summary(text, r"^permute: (\d+) functions tried, (\d+) matched, (\d+) closer", "tools/permute.py")
    s.git("diff", "--stat", "--", "drafts/")
    _, graded = s.run([c.py, c.tool("drafts"), "--version", c.version, "grade", "--from", c.tag, "--write"],
                      what="drafts.py grade")
    s.summary(graded, r"^drafts: \d+ graded", "drafts.py grade")
    s.facts = {"tried": int(won.group(1)), "matched": int(won.group(2)), "closer": int(won.group(3))}
    s.line = (f"{s.facts['tried']} tried, {s.facts['matched']} matched, {s.facts['closer']} closer "
              "(build/permute/<addr>.closer.cpp, not written back)")


def run_drafts(c: Context) -> list[dict]:
    """This run's rows of drafts/INDEX.csv that promote may move: a match, or registers or order."""
    sys.path.insert(0, str(c.root / "tools"))
    import drafts
    drafts.init(c.version)
    return [r for r in drafts.read_index() if r.get("from") == c.tag
            and r.get("difference") in ("match", drafts.REGISTERS)]


# Step 8's verdict store (issue: promote timed out three times in batch C, re-judging every registers-only draft).
# tools/equiv_test.py --cache (#1246) keys a judgment by a row of data/equivalence.csv, which a draft does not have,
# so step 8 keeps its own: each verdict equiv_test.py reached on a draft, under the draft's text with the include/
# headers it reaches and the tool release (every tools/**/*.py, which the guard holds at HEAD's text). A rerun takes
# the verdict for the same text and release instead of judging again: a `proved` one still has to be of the code the
# draft compiles to now (drafts.py promote --verdicts checks its digest), and any other (inconclusive, tested, fail)
# keeps the draft where it is, as a fresh judgment would. Verdicts reached before a stop (a timeout kills
# equiv_test.py) are kept from its progress file, so a rerun judges only what was not reached.
PROMOTE_STORE = "promote_verdicts.jsonl"     # under build/lean: one {"key": ..., "verdict": ...} a line
PROMOTE_PENDING = "promote_pending.json"     # the keys of the drafts the equiv_test.py run in progress judges
PROMOTE_JUDGED = "promote_judged.json"       # that run's --json (and its .jsonl progress, line by line)
PROMOTE_VERDICTS = "promote_verdicts.json"   # what drafts.py promote --verdicts reads


def tool_release(root: Path) -> str:
    """The tool release a verdict was reached under: a digest of every tools/**/*.py, by path and bytes."""
    h = hashlib.sha256()
    for p in sorted((root / "tools").rglob("*.py")):
        if "__pycache__" in p.parts:
            continue
        h.update(p.relative_to(root).as_posix().encode() + b"\0")
        h.update(p.read_bytes() + b"\0")
    return h.hexdigest()


def text_key(root: Path, rel: str) -> str | None:
    """A draft's text with the include/ headers it reaches, as a digest (what equiv_test.py's with_headers() reads),
    or None when the file cannot be read (it is judged)."""
    try:
        text = (root / rel).read_bytes()
    except OSError:
        return None
    h = hashlib.sha256(text)
    seen: set[Path] = set()
    todo = re.findall(rb'^#include "([^"]+)"', text, re.M)
    while todo:
        hdr = root / "include" / todo.pop().decode("utf-8", "replace")
        if hdr in seen or not hdr.is_file():
            continue
        seen.add(hdr)
        body = hdr.read_bytes()
        h.update(b"\0" + hdr.relative_to(root).as_posix().encode() + b"\0" + body)
        todo += re.findall(rb'^#include "([^"]+)"', body, re.M)
    return h.hexdigest()


def promote_keep(c: Context) -> int:
    """Move the verdicts an earlier equiv_test.py run of step 8 reached (its --json, or the .jsonl progress a stopped
    run left) into the store, under the keys recorded before it started; then forget that run. Returns how many."""
    pending_path = c.out / PROMOTE_PENDING
    judged = c.out / PROMOTE_JUDGED
    progress = judged.with_suffix(".jsonl")
    try:
        pending = json.loads(pending_path.read_text(encoding="utf-8")) if pending_path.is_file() else {}
    except (OSError, ValueError):
        pending = {}
    objs = []
    for path in (progress, judged):
        try:
            text = path.read_text(encoding="utf-8") if path.is_file() else ""
        except OSError:
            continue
        if text.lstrip().startswith("["):
            try:
                objs += json.loads(text)
            except ValueError:
                pass
        else:
            for line in text.splitlines():
                try:
                    objs.append(json.loads(line))
                except ValueError:
                    pass
    kept, seen = [], set()
    for o in objs:
        if not isinstance(o, dict) or not o.get("address") or not o.get("verdict") or o.get("limit"):
            continue
        key = pending.get(o.get("file", ""))
        if not key or key.get("address") != o["address"] or (o["file"], o["address"]) in seen:
            continue
        seen.add((o["file"], o["address"]))
        kept.append(json.dumps({"key": key, "verdict": o}) + "\n")
    if kept:
        with (c.out / PROMOTE_STORE).open("a", encoding="utf-8") as fh:
            fh.writelines(kept)
    for path in (pending_path, judged, progress):
        path.unlink(missing_ok=True)
    return len(kept)


def promote_store(c: Context) -> dict[tuple, dict]:
    """(address, text, release) -> the verdict the store holds for it (a later line wins)."""
    out = {}
    path = c.out / PROMOTE_STORE
    if not path.is_file():
        return out
    for line in path.read_text(encoding="utf-8").splitlines():
        try:
            o = json.loads(line)
            k = o["key"]
            out[(k["address"], k["text"], k["release"])] = o["verdict"]
        except (ValueError, KeyError, TypeError):
            continue
    return out


def promote_verdicts(s: Step, rows: list[dict]) -> Path | None:
    """The verdicts of this run's registers-only drafts, for drafts.py promote --verdicts: from the store for a draft
    whose text and tool release it holds a verdict for, from one equiv_test.py run for the others. None when no
    draft needs one (every row matches)."""
    c = s.ctx
    unproved = [r for r in rows if r.get("difference") != "match"]
    if not unproved:
        return None
    c.out.mkdir(parents=True, exist_ok=True)
    promote_keep(c)   # (what a stopped run of this step reached)
    release = tool_release(c.root)
    store = promote_store(c)
    keys = {r["file"]: {"address": f"{int(r['address'], 16):#x}", "text": text_key(c.root, r["file"]),
                        "release": release} for r in unproved}
    found, todo = {}, []
    for r in unproved:
        k = keys[r["file"]]
        hit = store.get((k["address"], k["text"], k["release"])) if k["text"] else None
        if hit is not None:
            found[r["file"]] = hit
        else:
            todo.append(r["file"])
    s.facts["verdicts_reused"] = len(found)
    s.facts["judged"] = len(todo)
    s.records.append(f"step 8's verdict store: {len(found)} reused (same text and tool release), {len(todo)} to "
                     "judge\n")
    if todo:
        (c.out / PROMOTE_PENDING).write_text(json.dumps({f: keys[f] for f in todo if keys[f]["text"]}),
                                             encoding="utf-8")
        try:
            _, out = s.run([c.py, c.tool("equiv_test"), "--version", c.version, *todo, "--json",
                            c.out / PROMOTE_JUDGED], ok=(0, 1), what="tools/equiv_test.py")
            s.summary(out, r"^equiv_test: \d+ proved", "tools/equiv_test.py")
        finally:
            promote_keep(c)
        store = promote_store(c)
        for f in todo:
            k = keys[f]
            if k["text"] and (hit := store.get((k["address"], k["text"], k["release"]))) is not None:
                found[f] = hit
    path = c.out / PROMOTE_VERDICTS
    path.write_text(json.dumps(list(found.values()), indent=1), encoding="utf-8")
    return path


def step_promote(s: Step, rows: list[dict] | None = None):
    c = s.ctx
    rows = run_drafts(c) if rows is None else rows
    if not rows:
        s.status, s.line = "skipped", "no draft of this run matches or is registers-only"
        return
    given = promote_verdicts(s, rows)
    _, text = s.run([c.py, c.tool("drafts"), "--version", c.version, "promote", *[r["file"] for r in rows],
                     "--write", *(["--verdicts", given] if given else [])], what="drafts.py promote")
    said = s.summary(text, r"^drafts: (\d+) moved to src/, (\d+) held", "drafts.py promote")
    moved = [(int(m.group(1), 16), m.group(2)) for m in map(MOVED.match, text.splitlines()) if m]
    if len(moved) != int(said.group(1)):
        raise Stop(f"drafts.py promote says {said.group(1)} moved but {len(moved)} `moved` lines were read: the "
                   "moved files are not known, so none is judged", lines_with(text, "moved", "drafts:"))
    by_address = {int(r["address"], 16): r for r in rows}
    stray = [f"0x{a:x} {rel}" for a, rel in moved if a not in by_address]
    if stray:
        raise Stop("drafts.py promote moved a function that is not among this run's drafts", stray)
    unproved = [(a, rel) for a, rel in moved if by_address[a].get("difference") != "match"]
    held = len(lines_with(text, "held "))
    not_yet = len(lines_with(text, "not yet "))
    s.facts.update({"moved": len(moved), "moved_matching": len(moved) - len(unproved), "moved_proved": 0,
                    "held": held, "not_ready": not_yet})
    if unproved:
        code, out = s.run([c.py, c.tool("equiv_test"), "--version", c.version, *[r for _, r in unproved],
                           "--write"], ok=(0, 1), what="tools/equiv_test.py")
        s.summary(out, r"^equiv_test: \d+ proved", "tools/equiv_test.py")
        verdicts: dict[str, list[str]] = {}
        for m in map(VERDICT.match, out.splitlines()):
            if m:
                verdicts.setdefault(m.group(3), []).append(m.group(1))
        back = [(a, rel, ", ".join(verdicts.get(rel, [])) or "no verdict read") for a, rel in unproved
                if not verdicts.get(rel) or any(v != "proved" for v in verdicts[rel])]
        s.facts["moved_proved"] = len(unproved) - len(back)
        if back:
            one = len(back) == 1
            raise Stop(f"{plural(len(back), 'moved file')} that {'does' if one else 'do'} not match "
                       f"{'has' if one else 'have'} no `proved` verdict: each goes back to drafts/ (tools/drafts.py, "
                       f"after promote): `PY tools/drafts.py --version {c.version} add <file> <addr> --from {c.tag} "
                       "--remove`, then run finish again",
                       [f"{rel}  0x{a:x}  ({why})" for a, rel, why in back])
    s.line = f"{len(moved)} moved to src/ ({s.facts['moved_proved']} proved, verdicts written), {held} held, " \
             f"{not_yet} not ready"


def run_sources(c: Context, s: Step) -> list[str]:
    """The run's sources: under src/, added or changed since the merge base with c.base (staged or not), or new."""
    since = [s.before["merge_base"]] if (s.before or {}).get("merge_base") else \
        s.git("merge-base", c.base, "HEAD").strip().splitlines()
    if not since:
        raise Stop(f"`git merge-base {c.base} HEAD` printed nothing")
    changed = s.git("diff", "--no-renames", "--name-only", "-z", "--diff-filter=AM", since[0], "--", "src/")
    new = s.git("ls-files", "-z", "--others", "--exclude-standard", "--", "src/")
    out = []
    for p in changed.split("\0") + new.split("\0"):
        if p.startswith("src/") and not p.startswith(tuple(f"src/{d}/" for d in GENERATED)) and p not in out \
                and (c.root / p).is_file():
            out.append(p)
    return out


def step_readability(s: Step):
    c = s.ctx
    run = c.config().get("started", "")
    if c.json_file("last_mile.json", {}).get("run") != run:   # never a last-mile restore once step 9 has started
        (c.out / "last_mile.json").write_text(json.dumps({"run": run, "why": "step 9 had started"}),
                                              encoding="utf-8")
    files = run_sources(c, s)
    s.records.append("the run's sources: " + (" ".join(files) or "none") + "\n")
    if not files:
        s.status, s.line = "skipped", "no source of this run under src/"
        return
    fm = c.tool("fakematch")
    _, barriers = s.run([c.py, fm, "--unneeded-barriers", "--version", c.version, "--write", *files],
                        what="fakematch.py --unneeded-barriers")
    removed = s.summary(barriers, r"^\d+ barriers: (\d+) not needed", "fakematch.py --unneeded-barriers")
    mark = fingerprint(c)   # after step 9's own writes
    code, unset = s.run([c.py, fm, "--unset", "--strict", *files], ok=(0, 1), what="fakematch.py --unset --strict")
    s.summary(unset, r"^\d+ files: \d+ reads of a variable that is not set", "fakematch.py --unset --strict")
    reads = [x for x in unset.splitlines() if HIT.match(x) and "(unset in the original)" not in x]
    reads += lines_with(unset, "UNSET-NOT-COMPILED")
    if code == 1 and not reads:
        raise Stop("fakematch.py --unset --strict failed (exit 1) with no unmarked read or uncompiled file listed",
                   first_error(unset))
    s.facts = {"files": len(files), "barriers_removed": int(removed.group(1)), "unset": len(reads)}
    if reads:   # a CI gate (build.yml): never accepted
        raise Stop(f"{plural(len(reads), 'unset read')} in the run's {plural(len(files), 'source')}: give the callee "
                   "the parameters it has, set the variable, or send the file back (drafts.py add ... --remove); "
                   "CI fails these, so they cannot be accepted", reads)
    code, listed = s.run([c.py, fm, "--list", *files], what="fakematch.py --list")
    unread = [x for x in listed.splitlines() if x.strip() and not HIT.match(x)]
    if unread:   # --list prints hits only: a line of another shape is output this step cannot judge
        raise Stop(f"fakematch.py --list printed {plural(len(unread), 'line')} that {'is' if len(unread) == 1 else 'are'}"
                   " not a `path:line  kind` hit: its output was not read", unread)
    hits = [x for x in listed.splitlines() if HIT.match(x)]
    s.facts["forms"] = len(hits)
    s.unchanged_since(mark)
    if hits:
        raise Stop(f"{plural(len(hits), 'form')} to judge in the run's {plural(len(files), 'source')}: take out what "
                   "was added only to match, then grade the file again (drafts.py add ... --remove if it no longer "
                   "matches)", hits, acceptable=True)
    s.line = f"{len(files)} sources: no unset read, no form listed; {s.facts['barriers_removed']} unneeded barriers removed"


def step_declarations(s: Step):
    c = s.ctx
    mark = s.before or fingerprint(c)   # what hub_migrate reports writing aside, the tree stays as it is
    written: set[str] = set()
    _, text = s.run([c.py, c.tool("decl_plan"), "--write", "--grown", c.base], what="tools/decl_plan.py")
    plan = s.summary(text, r"^plan: (\d+) symbols", "tools/decl_plan.py")
    folder = c.root / "build" / "decl_plans"
    chunks = sorted(folder.glob("chunk_*.tsv"), key=lambda p: int(re.sub(r"\D", "", p.stem) or 0)) \
        if folder.is_dir() else []
    try:
        chunks = [p for p in chunks if p.read_text(encoding="utf-8").strip()]
    except (OSError, UnicodeError) as e:
        raise Stop(f"a plan chunk under build/decl_plans/ cannot be read: {e}")
    if int(plan.group(1)) and not chunks:
        raise Stop(f"tools/decl_plan.py planned {plan.group(1)} symbols but wrote no chunk under build/decl_plans/")
    left = []
    for p in chunks:
        code, out = s.run([c.py, c.tool("hub_migrate"), "--version", c.version, "--plan", c.rel(p)], ok=None)
        if TRACEBACK in out or code not in (0, 1, 2):   # a crash first: its lines are not findings
            raise Stop(f"tools/hub_migrate.py failed on {p.name} (exit {code})", first_error(out))
        written |= set(HUB_WROTE.findall(out)) | set(HUB_HEADER.findall(out))
        if not re.search(r"^\s*\d+ rebuild round", out, re.M) and not (
                code == 0 and all(x.strip().startswith("DONE ") for x in out.splitlines() if x.strip())):
            raise Stop(f"tools/hub_migrate.py printed no summary line on {p.name}: its output was not read",
                       first_error(out))
        bad = [f"{p.name}: {x}" for x in lines_with(out, "UNDONE", "SKIP", "BROKEN", "ABORT")]
        if bad:
            raise Stop(f"tools/hub_migrate.py could not do {plural(len(bad), 'part')} of {p.name}: fix the plan or "
                       "the files it names, then run finish again", bad)
        found = [f"{p.name}: {x}" for x in lines_with(out, "LEFT")]
        if code != 0 and not found:
            raise Stop(f"tools/hub_migrate.py failed on {p.name} (exit {code})", first_error(out))
        left += found
    s.facts = {"planned": int(plan.group(1)), "left": len(left), "chunks": len(chunks)}
    s.unchanged_since(mark, allowed=lambda path: path in written)   # any other changed file stops
    if left:
        raise Stop(f"{plural(len(left), 'file')} left by hub_migrate: edit them by hand, or send a file whose copied "
                   "symbol cannot be planned back to drafts/ with the reason as its note", left, acceptable=True)
    s.line = f"{s.facts['planned']} copied symbols planned and moved into unit headers ({plural(len(chunks), 'chunk')})" \
        if chunks else "nothing copied to move"


def check_problems(code: int, text: str) -> list[str]:
    """check.py's lines that fail step 11: REGRESSION, DUPLICATE, EQUIV, REFS and a RELOC line in a hand-written
    source; its exit status, and a missing summary line, otherwise."""
    bad = []
    for x in text.splitlines():
        y = x.strip()
        if "REGRESSION" in y or y.startswith(("DUPLICATE ", "EQUIV ", "REFS ")):
            bad.append(y)
        elif y.startswith("RELOC ") and not any(f"src/{d}/" in y for d in GENERATED):
            bad.append(y)
    if code == 3:
        return [f"exit 3: check.py gave up waiting {CHECK_WAIT} minutes for the shared build/check lock (another "
                "worktree's run); run finish again when it is free"]
    if not re.search(r"^\d+ functions in src/: ", text, re.M):
        bad.append(f"no summary line (`N functions in src/: ...`; exit {code}): the output was not read")
    if code != 0 and not bad:
        bad = [f"exit {code}"] + first_error(text, 3)
    return bad


def summary_gate(pattern: str | None, fails: str | None = None):
    """A gate judged by its exit status and a summary line: exit 0 with the line passes. pattern None: a tool that
    prints nothing on success (gen_classes.py --check), which then must print nothing."""
    def judge(code: int, text: str) -> list[str]:
        if code != 0:
            return [f"exit {code}"] + (lines_with(text, fails)[:6] if fails else []) + first_error(text, 4)
        if pattern is None:
            return [f"printed output where it prints none on success: {first_error(text, 1)}"] if text.strip() else []
        if not re.search(pattern, text, re.M):
            return [f"no summary line (/{pattern}/): the output was not read"]
        return []
    return judge


def equiv_cap(c: Context) -> int:
    """The claim rows a pull request may add or change (tools/equiv_audit.py's CAP, which check-local.yml's
    `equiv_audit.py pr-rows` applies)."""
    m = re.search(r"^CAP = (\d+)", c.tool("equiv_audit").read_text(encoding="utf-8"), re.M)
    if not m:
        raise Stop("tools/equiv_audit.py has no `CAP = N` line: the claim-row cap is not known")
    return int(m.group(1))


def cap_judge(cap: int):
    """equiv_audit.py changed against the merge base: claim rows added or changed, and format-only ones (counted as
    changed, as pr-rows does unless it verifies the restamp), at most `cap`."""
    def judge(code: int, text: str) -> list[str]:
        pattern = r"^equiv_audit: (\d+) claim rows added or changed, and (\d+) whose digest format alone"
        found = summary_gate(pattern)(code, text)
        if found:
            return found
        m = re.search(pattern, text, re.M)
        n = int(m.group(1)) + int(m.group(2))
        if n > cap:
            return [f"{n} claim rows of data/equivalence.csv added or changed ({m.group(2)} of them format-only), over "
                    f"the cap of {cap} a pull request's check judges (tools/equiv_audit.py CAP): split the pull "
                    "request"]
        return []
    return judge


def equiv_base(c: Context, fp: dict) -> Path:
    """data/equivalence.csv at the merge base, under build/lean/finish/, for the claim-row count (empty when the merge
    base has none: every row then counts as added, never fewer)."""
    path = c.out / "finish" / "equivalence_base.csv"
    path.parent.mkdir(parents=True, exist_ok=True)
    code, out, _ = call(c.runner, ["git", "show", f"{fp.get('merge_base')}:data/equivalence.csv"], c.root, 600)
    path.write_text(out if code == 0 else "", encoding="utf-8", newline="")
    return path


def gates(c: Context, fp: dict) -> list[tuple[str, list, object]]:
    """Step 11's gates after check.py, on `fp`, the tree as check.py left it: policy_check --tree reads what step 12's
    commit would hold. Only gates scoped to what a run changes (its diff against the base, or the dump against
    data/functions/), each one CI also runs on every pull request (tools/tests/test_batch_lean_finish.py holds the
    lists together). The whole-tree gates whose inputs a run cannot change are left to CI (2026-12-14, the CI cuts:
    step 11 took 23 to 27 minutes, about 20 of them repeating CI): the tool tests and gen_commands (finish refuses
    to run while tools/ differs from HEAD), abi_facts, unflippable and gen_vtable_classes (the dump and data a run
    does not write), gen_classes, doc_sizes and documented_unknowns, the whole-tree policy_check (--tree, --base and
    --commits cover the change), the whole-tree fakematch --unset (step 9 ran it on the run's sources), and the two
    x86-64 compiles (the port sweep and one_definition)."""
    py, b, v = c.py, c.base, c.version
    t = c.tool
    return [
        ("policy_check --tree", [py, t("policy_check"), "--tree", fp.get("tree") or "HEAD", "--against", b],
         summary_gate(r"^policy: \d+ files of tree \S+ changed since \S+ checked, 0 problems", "policy:")),
        ("policy_check --base", [py, t("policy_check"), "--base", b],
         summary_gate(r"^policy: \d+ files checked, 0 problems", "policy:")),
        ("policy_check --commits", [py, t("policy_check"), "--commits", f"{b}..HEAD"],
         summary_gate(r"^policy: \d+ blobs .* checked, 0 problems", "policy:")),
        ("decl_check", [py, t("decl_check"), "--strict", "--base", b], summary_gate(r"^PASS decl_check", "FAIL")),
        ("struct_check", [py, t("struct_check"), "--base", b], summary_gate(r"^PASS struct_check", "WORSE")),
        ("fakematch --ratchet", [py, t("fakematch"), "--ratchet", "--base", b],
         summary_gate(r"^PASS fakematch ratchet", "FAIL")),
        ("lost_matches", [py, t("lost_matches"), "--base", b], summary_gate(r"^no matched function lost")),
        ("fnlist_check", [py, t("fnlist_check"), "--base", b], summary_gate(r"^counted \(not L\): ")),
        ("ceiling_check", [py, t("ceiling_check"), "--base", b], summary_gate(r"^data/reloc_ceiling\.csv: \d+ rows")),
        ("source_debt", [py, t("source_debt"), "--base", b, "--enforce"],
         summary_gate(r"^(PASS|FAIL) source debt", "FAIL source debt")),
        ("family_read", [py, t("family_read"), "check", "--base", b], summary_gate(r"^data/family_reads\.csv: ok")),
        ("verdict_runs", [py, t("verdict_runs"), "check", "--base", b],
         summary_gate(r"^verdict_runs: \d+ rows, .*; 0 problems$", "verdict_runs:")),
        ("rename", [py, t("rename"), "--check"], summary_gate(r"^rename --check: .*, 0 problems")),
        ("rename_global", [py, t("rename_global"), "--check"], summary_gate(r"^rename_global --check: .*, 0 problems")),
        ("name_check", [py, t("name_check"), "--version", v, "--strict"],
         summary_gate(r"^name_check: \d+ references under")),
        ("fnlist_check --version", [py, t("fnlist_check"), "--version", v],
         summary_gate(r"^data/functions/ agrees with the dump")),
        ("gen_vtable_addresses --check-form", [py, t("gen_vtable_addresses"), "--check-form"],
         summary_gate(r"^data/vtable_addresses\.csv: in form", "FAIL")),
        ("gen_vtable_addresses", [py, t("gen_vtable_addresses"), "--version", v, "--check"],
         summary_gate(r"^data/vtable_addresses\.csv: up to date", "FAIL")),
        ("equivalence cap", [py, t("equiv_audit"), "changed", "--base", c.rel(c.out / "finish" / "equivalence_base.csv"),
                             "--head", "data/equivalence.csv"], cap_judge(equiv_cap(c))),
    ]


# Warnings a gate prints that never stop the batch: shown under step 11 (source debt's count of placeholder types
# per new match, owner 2026-12-14, docs/reference.md, "Source debt").
WARNINGS = {"source_debt": "WARNING source debt"}


def step_gates(s: Step):
    c = s.ctx
    problems: list[tuple[str, list[str]]] = []
    texts: dict[str, str] = {}

    def gate(name: str, cmd: list, judge) -> str:
        code, text = s.run(cmd, ok=None)
        found = judge(code, text)
        if found:
            problems.append((name, found))
        if name in WARNINGS:
            s.notes += lines_with(text, WARNINGS[name])
        texts[name] = text
        return text

    mark = s.before or fingerprint(c)   # before check.py: after it, only what it and the prune write may differ
    check = [c.py, c.tool("check"), "--version", c.version, "--update", "--wait", str(CHECK_WAIT)]
    text = gate("check", check, check_problems)
    prune = lines_with(text, "EQUIV-PRUNE")
    if prune and not problems:
        gate("equiv_test --prune", [c.py, c.tool("equiv_test"), "--version", c.version, "--prune", "--write"],
             summary_gate(r"^equiv_test --prune: "))
        if not problems:
            gate("check (after --prune)", check, check_problems)
    after = s.unchanged_since(mark, allowed=lambda path: path.startswith(CHECK_WRITES))
    equiv_base(c, after)
    for name, cmd, judge in gates(c, after):
        gate(name, cmd, judge)
    s.unchanged_since(after)   # the gates write nothing the commit would hold
    before = c.out / "decl_before.txt"
    failed = [n for n, _ in problems]
    s.facts = {"pruned": len(prune), "failed": failed, "gates": 1 + len(gates(c, after)),
               "decl_before": (before.read_text(encoding="utf-8", errors="replace").splitlines() or [""])[0].strip()
               if before.exists() else "",
               "decl_after": next((x.strip() for x in texts.get("decl_check", "").splitlines()
                                   if x.startswith("decl_check:")), "")}
    if problems:
        firsts = [f"{n}: {found[0]}" for n, found in problems]
        rest = [f"{n}: {x}" for n, found in problems for x in found[1:]]
        raise Stop(f"{plural(len(failed), 'gate')} failed: {', '.join(failed)}", firsts + rest)
    s.line = f"check.py and {len(gates(c, after))} more gates pass (the run's own; CI runs the whole-tree ones)" + \
        (f"; {len(prune)} equivalence rows pruned" if prune else "")


RUNNERS = {5: step_land, 6: step_file, 7: step_permute, 8: step_promote, 9: step_readability, 10: step_declarations,
           11: step_gates}


# --- the fingerprint, state, lock and logs -----------------------------------------------------------------------


def digest(*parts: str) -> str:
    h = hashlib.sha256()
    for p in parts:
        h.update(p.encode("utf-8", "replace"))
        h.update(b"\0")
    return h.hexdigest()[:20]


def fingerprint(c: Context) -> dict:
    """The tree by content: the id of the tree `git add -A` would commit (into a temporary index, a copy of the real
    one, under build/lean/finish/; the real index is only read; the tree step 12's commit would hold), the
    submodules (their commits and uncommitted changes), --base, what it names and the merge base with it, and the
    branch."""
    said = c.git("rev-parse", *[a for n in IN_PROGRESS for a in ("--git-path", n)], "--git-path", "index",
                 c.base + "^{commit}", "HEAD", "--abbrev-ref", "HEAD").splitlines()
    if len(said) != len(IN_PROGRESS) + 4:
        raise Stop(f"`git rev-parse` printed {len(said)} lines for {len(IN_PROGRESS)} paths, the index, {c.base}, "
                   f"HEAD and the branch, not {len(IN_PROGRESS) + 4}")
    *busy, index, base_rev, head, branch = (x.strip() for x in said)
    busy = [n for n, p in zip(IN_PROGRESS, busy) if (c.root / p).exists()]
    if busy:
        raise Stop(f"a merge, rebase, cherry-pick or revert is in progress ({', '.join(busy)}): finish it or abort it "
                   "before running finish")
    tree, subs = content_tree(c, "", index)
    if c.merge_bases.get((base_rev, head)) is None:   # the same two commits have the same merge base
        c.merge_bases[(base_rev, head)] = c.git("merge-base", c.base, "HEAD").strip()
    return {"tree": tree, "subs": digest(*subs), "sub_trees": dict(x.rpartition(" ")[::2] for x in subs),
            "base": c.base, "base_rev": base_rev, "head": head,
            "merge_base": c.merge_bases[(base_rev, head)], "branch": branch}


def content_tree(c: Context, sub: str, real_index: str | None = None) -> tuple[str, list[str]]:
    """The tree id `git add -A` would commit in the repository at `sub` ('' the worktree, else a submodule's path),
    built in a copy of its index under build/lean/finish/; and `path tree` for each submodule in it, recursively
    (`git add -A` records a submodule's commit, not its uncommitted changes)."""
    folder = c.out / "finish"
    folder.mkdir(parents=True, exist_ok=True)
    index = folder / ("fingerprint" + re.sub(r"[^\w]+", "_", sub) + ".index")
    at = ["-C", sub] if sub else []
    if real_index is None:
        real_index = c.git(*at, "rev-parse", "--git-path", "index")
    real = Path(real_index.strip() or ".git/index")
    real = real if real.is_absolute() else c.root / sub / real
    if real.is_file():
        # The copy keeps the real index's time. git trusts an entry whose stat matches the file unless the entry is
        # not older than the index file (its racy check), and Git for Windows compares times to the second: a copy
        # dated now made git trust an entry written in the same second as a same-size edit, so the tree held the
        # old blob until the second had passed, and two reads with no edit between them differed.
        times = real.stat()
        shutil.copyfile(real, index)
        os.utime(index, ns=(times.st_atime_ns, times.st_mtime_ns))
    elif index.exists():
        index.unlink()
    env = {**os.environ, "GIT_INDEX_FILE": str(index)}
    c.git(*at, "add", "-A", env=env)
    tree = c.git(*at, "write-tree", env=env).strip()
    subs = []
    if (c.root / sub / ".gitmodules").is_file():
        code, out, _ = call(c.runner, ["git", *at, "config", "-f", ".gitmodules", "--get-regexp", r"\.path$"],
                            c.root, 600)
        if code not in (0, 1):   # 1 is "no submodule path"; any other failure (a locked file) is not an empty list:
            raise Stop(f"`git config -f .gitmodules` failed (exit {code}) in {sub or '.'}: the submodules could not "
                       "be listed, so the fingerprint would silently leave them out; run finish again")
        for line in out.splitlines() if code == 0 else []:
            path = line.partition(" ")[2].strip()
            inner = f"{sub}/{path}" if sub else path
            if path and (c.root / inner / ".git").exists():
                t, deeper = content_tree(c, inner)
                subs += [f"{inner} {t}", *deeper]
    return tree, subs


UNKNOWN = "(paths not known: a tree of the record is gone)"


def tree_changes(c: Context, old: dict | None, new: dict | None) -> list[str]:
    """The paths that differ between two fingerprints' trees (`git diff-tree -z`), submodules aside; [UNKNOWN] when
    git cannot compare them."""
    a, b = (old or {}).get("tree"), (new or {}).get("tree")
    if a == b:
        return []
    code, out, _ = call(c.runner, ["git", "diff-tree", "-r", "-z", "--name-only", "--no-renames", str(a), str(b)],
                        c.root, 600)
    if code != 0 or not a or not b:
        return [UNKNOWN]
    return [p for p in out.split("\0") if p.strip()]


def sub_changes(c: Context, old: dict, new: dict) -> list[str]:
    """What differs in the submodules between two fingerprints: each changed path, named with its submodule; the
    submodule and both trees when git cannot list the paths; '(a submodule)' when a record has no trees (an older
    finish.json)."""
    a, b = old.get("sub_trees"), new.get("sub_trees")
    if not isinstance(a, dict) or not isinstance(b, dict):
        return ["(a submodule)"]
    out = []
    for path in sorted(set(a) | set(b)):
        if a.get(path) == b.get(path):
            continue
        if path not in a or path not in b:
            out.append(f"{path} (a submodule {'no longer' if path in a else 'newly'} listed)")
            continue
        code, text, _ = call(c.runner, ["git", "-C", path, "diff-tree", "-r", "-z", "--name-only", "--no-renames",
                                        a[path], b[path]], c.root, 600)
        paths = [p for p in text.split("\0") if p.strip()] if code == 0 else []
        out += [f"{path}/{p} (in the submodule {path})" for p in paths] or \
            [f"{path} (a submodule: tree {a[path][:12]}, then {b[path][:12]})"]
    return out or ["(a submodule)"]


def run_context(c: Context, fp: dict) -> dict:
    """What, when it changes, starts the run again at step 5: the tag, the branch, config.json, and queue.json (as
    step 6 left it: compared once step 6 passed)."""
    q = c.out / "queue.json"
    cfg = c.out / "config.json"
    return {"tag": c.tag, "branch": fp.get("branch"), "config": sha_of(cfg) if cfg.exists() else None,
            "queue": sha_of(q) if q.exists() else None}


def restart_at(c: Context, state: dict, fp: dict, ctx: dict) -> tuple[int | None, str]:
    """The earliest step the record no longer holds for, and why; (None, '') when it holds."""
    old_ctx, old = state.get("context") or {}, state.get("fingerprint")
    if old_ctx:
        for k in ("tag", "branch", "config"):
            if old_ctx.get(k) != ctx.get(k):
                return 5, {"tag": "the tag", "branch": "the branch", "config": "build/lean/config.json"}[k] + \
                    " changed"
        if 6 in state.get("passed", []) and old_ctx.get("queue") and old_ctx.get("queue") != ctx.get("queue"):
            return 5, "build/lean/queue.json changed since step 6"
    if not old:
        return None, ""
    changed = tree_changes(c, old, fp)
    if UNKNOWN in changed:
        return 9, "the tree changed (" + UNKNOWN.strip("()") + ")"
    for name in SOURCES:
        if any(p.startswith(name + "/") for p in changed):
            return 9, f"{name}/ changed"
    if old.get("subs") != fp.get("subs"):
        return 9, "a submodule changed"
    if old.get("base") != fp.get("base") or old.get("merge_base") != fp.get("merge_base"):
        return 9, "--base or the merge base with it changed"
    if old.get("base_rev") != fp.get("base_rev"):
        return 10, f"{fp.get('base')} moved"
    if changed:
        return 11, "the tree changed"
    return None, ""


def load_state(c: Context) -> dict:
    path = c.out / "finish.json"
    try:
        state = json.loads(path.read_text(encoding="utf-8"))
    except FileNotFoundError:
        state = {}
    except (OSError, ValueError) as e:
        raise Stop(f"build/lean/finish.json cannot be read ({e}): delete it to start over at step 5")
    if state.get("tag") != c.tag or not isinstance(state.get("passed"), list) or \
            (state["passed"] and not (isinstance(state.get("fingerprint"), dict) and "tree" in state["fingerprint"])):
        # another run's record, the first, or one that lists passes with no tree to hold them to: start over
        state = {"tag": c.tag, "steps": {}, "passed": [], "accepted": {}}
    if not isinstance(state.get("accepted"), dict):
        state["accepted"] = {}
    return state


def save_state(c: Context, state: dict):
    c.out.mkdir(parents=True, exist_ok=True)
    state["next"] = next_step(state)
    (c.out / "finish.json").write_text(json.dumps(state, indent=1), encoding="utf-8")


def next_step(state: dict) -> int:
    return next((n for n in STEPS if n not in state.get("passed", [])), 12)


def drop_from(state: dict, n: int):
    """Steps n.. no longer passed, nor their acceptances."""
    state["passed"] = [x for x in state.get("passed", []) if x < n]
    state["accepted"] = {k: v for k, v in (state.get("accepted") or {}).items() if int(k) < n}


def log_path(c: Context, n: int) -> Path:
    return c.out / "finish" / f"{n:02d}_{NAMES[n]}.log"


def lock(c: Context):
    """build/lean/finish.lock through tools/dread/runlock.py: one finish at a time; a dead holder's lock is taken
    over with a note."""
    sys.path.insert(0, str(ROOT / "tools"))
    from dread import runlock
    return runlock.RunLock(c.out, "coord.py finish", wait=0, worktree=c.root, name="finish.lock", export=False), \
        runlock.Busy


def guard(c: Context):
    """The files finish runs or relies on as HEAD has them: an edit in the worktree would run untested code
    unattended."""
    entries = [x for x in c.git("status", "--porcelain", "-z", "--no-renames", "--untracked-files=all").split("\0")
               if x.strip()]
    changed = [x for x in entries if x[3:].startswith(GUARDED)]
    if changed:
        raise Stop("files under tools/ differ from HEAD's committed text (finish runs them and what they import): "
                   "commit the change (a kit or tool fix is its own pull request), or restore or remove it, before "
                   "running finish", changed)
    unmerged = sorted(x[3:] for x in entries if x[:2] in ("DD", "AU", "UD", "UA", "DU", "AA", "UU"))
    if unmerged:   # a merge, rebase or cherry-pick in progress without unmerged paths stops at the fingerprint
        raise Stop(f"{plural(len(unmerged), 'unmerged path')}: a merge, rebase, cherry-pick or revert is in progress; "
                   "finish it or abort it before running finish", unmerged)


def write_log(c: Context, s: Step):
    path = log_path(c, s.number)
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(f"step {s.number} ({NAMES[s.number]}), {time.strftime('%Y-%m-%d %H:%M:%S')}: {s.status}: "
                    f"{s.line}\n\n" + "\n".join(s.records)
                    + ("\nattention:\n" + "\n".join(s.attention) if s.attention else "")
                    + ("\nnotes:\n" + "\n".join(s.notes) if s.notes else ""), encoding="utf-8")
    return path


def show_lines(say, lines: list[str], path: str):
    for a in lines[:SHOWN]:
        say(f"       {a[:200]}")
    if len(lines) > SHOWN:
        say(f"       ... {len(lines) - SHOWN} more in {path}")


def plan_start(c: Context, state: dict, fp: dict, ctx: dict, start: int | None, accept: int | None, say) -> int:
    """Where this invocation starts, after taking stale passes out of the record; a Stop when --from or --accept
    asks for what the record does not allow."""
    if accept is not None and start is not None:
        raise Stop("give --accept or --from, not both")
    again, why = restart_at(c, state, fp, ctx)
    if again is not None:
        stale = [n for n in state["passed"] if n >= again]
        drop_from(state, again)
        stopped = state.get("stopped") or {}
        if stopped.get("step", 0) >= again and (stopped.get("fingerprint") != fp or stopped.get("context") != ctx):
            state.pop("stopped")   # what that stop listed was another tree's (a stop on this tree stays: --accept)
        if stale:
            say(f"  {why} since step {max(stale)} passed: steps {again} to 11 run again")
    if accept is not None:
        stopped = state.get("stopped") or {}
        if stopped.get("step") != accept:
            raise Stop(f"--accept {accept}: the run did not stop at step {accept}"
                       + (f" (it stopped at step {stopped['step']})" if stopped.get("step") else ""))
        if not stopped.get("acceptable"):
            raise Stop(f"--accept {accept}: that stop lists no findings to judge (a tool that failed or was not "
                       "read, a CI gate, a timeout): fix it and run finish again")
        if stopped.get("fingerprint") != fp or stopped.get("context") != ctx:
            raise Stop(f"--accept {accept}: the tree changed since step {accept} stopped, so what it listed is not "
                       "what is there now: run finish again and judge its new stop")
        missing = [n for n in STEPS if n < accept and n not in state["passed"]]
        if accept == 10 and missing == [9]:   # step 10 itself wrote under src/ or include/, which step 9 reads
            raise Stop("--accept 10: step 10 changed the run's sources, so step 9 has not passed on the tree it left: "
                       "run finish once more (steps 9 and 10 rerun on the tree step 10 left), then --accept 10")
        if missing:
            raise Stop(f"--accept {accept}: a step before it has not passed on this tree")
        state["steps"].setdefault(str(accept), {})["status"] = "accepted"
        state["passed"] = sorted(set(state["passed"]) | {accept})
        state["accepted"][str(accept)] = stopped.get("findings", [])
        state["fingerprint"], state["context"] = fp, ctx
        state.pop("stopped", None)
        say(f"  {accept:>2} {NAMES[accept]:<13} accepted: the {plural(len(state['accepted'][str(accept)]), 'finding')}"
            " it stopped on stay as they are (listed in the body)")
        return accept + 1
    if start is None:
        return next_step(state)
    if start not in STEPS and start != 12:
        raise Stop(f"--from {start}: no such step (5 to 11; 12 writes the body only)")
    skipped = [n for n in STEPS if n < start and n not in state["passed"]]
    if skipped:
        raise Stop(f"--from {start} would skip step {skipped[0]}, which has not passed on the tree as it is now "
                   f"(passed: {', '.join(map(str, state['passed'])) or 'none'}): run `coord.py finish --tag {c.tag}` "
                   f"(it starts at step {next_step(state)})")
    drop_from(state, start)
    return start


def finish(c: Context, start: int | None = None, stats_of=None, say=print, accept: int | None = None,
           workers_back: bool = False, stop_default: float | None = None) -> int:
    """Steps from `start` (where the record says, when None) to 11; 0 when all pass (the body is written), 2 at a
    stop, 1 when the run is refused before any step."""
    try:
        guard(c)
        held, busy = lock(c)
        try:
            held.acquire()
        except busy as e:
            raise Stop(f"another coord.py finish is running on build/lean: {e}")
        try:
            return _finish(c, start, stats_of, say, accept, workers_back, stop_default)
        finally:
            held.release()
    except Stop as e:
        say(f"coord.py finish: {e.line}")
        show_lines(say, e.attention, "the output above")
        return 1


def _finish(c, start, stats_of, say, accept, workers_back, stop_default) -> int:
    state = load_state(c)
    old = state.get("fingerprint") or {}
    if old.get("head") and old.get("base_rev") and old.get("merge_base"):   # two commits' merge base stays theirs
        c.merge_bases[(old["base_rev"], old["head"])] = old["merge_base"]
    fp = fingerprint(c)
    first = plan_start(c, state, fp, run_context(c, fp), start, accept, say)
    todo = [n for n in STEPS if n >= first]
    if (5 in todo or 6 in todo) and not workers_back:
        save_state(c, state)
        raise Stop("steps 5 and 6 pass --ended to coord.py land and file, which closes every job still open: give "
                   "--all-workers-back once every worker you started has returned (COORDINATOR.md, step 4)")
    if not todo:
        save_state(c, state)
        body = write_body(c, state, stats_of, stop_default)
        say(f"coord.py finish --tag {c.tag}: steps 5 to 11 passed on this tree; nothing run. Pull request body "
            f"written again: {c.rel(body)}")
        return 0
    say(f"coord.py finish --tag {c.tag}: steps {first} to 11; full output in {c.rel(c.out / 'finish')}/")
    for n in todo:
        s = Step(c, n, state)
        s.before = fp
        try:
            RUNNERS[n](s)
        except Stop as e:
            s.status, s.line, s.attention, s.acceptable = "stop", e.line, e.attention, e.acceptable
        except Exception as e:   # a bug or an unreadable file: fail closed, with the traceback in the log
            s.status, s.line = "stop", f"finish.py failed in step {n}: {type(e).__name__}: {e}"
            s.records.append(traceback.format_exc())
        path = c.rel(write_log(c, s))
        try:
            # the step's own last look at the tree, when it took one; the tree as the step found it when it ran
            # nothing that writes (a skipped step); else a new look
            fp = s.after or (fp if not s.wrote and s.status != "stop" else fingerprint(c))
            ctx = run_context(c, fp)
        except Stop as e:
            s.status, s.line, s.attention, s.acceptable = "stop", f"after the step: {e.line}", e.attention, False
            fp = ctx = None
        state["steps"][str(n)] = {"status": s.status, "line": s.line, "facts": s.facts, "log": path}
        say(f"  {n:>2} {NAMES[n]:<13} {s.status}: {s.line}")
        if s.status == "stop":
            # the record stays the last passed step's tree, so a change made before the stop (an edit under src/
            # while the gates ran) still sends the next run back to the step it needs
            state["stopped"] = {"step": n, "fingerprint": fp, "context": ctx, "acceptable": s.acceptable,
                                "findings": s.attention if s.acceptable else []}
            save_state(c, state)
            say(f"       log: {path}")
            show_lines(say, s.attention, path)
            say(f"STOPPED at step {n} ({NAMES[n]}). Fix it and run `coord.py finish --tag {c.tag}` again (it starts "
                f"at step {n})" + (f"; if every listed finding is fine as it is, `--accept {n}`" if s.acceptable
                                   else "") + f". COORDINATOR.md, step {n}, says what to do.")
            return 2
        show_lines(say, s.notes, path)
        state["passed"] = sorted(set(state["passed"]) | {n})
        state["accepted"].pop(str(n), None)   # passed on its own this time
        state["fingerprint"], state["context"] = fp, ctx
        state.pop("stopped", None)
        save_state(c, state)
    body = write_body(c, state, stats_of, stop_default)
    say(f"steps 5 to 11 done. Pull request body: {c.rel(body)} (fill the lines marked TO FILL), then step 12.")
    return 0


# --- the pull request body (step 13's figures) ---------------------------------------------------------------------


def o_count(rows) -> tuple[int, float]:
    """(O functions, percent of counted code): progress.py's `matching (O)` line, from data/functions rows."""
    o = counted = matched = 0
    for r in rows:
        if r.get("status") == "L":
            continue
        size = int(r.get("size") or 0)
        counted += size
        if r.get("status") == "O":
            o += 1
            matched += size
    return o, (100.0 * matched / counted if counted else 0.0)


def function_rows(c: Context, ref: str | None) -> list[dict]:
    """data/functions/*.csv rows of the worktree, or of `ref`; a Stop when git fails or nothing is found."""
    rows = []
    if ref is None:
        for p in sorted((c.root / "data" / "functions").glob("*.csv")):
            with p.open(encoding="utf-8", newline="") as fh:
                rows += list(csv.DictReader(fh))
    else:
        # git's quoted form (core.quotePath=true, its default) read back by tools/changed_paths.py: through the
        # runner, which answers text, a non-ASCII name is then the file's own, and a space does not cut it.
        sys.path.insert(0, str(ROOT / "tools"))
        import changed_paths
        for name in changed_paths.unquoted_lines(c.git("ls-tree", "--name-only", ref, "data/functions/")):
            if name.endswith(".csv"):
                rows += list(csv.DictReader(io.StringIO(c.git("show", f"{ref}:{name}"))))
    if not rows:
        raise Stop(f"no rows of data/functions/ read {'on ' + ref if ref else 'in the worktree'}")
    return rows


def recommendation(cfg: dict, stats: dict) -> str:
    """One recommendation for the next batch's attempt budget, from the attempt each match came on."""
    on = {int(k): v for k, v in (stats.get("matched_on_attempt") or {}).items()}
    budget = cfg.get("budget")
    if not on:
        return "nothing matched on a counted attempt, so this run says nothing about the budget"
    last = max(on)
    if budget and last < int(budget):
        return f"every match came by attempt {last} of {budget}: try `prepare.py --budget {last}`"
    return f"matches came up to attempt {last}" + (f" of {budget}" if budget else "") + ": keep the budget"


def kit_notes(queue: list[dict]) -> list[str]:
    """The RECOVERED, REQUEUED and GAVE UP cases of the run, from the queue (wave and record printed them)."""
    out = []
    for e in queue:
        for a in e.get("attempts") or []:
            if a.get("recovered") and a.get("outcome") == "skipped":
                out.append(f"GAVE UP 0x{e['addr']}")
            elif a.get("recovered"):
                out.append(f"RECOVERED 0x{e['addr']} ({a.get('outcome')}, {a.get('best')}%)")
        if e.get("requeues"):
            out.append(f"REQUEUED 0x{e['addr']} ({e['requeues']} time{'s' if e['requeues'] != 1 else ''})")
    return out


def cost_of(c: Context, queue: list[dict], cfg: dict) -> dict:
    """usage.py's report lines and the stop line's figure (`usd_per_kb`, None when nothing matched; `known`: False
    when no worker transcript is tied to the queue on this machine)."""
    sys.path.insert(0, str(KIT))
    import usage
    jobs = usage.tied_jobs(queue, usage.transcripts())
    if not jobs:
        return {"known": False, "lines": ["no worker transcripts tied to the queue on this machine (usage.py): "
                                          "TO FILL the cost figures"]}
    s = usage.summary(queue, jobs)
    return {"known": True, "usd_per_kb": s["usd_per_kb"], "usd": (s.get("usd") or {}).get("total", 0.0),
            "matched": s.get("matched"), "lines": usage.report(s, cfg.get("stop_usd_per_kb")).splitlines()}


def session_line(c: Context) -> str:
    """The body's cost line (issue #1186): this coordinator's session, its workers included (they are its
    subagents), priced by usage.py session, and what the tree bought against --base."""
    sys.path.insert(0, str(KIT))
    import usage
    return usage.session_cost_line(kind="matching", base=c.base, root=c.root)


def stop_line_lines(cfg: dict, cost: dict, record: dict, matched: int, stop_default: float | None) -> list[str]:
    """The stop line, what wave recorded of it for this run (build/lean/stop_line.json, kept by config.json
    `started`: a halt at the line, a wave that went on past it with --past-stop-line), the figure after land, and
    whether the run ended past the line: yes when wave halted or went past it, or when nothing matched, or when the
    figure is over the line; no only when the figure is known and at or under it. No record for this run: whether
    wave halted is not known (never "no halt")."""
    line = cfg.get("stop_usd_per_kb", stop_default)
    shown = f"${float(line):.2f} per matched KB" + ("" if "stop_usd_per_kb" in cfg else " (coord.py's default)") \
        if line is not None else "not known (no stop_usd_per_kb in build/lean/config.json)"
    if not isinstance(record, dict) or "run" not in record or record.get("run") != cfg.get("started"):
        record = None
    waves = []
    if record is None:
        pass
    elif record.get("halted"):
        waves.append(f"`coord.py wave` halted at the stop line {record['halted']} time"
                     f"{'s' if record['halted'] != 1 else ''} ({record.get('last_halt', '')})")
    if record and record.get("past_stop_line"):
        waves.append(f"{plural(record['past_stop_line'], 'wave')} went on past it (`--past-stop-line`)")
    rate = cost.get("usd_per_kb") if cost.get("known") else None
    figure = (f"${rate:.2f} per matched KB" if rate is not None else "nothing matched") if cost.get("known") \
        else "cost not known"
    if waves:
        past = "yes (wave recorded it)"
    elif not matched:
        past = "yes (nothing matched)"
    elif not cost.get("known") or line is None:
        past = "not known"
    elif rate is None:
        past = "yes (nothing matched)"
    else:
        past = "yes" if rate > float(line) else "no"
    said = "; ".join(waves) + ". " if waves else (
        "Waves: not known whether wave halted at the stop line (build/lean/stop_line.json has no record of this run). "
        if record is None else f"Wave did not halt at it ({plural(record.get('waves', 0), 'wave')} recorded). ")
    return [f"Stop line: {shown}. " + said + f"Figure after land: {figure}. Ended past the stop line: {past}."]


def require_passed(c: Context, state: dict):
    """The body is written only from steps 5 to 11 passed on the tree as it is now."""
    missing = [n for n in STEPS if n not in state.get("passed", [])]
    if missing:
        raise Stop(f"steps 5 to 11 have not all passed (step {missing[0]} has not): run `coord.py finish --tag "
                   f"{c.tag}` first")
    fp = fingerprint(c)
    again, why = restart_at(c, state, fp, run_context(c, fp))
    if again is not None:
        raise Stop(f"{why} since step 11 passed: run `coord.py finish --tag {c.tag}` (it runs the steps the change "
                   "needs and writes the body)")


def write_body(c: Context, state: dict | None = None, stats_of=None, stop_default: float | None = None) -> Path:
    state = load_state(c) if state is None else state
    require_passed(c, state)
    queue = c.queue()
    cfg = c.config()
    stats = stats_of(queue) if stats_of else {}
    steps = state.get("steps", {})
    fact = lambda n: (steps.get(str(n)) or {}).get("facts") or {}   # noqa: E731
    status = stats.get("status") or {}
    matched = [e for e in queue if e.get("status") == "matched"]
    kb = sum(e.get("size") or 0 for e in matched) / 1024
    setup = ", ".join(f"{k} {cfg[k]}" for k in ("model", "budget", "per_worker") if cfg.get(k))
    esc = cfg.get("escalate") or {}
    if esc.get("at") is not None and esc.get("budget") is not None:   # prepare.py --escalate-at/--escalate-budget
        setup += (", " if setup else "") + f"escalate at {esc['at']:g}% to opus, budget {esc['budget']}"
    w = ["## What this changes", "",
         f"Lean run `{c.tag}`: {len(queue)} functions queued" + (f" ({setup})" if setup else "") +
         f"; {status.get('matched', 0)} matched ({kb:.1f} KB), {status.get('registers', 0)} registers-only, "
         f"{status.get('failed', 0)} did not match" +
         (f", {status.get('held', 0)} held" if status.get("held") else "") + ".", ""]
    if matched:
        w.append("- Matched: " + ", ".join(f"0x{e['addr']}" for e in matched) + ".")
    p, pr = fact(7), fact(8)
    if p or pr:
        w.append(f"- Registers-only and filed matches: the permuter tried {p.get('tried', 0)} and matched "
                 f"{p.get('matched', 0)}; `drafts.py promote` moved {pr.get('moved', 0)} into `src/` "
                 f"({pr.get('moved_proved', 0)} proved by `tools/equiv_test.py`), held {pr.get('held', 0)}, "
                 f"{pr.get('not_ready', 0)} not ready (reasons in their rows of `drafts/INDEX.csv`).")
    f6 = fact(6)
    if f6:
        w.append(f"- Did not match: {f6.get('filed', 0)} drafts filed in `drafts/` with graded rows (`from` = "
                 f"`{c.tag}`)" + (f"; {f6['filed_grade_differs']} filed with another grade than the worker reported"
                                  if f6.get("filed_grade_differs") else "") + ".")
    if stats:
        w.append(f"- Attempts: matches by the attempt they came on {json.dumps(stats.get('matched_on_attempt', {}))}; "
                 f"{stats.get('graded_attempts', 0)} graded attempts; reference matches "
                 f"{json.dumps(stats.get('references', {}))}." +
                 (f" Filed as match but not landed: {', '.join(stats['filed_as_match_not_landed'])}."
                  if stats.get("filed_as_match_not_landed") else ""))
        if stats.get("held"):
            w.append("- Held: " + "; ".join(f"{a} ({why})" for a, why in stats["held"].items()) + ".")
    cost = cost_of(c, queue, cfg)
    w.append("- Cost (`tools/batch/lean/usage.py`; API-equivalent dollars, no bill):")
    w += [f"  - {x.strip()}" for x in cost["lines"]]
    w += [f"  - {x}" for x in stop_line_lines(cfg, cost, c.json_file("stop_line.json", {}), len(matched),
                                              stop_default)]
    g = fact(11)
    if g.get("decl_before") or g.get("decl_after"):
        w.append(f"- Declarations (`tools/decl_check.py`): before: {g.get('decl_before') or 'not recorded'}; "
                 f"after: {g.get('decl_after') or 'not recorded'}.")
    f9 = fact(9)
    if f9.get("barriers_removed"):
        w.append(f"- `fakematch.py --unneeded-barriers` removed {f9['barriers_removed']} barriers.")
    for n, findings in sorted((state.get("accepted") or {}).items(), key=lambda kv: int(kv[0])):
        w.append(f"- Step {n} ({NAMES[int(n)]}) stopped on {plural(len(findings), 'finding')} the coordinator "
                 "accepted as they are (TO FILL: why each stays):")
        w += [f"  - `{x.strip()}`" for x in findings]
    notes = kit_notes(queue)
    w.append("- Kit notes: " + ("; ".join(notes) if notes else "no worker ended without its result file") + ".")
    w.append(f"- Next batch: {recommendation(cfg, stats)}. TO FILL: anything else the run taught.")
    o0, p0 = o_count(function_rows(c, c.base))
    o1, p1 = o_count(function_rows(c, None))
    w += ["", "## Progress", "",
          f"- Matching (O), from `data/functions/`: {o0:,} functions, {p0:.4f}% of code on `{c.base}` -> "
          f"{o1:,}, {p1:.4f}% on this branch.", "", "## Cost", "", session_line(c), ""]
    template = c.root / ".github" / "pull_request_template.md"
    if template.exists():
        text = template.read_text(encoding="utf-8")
        at = text.find("## Checklist")
        if at >= 0:
            w.append(text[at:].rstrip())
    path = c.out / "pr_body.md"
    c.out.mkdir(parents=True, exist_ok=True)
    path.write_text("\n".join(w) + "\n", encoding="utf-8", newline="\n")
    return path


def main(argv: list[str], stats_of=None, stop_default: float | None = None) -> int:
    """argv: ['finish' | 'body', ...] as coord.py received it; stats_of: coord.py's stats_data; stop_default:
    coord.py's STOP_USD_PER_KB (the line when config.json has none)."""
    cmd = argv[0]
    if "--tag" not in argv:
        sys.exit(f"coord.py {cmd} --tag <run name>")
    opt = lambda name, default=None: argv[argv.index(name) + 1] if name in argv else default   # noqa: E731
    c = Context(ROOT, opt("--tag"), opt("--base", "origin/main"))
    if cmd == "body":
        try:
            print(c.rel(write_body(c, None, stats_of, stop_default)))
        except Stop as e:
            print(f"coord.py body: {e.line}")
            return 1
        return 0
    try:
        start = int(opt("--from")) if "--from" in argv else None
        accept = int(opt("--accept")) if "--accept" in argv else None
    except (TypeError, ValueError):
        sys.exit("coord.py finish: --from and --accept take a step number")
    return finish(c, start, stats_of, accept=accept, workers_back="--all-workers-back" in argv,
                  stop_default=stop_default)


if __name__ == "__main__":
    sys.exit("run it as coord.py finish --tag <run> --all-workers-back (or coord.py body --tag <run>)")
