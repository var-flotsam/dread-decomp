#!/usr/bin/env python3
"""coord.py finish and coord.py body: the coordinator's steps after the workers, in one command.

  coord.py finish --tag T [--from N] [--base REF]
                          runs steps 5 to 11 of COORDINATOR.md in order (land, file, the permuter, promote,
                          readability, declarations, the gates), once every worker has returned. Each step's
                          commands and their full output go to build/lean/finish/<NN>_<step>.log; the terminal
                          gets one line a step. It stops at the first step that needs a decision and prints the
                          lines to look at (at most ten). Run it again after the fix: it starts at the step it
                          stopped at (build/lean/finish.json). --from N starts at step N instead: --from N+1 goes
                          on past a step judged fine as it is, --from 5 starts over. When step 11 passes it writes
                          build/lean/pr_body.md (below). --base: the branch the run goes into (origin/main)
  coord.py body --tag T [--base REF]
                          writes build/lean/pr_body.md again: the pull request's description with the template's
                          headings, its figures from usage.py and coord.py stats (step 13), and what finish
                          recorded of steps 5 to 11. The lines marked TO FILL are the coordinator's

Why: the coordinator's own session was about a quarter of a batch's cost, most of it spent reading the output of
steps 5 to 13 (issue #1185). A step that needs nothing from the coordinator now costs it one line.

What stops a step (and nothing else does):
  5 land          `coord.py land` fails (declaration problems, a changed verifier file) or a draft was not retired
  6 file          a draft did not compile when filed (FILING FAILED) or a worker's file was refused (REFUSED)
  7 permute       tools/permute.py or drafts.py grade fails
  8 promote       drafts.py promote or tools/equiv_test.py fails (a draft promote holds is reported, not stopped on)
  9 readability   tools/fakematch.py lists a form, or a read of a variable that is not set, in the run's sources
  10 declarations tools/hub_migrate.py leaves a file (LEFT) or a plan step fails
  11 gates        any gate fails; every gate runs, so one stop lists them all. tools/port_sweep.py is a report and
                  never fails. EQUIV-PRUNE lines from check.py are handled (equiv_test.py --prune --write, then
                  check.py again)
The run's sources (step 9) are those under src/ added or changed since the merge base with --base, staged,
unstaged or untracked: a run commits nothing until step 12, and `fakematch.py --base` reads commits only.

Standard library only. Not a verifier file: it grades nothing itself and runs `coord.py land` as a command.
"""
from __future__ import annotations

import json
import re
import subprocess
import sys
import time
from pathlib import Path

KIT = Path(__file__).resolve().parent
ROOT = KIT.parents[2]
VERSION = "2.1.0"
STEPS = (5, 6, 7, 8, 9, 10, 11)
NAMES = {5: "land", 6: "file", 7: "permute", 8: "promote", 9: "readability", 10: "declarations", 11: "gates"}
SHOWN = 10          # attention lines printed at a stop
GENERATED = ("reflection", "reflection_types", "reflection_statics", "clones", "tables", "lifted")  # progress.py
HIT = re.compile(r"^\S+:\d+\s{2}")   # fakematch's `path:line  ...` lines (--list, --unset)
MOVED = re.compile(r"^moved\s+(0x[0-9a-fA-F]+)\s+(\S+)")


def run(cmd: list[str], root: Path) -> tuple[int, str]:
    """One command in the worktree: its exit status and its output (stdout, then stderr)."""
    r = subprocess.run(cmd, cwd=root, capture_output=True, text=True, encoding="utf-8", errors="replace")
    return r.returncode, (r.stdout or "") + (("\n[stderr]\n" + r.stderr) if r.stderr and r.stderr.strip() else "")


class Step:
    """One step's context: what it ran (for its log), what it found, and whether it stops the run."""

    def __init__(self, ctx: "Context", number: int):
        self.ctx, self.number = ctx, number
        self.records: list[str] = []
        self.status = "done"
        self.line = ""
        self.attention: list[str] = []
        self.facts: dict = {}

    def run(self, cmd: list[str]) -> tuple[int, str]:
        shown = " ".join(str(c) for c in cmd).replace(str(self.ctx.py), "PY")
        code, text = self.ctx.runner([str(c) for c in cmd], self.ctx.root)
        self.records.append(f"$ {shown}\n(exit {code})\n{text.rstrip()}\n")
        return code, text

    def stop(self, line: str, attention: list[str]):
        self.status, self.line = "stop", line
        self.attention = [a.rstrip() for a in attention if a.strip()]

    def skip(self, line: str):
        self.status, self.line = "skipped", line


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

    def queue(self) -> list[dict]:
        path = self.out / "queue.json"
        return json.loads(path.read_text(encoding="utf-8")) if path.exists() else []


def tail(text: str, n: int = SHOWN) -> list[str]:
    return [x for x in text.splitlines() if x.strip()][-n:]


def lines_with(text: str, *starts: str) -> list[str]:
    return [x for x in text.splitlines() if x.lstrip().startswith(starts)]


# --- the steps --------------------------------------------------------------------------------------------------


def step_land(s: Step):
    c = s.ctx
    code, text = s.run([c.py, c.coord, "land", "--tag", c.tag, "--ended"])
    staged = re.search(r"(\d+) matching files staged", text)
    not_now = lines_with(text, "NOT A MATCH NOW")
    left = lines_with(text, "draft not retired")
    s.facts = {"staged": int(staged.group(1)) if staged else 0, "not_a_match_now": len(not_now),
               "skipped": len(lines_with(text, "SKIP "))}
    if code != 0 and not left:
        s.stop("coord.py land did not stage the matches (exit %d)" % code, tail(text))
        return
    if left:
        s.stop(f"{len(left)} superseded draft{'s' if len(left) != 1 else ''} not retired", left)
        return
    if any(e.get("in_src") for e in c.queue()):   # the last mile: committed text back in every file that did not match
        s.run(["git", "checkout", "--", "src/"])
        s.facts["restored_src"] = True
    s.line = f"{s.facts['staged']} matching files staged" + \
        (f"; {len(not_now)} no longer match (filed at step 6)" if not_now else "") + \
        ("; src/ restored for the last mile" if s.facts.get("restored_src") else "")


def step_file(s: Step):
    c = s.ctx
    code, text = s.run([c.py, c.coord, "file", "--tag", c.tag, "--ended"])
    failed = lines_with(text, "FILING FAILED")
    refused = lines_with(text, "REFUSED")
    differs = lines_with(text, "FILED GRADE DIFFERS")
    done = re.search(r"(\d+) drafts filed \([^)]*\); (\d+) registers-only", text)
    s.facts = {"filed": int(done.group(1)) if done else 0, "registers": int(done.group(2)) if done else 0,
               "filed_grade_differs": len(differs), "no_draft": len(lines_with(text, "NO DRAFT"))}
    if refused:
        s.stop(f"{len(refused)} worker file{'s' if len(refused) != 1 else ''} refused (outside the job's folder or "
               "not named for its address): look before filing them by hand", refused)
        return
    if code != 0:
        s.stop(f"{len(failed)} draft{'s' if len(failed) != 1 else ''} did not compile when filed" if failed
               else f"coord.py file failed (exit {code})", failed or tail(text))
        return
    s.line = f"{s.facts['filed']} drafts filed, {s.facts['registers']} registers-only" + \
        (f"; {len(differs)} filed with another grade than the worker's" if differs else "")


def step_permute(s: Step):
    c = s.ctx
    listed = c.out / "registers.txt"
    files = [x.strip() for x in listed.read_text(encoding="utf-8").splitlines() if x.strip()] \
        if listed.exists() else []
    if not files:
        s.skip("no registers-only draft")
        return
    code, text = s.run([c.py, c.tool("permute.py"), "--version", c.version, *files, "--write"])
    if code != 0:
        s.stop(f"tools/permute.py failed (exit {code})", tail(text))
        return
    won = re.search(r"permute: (\d+) functions tried, (\d+) matched, (\d+) closer", text)
    s.run(["git", "diff", "--stat", "--", "drafts/"])
    code, graded = s.run([c.py, c.tool("drafts.py"), "--version", c.version, "grade", "--from", c.tag, "--write"])
    if code != 0:
        s.stop(f"drafts.py grade failed (exit {code})", tail(graded))
        return
    s.facts = {"tried": int(won.group(1)) if won else len(files), "matched": int(won.group(2)) if won else 0,
               "closer": int(won.group(3)) if won else 0}
    s.line = (f"{s.facts['tried']} tried, {s.facts['matched']} matched, {s.facts['closer']} closer "
              "(build/permute/<addr>.closer.cpp, not written back)")


def run_drafts(c: Context) -> list[dict]:
    """This run's rows of drafts/INDEX.csv that promote may move: a match, or registers or order."""
    sys.path.insert(0, str(c.root / "tools"))
    import drafts
    drafts.init(c.version)
    return [r for r in drafts.read_index() if r.get("from") == c.tag
            and r.get("difference") in ("match", drafts.REGISTERS)]


def step_promote(s: Step, rows: list[dict] | None = None):
    c = s.ctx
    rows = run_drafts(c) if rows is None else rows
    if not rows:
        s.skip("no draft of this run matches or is registers-only")
        return
    code, text = s.run([c.py, c.tool("drafts.py"), "--version", c.version, "promote", *[r["file"] for r in rows],
                        "--write"])
    if code != 0:
        s.stop(f"drafts.py promote failed (exit {code})", tail(text))
        return
    by_address = {int(r["address"], 16): r for r in rows}
    moved = [(int(m.group(1), 16), m.group(2)) for m in map(MOVED.match, text.splitlines()) if m]
    unproved = [rel for a, rel in moved if by_address.get(a, {}).get("difference") != "match"]
    held = len(lines_with(text, "held "))
    not_yet = len(lines_with(text, "not yet "))
    s.facts = {"moved": len(moved), "moved_matching": len(moved) - len(unproved), "moved_proved": len(unproved),
               "held": held, "not_ready": not_yet}
    if unproved:
        code, out = s.run([c.py, c.tool("equiv_test.py"), "--version", c.version, *unproved, "--write"])
        if code != 0:
            s.stop(f"tools/equiv_test.py failed on the {len(unproved)} promoted non-matching files (exit {code})",
                   tail(out))
            return
    s.line = f"{len(moved)} moved to src/ ({len(unproved)} proved, verdicts written), {held} held, {not_yet} not ready"


def run_sources(c: Context) -> list[str]:
    """The run's sources: under src/, added or changed since the merge base with c.base (staged or not), or new."""
    code, mb = c.runner(["git", "merge-base", c.base, "HEAD"], c.root)
    since = mb.strip().splitlines()[0] if code == 0 and mb.strip() else c.base
    _, changed = c.runner(["git", "diff", "--no-renames", "--name-only", "--diff-filter=AM", since, "--", "src/"],
                          c.root)
    _, new = c.runner(["git", "ls-files", "--others", "--exclude-standard", "--", "src/"], c.root)
    out = []
    for p in changed.splitlines() + new.splitlines():
        p = p.strip()
        if p.startswith("src/") and not p.startswith(tuple(f"src/{d}/" for d in GENERATED)) and p not in out \
                and (c.root / p).is_file():
            out.append(p)
    return out


def step_readability(s: Step):
    c = s.ctx
    files = run_sources(c)
    s.records.append("the run's sources: " + (" ".join(files) or "none") + "\n")
    if not files:
        s.skip("no source of this run under src/")
        return
    fm = c.tool("fakematch.py")
    outputs = []
    for args in (["--unneeded-barriers", "--version", c.version, "--write"], ["--list"], ["--unset"]):
        code, text = s.run([c.py, fm, *args, *files])
        if code != 0:
            s.stop(f"tools/fakematch.py {args[0]} failed (exit {code})", tail(text))
            return
        outputs.append(text)
    barriers, listed, unset = outputs
    hits = [x for x in listed.splitlines() if HIT.match(x)]
    reads = [x for x in unset.splitlines() if HIT.match(x) and "(unset in the original)" not in x]
    reads += lines_with(unset, "UNSET-NOT-COMPILED")
    removed = re.search(r"(\d+) barriers: (\d+) not needed", barriers)
    s.facts = {"files": len(files), "barriers_removed": int(removed.group(2)) if removed else 0,
               "forms": len(hits), "unset": len(reads)}
    if hits or reads:
        s.stop(f"{len(hits)} form{'s' if len(hits) != 1 else ''} to judge and {len(reads)} unset read"
               f"{'s' if len(reads) != 1 else ''} in the run's {len(files)} sources: take out what was added only to "
               "match, then grade the file again (drafts.py add ... --remove if it no longer matches)",
               (hits + reads)[:SHOWN * 2])
        return
    s.line = f"{len(files)} sources: no form listed, no unset read; {s.facts['barriers_removed']} unneeded barriers removed"


def step_declarations(s: Step):
    c = s.ctx
    code, text = s.run([c.py, c.tool("decl_plan.py"), "--write", "--grown", c.base])
    if code != 0:
        s.stop(f"tools/decl_plan.py failed (exit {code})", tail(text))
        return
    plan = re.search(r"plan: (\d+) symbols", text)
    chunks = sorted((c.root / "build" / "decl_plans").glob("chunk_*.tsv"),
                    key=lambda p: int(re.sub(r"\D", "", p.stem) or 0))
    chunks = [p for p in chunks if p.read_text(encoding="utf-8").strip()]
    left = []
    for p in chunks:
        code, out = s.run([c.py, c.tool("hub_migrate.py"), "--version", c.version, "--plan",
                           p.relative_to(c.root).as_posix()])
        left += lines_with(out, "LEFT")
        if code != 0:
            s.stop(f"tools/hub_migrate.py failed on {p.name} (exit {code})", left + tail(out))
            return
    s.facts = {"planned": int(plan.group(1)) if plan else 0, "left": len(left)}
    if left:
        s.stop(f"{len(left)} file{'s' if len(left) != 1 else ''} left by hub_migrate: edit them by hand, or send a "
               "file whose copied symbol cannot be planned back to drafts/ with the reason as its note", left)
        return
    s.line = f"{s.facts['planned']} copied symbols planned and moved into unit headers" if chunks \
        else "nothing copied to move"


def check_problems(code: int, text: str) -> list[str]:
    """check.py's lines that fail step 11: REGRESSION, DUPLICATE, EQUIV, REFS and a RELOC line in a hand-written
    source; its exit status otherwise."""
    bad = []
    for x in text.splitlines():
        y = x.strip()
        if "REGRESSION" in y or y.startswith(("DUPLICATE ", "EQUIV ", "REFS ")):
            bad.append(y)
        elif y.startswith("RELOC ") and not any(f"src/{d}/" in y for d in GENERATED):
            bad.append(y)
    if code != 0 and not bad:
        bad = [f"exit {code}"] + tail(text, 3)
    return bad


def step_gates(s: Step):
    c = s.ctx
    problems: list[str] = []
    failed: list[str] = []

    def gate(name: str, cmd: list, judge=None) -> str:
        code, text = s.run(cmd)
        found = judge(code, text) if judge else ([f"exit {code}"] + tail(text, 4) if code != 0 else [])
        if found:
            failed.append(name)
            problems.extend(f"{name}: {x}" for x in found)
        return text

    text = gate("check", [c.py, c.tool("check.py"), "--version", c.version, "--update"], check_problems)
    prune = lines_with(text, "EQUIV-PRUNE")
    if prune and "check" not in failed:
        s.run([c.py, c.tool("equiv_test.py"), "--version", c.version, "--prune", "--write"])
        gate("check (after --prune)", [c.py, c.tool("check.py"), "--version", c.version, "--update"],
             check_problems)
    decl = gate("decl_check", [c.py, c.tool("decl_check.py"), "--strict", "--base", c.base])
    gate("struct_check", [c.py, c.tool("struct_check.py"), "--base", c.base])
    gate("name_check", [c.py, c.tool("name_check.py"), "--version", c.version, "--strict"])
    gate("policy_check", [c.py, c.tool("policy_check.py"), "--base", c.base])
    _, sweep = s.run([c.py, c.tool("port_sweep.py"), "--version", c.version, "--jobs", "8"])
    tests = gate("tool tests", [c.py, "-m", "unittest", "discover", "-s", "tools/tests", "-t", "."],
                 lambda code, t: (lines_with(t, "FAIL:", "ERROR:")[:6] + tail(t, 1)) if code != 0 else [])
    before = c.out / "decl_before.txt"
    s.facts = {"pruned": len(prune), "failed": failed,
               "decl_before": (before.read_text(encoding="utf-8", errors="replace").splitlines() or [""])[0].strip()
               if before.exists() else "",
               "decl_after": next((x.strip() for x in decl.splitlines() if x.startswith("decl_check:")), ""),
               "port_sweep": (tail(sweep, 1) or [""])[0].strip(),
               "tests": (tail(tests, 1) or [""])[0].strip()}
    if problems:
        s.stop(f"{len(failed)} gate{'s' if len(failed) != 1 else ''} failed: {', '.join(failed)}", problems)
        return
    s.line = "check, decl_check, struct_check, name_check, policy_check and the tool tests pass" + \
        (f"; {len(prune)} equivalence rows pruned" if prune else "")


RUNNERS = {5: step_land, 6: step_file, 7: step_permute, 8: step_promote, 9: step_readability, 10: step_declarations,
           11: step_gates}


# --- state, logs and the command ---------------------------------------------------------------------------------


def load_state(c: Context) -> dict:
    path = c.out / "finish.json"
    try:
        state = json.loads(path.read_text(encoding="utf-8"))
    except (OSError, ValueError):
        state = {}
    if state.get("tag") != c.tag:   # another run's record: start over
        state = {"tag": c.tag, "next": STEPS[0], "steps": {}}
    return state


def save_state(c: Context, state: dict):
    c.out.mkdir(parents=True, exist_ok=True)
    (c.out / "finish.json").write_text(json.dumps(state, indent=1), encoding="utf-8")


def log_path(c: Context, n: int) -> Path:
    return c.out / "finish" / f"{n:02d}_{NAMES[n]}.log"


def finish(c: Context, start: int | None = None, stats_of=None, say=print) -> int:
    """Steps `start`..11 (the step recorded as next in finish.json when None); 0 when all pass (the body is
    written), 2 at a stop."""
    state = load_state(c)
    first = start if start is not None else state.get("next", STEPS[0])
    if first not in STEPS and first != 12:
        say(f"coord.py finish: no step {first} (steps 5 to 11)")
        return 1
    rel = lambda p: p.relative_to(c.root).as_posix()   # noqa: E731
    say(f"coord.py finish --tag {c.tag}: steps {first} to 11; full output in {rel(c.out / 'finish')}/")
    for n in [x for x in STEPS if x >= first]:
        s = Step(c, n)
        RUNNERS[n](s)
        path = log_path(c, n)
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(f"step {n} ({NAMES[n]}), {time.strftime('%Y-%m-%d %H:%M:%S')}: {s.status}: {s.line}\n\n"
                        + "\n".join(s.records) + ("\nattention:\n" + "\n".join(s.attention) if s.attention else ""),
                        encoding="utf-8")
        state["steps"][str(n)] = {"status": s.status, "line": s.line, "facts": s.facts, "log": rel(path)}
        say(f"  {n:>2} {NAMES[n]:<13} {s.status}: {s.line}")
        if s.status == "stop":
            state["next"] = n
            save_state(c, state)
            more = len(s.attention) - SHOWN
            for a in s.attention[:SHOWN]:
                say(f"       {a[:200]}")
            if more > 0:
                say(f"       ... {more} more in {rel(path)}")
            say(f"STOPPED at step {n} ({NAMES[n]}). Fix it and run `coord.py finish --tag {c.tag}` again (it starts "
                f"at step {n}); `--from {n + 1}` goes on with nothing changed. COORDINATOR.md, step {n}, says what to do.")
            return 2
        state["next"] = n + 1
        save_state(c, state)
    body = write_body(c, state, stats_of)
    say(f"steps 5 to 11 done. Pull request body: {rel(body)} (fill the lines marked TO FILL), then step 12.")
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
    """data/functions/*.csv rows of the worktree, or of `ref`."""
    import csv
    import io
    rows = []
    if ref is None:
        for p in sorted((c.root / "data" / "functions").glob("*.csv")):
            with p.open(encoding="utf-8", newline="") as fh:
                rows += list(csv.DictReader(fh))
        return rows
    code, names = c.runner(["git", "ls-tree", "--name-only", ref, "data/functions/"], c.root)
    if code != 0:
        return []
    for name in names.split():
        if name.endswith(".csv"):
            code, text = c.runner(["git", "show", f"{ref}:{name}"], c.root)
            if code == 0:
                rows += list(csv.DictReader(io.StringIO(text)))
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


def usage_lines(c: Context, queue: list[dict], cfg: dict) -> list[str]:
    sys.path.insert(0, str(KIT))
    import usage
    jobs = usage.tied_jobs(queue, usage.transcripts())
    if not jobs:
        return ["no worker transcripts tied to the queue on this machine (usage.py): TO FILL the cost figures"]
    s = usage.summary(queue, jobs)
    return usage.report(s, cfg.get("stop_usd_per_kb")).splitlines()


def write_body(c: Context, state: dict | None = None, stats_of=None) -> Path:
    queue = c.queue()
    cfg_path = c.out / "config.json"
    cfg = json.loads(cfg_path.read_text(encoding="utf-8")) if cfg_path.exists() else {}
    stats = stats_of(queue) if stats_of else {}
    steps = (state or load_state(c)).get("steps", {})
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
    w.append("- Cost (`tools/batch/lean/usage.py`; API-equivalent dollars, no bill):")
    w += [f"  - {x.strip()}" for x in usage_lines(c, queue, cfg)]
    g = fact(11)
    if g.get("decl_before") or g.get("decl_after"):
        w.append(f"- Declarations (`tools/decl_check.py`): before: {g.get('decl_before') or 'not recorded'}; "
                 f"after: {g.get('decl_after') or 'not recorded'}.")
    f9 = fact(9)
    if f9.get("barriers_removed"):
        w.append(f"- `fakematch.py --unneeded-barriers` removed {f9['barriers_removed']} barriers.")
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


def main(argv: list[str], stats_of=None) -> int:
    """argv: ['finish' | 'body', ...] as coord.py received it; stats_of: coord.py's stats_data."""
    cmd = argv[0]
    if "--tag" not in argv:
        sys.exit(f"coord.py {cmd} --tag <run name>")
    opt = lambda name, default=None: argv[argv.index(name) + 1] if name in argv else default   # noqa: E731
    c = Context(ROOT, opt("--tag"), opt("--base", "origin/main"))
    if cmd == "body":
        print(write_body(c, None, stats_of).relative_to(c.root).as_posix())
        return 0
    start = opt("--from")
    return finish(c, int(start) if start is not None else None, stats_of)


if __name__ == "__main__":
    sys.exit("run it as coord.py finish --tag <run> (or coord.py body --tag <run>)")
