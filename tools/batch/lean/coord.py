#!/usr/bin/env python3
"""Lean run coordinator helper (all state in build/lean/queue.json; runs in place from tools/batch/lean/).

  coord.py wave <n> [--per-worker K] [--ended]
                          record finished results, then print the next n jobs as JSON lines
                          {"addr", "addrs", "model", "prompt"}: one Agent call each (subagent_type lean-worker,
                          model = the Agent tool's model). A job holds up to K functions of one unit that get the
                          same model (K from --per-worker, else prepare.py --per-worker, else 1); each keeps its
                          own budget. A unit gets at most one job a wave, and none while a job of it is still
                          running, so its worker may edit the unit's own header (worker.md). Prints the run's
                          spend figure first (below; standard error), never a reason to stop
  coord.py record [--ended]
                          fold build/lean/results/*.json into the queue (wave, land and file do this first).
                          --ended (on record, wave, land and file): the coordinator says every worker it started
                          has returned, so a job still running has ended without its result file. Each gets one
                          rebuilt from try.py's count (build/lean/attempts/<addr>.json: the graded runs and the
                          file last graded; the outcome is the last run's grade), printed as RECOVERED; one try.py
                          never counted is requeued once (REQUEUED), then finished as failed (GAVE UP). Without
                          --ended a running job is left alone, as before (a worker may still be at work)
  coord.py land [--tag T] [--base REF]
                          grade every match again, check its declarations against the tree and `git add` it;
                          a file that does not match any more becomes a draft. The landed function's old draft
                          (file and its row, drafts/index/<address>.csv) is removed and staged with it (drafts.py
                          absorb).
                          Commits nothing. A match the declaration check names, or whose file was moved to drafts/
                          (a row there), is `held` (with its reason), not `failed`; stats counts it apart. An entry
                          an earlier run of a continued queue handled (`landed_by` another tag, or a function the
                          function list says src/ defines) is skipped, one SKIP line each. Refuses (exit 1,
                          naming the files, nothing graded) while anything under tools/ differs from the commit
                          checked out, or a commit of this branch changed it since its merge base with --base
                          (origin/main) (verifiers.py: a worker's edit of what grades it)
  coord.py file --tag T   every function that did not match goes to drafts/ with a graded row
                          (drafts/index/, tools/drafts.py), `from` = T; the registers-only ones are listed in
                          build/lean/registers.txt (LF line ends) for tools/permute.py and tools/equiv_test.py;
                          a draft is graded as the worker graded it (its includes written for its src/ folder);
                          one that does not compile is reported as FILING FAILED and counted, a note (exit 0); a function
                          prepare.py --from-src took from src/ is never filed (it stays as committed). Each filed
                          row's grade is kept in the queue (`filed`) and is the one stats and usage.py count: a
                          worker whose budget was spent may leave a final text try.py never graded. A row whose
                          filed grade is not the worker's recorded outcome is printed (FILED GRADE DIFFERS). A
                          draft keeps the worker's file name when it is named for its unit (drafts.py add).
                          An entry another run already filed (`filed_by` another tag) or whose function src/
                          already defines (function list) is skipped, one SKIP line each
  coord.py stats          counts by outcome, tier and model (a filed draft by its filed grade); per-tier match
                          rates; the attempt each match came on (try.py's count; "after the budget" for a
                          filed match), which is what the attempt budget is set from
  coord.py reset-running  requeue jobs left "running" by an interrupted wave
  coord.py finish --tag T --all-workers-back [--from N] [--accept 10] [--base REF]
                          COORDINATOR.md's steps 5 to 11 in one command (finish.py), once every worker is back
                          (--all-workers-back: steps 5 and 6 pass --ended): each step's full output to
                          build/lean/finish/, one line a step on the terminal, a stop only where a person must look
                          (run it again after the fix: it starts there; --from N runs from step N), and once step
                          11 passes the pull request body, build/lean/pr_body.md, final as written
  coord.py body --tag T [--base REF]
                          write build/lean/pr_body.md again (finish.py)

A worker with several functions pays its start-up once: every lean worker starts at about 100,000 tokens, so
one function per worker cost about 736,000 tokens a match in the pilot of 2026-11-12, where the batch runs of
2026-11-09 to 11-11, about 30 functions to a worker, came to about 10,000 a function (docs/JOURNAL.md).

Model and budget per job (prepare.py --model/--budget replaces the first three with one job per function):
  small (<= 600 B), first pass        sonnet, 2 attempts
  large (> 600 B),  first pass        sonnet, 3 attempts
  a sonnet non-match that came close one opus retry from its draft, 2 attempts; close is a best of at least
                                      `retry_at` (config.json, prepare.py --retry-at; 75 by default), a prior
                                      run's function included. The best is the kit's own count, the highest
                                      of try.py's graded runs (`graded`), not the worker's reported `best`;
                                      a job try.py counted nothing for gets no retry
  a registers-only result             no further model attempt: the permuter and the machine test take it
                                      from there (CLAUDE.md, "Completion", tier 2)
  one model (prepare.py --model)      one job per function, no retry, unless the run sets an escalation line
  a --model sonnet non-match that     one opus job from its draft, of `escalate`'s budget attempts, when the
  reached the escalation line         run's config.json has `escalate`: {"at": S, "budget": M} (prepare.py
                                      --escalate-at/--escalate-budget) and the job's counted best is at least
                                      S; off unless set, so a one-model run stays one job a function. The best
                                      is read as the retry reads it (try.py's graded runs)
The cheaper model goes first and the stronger one only on an answer that came close (#1184): until then a large
function's first pass was Opus, and most runs since 2026-12-07 were one Opus job per function (--model opus),
so Opus paid for every function that came nowhere near.

The budget is a cap, not advice: wave writes it into the job's queue entry, and try.py counts the graded runs
against it, shows the worker how many are left after each one and stops grading when they are spent. record
takes try.py's count (not the worker's own) into the attempt: `graded` (each run's score) and `matched_on`.

The spend figure. Once `stop_after` functions (config.json, prepare.py; 20 by default) have a recorded attempt,
each wave prints the run's API-equivalent dollars per matched KB (usage.py, from the worker transcripts) beside
the reference line `stop_usd_per_kb` (5.00 by default), on standard error. It is a figure for the coordinator's
pacing (the weekly allowance is the real limit), never a halt: until 2026-12-15 a wave over the line handed out
nothing and exited 3 until the owner said to go on (--past-stop-line, now accepted and ignored), which idled
batches and dropped queue tails (the 2026-12-15 audit, A87; the owner's decision 2). Without transcripts to read
it prints nothing.
"""
import json
import subprocess
import sys
from collections import Counter
from pathlib import Path

KIT = Path(__file__).resolve().parent
sys.path.insert(0, str(KIT))
import usage  # noqa: E402  (this folder)
import verifiers  # noqa: E402  (this folder)

ROOT = KIT.parents[2]
OUT = ROOT / "build" / "lean"
Q = OUT / "queue.json"
PY = sys.executable
RETRY_AT = 75           # a sonnet best at least this gets one opus retry (config.json `retry_at` overrides)
MAX_REQUEUES = 1         # recover: times a job its worker never graded goes back in the queue
VERSION = "2.1.0"
STOP_USD_PER_KB = 5.00   # the default reference line, API-equivalent dollars per matched KB (module docstring)
STOP_AFTER = 20          # functions with a recorded attempt before wave prints the spend figure
def load_config(out=None):
    """The run's build/lean/config.json (prepare.py), or {} before there is one."""
    path = (out or OUT) / "config.json"
    return json.loads(path.read_text(encoding="utf-8")) if path.exists() else {}


CFG = load_config()
STATUS = {"match": "matched", "registers": "registers", "order": "registers", "minor": "registers"}
# what fold() takes from try.py's count: a result file's own copy of these keys is dropped, so a worker cannot
# buy a retry or an escalation (plan() reads `graded` and `ended_early`) with figures try.py never counted
COUNTED = ("graded", "matched_on", "budget", "ended_early")


def load():
    return json.loads(Q.read_text(encoding="utf-8"))


def save(q):
    Q.write_text(json.dumps(q, indent=1), encoding="utf-8")


def escalation(cfg):
    """The run's escalation line, {"at": S, "budget": M} (config.json `escalate`, prepare.py --escalate-at and
    --escalate-budget), or None when it sets none or sets it malformed. It applies to a --model sonnet run only."""
    line = (cfg or {}).get("escalate") or {}
    try:
        at, budget = float(line["at"]), int(line["budget"])
    except (KeyError, TypeError, ValueError):
        return None
    return {"at": at, "budget": budget} if 0 < at <= 100 and budget >= 1 else None


def plan(e, cfg=None):
    """(model, budget) for e's next job, or None when it is finished."""
    cfg = CFG if cfg is None else cfg
    if cfg.get("model"):  # one model, one job per function (prepare.py --model), unless the run escalates
        if not e["attempts"]:
            return cfg["model"], cfg.get("budget", 3)
        line = escalation(cfg) if cfg["model"] == "sonnet" else None
        last = e["attempts"][-1]
        # no escalation for a match or near match, for a result with no outcome, or for a job try.py's early stop
        # ended (its best was under the run's early-stop line, whatever --escalate-at says)
        if (line is None or len(e["attempts"]) != 1 or last.get("model") != "sonnet"
                or last.get("outcome") is None or last.get("outcome") in STATUS or last.get("ended_early")):
            return None
        best = counted_best(last)
        return ("opus", line["budget"]) if best is not None and best >= line["at"] else None
    if not e["attempts"]:
        return ("sonnet", 2) if e["prior"] or e["tier"] == "small" else ("sonnet", 3)
    last = e["attempts"][-1]
    if last["outcome"] in STATUS:
        return None
    best = counted_best(last)
    if (len(e["attempts"]) == 1 and last["model"] == "sonnet" and best is not None
            and best >= float(cfg.get("retry_at", RETRY_AT))):
        return "opus", 2
    return None


def counted_best(job):
    """The best score of a closed job as the kit counted it: the highest of try.py's graded runs (`graded`, folded
    in by fold()), or None when try.py counted none. The worker's own `best` is not read: the retry is bought on
    the kit's figure, never on the worker's word."""
    scores = job.get("graded") or []
    return max(float(s) for s in scores) if scores else None


def ordinal(n):
    return f"{n}{'th' if 10 <= n % 100 <= 20 else {1: 'st', 2: 'nd', 3: 'rd'}.get(n % 10, 'th')}"


def graded(e, out=None):
    """try.py's count for e's current job, or None."""
    try:
        state = json.loads(((out or OUT) / "attempts" / f"{e['addr']}.json").read_text(encoding="utf-8"))
    except (OSError, ValueError):
        return None
    return state if state.get("job") == len(e["attempts"]) else None


def prompt(e, model, budget, cfg=None):
    cfg = CFG if cfg is None else cfg
    lines = [f"Follow {(KIT / 'worker.md').relative_to(ROOT).as_posix()} exactly (read it first).",
             f"Worktree: {ROOT}",
             f"Address: {e['addr']} ({e['size']} bytes); context build/lean/ctx/{e['addr']}.txt",
             f"Target file: {e['file']}",
             f"Attempt budget: {budget}. It is a cap: try.py counts each graded run, ends its output with how many "
             f"are left, and does not grade this function after the {ordinal(budget)}."]
    if cfg.get("refs"):
        lines.append("The context ends with the reference matches: functions that already match and look most like "
                     "this one, with their source. Read them before you write.")
    if cfg.get("ghidra") and (OUT / "ghidra" / f"{e['addr']}.txt").is_file():
        lines.append(f"Ghidra's view of the function is in build/lean/ghidra/{e['addr']}.txt: read it for the control "
                     "flow and the order of calls only. Never copy its text, names or types into any file; write your "
                     "own readable source per worker.md. Don't run tools/ghidra yourself.")
    draft = OUT / "drafts" / f"{e['addr']}.cpp"
    if draft.exists():
        last = e["attempts"][-1] if e["attempts"] else (e["prior"] or {})
        lines.append(f"Start from the previous best draft build/lean/drafts/{e['addr']}.cpp "
                     f"({last.get('best')}%, blocker: {last.get('blocker') or 'n/a'}); copy it to the target file and "
                     "grade it first. Fix what its KIND line names; don't rewrite parts that already match.")
    elif e["prior"]:
        lines.append(f"An earlier run reached {e['prior']['best']}% (blocker: {e['prior']['blocker'] or 'n/a'}).")
    if e.get("draft") and not draft.exists():
        d = e["draft"]
        lines.append(f"The context includes a prior attempt that did NOT match ({d['file']}: {d['similarity']}%, "
                     f"difference: {d['difference'] or 'n/a'}). It is an earlier non-matching try to improve on, not "
                     "a reference: check every line against the disassembly (worker.md, \"A prior attempt\").")
    return "\n".join(lines)


def prompt_many(es, model, cfg=None):
    """One worker's brief for several functions, done in order, each with its own budget."""
    cfg = CFG if cfg is None else cfg
    head = [f"Follow {(KIT / 'worker.md').relative_to(ROOT).as_posix()} exactly (read it first, and only once).",
            f"Worktree: {ROOT}",
            f"You have {len(es)} functions, in this order. Finish each one (its result file written) before you "
            "start the next. Each has its own attempt budget, a cap that try.py enforces; one function's unused "
            "attempts never carry over to another."]
    blocks = []
    for i, e in enumerate(es, 1):
        lines = prompt(e, model, e["budget"], cfg).splitlines()[2:]   # without the two header lines
        blocks.append(f"Function {i} of {len(es)}:\n" + "\n".join("  " + x for x in lines))
    return "\n".join(head) + "\n\n" + "\n\n".join(blocks)


def record(q):
    by = {e["addr"]: e for e in q}
    n = 0
    for p in sorted((OUT / "results").glob("*.json")):
        try:
            r = json.loads(p.read_text(encoding="utf-8"))
        except (json.JSONDecodeError, OSError):
            continue
        e = by.get(str(r.get("addr", "")).replace("0x", "").replace("fn_", ""))
        if not e or e["status"] != "running":
            continue
        fold(e, r)
        p.rename(p.with_suffix(f".{len(e['attempts'])}.done"))
        n += 1
    return n


def fold(e, r, state=None):
    """Close e's running job with its result r: what try.py counted goes beside what the worker reported."""
    r["model"] = e.pop("running_model", "?")
    for k in COUNTED:   # the kit's figures come from try.py's count only, never from the worker's result file
        r.pop(k, None)
    state = state or graded(e)
    if state:
        r["graded"] = [g["score"] for g in state["graded"]]
        r["matched_on"] = next((i for i, g in enumerate(state["graded"], 1) if g["match"]), None)
        r["budget"] = state["budget"]
        if state.get("ended_early"):
            r["ended_early"] = state["ended_early"]   # try.py's early stop (config.json `early_stop`)
    e["attempts"].append(r)
    e["status"] = "queued" if plan(e) else STATUS.get(r.get("outcome"), "failed")


def recovered(e, state):
    """The result a worker that ended without writing one would have written, from try.py's count (`state`).
    The outcome is the grade of the last graded run, the one of the file try.py saved (a match followed by a
    differing run is `differs`): `match` only when that run matched and the file is the job's own (own_draft),
    `registers` or `order` by its KIND, else `differs`. A count an older try.py wrote has no saved file: it is
    `differs`, whatever its runs. `file` is set only when it is the job's own; otherwise filing takes
    build/lean/drafts/<addr>.cpp."""
    runs = state.get("graded") or []
    best = max((g["score"] for g in runs), default=0.0)
    path, _ = own_draft(e, state.get("file"))
    last = runs[-1] if runs else {}
    kind = (last.get("kind") or "").split(" ")[0]
    if not state.get("file"):
        outcome = "differs"
    elif last.get("match") and path is not None:
        outcome = "match"
    else:
        outcome = kind if kind in ("registers", "order") else "differs"
    r = {"addr": e["addr"], "outcome": outcome, "best": best, "attempts": len(runs),
         "blocker": f"no result file; rebuilt by coord.py from try.py's count (last KIND {kind or 'n/a'})",
         "recovered": True}
    if path is not None:
        r["file"] = state["file"]
    return r


def recover(q):
    """For each job still running, run only when the coordinator says every worker has returned (`--ended`), with
    no build/lean/results/*.json: rebuild its result from try.py's count and fold it in, saying so. A job try.py
    never counted is requeued once (as reset-running does, counted in the entry's `requeues`); the second time its
    worker ends so, it is finished as a failure (`skipped`, best 0), so it is never handed out for ever. Run after
    record. Returns the number rebuilt."""
    n = 0
    for e in q:
        if e["status"] != "running":
            continue
        state = graded(e)
        if state is None:
            if e.get("requeues", 0) >= MAX_REQUEUES:
                fold(e, {"addr": e["addr"], "outcome": "skipped", "best": 0, "attempts": 0, "recovered": True,
                         "blocker": f"its worker ended before try.py graded a run, {e['requeues'] + 1} times"})
                e["status"] = "failed"
                print(f"GAVE UP 0x{e['addr']}: its worker ended again before try.py graded a run; finished as failed")
                continue
            e["requeues"] = e.get("requeues", 0) + 1
            e["status"] = "queued"
            e.pop("running_model", None)
            print(f"REQUEUED 0x{e['addr']}: its worker ended with no result file and try.py never counted a run of it "
                  f"(requeue {e['requeues']} of {MAX_REQUEUES})")
            continue
        r = recovered(e, state)
        fold(e, r, state)
        n += 1
        print(f"RECOVERED 0x{e['addr']}: its worker ended with no result file; rebuilt from try.py's count: "
              f"{r['outcome']} {r['best']:.1f}% after {r['attempts']} graded" + (f", file {r['file']}" if "file" in r
                                                                                    else ", no file of its own"))
    return n


def wave(q, k, per_worker=None, cfg=None):
    """Up to k jobs. A job takes up to per_worker queued functions of one unit that get the same model, in queue
    order; with per_worker 1 (the default) it is one function, as before. A unit gets at most one job a wave, and
    none while a job of it is still running (2026-12-15 audit, A92): its worker may then edit the unit's own header
    with no other worker in it. Its other functions wait for a later wave."""
    cfg = CFG if cfg is None else cfg
    per = max(1, int(per_worker or cfg.get("per_worker") or 1))
    busy = {e.get("unit") for e in q if e["status"] == "running"}
    groups, by_unit = [], {}
    for e in q:
        if e["status"] != "queued":
            continue
        pl = plan(e, cfg)
        if not pl:
            e["status"] = "failed"
            continue
        unit = e.get("unit")
        if unit in busy:
            continue
        g = by_unit.get(unit)
        if g is None:
            if len(groups) >= k:
                continue
            g = by_unit[unit] = {"model": pl[0], "entries": []}
            groups.append(g)
        elif g["model"] != pl[0] or len(g["entries"]) >= per:
            continue
        e["status"], e["running_model"], e["budget"] = "running", pl[0], pl[1]
        g["entries"].append(e)
    jobs = []
    for g in groups:
        es = g["entries"]
        text = prompt(es[0], g["model"], es[0]["budget"], cfg) if len(es) == 1 else prompt_many(es, g["model"], cfg)
        job = {"addr": es[0]["addr"], "addrs": [e["addr"] for e in es], "model": g["model"], "prompt": text}
        if cfg.get("effort"):
            job["effort"] = cfg["effort"]
        jobs.append(job)
    return jobs


def spend_line(q, cfg=None, jobs=None):
    """The run's spend figure (module docstring), or None before `stop_after` functions have an attempt or without
    transcripts to read. `jobs`: the run's transcripts tied to the queue (usage.tied_jobs), read from the transcripts
    when not given. The figure is usage.summary's `usd_per_kb`: every tied transcript over the KB of the queue's
    `matched` functions. A figure, never a halt."""
    cfg = CFG if cfg is None else cfg
    line = float(cfg.get("stop_usd_per_kb", STOP_USD_PER_KB))
    finished = sum(1 for e in q if e["attempts"])
    if finished < int(cfg.get("stop_after", STOP_AFTER)):
        return None
    if jobs is None:
        jobs = usage.tied_jobs(q, usage.transcripts())
    if not jobs:
        return None
    s = usage.summary(q, jobs)
    rate = "nothing matched yet" if s["usd_per_kb"] is None else f"${s['usd_per_kb']:.2f} per matched KB"
    side = "" if s["usd_per_kb"] is None else (" (over" if s["usd_per_kb"] > line else " (at or under") + \
        f" the reference line of ${line:.2f})"
    return (f"SPEND: {finished} functions finished, {s['matched']} matched ({s['matched_kb']:.1f} KB), "
            f"${s['usd'].get('total', 0.0):.2f} API-equivalent: {rate}{side}. A figure for pacing, not a stop.")


TREE_DONE = ("O", "m", "M")   # function-list statuses of a function defined in src/


def tree_status():
    """{address: status} of the function list (data/functions), the tree's own record of what src/ defines."""
    sys.path.insert(0, str(ROOT / "tools"))
    from dread import functions as function_list
    return {int(r["address"], 16): r["status"] for r in function_list.rows()}


def changed_headers():
    """The headers under include/ that differ from the commit checked out (a worker may edit its own unit's)."""
    r = subprocess.run(["git", "-c", "core.quotePath=false", "status", "--porcelain", "--", "include/"], cwd=ROOT,
                       capture_output=True, text=True)
    return [ln[3:].strip() for ln in r.stdout.splitlines() if ln[3:].strip()] if r.returncode == 0 else []


def draft_addresses():
    """The addresses that have a draft's row (drafts/index/)."""
    sys.path.insert(0, str(ROOT / "tools"))
    import drafts
    drafts.init(VERSION)
    return {int(r["address"], 16) for r in drafts.read_index()}


def earlier_run(e, marker, tag, tree):
    """Why an earlier run already handled queue entry e (a line for SKIP), or None. A queue continued by a second
    run keeps the first run's entries: `marker` ("landed_by" or "filed_by") is what land or file recorded, honoured
    when it names another run than `tag`; the function list (`tree`) is the fallback for a queue written before the
    markers: a function already defined in src/ is never moved back to drafts/. prepare.py --from-src entries
    (`in_src`) are in src/ by design and are never skipped here."""
    if e.get("in_src"):
        return None
    if marker in e and e[marker] != (tag or ""):
        return f"{marker.replace('_by', '')} by run '{e[marker]}'"
    status = tree.get(int(e["addr"], 16))
    if status in TREE_DONE:
        return f"already defined in src/ (status {status})"
    return None


def land(q, tag=None, tree=None, base="origin/main"):
    """Grade again every file a worker reported as a match; stage the ones that still are and whose
    declarations fit the tree. Refused, with nothing graded or staged, while anything under tools/ differs from the
    commit checked out, or a commit of this branch changed it since its merge base with `base` (verifiers.refusal).
    An entry an earlier run already landed is skipped (`earlier_run`);
    a match whose file is gone because it was moved to drafts/ (a row there) is `held`, with the reason, and so is
    one the declaration check names."""
    refused = verifiers.refusal(ROOT, base)
    if refused:
        print(refused)
        return 1
    tree = tree_status() if tree is None else tree
    drafted = headers = None
    ok, entries = [], {}
    for e in q:
        last = e["attempts"][-1] if e["attempts"] else {}
        f = last.get("file")
        if e["status"] not in ("matched", "held") or not f:
            continue
        why = earlier_run(e, "landed_by", tag, tree)
        if why:
            print(f"SKIP 0x{e['addr']}: {why}; not landed again")
            continue
        if not (ROOT / f).exists():
            drafted = draft_addresses() if drafted is None else drafted
            if int(e["addr"], 16) in drafted:
                e["status"], e["held"] = "held", "moved to drafts/ (a row in drafts/index/)"
                print(f"SKIP 0x{e['addr']}: held, its text is in drafts/ ({f} is not in src/)")
            else:
                print("MISSING", f)
                e["status"] = "failed"
            continue
        r = subprocess.run([PY, str(KIT / "try.py"), f], cwd=ROOT, capture_output=True, text=True)
        if r.returncode == 0 and "RELOC" not in r.stdout:
            ok.append(f)
            entries[f] = e
            e["status"] = "matched"   # a held match whose file is back in src/ and still matches
            e.pop("held", None)
            last["regraded"] = True   # a rebuilt (RECOVERED) match counts as matched from here (usage.summary)
        else:
            print("NOT A MATCH NOW (it will be filed as a draft):", f, r.stdout.strip().splitlines()[0:1])
            headers = changed_headers() if headers is None else headers
            if headers:   # a worker may edit its own unit's header (worker.md), and this file may include it
                print(f"  headers under include/ changed this run ({', '.join(headers[:5])}"
                      f"{', ...' if len(headers) > 5 else ''}): if one is the cause, its draft matches again "
                      "once the header is right, and finish's promote step lands it")
            e["status"], last["outcome"] = "failed", "differs"
    if not ok:
        save(q)
        print("no matches to land")
        return 0
    d = subprocess.run([PY, str(KIT / "declfile.py"), *ok], cwd=ROOT, capture_output=True, text=True)
    print(d.stdout.strip() or d.stderr[-500:])
    if d.returncode != 0:
        for f, e in entries.items():   # held, not failed: the match is right, its declarations are not
            lines = [x for x in d.stdout.splitlines() if f in x]
            if lines:
                e["status"], e["held"] = "held", "declarations: " + lines[0].strip()[:200]
        save(q)
        print("declaration problems: fix them in those files (include the header, or copy the listed signature) and "
              "run `coord.py land` again; a match you cannot fix waits in drafts/ (its entry is `held`):\n"
              f"  python tools/drafts.py --version {VERSION} add FILE ADDR --from TAG --note \"matches; held: ...\" --remove")
        return 1
    subprocess.run(["git", "add", *ok], cwd=ROOT, check=True)
    for e in entries.values():
        e["landed_by"] = tag or ""
    save(q)
    print(f"{len(ok)} matching files staged; nothing is committed")
    return retire_drafts(q, ok)


def retire_drafts(q, landed):
    """Remove the draft (file and drafts/index/ row) of each function that now matches in src/, through
    tools/drafts.py absorb (the code `drafts.py absorb --write` runs), and stage the removals. A draft the file
    does not define the function of is left and named. 1 when one was left, else 0."""
    sys.path.insert(0, str(ROOT / "tools"))
    import drafts
    from dread import functions as function_list
    drafts.init(VERSION)
    rows = drafts.read_index()
    listed = {int(r["address"], 16): r["name"] for r in function_list.rows()}
    by_file = {e["attempts"][-1].get("file"): e for e in q if e["status"] == "matched" and e["attempts"]}
    gone, left = [], 0
    for f in landed:
        e = by_file.get(f)
        mine = [r for r in rows if e and int(r["address"], 16) == int(e["addr"], 16)]
        if not mine:
            continue
        files = [ROOT / r["file"] for r in mine]
        done, problems = drafts.absorb(files, ROOT / f, rows, listed, True)
        for line in done:
            print(line)
        for line in problems:
            print(f"draft not retired  {line}")
        left += len(problems)
        gone += [r["file"] for r in mine if r not in rows]
    if gone:
        drafts.write_index(rows)
        subprocess.run(["git", "add", "-A", "--", "drafts/index", *gone], cwd=ROOT)   # a draft never committed is no error
        print(f"{len(gone)} superseded draft{'s' if len(gone) != 1 else ''} retired and staged")
    return 1 if left else 0


def own_draft(e, rel):
    """(path, None) when `rel`, the file a worker's result names, is that job's own draft, else (None, why).
    Its own: after resolving symlinks and `..`, a .cpp inside the folder of the job's target file (prepare.py's
    `src/<unit>/`), named for the address the job was given (`..._l<last six digits>`, `<addr>` or `fn_<addr>`).
    The result file is the worker's word, and the caller copies this file and unlinks it."""
    if not isinstance(rel, str) or not rel or "\0" in rel:
        return None, "no usable path"
    root = ROOT.resolve()
    folder = (root / e["file"]).parent.resolve()
    path = (root / rel).resolve()
    if folder not in path.parents:
        return None, f"{rel} is outside {folder.relative_to(root).as_posix()}/"
    addr = e["addr"]
    if path.suffix != ".cpp" or not (path.stem.endswith(f"_l{addr[-6:]}") or path.stem in (addr, f"fn_{addr}")):
        return None, f"{path.name} is not named for 0x{addr}"
    return path, None


def file_drafts(q, tag, tree=None):
    sys.path.insert(0, str(ROOT / "tools"))
    import drafts
    drafts.init(VERSION)
    rows = drafts.read_index()
    by_address = {int(r["address"], 16): r for r in rows}
    tree = tree_status() if tree is None else tree
    registers, filed, failed = [], 0, 0
    for e in q:
        if e["status"] not in ("registers", "failed") or not e["attempts"]:
            continue
        why = earlier_run(e, "filed_by", tag, tree)
        if why:
            print(f"SKIP 0x{e['addr']}: {why}; not filed again")
            continue
        if e.get("in_src"):   # prepare.py --from-src: the function stays in src/ as committed; never a draft
            print(f"IN SRC 0x{e['addr']}: left in src/, not filed ({e['status']}); restore its committed text")
            continue
        last = e["attempts"][-1]
        address = int(e["addr"], 16)
        kept, named = False, last.get("file")
        if named:
            path, why = own_draft(e, named)
            if path is not None:
                kept = path.is_file()
            elif isinstance(named, str) and "\0" not in named and (ROOT / named).is_file():
                print(f"REFUSED 0x{e['addr']}: {why}; nothing copied, nothing deleted")
                continue
        src = path if kept else OUT / "drafts" / f"{e['addr']}.cpp"
        if not src.is_file():
            print("NO DRAFT", e["addr"], last.get("blocker") or "")
            continue
        staged = None
        if not kept:   # the worker graded this text in its src/ folder: grade it where its includes resolve
            staged = stage_for_grading(src, e, last)
            src = staged
        try:
            row, ok = file_one(drafts, rows, by_address, src, e, last, kept, tag)
        finally:
            if staged is not None and staged.is_file():
                staged.unlink()
        if not ok:
            failed += 1
        else:
            e["filed_by"] = tag   # a later run of this queue leaves it alone
        if row is None:
            continue
        by_address[address] = row
        filed += 1
        e["filed"] = {"difference": row.get("difference", ""), "similarity": row.get("similarity", "")}
        if usage.FILED_STATUS.get(e["filed"]["difference"], "failed") != STATUS.get(last.get("outcome"), "failed"):
            print(f"FILED GRADE DIFFERS 0x{e['addr']}: the worker recorded {last.get('outcome')} "
                  f"({last.get('best')}%), filing graded {e['filed']['difference']} ({e['filed']['similarity']}%); "
                  "stats and usage.py count filing's grade" +
                  ("; it matches: promote it (drafts.py promote)" if e["filed"]["difference"] == "match" else ""))
        if row["difference"] == drafts.REGISTERS:
            registers.append(row["file"])
        print(",".join(row[f] for f in drafts.FIELDS)[:170])
    drafts.write_index(rows)
    # LF on every platform: the list goes through a shell into tools/permute.py
    with open(OUT / "registers.txt", "w", encoding="utf-8", newline="\n") as fh:
        fh.write("\n".join(registers) + ("\n" if registers else ""))
    print(f"{filed} drafts filed ({tag}); {len(registers)} registers-only, listed in build/lean/registers.txt")
    if failed:   # a note, not a stop (2026-12-15 audit, A82): the draft is filed as `build fails`, or the one there kept
        print(f"FILING FAILED: {failed} draft{'s' if failed != 1 else ''} did not compile when filed "
              "(see the FILING FAILED lines above; a draft already filed was kept)")
    return 0


def stage_for_grading(src, e, last):
    """A copy of the worker's draft in build/lean/filing/ whose relative includes are written for that folder.
    The worker's try.py runs graded the text in its src/ folder (`last['file']`, else the job's target file), where
    `#include "../../x.h"` resolves; build/lean/drafts/ is not a folder those includes were written for."""
    import drafts
    named = last.get("file")
    worker_dir = (ROOT / (named if isinstance(named, str) and named else e["file"])).parent
    # the worker's own file name when it is named for its unit (drafts.add keeps it, promote lands under it)
    own = Path(named).name if isinstance(named, str) and named else ""
    dst = OUT / "filing" / (own if drafts.unit_named(own, int(e["addr"], 16)) else src.name)
    dst.parent.mkdir(parents=True, exist_ok=True)
    text = src.read_text(encoding="utf-8").replace("\r\n", "\n")
    dst.write_text(drafts.rehome(text, worker_dir, dst.parent), encoding="utf-8", newline="\n")
    return dst


def file_one(drafts, rows, by_address, src, e, last, kept, tag):
    """File one job's draft at `src`: (its row, True); (None, True) when the draft already there was closer and
    stayed; (None or its row, False) when the text did not compile, said aloud (FILING FAILED), never silently
    kept over."""
    address = int(e["addr"], 16)
    old = by_address.get(address)
    if old:
        new = drafts.grade(src, address)
        if new["difference"] == "build fails":
            print(f"FILING FAILED 0x{e['addr']}: the text does not compile when filed ({new.get('error', '')[:120]}); "
                  f"the draft there is kept ({old['similarity']}%)")
            if kept:
                src.unlink()
            return None, False
        if float(new["similarity"] or 0) <= float(old["similarity"] or 0):
            print(f"kept the draft there is  0x{e['addr']}  ({old['similarity']}% against {new['similarity'] or 0}%)")
            if kept:
                src.unlink()
            return None, True
    row = drafts.add(src, address, tag, note=(last.get("blocker") or "")[:110], replace=bool(old),
                     remove=bool(kept), rows=rows)
    if row["difference"] == "build fails":
        print(f"FILING FAILED 0x{e['addr']}: the text does not compile when filed; filed as 'build fails'")
        return row, False
    return row, True


def attempt_stats(q):
    """On which graded attempt the matches came, and how many graded attempts the run made: the figures an
    attempt budget is set from. Jobs try.py did not count (an older run) are left out."""
    jobs = [a for e in q for a in e["attempts"] if "graded" in a]
    on = Counter(a["matched_on"] for a in jobs if a.get("outcome") == "match" and a.get("matched_on"))
    shown = {str(k): on[k] for k in sorted(on)}
    refs = Counter(("with a reference" if e.get("refs") else "without a reference", e["status"]) for e in q
                   if e["attempts"] and "refs" in e)
    out = {"matched_on_attempt": shown,
           "graded_attempts": sum(len(a["graded"]) for a in jobs),
           "references": {f"{k}/{s}": c for (k, s), c in sorted(refs.items())}}
    early = [a for a in jobs if a.get("ended_early")]
    if early:   # jobs try.py ended under the run's early-stop line, and the attempts their budgets had left
        out["ended_early"] = {"jobs": len(early),
                              "attempts_not_spent": sum(max(0, a.get("budget", 0) - len(a["graded"])) for a in early)}
    # a text the worker left ungraded once its budget was spent, which filing graded as a match: on its own line,
    # never inside the counts above (it is a draft until drafts.py promote lands it)
    late = [f"0x{e['addr']}" for e in q if usage.status_of(e) == "matched" and e["status"] != "matched"]
    if late:
        out["filed_as_match_not_landed"] = late
    return out


def stats(q):
    """Print stats_data(q) as one JSON line."""
    print(json.dumps(stats_data(q), default=dict))


def stats_data(q):
    """Counts by the queue's status (the workers' word, land's regrade), by model and outcome, and by tier, as
    before. Beside them, on their own: each function whose filed grade (coord.py file) is not its worker's outcome
    (`filed_grade_differs`), the matches among them (`filed_as_match_not_landed`), and the status counts with the
    filed grades taken (`status_with_filed_grades`). finish.py's pull request body reads it."""
    st = Counter(e["status"] for e in q)
    att = Counter((a["model"], a["outcome"]) for e in q for a in e["attempts"])
    tiers = {}
    for e in q:
        t = tiers.setdefault(e["tier"] + ("/prior" if e["prior"] else ""), Counter())
        t[e["status"]] += 1
    moved = {f"0x{e['addr']}": f"{e['attempts'][-1].get('outcome')} -> {e['filed']['difference']}" for e in q
             if "filed" in e and e["attempts"] and usage.status_of(e) != e["status"]}
    extra = {"filed_grade_differs": moved, "status_with_filed_grades": Counter(usage.status_of(e) for e in q)} \
        if moved else {}
    held = {f"0x{e['addr']}": e.get("held", "") for e in q if e["status"] == "held"}
    if held:   # matches land held back, counted apart from `failed`
        extra["held"] = held
    return {"status": dict(st), "attempts": {f"{m}/{o}": c for (m, o), c in att.items()},
            "tiers": {k: dict(v) for k, v in tiers.items()}, **attempt_stats(q),
            **{k: dict(v) if isinstance(v, Counter) else v for k, v in extra.items()}}


def main():
    cmd = sys.argv[1]
    if cmd == "file" and "--tag" not in sys.argv:
        sys.exit("coord.py file --tag <run name>")
    if cmd in ("finish", "body"):   # steps 5 to 11 and the pull request body: finish.py, not a verifier file
        import finish
        return finish.main(sys.argv[1:], stats_data)
    q = load()
    if cmd in ("record", "wave", "land", "file"):
        n = record(q)
        # only the coordinator knows that every worker it started has returned: it says so with --ended
        r = recover(q) if "--ended" in sys.argv else 0
        save(q)
        if cmd == "record":
            print(f"recorded {n}" + (f", rebuilt {r} from try.py's count" if r else ""))
            return 0
    if cmd == "wave":
        per = int(sys.argv[sys.argv.index("--per-worker") + 1]) if "--per-worker" in sys.argv else None
        spent = spend_line(q)   # (--past-stop-line, of the old halting line, is accepted and ignored)
        if spent:
            print(spent, file=sys.stderr)
        jobs = wave(q, int(sys.argv[2]), per)
        save(q)
        for j in jobs:
            print(json.dumps(j))
        waiting = sum(1 for e in q if e["status"] == "queued")
        if not jobs:
            print(f"NO JOB NOW: {waiting} queued functions wait on units with a job still running" if waiting
                  else "QUEUE EMPTY")
    elif cmd == "reset-running":
        for e in q:
            if e["status"] == "running":
                e["status"] = "queued"
                e.pop("running_model", None)
        save(q)
    elif cmd == "stats":
        stats(q)
    elif cmd == "land":
        return land(q, sys.argv[sys.argv.index("--tag") + 1] if "--tag" in sys.argv else None,
                    base=sys.argv[sys.argv.index("--base") + 1] if "--base" in sys.argv else "origin/main")
    elif cmd == "file":
        code = file_drafts(q, sys.argv[sys.argv.index("--tag") + 1])
        save(q)   # each filed row's grade (`filed`), which stats and usage.py count
        return code
    else:
        sys.exit(__doc__)
    return 0


if __name__ == "__main__":
    sys.exit(main())
