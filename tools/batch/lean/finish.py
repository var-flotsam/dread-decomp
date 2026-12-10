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
                          --accept N (steps 9 and 10 only): the lines step N stopped on were judged fine as they
                          are; recorded as accepted (the body says so) when the tree is as it was at the stop, then
                          the run goes on at N+1.
                          When step 11 passes it writes build/lean/pr_body.md (below). --base: the branch the run
                          goes into (origin/main)
  coord.py body --tag T [--base REF]
                          writes build/lean/pr_body.md again: the pull request's description with the template's
                          headings, its figures from usage.py and coord.py stats (step 13), and what finish
                          recorded of steps 5 to 11. Only when steps 5 to 11 passed on the tree as it is now. The
                          lines marked TO FILL are the coordinator's

Why: the coordinator's own session was about a quarter of a batch's cost, most of it spent reading the output of
steps 5 to 13 (issue #1185). A step that needs nothing from the coordinator now costs it one line.

finish is an unattended runner of gates, so it fails closed: an exit status a tool does not give on success, a
summary line it does not find, a git command that fails, output it cannot read, or a step that runs past its time
(60 minutes; the gates 150) stops the run with the step's log and the first error lines. A step's pass is never
taken on stale evidence: each completed step records a fingerprint of the tree (HEAD, and a hash of `git status
--porcelain`, `git diff`, `git diff --cached` and the untracked files). When the tree differs from the one the last
completed step left, the run goes again from step 11, or from step 9 when sources under src/ or include/ changed.
After a full pass on an unchanged tree, a run writes the body again and runs nothing.

What stops a step:
  5 land          `coord.py land` fails (declaration problems, a changed verifier file), prints `MISSING <file>` (a
                  reported match whose file is gone), or a draft was not retired. NOT A MATCH NOW lines are listed
                  (step 6 files them)
  6 file          a draft did not compile when filed (FILING FAILED) or a worker's file was refused (REFUSED). IN SRC
                  lines are listed (the last mile restored those files at step 5)
  7 permute       tools/permute.py or drafts.py grade fails
  8 promote       drafts.py promote or tools/equiv_test.py fails, the moved lines do not add up to promote's own
                  count, or a moved file that does not match has no `proved` verdict (it goes back with
                  `drafts.py add --remove`, by hand). A draft promote holds is reported, not stopped on
  9 readability   tools/fakematch.py lists a form, or `--unset --strict` a read of a variable that is not set, in the
                  run's sources
  10 declarations tools/hub_migrate.py leaves a file (LEFT, UNDONE, SKIP, BROKEN, ABORT) or a plan step fails
  11 gates        any gate fails; every gate runs, so one stop lists them all. EQUIV-PRUNE lines from check.py are
                  handled (equiv_test.py --prune --write, then check.py again). tools/port_sweep.py fails it only
                  when it does not run to its summary
The run's sources (step 9) are those under src/ added or changed since the merge base with --base, staged,
unstaged or untracked: a run commits nothing until step 12, and `fakematch.py --base` reads commits only.

The last mile (prepare.py --from-src): after land, step 5 puts the committed text back in this run's target files
that did not match (`git checkout -- <those files>`), only on its first pass, never once step 9 or 10 has run, and
it stops instead when any other tracked file under src/ has an unstaged change.

One finish at a time per build/lean (build/lean/finish.lock), and finish refuses to run while finish.py or
coord.py differ from HEAD's committed text.

Standard library only. Not a verifier file: it grades nothing itself and runs `coord.py land` as a command.
"""
from __future__ import annotations

import hashlib
import json
import os
import re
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
ACCEPTABLE = (9, 10)   # steps whose stop may be a judgement (a form that stays, a file left as it is)
MINUTES = {11: 150}    # a step's time; the others DEFAULT_MINUTES
DEFAULT_MINUTES = 60
CHECK_WAIT = 60        # check.py --wait: minutes to wait for another worktree's run of the shared build/check
SHOWN = 10             # attention lines printed at a stop
GUARDED = ("tools/batch/lean/finish.py", "tools/batch/lean/coord.py")
GENERATED = ("reflection", "reflection_types", "reflection_statics", "clones", "tables", "lifted")  # progress.py
HIT = re.compile(r"^src/\S+:\d+\s{2}\S")   # fakematch's `path:line  ...` lines (--list, --unset)
MOVED = re.compile(r"^moved\s+(0x[0-9a-fA-F]+)\s+(\S+)")
VERDICTS = ("proved", "tested", "behaves", "fail", "inconclusive", "not registers", "contradiction", "not proved")
VERDICT = re.compile(r"^(" + "|".join(VERDICTS) + r")\s+(?:(0x[0-9a-fA-F]+)\s+)?(\S+)")
ERROR = re.compile(r"Traceback \(most recent call last\)|\berror\b|\bfailed\b|\bFAIL|REGRESSION|DUPLICATE|MISSING|"
                   r"REFUSED|\bLEFT\b|UNDONE|BROKEN|ABORT|not retired|declaration problems|refus|verifier|"
                   r"\[stderr\]|cannot|does not compile", re.I)


class Stop(Exception):
    """A step stops the run: its line and the lines to look at."""

    def __init__(self, line: str, attention: list[str] | None = None):
        super().__init__(line)
        self.line, self.attention = line, [a.rstrip() for a in attention or [] if a.strip()]


def kill_tree(p: subprocess.Popen):
    if os.name == "nt":
        subprocess.run(["taskkill", "/T", "/F", "/PID", str(p.pid)], capture_output=True)
    else:
        import signal
        try:
            os.killpg(p.pid, signal.SIGKILL)
        except OSError:
            p.kill()
    p.wait()


def run(cmd: list[str], root: Path, timeout: float | None = None) -> tuple[int, str]:
    """One command in the worktree: its exit status and its output (stdout, then stderr). Output goes through
    files, not pipes, so a timeout that kills the command's process tree cannot hang on a pipe a grandchild holds;
    a timeout raises subprocess.TimeoutExpired."""
    with tempfile.TemporaryFile() as out, tempfile.TemporaryFile() as err:
        p = subprocess.Popen(cmd, cwd=root, stdout=out, stderr=err, stdin=subprocess.DEVNULL,
                             **({} if os.name == "nt" else {"start_new_session": True}))
        try:
            code = p.wait(timeout=timeout)
        except subprocess.TimeoutExpired:
            kill_tree(p)
            raise
        out.seek(0)
        err.seek(0)
        o, e = (x.read().decode("utf-8", errors="replace").replace("\r\n", "\n") for x in (out, err))
    return code, o + (("\n[stderr]\n" + e) if e.strip() else "")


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


class Context:
    def __init__(self, root: Path, tag: str, base: str = "origin/main", runner=run, py: str | None = None,
                 version: str = VERSION):
        self.root, self.tag, self.base, self.runner = root, tag, base, runner
        self.py = py or sys.executable
        self.version = version
        self.out = root / "build" / "lean"
        self.coord = KIT / "coord.py"

    def tool(self, name: str) -> Path:
        return self.root / "tools" / name

    def rel(self, p: Path) -> str:
        return p.relative_to(self.root).as_posix()

    def queue(self) -> list[dict]:
        path = self.out / "queue.json"
        if not path.exists():
            return []
        try:
            return json.loads(path.read_text(encoding="utf-8"))
        except ValueError as e:
            raise Stop(f"build/lean/queue.json cannot be read: {e}")

    def git(self, *args: str, timeout: float = 600) -> str:
        """A git command outside a step (the fingerprint, the guard, the body's figures): its output, or a Stop."""
        code, text = self.runner(["git", *args], self.root, timeout=timeout)
        if code != 0:
            raise Stop(f"`git {' '.join(args)}` failed (exit {code})", first_error(text))
        return text


class Step:
    """One step's context: what it ran (for its log), what it found, and whether it stops the run."""

    def __init__(self, ctx: Context, number: int):
        self.ctx, self.number = ctx, number
        self.records: list[str] = []
        self.status = "done"
        self.line = ""
        self.attention: list[str] = []
        self.notes: list[str] = []   # lines shown under a step that did not stop (NOT A MATCH NOW, IN SRC)
        self.facts: dict = {}
        self.minutes = MINUTES.get(number, DEFAULT_MINUTES)
        self.deadline = time.monotonic() + self.minutes * 60

    def run(self, cmd: list, ok: tuple[int, ...] | None = (0,), what: str | None = None) -> tuple[int, str]:
        """Run a command, logged. An exit status not in `ok` stops the step with the first error lines (ok=None:
        the caller judges it). Past the step's time the command is killed and the step stops."""
        cmd = [str(x) for x in cmd]
        shown = " ".join(cmd).replace(str(self.ctx.py), "PY")
        left = self.deadline - time.monotonic()
        try:
            if left <= 0:
                raise subprocess.TimeoutExpired(cmd, 0)
            code, text = self.ctx.runner(cmd, self.ctx.root, timeout=left)
        except subprocess.TimeoutExpired:
            self.records.append(f"$ {shown}\n(killed: step {self.number}'s {self.minutes} minutes ran out)\n")
            raise Stop(f"step {self.number} ran past its {self.minutes} minutes in `{shown[:120]}`: the command was "
                       "stopped. Find out why it was slow (another check.py run, a large batch) and run finish again")
        self.records.append(f"$ {shown}\n(exit {code})\n{text.rstrip()}\n")
        if ok is not None and code not in ok:
            raise Stop(f"{what or shown[:60]} failed (exit {code})", first_error(text))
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


# --- the steps --------------------------------------------------------------------------------------------------


def last_mile_targets(c: Context, queue: list[dict]) -> list[str]:
    """This run's last-mile files (prepare.py --from-src) that did not match: land staged the ones that did."""
    out = []
    for e in queue:
        if not e.get("in_src") or e.get("landed_by", c.tag) != c.tag or e.get("filed_by", c.tag) != c.tag:
            continue
        if e.get("status") != "matched" and e.get("file") and e["file"] not in out:
            out.append(e["file"])
    return out


def step_land(s: Step, state: dict):
    c = s.ctx
    code, text = s.run([c.py, c.coord, "land", "--tag", c.tag, "--ended"], ok=None)
    staged = re.search(r"^(\d+) matching files staged", text, re.M)
    nothing = re.search(r"^no matches to land", text, re.M)
    missing = lines_with(text, "MISSING")
    not_now = lines_with(text, "NOT A MATCH NOW")
    left = lines_with(text, "draft not retired")
    s.facts = {"staged": int(staged.group(1)) if staged else 0, "not_a_match_now": len(not_now),
               "skipped": len(lines_with(text, "SKIP "))}
    if code != 0 and not (code == 1 and staged and left):
        problems = re.search(r"^declfile: (\d+) problems", text, re.M)
        if problems and int(problems.group(1)):   # declfile's problem lines come just before its count
            before = text[:problems.start()].splitlines()
            shown = [x for x in before if x.strip()][-int(problems.group(1)):] + lines_with(text, "declaration problems")
        else:
            shown = first_error(text)
        raise Stop(f"coord.py land failed (exit {code})", shown + [x for x in left + missing if x not in shown])
    if left:
        raise Stop(f"{plural(len(left), 'superseded draft')} not retired: retire each by hand (drafts.py absorb) or "
                   "say why it stays", left)
    if not (staged or nothing):
        s.summary(text, r"^(\d+ matching files staged|no matches to land)", "coord.py land")
    if missing:
        raise Stop(f"{plural(len(missing), 'reported match')} whose file is gone (MISSING): land recorded each as "
                   "failed; find out why the file went (a match lost) before running finish again, which goes on "
                   "with them as failed", missing + not_now)
    s.notes = not_now
    targets = last_mile_targets(c, c.queue())
    if targets:
        ran = sorted(set(state.get("ever", [])) & {9, 10})
        if state.get("restored_src"):
            s.notes.append("last mile: committed text already restored on an earlier pass; not restored again")
        elif ran:
            s.notes.append(f"last mile: not restored (step {ran[0]} has run since; restoring now would undo it)")
        else:
            modified = [p for p in s.git("diff", "--name-only", "--", "src/").splitlines() if p.strip()]
            other = [p for p in modified if p not in targets]
            if other:
                raise Stop(f"{plural(len(other), 'tracked file')} under src/ other than this run's last-mile targets "
                           "have unstaged changes: restoring the targets is safe only on its own; commit, stash or "
                           "undo those first", other)
            s.run(["git", "checkout", "--", *targets], what="git checkout")
            s.facts["restored_src"] = len(targets)
            state["restored_src"] = True
    s.line = f"{s.facts['staged']} matching files staged" + \
        (f"; {len(not_now)} no longer match (filed at step 6)" if not_now else "") + \
        (f"; committed text restored in {plural(s.facts['restored_src'], 'last-mile file')}"
         if s.facts.get("restored_src") else "")


def step_file(s: Step, state: dict):
    c = s.ctx
    code, text = s.run([c.py, c.coord, "file", "--tag", c.tag, "--ended"], ok=None)
    failed = lines_with(text, "FILING FAILED")
    refused = lines_with(text, "REFUSED")
    differs = lines_with(text, "FILED GRADE DIFFERS")
    in_src = lines_with(text, "IN SRC")
    if refused:
        raise Stop(f"{plural(len(refused), 'worker file')} refused (outside the job's folder or not named for its "
                   "address): look before filing them by hand", refused)
    if code == 1 and failed:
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


def step_permute(s: Step, state: dict):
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
    _, text = s.run([c.py, c.tool("permute.py"), "--version", c.version, *files, "--write"], what="tools/permute.py")
    won = s.summary(text, r"^permute: (\d+) functions tried, (\d+) matched, (\d+) closer", "tools/permute.py")
    s.git("diff", "--stat", "--", "drafts/")
    _, graded = s.run([c.py, c.tool("drafts.py"), "--version", c.version, "grade", "--from", c.tag, "--write"],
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


def step_promote(s: Step, state: dict, rows: list[dict] | None = None):
    c = s.ctx
    rows = run_drafts(c) if rows is None else rows
    if not rows:
        s.status, s.line = "skipped", "no draft of this run matches or is registers-only"
        return
    _, text = s.run([c.py, c.tool("drafts.py"), "--version", c.version, "promote", *[r["file"] for r in rows],
                     "--write"], what="drafts.py promote")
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
    s.facts = {"moved": len(moved), "moved_matching": len(moved) - len(unproved), "moved_proved": 0,
               "held": held, "not_ready": not_yet}
    if unproved:
        code, out = s.run([c.py, c.tool("equiv_test.py"), "--version", c.version, *[r for _, r in unproved],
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
                       f"{'has' if one else 'have'} no `proved` verdict: each goes back "
                       "to drafts/ (tools/drafts.py, after promote): `PY tools/drafts.py --version "
                       f"{c.version} add <file> <addr> --from {c.tag} --remove`, then run finish again",
                       [f"{rel}  0x{a:x}  ({why})" for a, rel, why in back])
    s.line = f"{len(moved)} moved to src/ ({s.facts['moved_proved']} proved, verdicts written), {held} held, " \
             f"{not_yet} not ready"


def run_sources(c: Context, s: Step) -> list[str]:
    """The run's sources: under src/, added or changed since the merge base with c.base (staged or not), or new."""
    since = s.git("merge-base", c.base, "HEAD").strip().splitlines()
    if not since:
        raise Stop(f"`git merge-base {c.base} HEAD` printed nothing")
    changed = s.git("diff", "--no-renames", "--name-only", "--diff-filter=AM", since[0], "--", "src/")
    new = s.git("ls-files", "--others", "--exclude-standard", "--", "src/")
    out = []
    for p in changed.splitlines() + new.splitlines():
        p = p.strip()
        if p.startswith("src/") and not p.startswith(tuple(f"src/{d}/" for d in GENERATED)) and p not in out \
                and (c.root / p).is_file():
            out.append(p)
    return out


def step_readability(s: Step, state: dict):
    c = s.ctx
    files = run_sources(c, s)
    s.records.append("the run's sources: " + (" ".join(files) or "none") + "\n")
    if not files:
        s.status, s.line = "skipped", "no source of this run under src/"
        return
    fm = c.tool("fakematch.py")
    _, barriers = s.run([c.py, fm, "--unneeded-barriers", "--version", c.version, "--write", *files],
                        what="fakematch.py --unneeded-barriers")
    removed = s.summary(barriers, r"^\d+ barriers: (\d+) not needed", "fakematch.py --unneeded-barriers")
    _, listed = s.run([c.py, fm, "--list", *files], what="fakematch.py --list")
    unread = [x for x in listed.splitlines() if x.strip() and not HIT.match(x)]
    if unread:   # --list prints hits only: a line of another shape is output this step cannot judge
        raise Stop(f"fakematch.py --list printed {plural(len(unread), 'line')} that {'is' if len(unread) == 1 else 'are'}"
                   " not a `path:line  kind` hit: its output was not read", unread)
    hits = [x for x in listed.splitlines() if HIT.match(x)]
    code, unset = s.run([c.py, fm, "--unset", "--strict", *files], ok=(0, 1), what="fakematch.py --unset --strict")
    s.summary(unset, r"^\d+ files: \d+ reads of a variable that is not set", "fakematch.py --unset --strict")
    reads = [x for x in unset.splitlines() if HIT.match(x) and "(unset in the original)" not in x]
    reads += lines_with(unset, "UNSET-NOT-COMPILED")
    if code == 1 and not reads:
        raise Stop("fakematch.py --unset --strict failed (exit 1) with no unmarked read or uncompiled file listed",
                   first_error(unset))
    s.facts = {"files": len(files), "barriers_removed": int(removed.group(1)), "forms": len(hits),
               "unset": len(reads)}
    if hits or reads:
        raise Stop(f"{plural(len(hits), 'form')} to judge and {plural(len(reads), 'unset read')} in the run's "
                   f"{plural(len(files), 'source')}: take out what was added only to match, then grade the file again "
                   "(drafts.py add ... --remove if it no longer matches); a form that stays as it is: --accept 9",
                   hits + reads)
    s.line = f"{len(files)} sources: no form listed, no unset read; {s.facts['barriers_removed']} unneeded barriers removed"


def step_declarations(s: Step, state: dict):
    c = s.ctx
    _, text = s.run([c.py, c.tool("decl_plan.py"), "--write", "--grown", c.base], what="tools/decl_plan.py")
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
        code, out = s.run([c.py, c.tool("hub_migrate.py"), "--version", c.version, "--plan", c.rel(p)], ok=None)
        found = [f"{p.name}: {x}" for x in lines_with(out, "LEFT", "UNDONE", "SKIP", "BROKEN", "ABORT")]
        left += found
        read = re.search(r"^\s*\d+ rebuild round", out, re.M) or \
            (code == 0 and all(x.strip().startswith("DONE ") for x in out.splitlines() if x.strip()))
        if code not in (0, 1, 2) or (code != 0 and not found):
            raise Stop(f"tools/hub_migrate.py failed on {p.name} (exit {code})", left + first_error(out))
        if not read and not found:
            raise Stop(f"tools/hub_migrate.py printed no summary line on {p.name}: its output was not read",
                       first_error(out))
    s.facts = {"planned": int(plan.group(1)), "left": len(left), "chunks": len(chunks)}
    if left:
        raise Stop(f"{plural(len(left), 'line')} of hub_migrate to act on: edit the LEFT files by hand, or send a "
                   "file whose copied symbol cannot be planned back to drafts/ with the reason as its note; a file "
                   "left as it is on purpose: --accept 10", left)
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


def summary_gate(pattern: str, fails: str | None = None):
    """A gate judged by its exit status and a summary line: exit 0 with the line passes."""
    def judge(code: int, text: str) -> list[str]:
        if code != 0:
            return [f"exit {code}"] + (lines_with(text, fails)[:6] if fails else []) + first_error(text, 4)
        if not re.search(pattern, text, re.M):
            return [f"no summary line (/{pattern}/): the output was not read"]
        return []
    return judge


def step_gates(s: Step, state: dict):
    c = s.ctx
    problems: list[tuple[str, list[str]]] = []

    def gate(name: str, cmd: list, judge) -> str:
        code, text = s.run(cmd, ok=None)
        found = judge(code, text)
        if found:
            problems.append((name, found))
        return text

    check = [c.py, c.tool("check.py"), "--version", c.version, "--update", "--wait", str(CHECK_WAIT)]
    text = gate("check", check, check_problems)
    prune = lines_with(text, "EQUIV-PRUNE")
    if prune and not problems:
        gate("equiv_test --prune", [c.py, c.tool("equiv_test.py"), "--version", c.version, "--prune", "--write"],
             summary_gate(r"^equiv_test --prune: "))
        if not problems:
            gate("check (after --prune)", check, check_problems)
    decl = gate("decl_check", [c.py, c.tool("decl_check.py"), "--strict", "--base", c.base],
                summary_gate(r"^PASS decl_check", "FAIL"))
    gate("struct_check", [c.py, c.tool("struct_check.py"), "--base", c.base],
         summary_gate(r"^PASS struct_check", "WORSE"))
    gate("name_check", [c.py, c.tool("name_check.py"), "--version", c.version, "--strict"],
         summary_gate(r"^name_check: \d+ references under"))
    gate("policy_check", [c.py, c.tool("policy_check.py"), "--base", c.base],
         summary_gate(r"^policy: \d+ files checked, 0 problems", "policy:"))
    sweep = gate("port_sweep", [c.py, c.tool("port_sweep.py"), "--version", c.version, "--jobs", "8"],
                 summary_gate(r"^files: \d+ compiled \d+, failed \d+"))
    tests = gate("tool tests", [c.py, "-m", "unittest", "discover", "-s", "tools/tests", "-t", "."],
                 lambda code, t: ([f"exit {code}"] + lines_with(t, "FAIL:", "ERROR:")[:6] + first_error(t, 2))
                 if code != 0 else
                 ([] if re.search(r"^Ran \d+ tests?", t, re.M) and re.search(r"^OK", t, re.M)
                  else ["no `Ran N tests` and `OK` lines: the output was not read"]))
    before = c.out / "decl_before.txt"
    failed = [n for n, _ in problems]
    s.facts = {"pruned": len(prune), "failed": failed,
               "decl_before": (before.read_text(encoding="utf-8", errors="replace").splitlines() or [""])[0].strip()
               if before.exists() else "",
               "decl_after": next((x.strip() for x in decl.splitlines() if x.startswith("decl_check:")), ""),
               "port_sweep": next((x.strip() for x in sweep.splitlines() if x.startswith("files: ")), ""),
               "tests": next((x.strip() for x in tests.splitlines() if re.match(r"Ran \d+ tests?", x)), "")}
    if problems:
        firsts = [f"{n}: {found[0]}" for n, found in problems]
        rest = [f"{n}: {x}" for n, found in problems for x in found[1:]]
        raise Stop(f"{plural(len(failed), 'gate')} failed: {', '.join(failed)}", firsts + rest)
    s.line = "check, decl_check, struct_check, name_check, policy_check, port_sweep and the tool tests pass" + \
        (f"; {len(prune)} equivalence rows pruned" if prune else "")


RUNNERS = {5: step_land, 6: step_file, 7: step_permute, 8: step_promote, 9: step_readability, 10: step_declarations,
           11: step_gates}


# --- the fingerprint, state, lock and logs -----------------------------------------------------------------------


def digest(*parts: str | bytes) -> str:
    h = hashlib.sha256()
    for p in parts:
        h.update(p if isinstance(p, bytes) else p.encode("utf-8", "replace"))
        h.update(b"\0")
    return h.hexdigest()[:20]


def untracked(c: Context, *paths: str) -> list[str]:
    """Untracked, not ignored files (names and contents: git status shows an untracked file's name only)."""
    text = c.git("ls-files", "--others", "--exclude-standard", "-z", "--", *paths)
    out = []
    for name in sorted(x.strip() for x in text.split("\0") if x.strip()):
        p = c.root / name
        try:
            out.append(name + ":" + (hashlib.sha256(p.read_bytes()).hexdigest() if p.is_file() else "-"))
        except OSError as e:
            raise Stop(f"{name} cannot be read for the tree's fingerprint: {e}")
    return out


def fingerprint(c: Context) -> dict:
    """The tree as a step left it: HEAD, a hash of everything not committed, and one of the sources alone."""
    head = c.git("rev-parse", "HEAD").strip()
    tree = digest(head, c.git("status", "--porcelain", "--untracked-files=all"), c.git("diff"),
                  c.git("diff", "--cached"), *untracked(c))
    sources = digest(c.git("rev-parse", "HEAD:src", "HEAD:include"), c.git("diff", "HEAD", "--", "src/", "include/"),
                     *untracked(c, "src/", "include/"))
    return {"head": head, "tree": tree, "sources": sources}


def load_state(c: Context) -> dict:
    path = c.out / "finish.json"
    try:
        state = json.loads(path.read_text(encoding="utf-8"))
    except FileNotFoundError:
        state = {}
    except (OSError, ValueError) as e:
        raise Stop(f"build/lean/finish.json cannot be read ({e}): delete it to start over at step 5")
    if state.get("tag") != c.tag or "passed" not in state:   # another run's record, or the first: start over
        state = {"tag": c.tag, "steps": {}, "passed": [], "ever": []}
    return state


def save_state(c: Context, state: dict):
    c.out.mkdir(parents=True, exist_ok=True)
    state["next"] = next_step(state)
    (c.out / "finish.json").write_text(json.dumps(state, indent=1), encoding="utf-8")


def next_step(state: dict) -> int:
    return next((n for n in STEPS if n not in state.get("passed", [])), 12)


def log_path(c: Context, n: int) -> Path:
    return c.out / "finish" / f"{n:02d}_{NAMES[n]}.log"


class Lock:
    """build/lean/finish.lock, with the holder's pid: one finish at a time on a run's build/lean."""

    def __init__(self, c: Context):
        self.path = c.out / "finish.lock"
        self.held = False

    def __enter__(self):
        self.path.parent.mkdir(parents=True, exist_ok=True)
        try:
            fd = os.open(self.path, os.O_CREAT | os.O_EXCL | os.O_WRONLY)
        except FileExistsError:
            try:
                who = self.path.read_text(encoding="utf-8").strip()
            except OSError:
                who = "unknown"
            raise Stop(f"another coord.py finish holds build/lean/finish.lock ({who}): wait for it. If no finish is "
                       "running (one that was killed leaves a stale lock), delete build/lean/finish.lock and run "
                       "again")
        with os.fdopen(fd, "w", encoding="utf-8") as fh:
            fh.write(f"pid {os.getpid()} since {time.strftime('%Y-%m-%d %H:%M:%S')}\n")
        self.held = True
        return self

    def __exit__(self, *exc):
        if self.held:
            try:
                self.path.unlink()
            except OSError:
                pass
        return False


def guard(c: Context):
    """finish.py and coord.py as HEAD has them: an edit in the worktree would run untested code unattended."""
    changed = [x for x in c.git("status", "--porcelain", "--untracked-files=all", "--", *GUARDED).splitlines()
               if x.strip()]
    if changed:
        raise Stop("finish.py or coord.py differ from HEAD's committed text: commit the change (its own pull "
                   "request: a kit fix) or restore it (`git checkout -- <file>`) before running finish", changed)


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


def plan_start(c: Context, state: dict, cur: dict, start: int | None, accept: int | None, say) -> int:
    """Where this invocation starts, after taking stale passes out of the record; a Stop when --from or --accept
    asks for what the record does not allow."""
    if accept is not None and start is not None:
        raise Stop("give --accept or --from, not both")
    last = state.get("fingerprint")
    if last and last != cur:
        again = 9 if last.get("sources") != cur["sources"] else 11
        stale = [n for n in state["passed"] if n >= again]
        state["passed"] = [n for n in state["passed"] if n < again]
        if (state.get("stopped") or {}).get("step", 0) >= again:
            state.pop("stopped")   # what that stop listed was another tree's
        if stale:
            say(f"  the tree changed since step {max(stale)} passed"
                + (" (sources under src/ or include/ too)" if again == 9 else "")
                + f": steps {again} to 11 run again")
    if accept is not None:
        stopped = state.get("stopped") or {}
        if accept not in ACCEPTABLE:
            raise Stop(f"--accept takes step 9 or 10 (a judgement on what it listed), not {accept}")
        if stopped.get("step") != accept:
            raise Stop(f"--accept {accept}: the run did not stop at step {accept}"
                       + (f" (it stopped at step {stopped['step']})" if stopped.get("step") else ""))
        if stopped.get("fingerprint") != cur:
            raise Stop(f"--accept {accept}: the tree changed since step {accept} stopped, so what it listed is not "
                       "what is there now: run finish again and judge its new stop")
        if any(n not in state["passed"] for n in STEPS if n < accept):
            raise Stop(f"--accept {accept}: a step before it has not passed on this tree")
        rec = state["steps"].get(str(accept), {})
        rec["status"] = "accepted"
        state["steps"][str(accept)] = rec
        state["passed"] = sorted(set(state["passed"]) | {accept})
        state["accepted"] = sorted(set(state.get("accepted", [])) | {accept})
        state["fingerprint"] = cur
        state.pop("stopped", None)
        say(f"  {accept:>2} {NAMES[accept]:<13} accepted: the lines it stopped on stay as they are (recorded in the "
            "body)")
        return accept + 1 if start is None else start
    if start is None:
        return next_step(state)
    if start not in STEPS and start != 12:
        raise Stop(f"--from {start}: no such step (5 to 11; 12 writes the body only)")
    skipped = [n for n in STEPS if n < start and n not in state["passed"]]
    if skipped:
        raise Stop(f"--from {start} would skip step {skipped[0]}, which has not passed on the tree as it is now "
                   f"(passed: {', '.join(map(str, state['passed'])) or 'none'}): run `coord.py finish --tag {c.tag}` "
                   f"(it starts at step {next_step(state)})")
    state["passed"] = [n for n in state["passed"] if n < start]
    return start


def finish(c: Context, start: int | None = None, stats_of=None, say=print, accept: int | None = None,
           workers_back: bool = False, stop_default: float | None = None) -> int:
    """Steps from `start` (where the record says, when None) to 11; 0 when all pass (the body is written), 2 at a
    stop, 1 when the run is refused before any step."""
    try:
        guard(c)
        with Lock(c):
            return _finish(c, start, stats_of, say, accept, workers_back, stop_default)
    except Stop as e:
        say(f"coord.py finish: {e.line}")
        show_lines(say, e.attention, "the output above")
        return 1


def _finish(c, start, stats_of, say, accept, workers_back, stop_default) -> int:
    state = load_state(c)
    cur = fingerprint(c)
    first = plan_start(c, state, cur, start, accept, say)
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
        s = Step(c, n)
        state["ever"] = sorted(set(state.get("ever", [])) | {n})
        try:
            RUNNERS[n](s, state)
        except Stop as e:
            s.status, s.line, s.attention = "stop", e.line, e.attention
        except Exception as e:   # a bug or an unreadable file: fail closed, with the traceback in the log
            s.status, s.line = "stop", f"finish.py failed in step {n}: {type(e).__name__}: {e}"
            s.records.append(traceback.format_exc())
        path = c.rel(write_log(c, s))
        try:
            fp = fingerprint(c)
        except Stop as e:
            s.status, s.line, s.attention = "stop", f"after the step: {e.line}", e.attention
            fp = None
        state["steps"][str(n)] = {"status": s.status, "line": s.line, "facts": s.facts, "log": path,
                                  "fingerprint": fp}
        say(f"  {n:>2} {NAMES[n]:<13} {s.status}: {s.line}")
        if s.status == "stop":
            state["stopped"] = {"step": n, "fingerprint": fp}
            if fp:
                state["fingerprint"] = fp
            save_state(c, state)
            say(f"       log: {path}")
            show_lines(say, s.attention, path)
            say(f"STOPPED at step {n} ({NAMES[n]}). Fix it and run `coord.py finish --tag {c.tag}` again (it starts "
                f"at step {n})" + (f"; if every listed line is fine as it is, `--accept {n}`" if n in ACCEPTABLE
                                   else "") + f". COORDINATOR.md, step {n}, says what to do.")
            return 2
        show_lines(say, s.notes, path)
        state["passed"] = sorted(set(state["passed"]) | {n})
        state["fingerprint"] = fp
        state["accepted"] = [x for x in state.get("accepted", []) if x != n]   # passed on its own this time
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
    import csv
    import io
    rows = []
    if ref is None:
        for p in sorted((c.root / "data" / "functions").glob("*.csv")):
            with p.open(encoding="utf-8", newline="") as fh:
                rows += list(csv.DictReader(fh))
    else:
        for name in c.git("ls-tree", "--name-only", ref, "data/functions/").split():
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
            "lines": usage.report(s, cfg.get("stop_usd_per_kb")).splitlines()}


def stop_line_lines(cfg: dict, cost: dict, stop_default: float | None) -> list[str]:
    """The stop line, the run's figure against it, and whether the run ended past it. coord.py does not record
    `wave --past-stop-line`: past the line is read from the figure, as wave's own test reads it."""
    line = cfg.get("stop_usd_per_kb", stop_default)
    shown = f"${float(line):.2f} per matched KB" + ("" if "stop_usd_per_kb" in cfg else " (coord.py's default)") \
        if line is not None else "not known (no stop_usd_per_kb in build/lean/config.json)"
    if not cost.get("known"):
        return [f"Stop line: {shown}; cost per matched KB: cost not known; past the stop line: not known."]
    rate = cost.get("usd_per_kb")
    figure = f"${rate:.2f}" if rate is not None else "nothing matched"
    if line is None:
        past = "not known"
    elif rate is None:
        past = "yes (nothing matched)" if cost.get("usd") else "no"
    else:
        past = "yes" if rate > float(line) else "no"
    return [f"Stop line: {shown}; this run's figure: {figure} per matched KB; ended past the stop line: {past} (from "
            "the figure: coord.py does not record `wave --past-stop-line`)."]


def require_passed(c: Context, state: dict):
    """The body is written only from steps 5 to 11 passed on the tree as it is now."""
    missing = [n for n in STEPS if n not in state.get("passed", [])]
    if missing:
        raise Stop(f"steps 5 to 11 have not all passed (step {missing[0]} has not): run `coord.py finish --tag "
                   f"{c.tag}` first")
    if state.get("fingerprint") != fingerprint(c):
        raise Stop(f"the tree changed since step 11 passed: run `coord.py finish --tag {c.tag}` (it runs the steps "
                   "the change needs and writes the body)")


def write_body(c: Context, state: dict | None = None, stats_of=None, stop_default: float | None = None) -> Path:
    state = load_state(c) if state is None else state
    require_passed(c, state)
    queue = c.queue()
    cfg_path = c.out / "config.json"
    cfg = json.loads(cfg_path.read_text(encoding="utf-8")) if cfg_path.exists() else {}
    stats = stats_of(queue) if stats_of else {}
    steps = state.get("steps", {})
    fact = lambda n: (steps.get(str(n)) or {}).get("facts") or {}   # noqa: E731
    status = stats.get("status") or {}
    matched = [e for e in queue if e.get("status") == "matched"]
    kb = sum(e.get("size") or 0 for e in matched) / 1024
    setup = ", ".join(f"{k} {cfg[k]}" for k in ("model", "budget", "per_worker") if cfg.get(k))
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
    w += [f"  - {x}" for x in stop_line_lines(cfg, cost, stop_default)]
    g = fact(11)
    if g.get("decl_before") or g.get("decl_after"):
        w.append(f"- Declarations (`tools/decl_check.py`): before: {g.get('decl_before') or 'not recorded'}; "
                 f"after: {g.get('decl_after') or 'not recorded'}.")
    f9 = fact(9)
    if f9.get("barriers_removed"):
        w.append(f"- `fakematch.py --unneeded-barriers` removed {f9['barriers_removed']} barriers.")
    for n in state.get("accepted", []):
        rec = steps.get(str(n)) or {}
        w.append(f"- Step {n} ({NAMES[n]}) stopped and the coordinator accepted what it listed as it is: "
                 f"{rec.get('line', '')} TO FILL: why each listed line stays.")
    notes = kit_notes(queue)
    w.append("- Kit notes: " + ("; ".join(notes) if notes else "no worker ended without its result file") + ".")
    w.append(f"- Next batch: {recommendation(cfg, stats)}. TO FILL: anything else the run taught.")
    o0, p0 = o_count(function_rows(c, c.base))
    o1, p1 = o_count(function_rows(c, None))
    w += ["", "## Progress", "",
          f"- Matching (O), from `data/functions/`: {o0:,} functions, {p0:.4f}% of code on `{c.base}` -> "
          f"{o1:,}, {p1:.4f}% on this branch.", ""]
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
