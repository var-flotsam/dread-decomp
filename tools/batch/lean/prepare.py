#!/usr/bin/env python3
"""Lean run: work queue and per-function context (run once in the run's worktree, from origin/main).

  prepare.py --sample 50            stratified test sample (seeded)
  prepare.py --all [--min 24] [--max 2000] [--order nearest] [--top N]
                                    the pool: every remaining status-U function from --min up to --max bytes
                                    (--max 0: no upper bound), any unit, past the admission line (below); with
                                    --top N only the first N in the queue's order. `--all --order nearest --top
                                    100` is a batch: the 100 functions most like matched code, of any size the
                                    band allows (the owner's decision 2 of 2026-12-15: any U function, ranked
                                    by similarity; no unit or class of its own, no 400-byte shape)
  prepare.py --addrs FILE [--model sonnet --budget 3]
                                    exactly the addresses in FILE (one hex address per line, or a CSV with an
                                    `address` column, such as a ranking's top40.csv; still-U functions not
                                    defined in src/ only); the options go to build/lean/config.json, which
                                    coord.py follows for every job
  --order size|nearest|given        the queue's order. size (the default): small functions first, then large,
                                    prior failures last within each tier, then by size. nearest: prior failures
                                    last, then by the best `lined` score against a matched hand-written function
                                    (similar.Index.search: the shortlist without the clean-file filter or the
                                    0.45 floor; 0 with no candidate), highest first, size breaking ties. Each
                                    entry records its score as `nearest` {lined, ref} whenever the index is built.
                                    given (with --addrs): the order the file lists them in, nothing moved
  prepare.py --drafts DIR [DIR...]  the still-U functions that have a draft DIR/<addr>.cpp or DIR/fn_<addr>.cpp;
                                    each draft is copied to build/lean/drafts/ and the worker starts from it
  --effort high                     the Agent effort for every job (config.json)
  --ghidra                          save Ghidra's view of each function to build/lean/ghidra/<addr>.txt (read-only
                                    reference for the worker; build/ is never committed). Off by default. Sequential:
                                    Ghidra's project admits one process, so workers must not run tools/ghidra
                                    themselves. Each function has GHIDRA_SECONDS; one that fails or runs past them
                                    is left without a view, with a line saying so, and prepare goes on (batch D's
                                    prepare waited 68 minutes on a decompiler that could not start)
  --prior GLOB                      results/*.json files of an earlier run: its best score and blocker go into
                                    the brief of a function it did not match
  --refs N                          reference matches per function (default 3; 0: none): the hand-written functions
                                    that already match and look most like it, with their source, at the end of its
                                    context (similar.py)
  --from-src                        with --addrs: the last mile. Takes functions already in src/ that do not match
                                    (status M, defined in exactly one file, not under a generated directory of
                                    src/, which is regenerated and never edited by hand) instead of status-U ones.
                                    The target is that file, edited in place; the context opens with `ALREADY IN
                                    src/`, then the file's text and its difference from the original now
                                    (trymatch, graded at prepare time), and the worker follows worker.md, "A target
                                    already in src/". The M line is no longer parked (the 2026-12-15 audit, section
                                    2.11): a last-mile batch of majors is an ordinary lean batch
                                    (tools/batch/README.md, "Batches"), paced like any other; the pilot's 16 queued
                                    jobs that never ran (#913) go first (COORDINATOR.md, step 2)
  --minors                          with --from-src: status m functions too, but never one with a `proved` verdict
                                    (verified equivalent: its match is the permuter's, tools/permute.py, not a
                                    model's). The minors' line is still parked, with its own recipe and stop rule
                                    (docs/reference.md, "The minors' last mile"): a run with --minors is the
                                    owner's call, not a batch of the "Batches" shape
  --no-prior-drafts                 leave out the prior attempts below
  --prior-draft-chars N             the most characters of a prior attempt's text in a context (default 6000)
  --stop-usd-per-kb X --stop-after N
                                    the reference line coord.py wave prints the run's spend figure beside (default
                                    5.00 API-equivalent dollars per matched KB, once 20 functions have an attempt);
                                    a figure, never a halt. config.json also records when the run started, which
                                    is where usage.py starts reading worker transcripts
  --admit-lined X                   the admission line (below; default 0.35); the coordinator's choice, lower or
                                    higher
  --admit-all                       queue every function asked for, past the admission line
  --base REF                        the branch the run goes into (default origin/main): another worktree's run
                                    whose work is not in it yet is live (below)
  --retry-at S                      coord.py's Opus retry goes to a Sonnet non-match whose best is at least S%
                                    (default 75; config.json `retry_at`)
  --early-stop-after N --early-stop-under S
                                    try.py ends a job whose best after N graded attempts is under S% (config.json
                                    `early_stop`); off unless both are given. Set them from outcomes.py's
                                    "Early stop" table, not by guess
  --escalate-at S --escalate-budget M
                                    with --model sonnet: a Sonnet job that did not match and whose best graded
                                    score is at least S% gets one Opus job of M attempts (config.json
                                    `escalate`; coord.py plan()); off unless both are given, so a one-model run
                                    stays one job a function. The tiered recipe (no --model) escalates already,
                                    by --retry-at. Set S from outcomes.py's "Retry" and "Models" tables

Admission (#1184). A function with no reference match (similar.py: no `alike`, `names` or `slot` reference) and a
best `lined` score under the line (--admit-lined, 0.35 by default) does not enter the queue: jobs in which
nothing matched took 56% of the money in the runs that report it, and these are the functions such jobs are made
of. The default is set from the runs' own record (outcomes.py over 26 local run folders, 2026-12-10): functions
with no reference match and a score under 0.30 matched 0 of 113; a line at 0.35 would have kept out 160
functions, lost 3 matches and saved 514 graded attempts, where 0.50 would have lost 43 (of 187). The config
records the line used (`admission`). The coordinator may pass any line, or --admit-all, and may top a short queue
up from further down a ranked pool (--top counts the functions admitted; the 2026-12-15 audit, A91). Each
function kept out is listed in build/lean/refused.csv (address, size, unit, lined, the nearest matched function),
and prepare.py's last line counts them. Not applied to --from-src or --drafts, which start from a text that
already exists. outcomes.py, "Admission", shows what each line would have kept out of the recorded runs and the
matches among them; move the default when it says so.

Another run's functions (the 2026-12-15 audit, A94: seven functions were worked by two runs at once). A function
in the build/lean/queue.json of another worktree of this repository (`git worktree list`) whose run is live is
left out, with a line for each one an --addrs file names and a count otherwise. A run is live while its queue
has a function queued or running, its worktree has uncommitted changes, or its HEAD is not in --base yet (its
pull request not merged). The same file reached through two worktrees (a build/ junction) is read once, and this
worktree's own queue, which this run replaces, is not read.

Writes build/lean/queue.json (one entry per function: addr, size, tier, target file, prior attempt) and
build/lean/ctx/<addr>.txt (annotated disassembly + headers that already declare its symbols + a prior attempt +
reference matches). The kit runs in place from tools/batch/lean/; everything it writes is under build/lean/ of the
worktree.

A prior attempt. By default a function with a draft (a row in drafts/index/) gets that draft's text in its context,
headed by its recorded difference (operations, control flow, calls, registers or order, build fails), its
similarity and its note, and marked as a non-matching attempt to improve on, not a reference (the run of
2026-12-01 queued 98 functions, 94 of which had a draft their workers never saw). The text is bounded: at most
--prior-draft-chars characters (default 6000, about 1,500 tokens), cut at a line with a note saying how much
was left out; the file's own path is given for the rest. Not for a function --drafts already starts from.

The tools. A run grades with the committed tools, whatever commit it is on: coord.py land and finish refuse while
anything under tools/ differs from the commit (verifiers.py). prepare.py no longer records the verifier files'
hashes, so a run may merge main and grade with the tools it brings (the 2026-12-15 audit, A58).
"""
import argparse
import csv
import glob
import importlib
import json
import os
import random
import re
import subprocess
import sys
import time
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
OUT = ROOT / "build" / "lean"
sys.path.insert(0, str(ROOT / "tools"))
import context  # noqa: E402  (this folder)
import similar  # noqa: E402  (this folder)
import tu_map  # noqa: E402
import vtables  # noqa: E402

PRIOR_DRAFT_CHARS = 6000
ADMIT_LINED = 0.35   # the default admission line (module docstring, "Admission")
GHIDRA_SECONDS = 120   # --ghidra: the most one function's Ghidra view may take
LIVE = ("queued", "running")   # queue statuses that keep another worktree's run live


ORDERS = ("size", "nearest", "given")


def tier(size):
    return "small" if size <= 600 else "large"


def read_addresses(text):
    """The addresses an --addrs file lists: one hex address per line (`0x` and `fn_` optional), or a CSV whose
    header has an `address` column (tools that rank functions write one, e.g. a pilot's top40.csv)."""
    lines = [ln for ln in text.splitlines() if ln.strip()]
    if lines and "address" in [c.strip() for c in lines[0].split(",")]:
        rows = csv.DictReader(lines)
        tokens = [r["address"] for r in rows if (r.get("address") or "").strip()]
    else:
        tokens = text.split()
    return [int(t.strip().replace("fn_", ""), 16) for t in tokens]


def sort_entries(entries, order="size", given=None):
    """The queue's order. `size` (the default): small functions first, then large; a function a prior run did
    not match after the others of its tier; then by size. `nearest`: prior failures last as well, then by the
    best `lined` score against a matched hand-written function (the entry's `nearest`, similar.Index.search),
    highest first; size breaks ties. The score predicted a match better than size or tier in 10,063 recorded
    attempts (AUC 0.71 against 0.50), so the tiers are not kept. `given`: the order of `given`, the addresses
    as the --addrs file lists them (its first place for one listed twice), prior failures and all."""
    if order == "given":
        place = {}
        for i, x in enumerate(given or []):
            place.setdefault(x, i)
        entries.sort(key=lambda e: place.get(int(e["addr"], 16), len(place)))
    elif order == "nearest":
        entries.sort(key=lambda e: (e["prior"] is not None, -(e.get("nearest") or {}).get("lined", 0.0), e["size"]))
    else:
        entries.sort(key=lambda e: (e["tier"] != "small", e["prior"] is not None, e["size"]))
    return entries


def admitted(e, refs, line):
    """Whether a function enters the queue: it has a reference match (`refs`, similar.Index.search's), or its best
    `lined` score (the entry's `nearest`) is at least `line`."""
    return bool(refs) or (e.get("nearest") or {}).get("lined", 0.0) >= line


def admit(entries, found, line):
    """(the entries admitted, the entries kept out) by admitted(); `found`: address -> its reference matches."""
    kept, out = [], []
    for e in entries:
        (kept if admitted(e, found.get(e["addr"]), line) else out).append(e)
    return kept, out


def write_refused(out, path):
    """build/lean/refused.csv: the functions admission kept out, with what decided it."""
    with path.open("w", newline="", encoding="utf-8") as fh:
        w = csv.writer(fh, lineterminator="\n")
        w.writerow(["address", "size", "unit", "lined", "nearest_ref"])
        for e in out:
            n = e.get("nearest") or {}
            w.writerow([f"0x{e['addr']}", e["size"], e["unit"], n.get("lined", 0.0),
                        f"0x{n['ref']}" if n.get("ref") else ""])


def worktrees(text):
    """[(path, HEAD commit or None)] from `git worktree list --porcelain`."""
    out = []
    for block in text.replace("\r\n", "\n").split("\n\n"):
        path = head = None
        for line in block.splitlines():
            if line.startswith("worktree "):
                path = Path(line[len("worktree "):].strip())
            elif line.startswith("HEAD "):
                head = line[len("HEAD "):].strip()
        if path is not None:
            out.append((path, head))
    return out


def live_queues(root=ROOT, base="origin/main", git=None):
    """{address: the worktree's folder name} of the functions in another live run's queue (module docstring,
    "Another run's functions"). `git(args, cwd)`: (exit status, stdout), subprocess by default."""
    def run_git(args, cwd):
        # GIT_OPTIONAL_LOCKS=0: `git status` in another session's worktree never takes its index.lock to refresh it
        r = subprocess.run(["git", *args], cwd=cwd, capture_output=True, text=True,
                           env={**os.environ, "GIT_OPTIONAL_LOCKS": "0"})
        return r.returncode, r.stdout
    git = git or run_git
    code, listed = git(["worktree", "list", "--porcelain"], root)
    if code != 0:
        return {}
    seen = {(Path(root) / "build" / "lean" / "queue.json").resolve()}
    out = {}
    for path, head in worktrees(listed):
        queue = path / "build" / "lean" / "queue.json"
        try:
            if not queue.is_file() or queue.resolve() in seen:
                continue
            seen.add(queue.resolve())
            entries = json.loads(queue.read_text(encoding="utf-8"))
        except (OSError, ValueError):
            continue
        if not isinstance(entries, list):
            continue
        live = any(isinstance(e, dict) and e.get("status") in LIVE for e in entries)
        if not live and head:
            live = git(["merge-base", "--is-ancestor", head, base], root)[0] != 0
        if not live:
            code, dirty = git(["status", "--porcelain", "--untracked-files=no"], path)
            live = code != 0 or bool(dirty.strip())
        if not live:
            continue
        for e in entries:
            try:
                out.setdefault(int(str(e["addr"]), 16), path.name)
            except (KeyError, TypeError, ValueError):
                continue
    return out


def draft_index(root=ROOT):
    """{address: its draft's row} (drafts/index/, tools/dread/drafts_index.py), or {} without the folder."""
    from dread import drafts_index
    return {int(r["address"], 16): r for r in drafts_index.read(drafts_index.directory(root)) if r.get("address")}


def prior_draft(row, root=ROOT, limit=PRIOR_DRAFT_CHARS):
    """(context lines, the queue entry's `draft`) for a draft's row (drafts/index/), or ([], None) when its file is
    missing. The text is cut at a line boundary to at most `limit` characters."""
    path = Path(root) / row["file"]
    try:
        text = path.read_text(encoding="utf-8", errors="replace")
    except OSError:
        return [], None
    meta = {"file": row["file"], "difference": row.get("difference", ""), "similarity": row.get("similarity", "")}
    head = [f"A prior attempt that did NOT match: {row['file']} (difference: {meta['difference'] or 'n/a'}; "
            f"similarity {meta['similarity'] or '?'}%; run {row.get('from') or '?'}).",
            "It is an earlier non-matching try to improve on, not a reference: where it and the disassembly part, "
            "the disassembly is right." + (f" Its note: {row['note']}" if row.get("note") else ""),
            "----- prior attempt -----"]
    body = text if len(text) <= limit else text[:limit].rsplit("\n", 1)[0]
    lines = head + body.rstrip("\n").splitlines()
    if len(body) < len(text):
        lines.append(f"[... {len(text) - len(body)} more characters not shown; the whole text is {row['file']}]")
        meta["cut"] = True
    lines.append("----- end of the prior attempt -----")
    return lines, meta


IN_SRC = "ALREADY IN src/"   # the first words of a --from-src context; worker.md, "A target already in src/"
SRC_STATUSES = ("M",)          # the last mile the 2026-12-15 audit unparked (section 2.11): majors only
MINOR = "m"                    # only with --minors, and never a proved one (last_mile())


def proved_addresses() -> frozenset[int]:
    """The functions with a `proved` verdict under today's rules (tools/equiv_test.py's addresses_with): verified
    equivalent, tier 2, whose match is the permuter's to find, not a model's (CLAUDE.md, "Purpose and completion", proof tiers)."""
    import equiv_test
    return equiv_test.addresses_with(equiv_test.PROVED)


def last_mile(want, funcs, where, minors=False, proved=frozenset()):
    """(the functions of `want` a --from-src run takes, a line for each it leaves out). It takes a function of status
    M (with `minors`, also an m that is not in `proved`) defined in exactly one src/ file (`where`: defining_files())
    outside the generated directories, which are never edited by hand (CLAUDE.md, "Generated sources")."""
    import progress
    generated = tuple(f"src/{d}/" for d in sorted(progress.GENERATED_DIRS))
    work, out = [], []
    for x in sorted(want):
        status = funcs.get(x, (0, 0, "?"))[2]
        files = where.get(x, ())
        if status == MINOR and not minors:
            why = ("status m: the minors' line is parked (its own recipe and stop rule; a proved one is the "
                   "permuter's); --minors takes an unproved one")
        elif status == MINOR and x in proved:
            why = "status m with a proved verdict: verified equivalent, its match is the permuter's (tools/permute.py)"
        elif status not in SRC_STATUSES and status != MINOR:
            why = f"--from-src takes a function of status M (status {status})"
        elif len(files) != 1:
            why = f"--from-src takes a function defined in exactly one src/ file ({len(files)} files)"
        elif next(iter(files)).startswith(generated):
            why = f"defined in a generated source ({next(iter(files))}), which is regenerated, never edited by hand"
        else:
            work.append(x)
            continue
        out.append(f"prepare: 0x{x:x} left out: {why}")
    return work, out


def defining_files(defs):
    """{address: the src/ files whose lines in `defs` (git grep -n output, `file:line:text`) define fn_<address>}."""
    found = {}
    for ln in defs.splitlines():
        parts = ln.split(":", 2)
        if len(parts) < 3:
            continue
        for m in re.finditer(r"\bfn_([0-9a-f]{10})\(", parts[2]):
            found.setdefault(int(m.group(1), 16), set()).add(parts[0])
    return found


def in_src_lines(path, text, diff, limit=PRIOR_DRAFT_CHARS):
    """The context's opening block for a --from-src target: what to do, the file's text (cut at a line to at most
    `limit` characters, the whole being the file itself) and its difference from the original now."""
    body = text if len(text) <= limit else text[:limit].rsplit("\n", 1)[0]
    lines = [f"{IN_SRC}: this function is already in {path} and does not match. Edit that file in place, the target "
             "function only, and follow worker.md, \"A target already in src/\".",
             "----- the current text -----", *body.rstrip("\n").splitlines()]
    if len(body) < len(text):
        lines.append(f"[... {len(text) - len(body)} more characters not shown; read {path} for the rest]")
    lines += ["----- end of the current text -----", "",
              "Its difference from the original now (graded when the batch was prepared; not one of your attempts):",
              *(diff.rstrip("\n").splitlines() or ["(no grade)"]), ""]
    return lines


def current_diff(path, address):
    """trymatch's short output for the file as it is (try.py's `shown`), graded outside any job's count, and the
    function's (score, KIND, match)."""
    grader = importlib.import_module("try")
    p = subprocess.run([sys.executable, str(ROOT / "tools" / "trymatch.py"), "--version", "2.1.0", path, "-v",
                        "--obj-dir", str(OUT / "obj" / f"prep_{Path(path).stem}")],
                       cwd=ROOT, capture_output=True, text=True)
    lines = (p.stdout + p.stderr).splitlines()
    return (grader.shown(lines, p.returncode), *grader.grade_of(lines, f"{address:x}", p.returncode))


def main():
    ap = argparse.ArgumentParser()
    g = ap.add_mutually_exclusive_group(required=True)
    g.add_argument("--sample", type=int)
    g.add_argument("--all", action="store_true")
    g.add_argument("--addrs", type=Path)
    g.add_argument("--drafts", type=Path, nargs="+")
    ap.add_argument("--effort", help="Agent effort for every job, e.g. high")
    ap.add_argument("--ghidra", action="store_true")
    ap.add_argument("--model", choices=("sonnet", "opus"),
                    help="one model for every job (no retries unless --escalate-at); default: coord.py's tiers. Workers are Sonnet or "
                         "Opus, not Fable (owner, 2026-12-01)")
    ap.add_argument("--stop-usd-per-kb", type=float, default=5.00,
                    help="the reference line coord.py wave prints the spend figure beside: API-equivalent dollars "
                         "per matched KB (usage.py); never a halt")
    ap.add_argument("--stop-after", type=int, default=20,
                    help="functions with a recorded attempt before wave prints the spend figure")
    ap.add_argument("--budget", type=int, default=3)
    ap.add_argument("--min", type=int, default=24, help="with --all: the smallest function, in bytes (default 24)")
    ap.add_argument("--max", type=int, default=2000,
                    help="with --all: the largest function, in bytes (default 2000; 0: no upper bound)")
    ap.add_argument("--top", type=int, help="keep only the first N admitted functions in the queue's order")
    ap.add_argument("--base", default="origin/main",
                    help="the branch the run goes into: another worktree's run not in it yet is live (default "
                         "origin/main)")
    ap.add_argument("--prior", default="")
    ap.add_argument("--refs", type=int, default=3, help="reference matches per function (0: none)")
    ap.add_argument("--order", choices=ORDERS, default="size",
                    help="queue order: size (small first, the default), nearest (best match to a matched function "
                         "first) or given (the order of the --addrs file)")
    ap.add_argument("--from-src", action="store_true",
                    help="with --addrs: functions already in src/ that do not match (status M; not in a generated "
                         "source), edited in place")
    ap.add_argument("--minors", action="store_true",
                    help="with --from-src: also status m functions without a proved verdict (the minors' line, "
                         "parked: the owner's call)")
    ap.add_argument("--no-prior-drafts", action="store_true",
                    help="leave a function's draft (a row in drafts/index/) out of its context")
    ap.add_argument("--prior-draft-chars", type=int, default=PRIOR_DRAFT_CHARS,
                    help="the most characters of a prior attempt's text in a context")
    ap.add_argument("--seed", type=int, default=1109)
    ap.add_argument("--per-worker", type=int, default=10,
                    help="functions of one unit per worker (coord.py wave); 1 for one worker per function")
    ap.add_argument("--admit-lined", type=float, default=ADMIT_LINED,
                    help="a function with no reference match enters the queue only with a best lined score at least "
                         f"this (default {ADMIT_LINED:g})")
    ap.add_argument("--admit-all", action="store_true",
                    help="no admission line: every function asked for is queued")
    ap.add_argument("--retry-at", type=float, default=75,
                    help="coord.py's Opus retry goes to a Sonnet non-match whose best is at least this (default 75)")
    ap.add_argument("--early-stop-after", type=int,
                    help="with --early-stop-under: try.py ends a job after this many graded attempts ...")
    ap.add_argument("--early-stop-under", type=float,
                    help="... when its best score is under this (percent); outcomes.py's Early stop table sets it")
    ap.add_argument("--escalate-at", type=float,
                    help="with --model sonnet and --escalate-budget: a Sonnet non-match whose best is at least this "
                         "(percent) gets one Opus job ...")
    ap.add_argument("--escalate-budget", type=int, help="... of this many attempts (off unless both are given)")
    a = ap.parse_args()
    if (a.early_stop_after is None) != (a.early_stop_under is None):
        sys.exit("prepare: --early-stop-after and --early-stop-under go together")
    if (a.escalate_at is None) != (a.escalate_budget is None):
        sys.exit("prepare: --escalate-at and --escalate-budget go together")
    if a.escalate_at is not None:
        if a.model != "sonnet":
            sys.exit("prepare: --escalate-at goes with --model sonnet (the tiered recipe, with no --model, already "
                     "gives a close Sonnet non-match one Opus job: --retry-at)")
        if not 0 < a.escalate_at <= 100 or a.escalate_budget < 1:
            sys.exit("prepare: --escalate-at is a score over 0 and at most 100, --escalate-budget at least 1")
    if a.top is not None and a.top < 1:
        sys.exit("prepare: --top is at least 1")
    OUT.mkdir(parents=True, exist_ok=True)
    funcs = context.load_functions()
    if a.from_src and not a.addrs:
        sys.exit("prepare: --from-src takes the functions an --addrs file lists")
    if a.minors and not a.from_src:
        sys.exit("prepare: --minors goes with --from-src")
    if a.order == "given" and not a.addrs:
        sys.exit("prepare: --order given keeps the order of an --addrs file")
    defs = subprocess.run(["git", "grep", "-nE", r"^[A-Za-z].*\bfn_[0-9a-f]{10}\(.*\)\s*(const\s*)?\{?$", "--",
                           "src", ":!src/lifted"], cwd=ROOT, capture_output=True, text=True).stdout
    where = defining_files(defs)
    defined = set(where)
    prior = {}
    for p in glob.glob(a.prior) if a.prior else []:
        found = json.load(open(p, encoding="utf-8"))
        for r in found if isinstance(found, list) else [found]:
            ad = str(r.get("addr", "")).replace("0x", "").replace("fn_", "")
            if r.get("outcome") != "match":
                prior[ad] = {"outcome": r.get("outcome"), "best": r.get("best_similarity") or r.get("best") or 0,
                             "blocker": r.get("blocker", "")}
    draft_src = {}
    for d in a.drafts or []:
        for f in d.glob("*.cpp"):
            try:
                draft_src[int(f.stem.replace("fn_", ""), 16)] = f
            except ValueError:
                pass
    listed = read_addresses(a.addrs.read_text(encoding="utf-8")) if a.addrs else []
    if a.addrs or a.drafts:
        want = set(listed) if a.addrs else set(draft_src)
        if a.from_src:
            work, left = last_mile(want, funcs, where, a.minors, proved_addresses() if a.minors else frozenset())
            for line in left:
                print(line)
            targets = sorted({f for x in work for f in where[x]})
            dirty = subprocess.run(["git", "status", "--porcelain", "--", *targets], cwd=ROOT, capture_output=True,
                                   text=True) if targets else None
            if dirty is not None and (dirty.returncode or dirty.stdout.strip()):
                # coord.py finish puts the committed text back in a target that did not match: a change made
                # before the run would be lost with it
                sys.exit("prepare: --from-src targets with uncommitted changes (commit or undo them first):\n  "
                         + (dirty.stdout.strip() or dirty.stderr.strip()).replace("\n", "\n  "))
        else:
            work = [x for x in want if funcs.get(x, (0, 0, ""))[2] == "U" and x not in defined]
    else:
        work = [x for x, (sz, _, st) in funcs.items() if st == "U" and a.min <= sz and (not a.max or sz <= a.max)
                and x not in defined]
    taken = live_queues(ROOT, a.base)
    shared = [x for x in work if x in taken]
    if shared:
        for x in sorted(shared) if a.addrs or a.drafts else []:
            print(f"prepare: 0x{x:x} left out: the live run in {taken[x]} has it in its queue")
        work = [x for x in work if x not in taken]
    cfg = ({"model": a.model, "budget": a.budget, "effort": a.effort, "ghidra": a.ghidra, "refs": a.refs} if a.model
           else {"effort": a.effort, "ghidra": a.ghidra, "refs": a.refs})
    cfg["per_worker"], cfg["order"] = a.per_worker, a.order
    cfg["stop_usd_per_kb"], cfg["stop_after"] = a.stop_usd_per_kb, a.stop_after
    cfg["started"] = time.time()   # usage.py reads the worker transcripts written after this
    cfg["prior_drafts"] = not a.no_prior_drafts
    cfg["from_src"] = a.from_src
    off = "admit-all" if a.admit_all else "from-src" if a.from_src else "drafts" if a.drafts else None
    admission = off is None
    cfg["admission"] = {"lined": a.admit_lined} if admission else {"lined": None, "off": off}
    cfg["retry_at"] = a.retry_at
    if a.early_stop_after is not None:
        cfg["early_stop"] = {"after": a.early_stop_after, "under": a.early_stop_under}
    if a.escalate_at is not None:
        cfg["escalate"] = {"at": a.escalate_at, "budget": a.escalate_budget}
    (OUT / "config.json").write_text(json.dumps(cfg), encoding="utf-8")

    units = tu_map.load_map()
    starts = tu_map.unit_starts(units)
    entries = []
    for x in work:
        u = tu_map.find_unit(units, x, starts)
        if u is None:
            continue
        d = tu_map.source_folder(u)
        hints = u["class_hint"].split(";") if u["class_hint"] else []
        ad = f"{x:x}"
        entries.append({"addr": ad, "size": funcs[x][0], "tier": tier(funcs[x][0]), "unit": int(u["index"]),
                        "hint": hints[0] if hints else "", "dir": f"src/{d}",
                        "file": f"src/{d}/{d.split('/')[-1]}_<What>_l{ad[-6:]}.cpp", "prior": prior.get(ad)})
        if a.from_src:
            entries[-1]["file"] = next(iter(where[x]))

    if a.sample:
        rng = random.Random(a.seed)
        fresh_small = [e for e in entries if e["tier"] == "small" and not e["prior"]]
        retry_small = [e for e in entries if e["tier"] == "small" and e["prior"] and e["prior"]["best"] >= 50]
        large = [e for e in entries if e["tier"] == "large"]
        n = a.sample
        k_retry = min(round(n * 0.2), len(retry_small))
        k_fresh = round(n * 0.6) - k_retry
        entries = (rng.sample(fresh_small, min(k_fresh, len(fresh_small))) + rng.sample(retry_small, k_retry) +
                   rng.sample(large, min(n - k_fresh - k_retry, len(large))))
    binary = context.Binary()
    index = (similar.Index(funcs, similar.definitions(), binary.read, siblings=vtables.sibling_map("2.1.0"))
             if a.refs or a.order == "nearest" or admission else None)
    found = {}   # address -> its reference matches, searched once
    if index:
        for e in entries:
            # admission asks whether any reference exists, so it searches as many as a context would show by default
            refs, best = index.search(int(e["addr"], 16), e["size"], a.refs or (3 if admission else 0))
            found[e["addr"]] = refs
            e["nearest"] = {"lined": best["lined"], "ref": f"{best['ref']:x}" if best["ref"] else None}
    refused = []
    if admission:
        entries, refused = admit(entries, found, a.admit_lined)
        write_refused(refused, OUT / "refused.csv")
    sort_entries(entries, a.order, listed)
    beyond = 0
    if a.top is not None and len(entries) > a.top:
        beyond, entries = len(entries) - a.top, entries[:a.top]

    (OUT / "ctx").mkdir(parents=True, exist_ok=True)
    hidx = context.header_index()
    drafts_by_address = {} if a.no_prior_drafts else draft_index(ROOT)

    def unit_of(address):
        u = tu_map.find_unit(units, address, starts)
        return u and int(u["index"])

    for e in entries:
        x = int(e["addr"], 16)
        asm, syms = binary.disasm(x, e["size"], funcs)
        decls = sorted({f'#include "{hidx[s][0]}"  // {hidx[s][1]}' for s in syms if s in hidx})
        e["name"] = context.inferred_name(x) or f"fn_{e['addr']}"
        txt = [f"{e['name']} (0x{e['addr']}, {e['size']} bytes), unit {e['unit']} hint '{e['hint']}'", "",
               "Disassembly (calls, globals, strings annotated; read only, never copy into src/):", asm]
        if decls:
            txt += ["", "Headers that already declare some of these symbols:", *decls]
        if a.from_src:
            text = (ROOT / e["file"]).read_text(encoding="utf-8", errors="replace")
            diff, score, kind, match = current_diff(e["file"], x)
            e["in_src"] = {"status": funcs[x][2], "score": score, "kind": kind, "match": match}
            txt = in_src_lines(e["file"], text, diff, a.prior_draft_chars) + txt
        elif x in drafts_by_address and x not in draft_src:
            lines, e["draft"] = prior_draft(drafts_by_address[x], ROOT, a.prior_draft_chars)
            if lines:
                txt += ["", *lines]
        if index and a.refs:
            refs = found[e["addr"]]
            e["refs"] = [{"addr": f"{r['addr']:x}", "kind": r["kind"], "lined": r["lined"], "named": r["named"]}
                         for r in refs]
            txt += ["", *similar.render(refs, lambda t: funcs[t][1] if t in funcs else context.global_label(t), unit_of,
                                        e["unit"], lambda ra, rs: binary.disasm(ra, rs, funcs)[0])]
        (OUT / "ctx" / f"{e['addr']}.txt").write_text("\n".join(txt) + "\n", encoding="utf-8")
    if draft_src:
        (OUT / "drafts").mkdir(parents=True, exist_ok=True)
        for e in entries:
            src = draft_src.get(int(e["addr"], 16))
            if src:
                (OUT / "drafts" / f"{e['addr']}.cpp").write_bytes(src.read_bytes())
    if a.ghidra:
        (OUT / "ghidra").mkdir(parents=True, exist_ok=True)
        for e in entries:
            why = ghidra_view(e["addr"], OUT / "ghidra" / f"{e['addr']}.txt")
            if why:
                print(f"prepare: no Ghidra view for {e['addr']} ({why}); its worker goes without one")
    for e in entries:
        e["status"] = "queued"
        e["attempts"] = []
    (OUT / "queue.json").write_text(json.dumps(entries, indent=1), encoding="utf-8")
    print(f"queue: {len(entries)} functions; tiers {dict(Counter(e['tier'] for e in entries))}; "
          f"with a prior failed attempt {sum(1 for e in entries if e['prior'])}; skipped as defined {len(defined)}"
          + (f"; with a reference match {sum(1 for e in entries if e.get('refs'))}" if a.refs else "")
          + ("" if a.no_prior_drafts else f"; with a prior draft {sum(1 for e in entries if e.get('draft'))}")
          + (f"; already in src/, edited in place {len(entries)} (matching as they are: "
             f"{sum(1 for e in entries if e['in_src']['match'])})" if a.from_src else "")
          + (f"; kept out by admission {len(refused)} (no reference match and lined under {a.admit_lined:g}: "
             "build/lean/refused.csv)" if admission else "; admission off")
          + (f"; in another live run's queue, left out {len(shared)}" if shared else "")
          + (f"; past --top {a.top}, left out {beyond}" if beyond else ""))


def ghidra_view(addr, path, seconds=GHIDRA_SECONDS):
    """Ghidra's view of one function into `path`; why there is none (a failure, or past `seconds`), else None."""
    cmd = [sys.executable, str(ROOT / "tools" / "ghidra" / "decompile.py"), "--version", "2.1.0", addr]
    try:
        r = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, timeout=seconds)
    except subprocess.TimeoutExpired:
        return f"Ghidra ran past {seconds} s"
    if "Ghidra decompilation" not in r.stdout:
        return (r.stdout or r.stderr).strip()[:200] or f"exit {r.returncode}"
    path.write_text(r.stdout, encoding="utf-8")
    return None


if __name__ == "__main__":
    main()
