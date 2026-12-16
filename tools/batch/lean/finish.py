#!/usr/bin/env python3
"""coord.py finish and coord.py body: the coordinator's steps after the workers, in one command.

  coord.py finish --tag T --all-workers-back [--from N] [--base REF]
                          runs steps 5 to 11 of COORDINATOR.md in order (land, file, the permuter, promote,
                          readability, declarations, the gates). Each step's commands and their full output go to
                          build/lean/finish/<NN>_<step>.log; the terminal gets one line a step. It stops only where
                          a person must look (below), prints that step's log path and the lines to look at. Run it
                          again after the fix: it starts at the step it stopped at (build/lean/finish.json).
                          --all-workers-back: every worker started has returned; steps 5 and 6 pass `--ended` to
                          coord.py land and file, which closes every job still open, so finish refuses to run them
                          without it.
                          --from N starts at step N (5 to 11; 12 writes the body only), to run it and the steps
                          after it again; refused when a step before N has not passed in the run's record. The
                          steps are safe to run again: after an edit of your own, run from the earliest step it
                          touches (under src/ or include/: --from 9; anything else: --from 11).
                          No stop can be accepted: --accept went on 2026-12-15 with step 10's one acceptable stop
                          (the owner's decision 5 made what hub_migrate.py leaves a report), and any spelling of it
                          (--accept N, --accept=N) exits saying so.
                          When step 11 passes it writes build/lean/pr_body.md (below). --base: the branch the run
                          goes into (origin/main)
  coord.py body --tag T [--base REF]
                          writes build/lean/pr_body.md again: the pull request's description, final as written
                          (matched, proved, sent back, held with the reason, drafts, the attempts, the forms the run
                          added, the verdict rows step 11 demoted, its references to check, progress), from what
                          finish recorded of steps 5 to 11 and coord.py stats. Only when steps 5 to 11 passed in
                          the record.

Why: the coordinator's own session was about a quarter of a batch's cost, most of it spent reading the output of
steps 5 to 13 (issue #1185). A step that needs nothing from the coordinator costs it one line. Byte matches land
first (the 2026-12-15 audit, package 7): nothing the batch's own work shows (a draft that does not compile when
filed, a proof not reached, an unset read, a form that steers the compiler) stops the run. Each is a note in the
step's log and the body, or the file goes back to drafts/ by itself.

What stops a step, where a person must look:
  5 land          `coord.py land` fails (declaration problems, a changed file under tools/), prints `MISSING
                  <file>` (a reported match whose file is gone), or a draft was not retired (the stop gives the
                  commands for each case). NOT A MATCH NOW lines are listed (step 6 files them). The last mile, below
  6 file          a worker's file was refused (REFUSED: outside its job's folder, or not named for its address).
                  FILING FAILED (a draft that did not compile when filed) and IN SRC lines are listed
  7 permute       tools/permute.py or drafts.py grade fails
  8 promote       drafts.py promote, equiv_test.py or drafts.py add fails, or the moved lines do not add up to
                  promote's own count. The matching drafts move first, with no proof run (an empty --verdicts
                  file, so promote judges nothing). Then the registers-only ones: one `equiv_test.py --prove-only
                  --json` run of at most PROVE_MINUTES (a verdict reached for the same text and the same
                  equiv_test.py release is reused, build/lean/promote_verdicts.jsonl), promote --verdicts, and one
                  `equiv_test.py --write` run on the moved files of at most WRITE_MINUTES, which records the rows.
                  A moved file without a `proved` verdict, or whose verdict equiv_test.py did not record (`not
                  recorded:`), goes back to drafts/ by itself (`drafts.py add <file> <addr> --from T --replace
                  --remove`, then `git rm --cached`); a run past its minutes is a note, and its drafts stay drafts.
                  A --write run that is killed (its minutes, or the step's) has data/equivalence.csv put back
                  as it was before it ran: it rewrites it in place
  9 readability   `fakematch.py --unset --strict` on the run's sources, as CI runs it: a file with an unmarked
                  read of a variable that is not set goes back to drafts/ by itself, its queue entry `held`; the
                  step stops only for one it cannot send (a file the merge base already has, one whose address
                  the run does not know, one fakematch could not compile), and when fakematch counts more unmarked
                  reads than finish read lines of. `fakematch.py --list`'s forms on the lines the run added, in its
                  sources and its headers under include/ (the generated ones aside), go into the body; never a
                  stop. A byte match that needs a steering form lands as O, with the cleanup mark
                  (`// CLEANUP(steering): ...` above its definition; fakematch.py --cleanup lists them) and outside
                  the clean headline until the form goes (the 2026-12-15 audit, section 2.12); for a form in a
                  header the mark is what keeps its users out of the headline (progress.py counts the mark)
  10 declarations tools/decl_plan.py and tools/hub_migrate.py move the run's copied declarations into unit headers.
                  What hub_migrate leaves (LEFT, UNDONE, SKIP, BROKEN, ABORT: it puts back every edit it cannot
                  verify) is a report in the body, never a stop: the owner's decision 5 (2026-12-15, "split") made
                  the one-declaration rule a report and kept conflicting declarations a gate (step 11). It stops
                  only where its evidence cannot be read (a crash, no summary line, a failure that names no file, a
                  plan chunk that cannot be read) or a file hub_migrate does not report writing changed while the
                  step ran (the trees `git add -A` would commit before and after it)
  11 gates        check.py --update (no REGRESSION, DUPLICATE, EQUIV (a row still saying `pass`, or of an older
                  digest format) or hand-written RELOC line; REFS, EQUIV-STALE and EQUIV-DEMOTE are warnings, and
                  --update writes a demoted row `stale` into data/equivalence.csv, which step 12 commits),
                  lost_matches.py --base and policy_check.py --tree on the tree step 12 would commit (untracked
                  files included): the gates that keep a byte match honest; and the two declaration and layout
                  gates decision 5 keeps, as CI's policy job runs them: decl_check.py --conflicts --base (a symbol
                  newly declared or defined with other types than elsewhere; a copy step 10 left where it is is
                  reported, never failed) and struct_check.py --base. Every gate runs, so one stop lists them all.
                  EQUIV-PRUNE lines from check.py are handled by equiv_test.py --prune --write
                  (data/equivalence.csv only; check.py is not run again). The warnings never stop the step, and are
                  never hidden: the addresses of the EQUIV-DEMOTE and REFS lines go into the step's terminal line
                  and the body ("Demoted", "References to check"), the EQUIV-STALE ones into the body (their count
                  into the line), and the lines themselves under the step's line. A check.py or --prune killed at
                  the step's time has data/equivalence.csv put back as it was before the step's check.py ran (both
                  rewrite it in place). The rest is CI's: it judges the pushed commit
The run's sources (step 9) are those under src/ added or changed since the merge base with --base, staged,
unstaged or untracked: a run commits nothing until step 12, and `fakematch.py --base` reads commits only. Its
headers are those under include/ found the same way; step 9 lists their forms only.

The record (build/lean/finish.json) is the steps that passed for the tag, and a stop. There is no fingerprint of
the tree: a step is run again by --from (2026-12-15 audit, A81: the fingerprints, the restart rules and the
tree-changed-while-it-ran stops cost more runs than they caught; CI judges the commit anyway). A record of
another tag is started over.

The last mile (prepare.py --from-src): after land, step 5 puts the committed text back in this run's target files
that did not match (`git checkout -- <file>`, which writes the index's text: so only a file with nothing staged).
It restores a file only when it is under src/ and its bytes are the text try.py last graded for the function's last
job (`last_sha` in build/lean/attempts/<addr>.json, for that job of this run: its `started`); otherwise it stops and names the file (and the
record when there is none). At most once a run (config.json `started`), never once step 9 has started: the mark is
kept in build/lean/last_mile.json and in each queue entry (`last_mile_run`), so deleting either file, or
finish.json, does not repeat it.

One finish at a time per build/lean (build/lean/finish.lock, tools/dread/runlock.py: a dead holder's lock is taken
over). finish refuses to run while anything under tools/ (tracked or untracked) differs from HEAD's committed text,
or a commit of the branch changed it since the merge base with --base (a run grades with the tools the base has;
after a merge of main, main's tools are inside the merge base), and while a merge, rebase, cherry-pick or revert
is in progress or a path is unmerged. Paths are read from git
with -z, and git runs with GIT_OPTIONAL_LOCKS=0 (`git status` never rewrites the real index). One generous time
limit a step (60 minutes; the gates 150): past it the command is killed and the step stops.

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
PROVE_MINUTES = 10     # step 8: the equiv_test.py --prove-only run on the registers-only drafts
WRITE_MINUTES = 10     # step 8: the equiv_test.py --write run on the files promote moved
CHECK_WAIT = 60        # check.py --wait: minutes to wait for another worktree's run of the shared build/check
KILL_WAIT = 30         # seconds to wait for a killed command's process tree to go
SHOWN = 10             # attention lines printed at a stop
BODY_REFS = 20         # step 11's REFS lines listed in the body ("References to check"); the log has them all
# Every tool a step runs, by name: the steps build their commands from this.
TOOLS = {name: f"tools/{name}.py" for name in (
    "permute", "drafts", "equiv_test", "fakematch", "decl_plan", "hub_migrate", "check", "policy_check",
    "lost_matches", "decl_check", "struct_check")}
TOOLS["coord"] = "tools/batch/lean/coord.py"
GUARDED = ("tools/",)   # every tool and what it imports, tracked or not, must be HEAD's (the guard)
IN_PROGRESS = ("MERGE_HEAD", "CHERRY_PICK_HEAD", "REVERT_HEAD", "rebase-merge", "rebase-apply")
GENERATED = ("reflection", "reflection_types", "reflection_statics", "clones", "tables", "lifted")  # progress.py
GENERATED_HEADERS = ("include/reflected/", "include/base/reflection/UnkClassGetters.h")   # fakematch.py's
# fakematch's `path:line  ...` lines (--unset; --list: FORM, which reads the run's headers too); a path may hold a
# space (`src/game/With Space.cpp:3  x`)
HIT = re.compile(r"^(src/.+?):(\d+)\s{2}\S")
FORM = re.compile(r"^((?:src|include)/.+?):(\d+)\s{2}\S")
UNSET_SUMMARY = r"^\d+ files: (\d+) reads of a variable that is not set(?:, in \d+ files; (\d+) marked)?"
MOVED = re.compile(r"^moved\s+(0x[0-9a-fA-F]+)\s+(\S+)")
VERDICTS = ("proved", "tested", "behaves", "fail", "inconclusive", "not registers", "contradiction", "not proved")
VERDICT = re.compile(r"^(" + "|".join(VERDICTS) + r")\s+(?:(0x[0-9a-fA-F]+)\s+)?(\S+)")
NOT_RECORDED = re.compile(r"^not recorded: (0x[0-9a-fA-F]+)", re.M)   # equiv_test.py record()'s refusal of a verdict
TABLES = ("data/equivalence.csv",)   # what equiv_test.py --write rewrites in place
# hub_migrate.py's lines naming a file it wrote (step 10: the files it may change)
HUB_WROTE = re.compile(r"^\s+(?:migrated|LEFT|MOVED|UNDONE|DROPPED)\s+(\S+)", re.M)
HUB_HEADER = re.compile(r"^\S+: (?:canonical )?header (\S+)", re.M)
HUB_LEFT = ("LEFT", "UNDONE", "SKIP", "BROKEN", "ABORT")   # what hub_migrate.py did not do: step 10's report
HUNK = re.compile(r"^@@ -\S+ \+(\d+)(?:,(\d+))? @@")
ERROR = re.compile(r"Traceback \(most recent call last\)|\berror\b|\bfailed\b|\bFAIL|REGRESSION|DUPLICATE|MISSING|"
                   r"REFUSED|\bLEFT\b|UNDONE|BROKEN|ABORT|not retired|declaration problems|refus|TOOLS CHANGED|"
                   r"\[stderr\]|cannot|does not compile", re.I)
TRACEBACK = "Traceback (most recent call last)"


class Stop(Exception):
    """A step stops the run: its line and the lines to look at. None can be accepted: a finding a person may judge
    fine is a note or a line of the body instead (2026-12-15: step 10's leftovers, decision 5)."""

    def __init__(self, line: str, attention: list[str] | None = None):
        super().__init__(line)
        self.line = line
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

    def save_queue(self, queue: list[dict]):
        (self.out / "queue.json").write_text(json.dumps(queue, indent=1), encoding="utf-8")

    def config(self) -> dict:
        return self.json_file("config.json", {})

    def git(self, *args: str, env: dict | None = None, timeout: float = 600) -> str:
        """A git command outside a step (the guard, the tree, the body's figures): its stdout, or a Stop."""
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
        self.notes: list[str] = []   # lines shown under a step that did not stop (NOT A MATCH NOW, sent back, ...)
        self.facts: dict = {}
        self.killed = False   # the last command run was killed at its time (its own, or the step's)
        self.minutes = MINUTES.get(number, DEFAULT_MINUTES)
        self.deadline = time.monotonic() + self.minutes * 60

    def run(self, cmd: list, ok: tuple[int, ...] | None = (0,), what: str | None = None,
            limit: float | None = None) -> tuple[int | None, str]:
        """Run a command, logged: (exit, its output). A tool's output is stdout then its stderr (marked [stderr]);
        git's is stdout alone, its stderr logged and never parsed. An exit status not in `ok` stops the step with
        the first error lines (ok=None: the caller judges it). Past the step's time the command is killed and the
        step stops. `limit` (seconds): the command's own budget inside the step's; past it the command is killed
        and (None, '') returned, for the caller to note (the step goes on)."""
        cmd = [str(x) for x in cmd]
        shown = " ".join(cmd).replace(str(self.ctx.py), "PY")
        left = self.deadline - time.monotonic()
        soft = limit is not None and limit < left
        self.killed = False
        try:
            if left <= 0:
                raise subprocess.TimeoutExpired(cmd, 0)
            code, out, err = call(self.ctx.runner, cmd, self.ctx.root, limit if soft else left)
        except subprocess.TimeoutExpired:
            self.killed = True
            if soft:
                self.records.append(f"$ {shown}\n(killed: its {limit / 60:g} minutes ran out; the step goes on)\n")
                return None, ""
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


HALF_WRITTEN = {
    8: "; drafts.py promote may have left data/functions/, drafts/index/ or a moved file half-written: look at "
       "`git status`, and put back by hand what is (e.g. `git checkout -- data/functions`); finish does not (it puts "
       "back only data/equivalence.csv after a killed equiv_test.py --write)",
    11: "; check.py --update may have left data/functions/ half-written: `git checkout -- data/functions` by hand "
        "puts it back (finish does not). It and equiv_test.py --prune --write also rewrite data/equivalence.csv (a "
        "demoted or pruned row): finish puts that back as it was before the step's check.py ran (the lines below say "
        "so; a `git checkout` of it would drop the rows step 8 recorded)",
}


# --- the steps --------------------------------------------------------------------------------------------------


def drafts_rows(c: Context) -> list[dict]:
    """The drafts' rows of the run's tree (drafts/index/, tools/dread/drafts_index.py); [] when there are none."""
    sys.path.insert(0, str(c.root / "tools"))
    from dread import drafts_index
    return drafts_index.read(drafts_index.directory(c.root))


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
            out.append(f"  the draft also holds another function: `git rm drafts/index/{addr}.csv` (its row only; "
                       "the file stays), then run finish again")
        else:
            out.append(f"  the draft is this function alone: once the landed file is seen to define {addr}, "
                       f"`git rm {rel} drafts/index/{addr}.csv` (the file and its row), then run finish again")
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
    c.save_queue(queue)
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
    code, text = s.run([c.py, c.tool("coord"), "land", "--tag", c.tag, "--ended", "--base", c.base], ok=None)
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
        raise Stop(f"{plural(len(missing), 'reported match', 'reported matches')} whose file is gone (MISSING): land "
                   "recorded each as "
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
    if code != 0:
        raise Stop(f"coord.py file failed (exit {code})", first_error(text))
    done = s.summary(text, r"^(\d+) drafts filed \([^)]*\); (\d+) registers-only", "coord.py file")
    failing = [x for x in failed if not x.startswith("FILING FAILED:")]   # the per-draft lines, not the count
    s.facts = {"filed": int(done.group(1)), "registers": int(done.group(2)), "filed_grade_differs": len(differs),
               "no_draft": len(lines_with(text, "NO DRAFT")), "in_src": len(in_src),
               "filing_failed": failing}
    s.notes = failing + in_src
    s.line = f"{s.facts['filed']} drafts filed, {s.facts['registers']} registers-only" + \
        (f"; {len(differs)} filed with another grade than the worker's" if differs else "") + \
        (f"; {plural(len(failing), 'draft')} did not compile when filed (FILING FAILED)" if failing else "") + \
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
    """This run's drafts' rows (drafts/index/) that promote may move: a match, or registers or order."""
    sys.path.insert(0, str(c.root / "tools"))
    import drafts
    drafts.init(c.version)
    return [r for r in drafts.read_index() if r.get("from") == c.tag
            and r.get("difference") in ("match", drafts.REGISTERS)]


# Step 8's verdict store (issue: promote timed out three times in batch C, re-judging every registers-only draft).
# tools/equiv_test.py --cache (#1246) keys a judgment by a row of data/equivalence.csv, which a draft does not have,
# so step 8 keeps its own: each verdict the --prove-only run reached on a draft, under the draft's text with the
# include/ headers it reaches and equiv_test.py's release (the files it imports, followed through their imports;
# the guard holds them at HEAD's text). A rerun takes the verdict for the same text and release instead of judging
# again: a `proved` one still has to be of the code the draft compiles to now (drafts.py promote --verdicts checks
# its digest), and a `not proved` one keeps the draft where it is, as a fresh judgment would.
PROMOTE_STORE = "promote_verdicts.jsonl"     # under build/lean: one {"key": ..., "verdict": ...} a line
PROMOTE_PENDING = "promote_pending.json"     # the keys of the drafts the equiv_test.py run in progress judges
PROMOTE_JUDGED = "promote_judged.json"       # that run's --json (and its .jsonl progress, line by line)
PROMOTE_VERDICTS = "promote_verdicts.json"   # what drafts.py promote --verdicts reads
NO_VERDICTS = "promote_none.json"            # an empty list: promote of the matching drafts judges nothing


def equiv_release(root: Path) -> str:
    """The release a verdict was reached under: a digest of tools/equiv_test.py and every tools/ file it imports,
    inside its functions too, by path and bytes (verifiers.closure)."""
    sys.path.insert(0, str(KIT))
    import verifiers
    h = hashlib.sha256()
    for rel in verifiers.closure(("tools/equiv_test.py",), root, every_import=True):
        h.update(rel.encode() + b"\0")
        h.update((root / rel).read_bytes() + b"\0")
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


def promote_verdicts(s: Step, rows: list[dict]) -> Path:
    """The verdicts of this run's registers-only drafts, for drafts.py promote --verdicts: from the store for a draft
    whose text and equiv_test.py release it holds a verdict for, from one `equiv_test.py --prove-only` run of at
    most PROVE_MINUTES for the others (past it: a note, and the drafts it did not reach stay drafts)."""
    c = s.ctx
    c.out.mkdir(parents=True, exist_ok=True)
    promote_keep(c)   # (what a stopped run of this step reached)
    release = equiv_release(c.root)
    store = promote_store(c)
    keys = {r["file"]: {"address": f"{int(r['address'], 16):#x}", "text": text_key(c.root, r["file"]),
                        "release": release} for r in rows}
    found, todo = {}, []
    for r in rows:
        k = keys[r["file"]]
        hit = store.get((k["address"], k["text"], k["release"])) if k["text"] else None
        if hit is not None:
            found[r["file"]] = hit
        else:
            todo.append(r["file"])
    s.facts["verdicts_reused"] = len(found)
    s.facts["judged"] = len(todo)
    s.records.append(f"step 8's verdict store: {len(found)} reused (same text and equiv_test.py release), "
                     f"{len(todo)} to judge\n")
    if todo:
        (c.out / PROMOTE_PENDING).write_text(json.dumps({f: keys[f] for f in todo if keys[f]["text"]}),
                                             encoding="utf-8")
        try:
            code, out = s.run([c.py, c.tool("equiv_test"), "--version", c.version, *todo, "--prove-only", "--json",
                               c.out / PROMOTE_JUDGED], ok=(0, 1), what="tools/equiv_test.py --prove-only",
                              limit=PROVE_MINUTES * 60)
            if code is None:
                s.notes.append(f"the proofs ran past their {PROVE_MINUTES} minutes: the registers-only drafts they "
                               "did not reach stay drafts (a later finish --from 8 takes up the rest)")
            else:
                s.summary(out, r"^equiv_test: \d+ proved", "tools/equiv_test.py --prove-only")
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


def promote(s: Step, rows: list[dict], verdicts: Path, what: str) -> tuple[list[tuple[int, str]], int, int]:
    """drafts.py promote --write of `rows` with the verdicts in `verdicts`: (moved, as (address, file in src/); held;
    not ready)."""
    c = s.ctx
    _, text = s.run([c.py, c.tool("drafts"), "--version", c.version, "promote", *[r["file"] for r in rows],
                     "--write", "--verdicts", verdicts], what=what)
    said = s.summary(text, r"^drafts: (\d+) moved to src/, (\d+) held", "drafts.py promote")
    moved = [(int(m.group(1), 16), m.group(2)) for m in map(MOVED.match, text.splitlines()) if m]
    if len(moved) != int(said.group(1)):
        raise Stop(f"drafts.py promote says {said.group(1)} moved but {len(moved)} `moved` lines were read: the "
                   "moved files are not known, so none is judged", lines_with(text, "moved", "drafts:"))
    asked = {int(r["address"], 16) for r in rows}
    stray = [f"0x{a:x} {rel}" for a, rel in moved if a not in asked]
    if stray:
        raise Stop("drafts.py promote moved a function that is not among this run's drafts", stray)
    return moved, int(said.group(2)), len(lines_with(text, "not yet "))


def send_back(s: Step, rel: str, address: int, why: str):
    """Put a file of this run back in drafts/ (drafts.py add --replace --remove: graded there, with `why` as its
    note) and take it out of the index, so the commit holds no text of it under src/."""
    c = s.ctx
    s.run([c.py, c.tool("drafts"), "--version", c.version, "add", rel, f"0x{address:x}", "--from", c.tag, "--note",
           " ".join(why.split())[:100], "--replace", "--remove"], what="drafts.py add --remove")
    s.git("rm", "-q", "--cached", "--ignore-unmatch", "--", rel)


def snapshot(root: Path, rels) -> dict[str, bytes | None]:
    """Each file's bytes (None: it does not exist)."""
    out = {}
    for rel in rels:
        try:
            out[rel] = (root / rel).read_bytes()
        except FileNotFoundError:
            out[rel] = None
    return out


def put_back(root: Path, saved: dict[str, bytes | None]) -> list[str]:
    """Write each file back as `saved` holds it (None: delete it); the ones that had changed."""
    changed = []
    for rel, data in saved.items():
        path = root / rel
        try:
            now = path.read_bytes()
        except FileNotFoundError:
            now = None
        if now == data:
            continue
        changed.append(rel)
        if data is None:
            path.unlink()
        else:
            path.write_bytes(data)
    return changed


def step_promote(s: Step, rows: list[dict] | None = None):
    c = s.ctx
    rows = run_drafts(c) if rows is None else rows
    if not rows:
        s.status, s.line = "skipped", "no draft of this run matches or is registers-only"
        return
    matches = [r for r in rows if r.get("difference") == "match"]
    registers = [r for r in rows if r.get("difference") != "match"]
    s.facts.update({"moved_matching": [], "proved": [], "sent_back": [], "moved_files": {}, "held": 0,
                    "not_ready": 0})
    if matches:   # first, and with no proof run: a byte match never waits on one
        none = c.out / NO_VERDICTS
        c.out.mkdir(parents=True, exist_ok=True)
        none.write_text("[]", encoding="utf-8")
        moved, held, not_yet = promote(s, matches, none, "drafts.py promote (the matching drafts)")
        s.facts["moved_matching"] = [f"0x{a:x}" for a, _ in moved]
        s.facts["moved_files"].update({rel: f"0x{a:x}" for a, rel in moved})
        s.facts["held"] += held
        s.facts["not_ready"] += not_yet
    if registers:
        given = promote_verdicts(s, registers)
        moved, held, not_yet = promote(s, registers, given, "drafts.py promote (the registers-only drafts)")
        s.facts["moved_files"].update({rel: f"0x{a:x}" for a, rel in moved})
        s.facts["held"] += held
        s.facts["not_ready"] += not_yet
        verdicts: dict[str, list[str]] = {}
        refused: set[int] = set()
        if moved:
            saved = snapshot(c.root, TABLES)   # --write rewrites the table in place: a kill may leave it cut short
            try:
                code, out = s.run([c.py, c.tool("equiv_test"), "--version", c.version, *[r for _, r in moved],
                                   "--write"], ok=(0, 1), what="tools/equiv_test.py --write",
                                  limit=WRITE_MINUTES * 60)
            except Stop as e:
                if s.killed:   # the step's own time ran out inside it
                    e.attention += [f"{rel}: put back as it was before equiv_test.py --write ran"
                                    for rel in put_back(c.root, saved)]
                raise
            if code is None:
                restored = put_back(c.root, saved)
                s.notes.append(f"equiv_test.py --write ran past its {WRITE_MINUTES} minutes" +
                               (f", stopped while writing: {' and '.join(restored)} put back as before it ran;"
                                if restored else ":") +
                               " nothing it judged counts, so the files promote moved go back to drafts/")
            else:
                s.summary(out, r"^equiv_test: \d+ proved", "tools/equiv_test.py --write")
                for m in map(VERDICT.match, out.splitlines()):
                    if m:
                        verdicts.setdefault(m.group(3), []).append(m.group(1))
                refused = {int(x, 16) for x in NOT_RECORDED.findall(out)}
        for a, rel in moved:
            found = verdicts.get(rel, [])
            if found and all(v == "proved" for v in found) and a not in refused:
                s.facts["proved"].append(f"0x{a:x}")
                continue
            why = (", ".join(found) or "no verdict") + (" (not recorded)" if a in refused else "")
            send_back(s, rel, a, f"registers or order; equiv_test.py: {why}")
            s.facts["sent_back"].append(f"0x{a:x} {rel} (equiv_test.py: {why})")
            s.facts["moved_files"].pop(rel, None)
        s.notes += [f"sent back to drafts/: {x}" for x in s.facts["sent_back"]]
    s.line = (f"{len(s.facts['moved_matching'])} matching drafts moved to src/, {len(s.facts['proved'])} proved and "
              f"moved, {len(s.facts['sent_back'])} sent back to drafts/ (no `proved` row), {s.facts['held']} held, "
              f"{s.facts['not_ready']} not ready")


def merge_base(s: Step) -> str:
    since = s.git("merge-base", s.ctx.base, "HEAD").strip().splitlines()
    if not since:
        raise Stop(f"`git merge-base {s.ctx.base} HEAD` printed nothing")
    return since[0].strip()


def run_sources(c: Context, s: Step, base: str, folder: str = "src/") -> tuple[list[str], set[str]]:
    """The run's sources: under src/ (or `folder`: include/ for the run's headers), added or changed since the merge
    base `base` (staged or not), or new, the generated ones aside; and the new ones (untracked)."""
    changed = s.git("diff", "--no-renames", "--name-only", "-z", "--diff-filter=AM", base, "--", folder)
    new = s.git("ls-files", "-z", "--others", "--exclude-standard", "--", folder)
    generated = tuple(f"src/{d}/" for d in GENERATED) + GENERATED_HEADERS
    out = []
    for p in changed.split("\0") + new.split("\0"):
        if p.startswith(folder) and not p.startswith(generated) and p not in out and (c.root / p).is_file():
            out.append(p)
    return out, {p for p in new.split("\0") if p}


def added_lines(s: Step, base: str, files: list[str], untracked: set[str]) -> dict[str, set[int] | None]:
    """For each file, the line numbers the run added or changed since `base` (`git diff -U0`); None for an untracked
    file (every line is the run's)."""
    out: dict[str, set[int] | None] = {f: None for f in files if f in untracked}
    tracked = [f for f in files if f not in untracked]
    if not tracked:
        return out
    text = s.git("-c", "core.quotePath=false", "diff", "-U0", "--no-renames", "--no-color", "--no-ext-diff", base,
                 "--", *tracked)
    cur = None
    for line in text.splitlines():
        if line.startswith("+++ "):
            path = line[4:]
            cur = path[2:] if path.startswith("b/") else None
            if cur is not None:
                out.setdefault(cur, set())
        elif cur is not None and (m := HUNK.match(line)):
            start, n = int(m.group(1)), 1 if m.group(2) is None else int(m.group(2))
            out[cur].update(range(start, start + n))
    return out


def address_of(c: Context, rel: str, queue: list[dict], state: dict) -> int | None:
    """The function a file of this run is for: its queue entry's (the last attempt's file, or a last-mile target),
    else the one step 8 moved it for."""
    for e in queue:
        last = e["attempts"][-1] if e.get("attempts") else {}
        if last.get("file") == rel or (e.get("in_src") and e.get("file") == rel):
            return int(e["addr"], 16)
    moved = (((state.get("steps") or {}).get("8") or {}).get("facts") or {}).get("moved_files") or {}
    return int(moved[rel], 16) if rel in moved else None


def step_readability(s: Step):
    c = s.ctx
    run = c.config().get("started", "")
    if c.json_file("last_mile.json", {}).get("run") != run:   # never a last-mile restore once step 9 has started
        (c.out / "last_mile.json").write_text(json.dumps({"run": run, "why": "step 9 had started"}),
                                              encoding="utf-8")
    base = merge_base(s)
    files, untracked = run_sources(c, s, base)
    s.records.append("the run's sources: " + (" ".join(files) or "none") + "\n")
    s.facts = {"files": len(files), "sent_back": [], "forms": [], "forms_elsewhere": 0}
    if not files:
        s.status, s.line = "skipped", "no source of this run under src/"
        return
    fm = c.tool("fakematch")
    code, unset = s.run([c.py, fm, "--unset", "--strict", *files], ok=(0, 1), what="fakematch.py --unset --strict")
    said = s.summary(unset, UNSET_SUMMARY, "fakematch.py --unset --strict")
    reads = [x for x in unset.splitlines() if HIT.match(x) and "(unset in the original)" not in x]
    uncompiled = lines_with(unset, "UNSET-NOT-COMPILED")
    if code == 1 and not reads and not uncompiled:
        raise Stop("fakematch.py --unset --strict failed (exit 1) with no unmarked read or uncompiled file listed",
                   first_error(unset))
    unmarked = int(said.group(1)) - int(said.group(2) or 0)
    if unmarked > len(reads):   # a read whose line was not read would stay in src/ unseen: nothing is sent back
        raise Stop(f"fakematch.py --unset --strict counts {plural(unmarked, 'unmarked read')} but finish read "
                   f"{len(reads)} `path:line` {'line' if len(reads) == 1 else 'lines'} of them: the others were not "
                   "read, so no file is sent back; send each file with an unmarked read back by hand (drafts.py "
                   "add ... --remove) or fix it", [x for x in unset.splitlines() if x.strip()][:SHOWN])
    by_file: dict[str, list[str]] = {}
    for x in reads:
        by_file.setdefault(HIT.match(x).group(1), []).append(x)
    queue = c.queue()
    cannot = list(uncompiled)
    for rel, hits in by_file.items():
        address = address_of(c, rel, queue, s.state)
        at_base = s.run(["git", "cat-file", "-e", f"{base}:{rel}"], ok=None)[0] == 0
        if address is None or at_base:
            cannot += [f"{x}  ({'the merge base has this file' if at_base else 'no function of this run names it'})"
                       for x in hits]
            continue
        send_back(s, rel, address, "unset read: " + hits[0].split("  ", 1)[-1])
        s.facts["sent_back"].append(f"0x{address:x} {rel} ({plural(len(hits), 'unset read')})")
        for e in queue:
            last = e["attempts"][-1] if e.get("attempts") else {}
            if int(e["addr"], 16) == address and last.get("file") == rel and e.get("status") == "matched":
                e["status"], e["held"] = "held", f"sent back to drafts/: {plural(len(hits), 'unset read')}"
    if s.facts["sent_back"]:
        c.save_queue(queue)
        files = [f for f in files if (c.root / f).is_file()]
    s.notes = [f"sent back to drafts/: {x}" for x in s.facts["sent_back"]]
    if cannot:   # a CI gate (build.yml) on a file finish cannot send back by itself
        raise Stop(f"{plural(len(cannot), 'unset read')} (or uncompiled file) in the run's sources that finish cannot "
                   "send back to drafts/ by itself: give the callee the parameters it has, set the variable, or send "
                   "the file back (drafts.py add ... --remove); CI fails these", cannot)
    if not files:
        s.line = f"{len(s.facts['sent_back'])} sent back to drafts/ (unset read); no source of this run left in src/"
        return
    # The run's headers under include/ are listed too: a steering form a function needs may sit in its class's layout
    # or a helper there, which the scan of the function's own file does not follow (its users need the cleanup mark).
    headers, new_headers = run_sources(c, s, base, "include/")
    if headers:
        s.records.append("the run's headers: " + " ".join(headers) + "\n")
    code, listed = s.run([c.py, fm, "--list", *files, *headers], ok=None, what="fakematch.py --list")
    hits = [x for x in listed.splitlines() if FORM.match(x)]
    if code != 0:   # a report: its failure is a note, never a stop
        s.notes.append(f"fakematch.py --list failed (exit {code}): the forms were not listed")
    else:
        added = added_lines(s, base, files + headers, untracked | new_headers)
        for x in hits:
            m = FORM.match(x)
            lines = added.get(m.group(1), set())
            if lines is None or int(m.group(2)) in lines:
                s.facts["forms"].append(x.strip())
            else:
                s.facts["forms_elsewhere"] += 1
    s.line = f"{len(files)} sources: {len(s.facts['sent_back'])} sent back to drafts/ (unset read); " \
             f"{plural(len(s.facts['forms']), 'form')} on lines the run added (in the body)"


def tree_changes(c: Context, a: str, b: str) -> list[str]:
    """The paths that differ between two trees (`git diff-tree -z`); one line saying so when git cannot list them."""
    if a == b:
        return []
    code, out, _ = call(c.runner, ["git", "diff-tree", "-r", "-z", "--name-only", "--no-renames", a, b], c.root, 600)
    if code != 0:
        return [f"(the paths are not known: `git diff-tree {a} {b}` failed, exit {code})"]
    return [p for p in out.split("\0") if p.strip()]


def step_declarations(s: Step):
    """decl_plan.py and hub_migrate.py move the run's copied declarations into unit headers. What hub_migrate.py does
    not do (HUB_LEFT: a file it leaves, an edit it undid, a symbol it skipped, a file that did not compile before,
    a plan it aborted; it puts back every edit it cannot verify) is a report, noted and listed in the body, never a
    stop: the owner's decision 5 (2026-12-15, "split") made the one-declaration rule a report, and step 11's
    decl_check.py --conflicts keeps the gate on conflicting declarations (a copy with other types fails there). It
    stops where its evidence cannot be read (a crash, no summary line, a failure that names nothing it did not do)
    and on any file that changed while the step ran other than those hub_migrate.py reports writing (the trees
    `git add -A` would commit before and after; a submodule's uncommitted edit is not seen)."""
    c = s.ctx
    before = commit_tree(c)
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
        found = [f"{p.name}: {x}" for x in lines_with(out, *HUB_LEFT)]
        if code != 0 and not found:
            raise Stop(f"tools/hub_migrate.py failed on {p.name} (exit {code}) and named nothing it left",
                       first_error(out))
        left += found
    s.facts = {"planned": int(plan.group(1)), "left": len(left), "chunks": len(chunks), "report": left}
    changed = [p for p in tree_changes(c, before, commit_tree(c)) if p not in written]
    if changed:   # any other changed file stops
        raise Stop("the tree changed while step 10 ran, in files hub_migrate.py does not report writing (an edit or "
                   "another command beside finish): look at them, then run finish again", changed)
    s.notes = [f"left where it is (a report, decision 5): {x}" for x in left]
    planned = f"{s.facts['planned']} copied symbols planned ({plural(len(chunks), 'chunk')})"
    s.line = (f"{planned}; {plural(len(left), 'line')} of what hub_migrate did not move (in the body; a report)"
              if left else f"{planned} and moved into unit headers" if chunks else "nothing copied to move")


def check_problems(code: int, text: str) -> list[str]:
    """check.py's lines that fail step 11: REGRESSION, DUPLICATE, EQUIV (a `pass` row, or an older digest format)
    and a RELOC line in a hand-written source; its exit status, and a missing summary line, otherwise. REFS lines and
    the EQUIV- warnings do not (check.py's docstring, since 2026-12-15)."""
    bad = []
    for x in text.splitlines():
        y = x.strip()
        if "REGRESSION" in y or y.startswith(("DUPLICATE ", "EQUIV ")):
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


def summary_gate(pattern: str, fails: str | None = None):
    """A gate judged by its exit status and a summary line: exit 0 with the line passes."""
    def judge(code: int, text: str) -> list[str]:
        if code != 0:
            return [f"exit {code}"] + (lines_with(text, fails)[:6] if fails else []) + first_error(text, 4)
        if not re.search(pattern, text, re.M):
            return [f"no summary line (/{pattern}/): the output was not read"]
        return []
    return judge


def commit_tree(c: Context) -> str:
    """The id of the tree `git add -A` would commit (the tree step 12's commit holds, untracked files included),
    built in a copy of the real index under build/lean/finish/: the real index is only read."""
    folder = c.out / "finish"
    folder.mkdir(parents=True, exist_ok=True)
    index = folder / "commit.index"
    real = Path(c.git("rev-parse", "--git-path", "index").strip() or ".git/index")
    real = real if real.is_absolute() else c.root / real
    if real.is_file():
        # The copy keeps the real index's time. git trusts an entry whose stat matches the file unless the entry is
        # not older than the index file (its racy check), and Git for Windows compares times to the second: a copy
        # dated now made git trust an entry written in the same second as a same-size edit, so the tree held the
        # old blob until the second had passed.
        times = real.stat()
        shutil.copyfile(real, index)
        os.utime(index, ns=(times.st_atime_ns, times.st_mtime_ns))
    elif index.exists():
        index.unlink()
    env = {**os.environ, "GIT_INDEX_FILE": str(index)}
    c.git("add", "-A", env=env)
    return c.git("write-tree", env=env).strip()


def gates(c: Context, tree: str) -> list[tuple[str, list, object]]:
    """Step 11's gates after check.py (2026-12-15 audit, A77-A86: step 11 ran 19 gates, 23 to 27 minutes, most of
    them repeating CI). The two that keep a byte match honest beside it: lost_matches.py, no function that matched
    on the base matches no longer; policy_check.py --tree, what step 12's commit would hold (no game data, no
    excerpt, no home path). And the two declaration and layout gates the owner's decision 5 (2026-12-15, "split")
    keeps, as CI's policy job runs them: decl_check.py --conflicts, no symbol newly declared or defined with other
    types than elsewhere (an identical copy, such as one step 10 left where it is, is reported, never failed), and
    struct_check.py, no type name with a second, different definition."""
    py, b = c.py, c.base
    return [
        ("lost_matches", [py, c.tool("lost_matches"), "--base", b], summary_gate(r"^no matched function lost")),
        ("policy_check --tree", [py, c.tool("policy_check"), "--tree", tree, "--against", b],
         summary_gate(r"^policy: \d+ files of tree \S+ changed since \S+ checked, 0 problems", "policy:")),
        ("decl_check --conflicts", [py, c.tool("decl_check"), "--conflicts", "--base", b],
         summary_gate(r"^PASS decl_check", "CONFLICT")),
        ("struct_check", [py, c.tool("struct_check"), "--base", b], summary_gate(r"^PASS struct_check", "WORSE")),
    ]


def first_fields(lines: list[str]) -> list[str]:
    """The field after each line's kind (an address), once each, in the order of the lines."""
    out: list[str] = []
    for x in lines:
        f = x.split()
        if len(f) > 1 and f[1] not in out:
            out.append(f[1])
    return out


def few(items: list[str], n: int = 5) -> str:
    """The first n items, and how many more there are."""
    return ", ".join(items[:n]) + (f" and {len(items) - n} more" if len(items) > n else "")


def warnings_of(text: str) -> dict[str, list[str]]:
    """check.py's warnings that step 11 carries into its line and the body (they no longer fail it, since
    2026-12-15): `demoted` and `stale`, the addresses of the EQUIV-DEMOTE and EQUIV-STALE lines; `refs`, the REFS
    lines, each cut to 200 characters (a function may have several); `lines`, all of them as printed."""
    demote, stale, refs = (lines_with(text, k) for k in ("EQUIV-DEMOTE ", "EQUIV-STALE ", "REFS "))
    return {"demoted": first_fields(demote), "stale": first_fields(stale), "refs": [x[:200] for x in refs],
            "lines": demote + refs + stale}


def step_gates(s: Step):
    c = s.ctx
    problems: list[tuple[str, list[str]]] = []

    def gate(name: str, cmd: list, judge) -> str:
        code, text = s.run(cmd, ok=None)
        found = judge(code, text)
        if found:
            problems.append((name, found))
        return text

    check = [c.py, c.tool("check"), "--version", c.version, "--update", "--wait", str(CHECK_WAIT)]
    saved = snapshot(c.root, TABLES)   # check.py --update (a demotion) and --prune rewrite it in place
    try:
        text = gate("check", check, check_problems)
        prune = lines_with(text, "EQUIV-PRUNE")
        if prune and not problems:   # data/equivalence.csv only, which no status reads: check.py is not run again
            gate("equiv_test --prune", [c.py, c.tool("equiv_test"), "--version", c.version, "--prune", "--write"],
                 summary_gate(r"^equiv_test --prune: "))
    except Stop as e:
        if s.killed:   # the step's own time ran out inside one of them: a kill may leave the table cut short
            e.attention += [f"{rel}: put back as it was before the step's check.py ran"
                            for rel in put_back(c.root, saved)]
        raise
    warned = warnings_of(text)
    listed = gates(c, commit_tree(c))
    for name, cmd, judge in listed:
        gate(name, cmd, judge)
    failed = [n for n, _ in problems]
    s.facts = {"pruned": len(prune), "failed": failed, "gates": 1 + len(listed), "demoted": warned["demoted"],
               "refs": warned["refs"], "equiv_stale": warned["stale"]}
    s.notes = warned["lines"]   # under the step's line when it passes; the log has them either way
    if problems:
        firsts = [f"{n}: {found[0]}" for n, found in problems]
        rest = [f"{n}: {x}" for n, found in problems for x in found[1:]]
        raise Stop(f"{plural(len(failed), 'gate')} failed: {', '.join(failed)}", firsts + rest)
    refs = first_fields(warned["refs"])
    s.line = f"check.py, {', '.join(n for n, _, _ in listed)} pass (CI runs the rest)" + \
        (f"; {len(prune)} equivalence rows pruned" if prune else "") + \
        (f"; DEMOTED {plural(len(warned['demoted']), 'verdict row')} to `stale` ({few(warned['demoted'])}): their "
         "functions no longer count as done; commit data/equivalence.csv" if warned["demoted"] else "") + \
        (f"; REFERENCES TO CHECK in {plural(len(refs), 'function')} ({few(refs)})" if refs else "") + \
        (f"; {plural(len(warned['stale']), 'EQUIV-STALE line')}" if warned["stale"] else "")


RUNNERS = {5: step_land, 6: step_file, 7: step_permute, 8: step_promote, 9: step_readability, 10: step_declarations,
           11: step_gates}


# --- the state, lock, guard and logs -----------------------------------------------------------------------------


def load_state(c: Context) -> dict:
    path = c.out / "finish.json"
    try:
        state = json.loads(path.read_text(encoding="utf-8"))
    except FileNotFoundError:
        state = {}
    except (OSError, ValueError) as e:
        raise Stop(f"build/lean/finish.json cannot be read ({e}): delete it to start over at step 5")
    if not isinstance(state, dict) or state.get("tag") != c.tag or not isinstance(state.get("passed"), list) \
            or not isinstance(state.get("steps"), dict):
        state = {"tag": c.tag, "steps": {}, "passed": [], "accepted": {}}   # another run's record, or the first
    if not isinstance(state.get("accepted"), dict):
        state["accepted"] = {}   # what an older finish's --accept recorded (the body still lists it)
    for old in ("fingerprint", "context"):   # an older finish's record of the tree: not read any more
        state.pop(old, None)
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
    """No merge, rebase, cherry-pick or revert in progress, and the files finish runs or relies on as HEAD has
    them: an edit in the worktree would run untested code unattended."""
    said = c.git("rev-parse", *[a for n in IN_PROGRESS for a in ("--git-path", n)]).splitlines()
    if len(said) != len(IN_PROGRESS):
        raise Stop(f"`git rev-parse --git-path` printed {len(said)} lines for {len(IN_PROGRESS)} paths")
    busy = [n for n, p in zip(IN_PROGRESS, said) if p.strip() and (c.root / p.strip()).exists()]
    if busy:
        raise Stop(f"a merge, rebase, cherry-pick or revert is in progress ({', '.join(busy)}): finish it or abort it "
                   "before running finish")
    entries = [x for x in c.git("status", "--porcelain", "-z", "--no-renames", "--untracked-files=all").split("\0")
               if x.strip()]
    changed = [x for x in entries if x[3:].startswith(GUARDED)]
    if changed:
        raise Stop("files under tools/ differ from HEAD's committed text (finish runs them and what they import): "
                   "commit the change (a kit or tool fix is its own pull request), or restore or remove it, before "
                   "running finish", changed)
    unmerged = sorted(x[3:] for x in entries if x[:2] in ("DD", "AU", "UD", "UA", "DU", "AA", "UU"))
    if unmerged:
        raise Stop(f"{plural(len(unmerged), 'unmerged path')}: a merge, rebase, cherry-pick or revert is in progress; "
                   "finish it or abort it before running finish", unmerged)
    # A committed edit is the branch's own: land and finish grade with the tools the base has (after a merge of main,
    # main's tool changes are inside the merge base, so a run may still merge main and use them: the audit's A58).
    since = c.git("merge-base", c.base, "HEAD").strip().splitlines()
    if not since:
        raise Stop(f"`git merge-base {c.base} HEAD` printed nothing: whether a commit of this branch changed tools/ is "
                   "not known")
    committed = [p for p in c.git("diff", "--name-only", "-z", "--no-renames", since[0].strip(), "HEAD", "--",
                                  *GUARDED).split("\0") if p.strip()]
    if committed:
        raise Stop(f"commits of this branch changed files under tools/ since its merge base with {c.base} (finish runs "
                   "them and what they import, and land grades with them): a kit or tool fix is its own pull request; "
                   "once it is on main, merge main into this branch", committed)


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


def plan_start(c: Context, state: dict, start: int | None) -> int:
    """Where this invocation starts; a Stop when --from asks for what the record does not allow."""
    if start is None:
        return next_step(state)
    if start not in STEPS and start != 12:
        raise Stop(f"--from {start}: no such step (5 to 11; 12 writes the body only)")
    skipped = [n for n in STEPS if n < start and n not in state["passed"]]
    if skipped:
        raise Stop(f"--from {start} would skip step {skipped[0]}, which has not passed in this run's record "
                   f"(passed: {', '.join(map(str, state['passed'])) or 'none'}): run `coord.py finish --tag {c.tag}` "
                   f"(it starts at step {next_step(state)})")
    drop_from(state, start)
    return start


def finish(c: Context, start: int | None = None, stats_of=None, say=print, workers_back: bool = False) -> int:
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
            return _finish(c, start, stats_of, say, workers_back)
        finally:
            held.release()
    except Stop as e:
        say(f"coord.py finish: {e.line}")
        show_lines(say, e.attention, "the output above")
        return 1


def _finish(c, start, stats_of, say, workers_back) -> int:
    state = load_state(c)
    first = plan_start(c, state, start)
    todo = [n for n in STEPS if n >= first]
    if (5 in todo or 6 in todo) and not workers_back:
        save_state(c, state)
        raise Stop("steps 5 and 6 pass --ended to coord.py land and file, which closes every job still open: give "
                   "--all-workers-back once every worker you started has returned (COORDINATOR.md, step 4)")
    if not todo:
        save_state(c, state)
        body = write_body(c, state, stats_of)
        say(f"coord.py finish --tag {c.tag}: steps 5 to 11 passed; nothing run (--from N runs a step again). Pull "
            f"request body written again: {c.rel(body)}")
        return 0
    say(f"coord.py finish --tag {c.tag}: steps {first} to 11; full output in {c.rel(c.out / 'finish')}/")
    for n in todo:
        s = Step(c, n, state)
        try:
            RUNNERS[n](s)
        except Stop as e:
            s.status, s.line, s.attention = "stop", e.line, e.attention
        except Exception as e:   # a bug or an unreadable file: fail closed, with the traceback in the log
            s.status, s.line = "stop", f"finish.py failed in step {n}: {type(e).__name__}: {e}"
            s.records.append(traceback.format_exc())
        path = c.rel(write_log(c, s))
        state["steps"][str(n)] = {"status": s.status, "line": s.line, "facts": s.facts, "log": path}
        say(f"  {n:>2} {NAMES[n]:<13} {s.status}: {s.line}")
        if s.status == "stop":
            state["stopped"] = {"step": n}
            save_state(c, state)
            say(f"       log: {path}")
            show_lines(say, s.attention, path)
            say(f"STOPPED at step {n} ({NAMES[n]}). Fix it and run `coord.py finish --tag {c.tag}` again (it starts "
                f"at step {n}). COORDINATOR.md, step {n}, says what to do.")
            return 2
        show_lines(say, s.notes, path)
        state["passed"] = sorted(set(state["passed"]) | {n})
        state["accepted"].pop(str(n), None)   # passed on its own this time
        state.pop("stopped", None)
        save_state(c, state)
    body = write_body(c, state, stats_of)
    say(f"steps 5 to 11 done. Pull request body: {c.rel(body)} (final as written), then step 12.")
    return 0


# --- the pull request body ------------------------------------------------------------------------------------------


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


def cap_bound(queue: list[dict]) -> int:
    """The matches that came on their job's last allowed attempt (try.py's count: `matched_on` equal to the job's
    `budget`): where the cap, not the function, may have ended the job."""
    return sum(1 for e in queue for a in e.get("attempts") or [] if a.get("outcome") == "match"
               and a.get("matched_on") and a.get("budget") and int(a["matched_on"]) >= int(a["budget"]))


def recommendation(cfg: dict, stats: dict, bound: int = 0) -> str:
    """One recommendation for the next batch's attempt budget, from the attempt each match came on. A match on the
    cap's own attempt says the cap may have bound (2026-12-15 audit, A90: "keep the budget" repeated the cap
    whenever it bound)."""
    on = {int(k): v for k, v in (stats.get("matched_on_attempt") or {}).items()}
    budget = cfg.get("budget")
    if not on:
        return "nothing matched on a counted attempt, so this run says nothing about the budget"
    last = max(on)
    if bound or (budget and last >= int(budget)):
        n = bound or on.get(last, 0)
        return (f"{plural(n, 'match', 'matches')} came on the cap's own attempt: the cap bound, raise it once to measure"
                + (f" (`prepare.py --budget {int(budget) + 1}`)" if budget else ""))
    if budget and last < int(budget):
        return f"every match came by attempt {last} of {budget}: try `prepare.py --budget {last}`"
    return f"matches came by attempt {last}, under each job's cap: keep the budget"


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


def require_passed(c: Context, state: dict):
    """The body is written only from steps 5 to 11 passed in the record."""
    missing = [n for n in STEPS if n not in state.get("passed", [])]
    if missing:
        raise Stop(f"steps 5 to 11 have not all passed (step {missing[0]} has not): run `coord.py finish --tag "
                   f"{c.tag}` first")


def write_body(c: Context, state: dict | None = None, stats_of=None) -> Path:
    """build/lean/pr_body.md: the pull request's description, final as written (2026-12-15 audit, A86: no lines
    left to fill, no checklist, no cost line)."""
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
        w.append("- Matched (byte-identical, in `src/`): " + ", ".join(f"0x{e['addr']}" for e in matched) + ".")
    p, pr = fact(7), fact(8)
    if pr.get("moved_matching"):
        w.append("- Drafts that match, moved into `src/`: " + ", ".join(pr["moved_matching"]) + ".")
    if pr.get("proved"):
        w.append("- Proved (registers or order; `tools/equiv_test.py` recorded `proved`), moved into `src/` as "
                 "`NON_MATCHING(minor)`: " + ", ".join(pr["proved"]) + ".")
    if p:
        w.append(f"- Permuter: tried {p.get('tried', 0)}, matched {p.get('matched', 0)}, closer {p.get('closer', 0)}.")
    back = [*(pr.get("sent_back") or []), *(fact(9).get("sent_back") or [])]
    if back:
        w.append("- Sent back to `drafts/`: " + "; ".join(back) + ".")
    if stats.get("held"):
        w.append("- Held: " + "; ".join(f"{a} ({why})" for a, why in stats["held"].items()) + ".")
    f6 = fact(6)
    if f6:
        w.append(f"- Did not match: {f6.get('filed', 0)} drafts filed in `drafts/` with graded rows (`from` = "
                 f"`{c.tag}`)" + (f"; {f6['filed_grade_differs']} filed with another grade than the worker reported"
                                  if f6.get("filed_grade_differs") else "") +
                 (f"; {plural(len(f6['filing_failed']), 'draft')} did not compile when filed"
                  if f6.get("filing_failed") else "") + ".")
    if pr.get("held") or pr.get("not_ready"):
        w.append(f"- Promote held {pr.get('held', 0)} and found {pr.get('not_ready', 0)} not ready (the reasons are in "
                 "their rows, `drafts/index/<address>.csv`).")
    if stats:
        w.append(f"- Attempts: matches by the attempt they came on {json.dumps(stats.get('matched_on_attempt', {}))}; "
                 f"{stats.get('graded_attempts', 0)} graded attempts; reference matches "
                 f"{json.dumps(stats.get('references', {}))}." +
                 (f" Filed as match but not landed: {', '.join(stats['filed_as_match_not_landed'])}."
                  if stats.get("filed_as_match_not_landed") else ""))
    forms = fact(9).get("forms") or []
    if forms:
        w.append(f"- Forms `fakematch.py --list` lists on lines this run added, in its sources and its headers under "
                 f"`include/` ({len(forms)}). A byte match with one lands as O, counted outside the clean headline "
                 "until the form goes. The function that needs one is to carry `// CLEANUP(steering): <the form>: "
                 "<what it reproduces>` above its definition, which nothing here checks; for a form in a header "
                 "the mark is what counts its users outside the headline, since the scan does not follow a header "
                 "under `include/` to them (`fakematch.py --cleanup` on these files, or `--cleanup --base` once "
                 "they are committed, lists the forms, and the functions marked or not):")
        w += [f"  - `{x}`" for x in forms]
    left = fact(10).get("report") or []
    if left:
        w.append(f"- Declarations left where they are ({len(left)}; what `tools/hub_migrate.py` did not move, a report "
                 "under the owner's decision 5, for a later cleanup batch):")
        w += [f"  - `{x.strip()}`" for x in left]
    # What an older finish's --accept recorded (a run begun before 2026-12-15).
    for n, findings in sorted((state.get("accepted") or {}).items(), key=lambda kv: int(kv[0])):
        w.append(f"- Step {n} ({NAMES[int(n)]}): {plural(len(findings), 'finding')} left as they are:")
        w += [f"  - `{x.strip()}`" for x in findings]
    g = fact(11)
    if g.get("equiv_stale"):
        w.append("- `EQUIV-STALE` (check.py, a warning: a verdict row of another status or older rules, or a "
                 "functional mark without its verdict; no figure counts it as done by that row): "
                 + ", ".join(g["equiv_stale"]) + ".")
    notes = kit_notes(queue)
    w.append("- Kit notes: " + ("; ".join(notes) if notes else "no worker ended without its result file") + ".")
    w.append(f"- Next batch: {recommendation(cfg, stats, cap_bound(queue))}.")
    if g.get("demoted"):
        w += ["", "### Demoted", "",
              "`check.py --update` wrote these rows of `data/equivalence.csv` `stale`, committed with this run: "
              + ", ".join(g["demoted"]) + ". Their code changed since it was judged, so no figure counts the "
              f"function as done until `tools/equiv_test.py --version {c.version} --write <file>` judges it again."]
    if g.get("refs"):
        refs = g["refs"]
        w += ["", "### References to check", "",
              f"`check.py`'s `REFS` lines ({plural(len(first_fields(refs)), 'function')}; a warning since 2026-12-15): "
              "a call or a global the original does not have (or a global named after a GOT slot) in a "
              "registers-only function, or in a `NON_MATCHING(minor)` one whose note does not name it. "
              "`tools/ref_check.py --version "
              f"{c.version} <file>` shows each function's whole comparison.", ""]
        w += [f"- `{x.replace('`', chr(39))}`" for x in refs[:BODY_REFS]]
        if len(refs) > BODY_REFS:
            w.append(f"- ... {len(refs) - BODY_REFS} more in step 11's log (`build/lean/finish/11_gates.log`).")
    o0, p0 = o_count(function_rows(c, c.base))
    o1, p1 = o_count(function_rows(c, None))
    w += ["", "## Progress", "",
          f"- Matching (O), from `data/functions/`: {o0:,} functions, {p0:.4f}% of code on `{c.base}` -> "
          f"{o1:,}, {p1:.4f}% on this branch.", ""]
    path = c.out / "pr_body.md"
    c.out.mkdir(parents=True, exist_ok=True)
    path.write_text("\n".join(w), encoding="utf-8", newline="\n")
    return path


def main(argv: list[str], stats_of=None) -> int:
    """argv: ['finish' | 'body', ...] as coord.py received it; stats_of: coord.py's stats_data."""
    cmd = argv[0]
    if "--tag" not in argv:
        sys.exit(f"coord.py {cmd} --tag <run name>")
    opt = lambda name, default=None: argv[argv.index(name) + 1] if name in argv else default   # noqa: E731
    c = Context(ROOT, opt("--tag"), opt("--base", "origin/main"))
    if cmd == "body":
        try:
            print(c.rel(write_body(c, None, stats_of)))
        except Stop as e:
            print(f"coord.py body: {e.line}")
            return 1
        return 0
    if any(x == "--accept" or x.startswith("--accept=") for x in argv):
        sys.exit("coord.py finish: there is no --accept (it went on 2026-12-15): what hub_migrate.py leaves at step 10 "
                 "is a report in the body now (the owner's decision 5), and no other stop can be accepted. Fix what "
                 "the stop names and run finish again, or --from N")
    try:
        start = int(opt("--from")) if "--from" in argv else None
    except (TypeError, ValueError):
        sys.exit("coord.py finish: --from takes a step number")
    return finish(c, start, stats_of, workers_back="--all-workers-back" in argv)


if __name__ == "__main__":
    sys.exit("run it as coord.py finish --tag <run> --all-workers-back (or coord.py body --tag <run>)")
