#!/usr/bin/env python3
"""usage.py [<subagents dir>] [--json]: what a lean run's workers spent, per job and per result.

Reads the worker transcripts (~/.claude/projects/*/*/subagents/*.jsonl) written since the run was prepared
(build/lean/config.json, `started`), or only those in the directory given, and ties each to its functions
by the "Address: <addr> (<n> bytes)" lines of its brief and to their outcomes through build/lean/queue.json.

Each API request is counted once. Claude Code writes one transcript line per content block (thinking, text,
each tool call), and every line repeats the request's usage; summing lines, as this tool did until
2026-12-01, counts about 1.8 times the real figure. A request is known by its message id.

Prints, by model: jobs, requests, the start (the context of a job's first request: what a worker carries
before it reads anything) and the four meters. Then API-equivalent dollars at tools/name_batch.py's prices:
the total and its parts, the share the starts account for (written once, read on every later request), per
matched function, per matched KB (the stop line's unit, see coord.py wave), and the share spent on jobs where
nothing matched. Workers are subagents and run on the subscription, so the dollars compare runs; they are no
bill and never go in build/name_batch/ledger.csv. A job's final context, the figure the Agent tool reports,
is a measure of context, not of cost.

The stop line's figure counts as it did before 2026-12-05 (summary): every tied transcript over the KB of the
queue's `matched` functions. The coordinator's own transcript, when it is a subagent's, names the queue's
functions (it printed coord.py wave's briefs) and is tied like a worker's, so it is in that figure, as it was.
It is now known (by those briefs printed as JSON and by its Agent calls), and two labelled lines beside the
figure give the workers alone and the coordinator's overhead. Also beside it, never in the matched count: the
drafts coord.py file graded as a match that are not landed, and rebuilt (RECOVERED) matches coord.py land has
not graded again.

usage.py session [<transcript or session id> ...] [--kind K] [--base REF] [--since TIME] [--no-record] [--json]
[--list]: a session's cost since its last line, as the one line every pull request body carries (issue #1186;
.github/pull_request_template.md, "Cost"). With no argument it prices the session it runs in:
$CLAUDE_CODE_SESSION_ID's transcript when that is set, else the newest transcript of this repository's folder under
~/.claude/projects/ (or of any folder whose transcript names a working directory inside this repository). A
subagent shares its parent's CLAUDE_CODE_SESSION_ID, so when that session worked in another work tree than the one
this runs in (a worktree inside the parent's folder included), the no-argument form refuses rather than print the
parent's total: a worker passes its own transcript, which --list finds. A session's transcript is priced with its
subagents' (<session>/subagents/*.jsonl); a subagent's own transcript passed by path is priced alone. Each request is counted once across all the files.

Each request is priced for one branch only, and a branch's line is its total, so the merged lines add up to the true
cost from each session's first start onward (tools/daily.py sums them): a ledger, build/cost_line/ledger.json in the
main checkout (shared by every worktree), records which requests each line priced, for which branch (the branch's
upstream when it has one other than the base, else its name), and each transcript's dollars for it, by its absolute
path however it was typed (a relative key of an older ledger is made absolute where it resolves). A line leaves
out requests another branch's line priced: a worker's own pull request, or the session's line for an earlier one.
It adds the requests the ledger already gives its branch, read again from their transcripts or, for one that is
gone, from the dollars stored, so a second worker on a branch (a fix worker passing only its own transcript) prints
the branch's total, the first worker's included. Of new requests it prices only those after the session's last
request another line priced; when there is none, those after the branch was created (the time of its reflog's
creation entry), else after its first commit (the line says "since first commit"), unless --since gives the time;
with none of these it refuses. A subagent's transcript passed alone needs no start. Running it again on the same
branch gives the same line with anything new, so the line is replaced, never added to. A worker's requests after
its own line fall to its coordinator's next line. --no-record prints without writing the ledger (no folder, no
lock). A ledger that cannot be read is left as it is and nothing is priced. A "not known" line gives a short fixed
reason, never a path (it goes into a public body); the details go to standard error. Not handled: the ledger only
grows, and a branch renamed between two lines counts as two branches.

A request whose model is missing or not in tools/name_batch.py's PRICES is priced at the dearest rate there, and
the line says so beside that model ("(unpriced model, priced at the dearest rate)"). Prices past 200k tokens of
context are not modelled. --list prints this repository's session transcripts and the subagent transcripts that
are this shell's session's, work inside this worktree, or whose brief names it, newest first, with their first
user line. The line:

  Cost: $12.34 API-equivalent (kind: matching; opus-5-5 $11.80, sonnet-5-5 $0.54; 312 requests since
  2026-12-10 14:02 UTC, 4 transcripts; usage.py session, no bill). Bought: 4.2 KB matched (12 functions),
  20 functions read, 9 members named, 3 functions named.

What it bought is read from the tree against the merge base with --base (default origin/main), the working tree
included: matched, the functions that are `O` in data/functions/ now and were not (their size); read, the
functions of the sampled reads data/family_reads.csv gained (`pass` or `fail` rows whose family, scope, generator
commit, date and seed are new: a changed note is no new read); members named, the rows of
data/member_names.csv and data/class_members.csv that now give a real name where there was none or a
placeholder; functions named, the addresses data/names.csv gained. --kind (tools/dread/cost_line.py's KINDS, which
the template lists) says what the work was; by default matching when anything matched, else naming when anything
was named, else reading when anything was read, else other. tools/daily.py adds the lines of the merged pull
requests up by week and kind. The dollars compare work; they are no bill (sessions run on the subscription).
"""
import argparse
import csv
import datetime as dt
import io
import json
import os
import re
import statistics
import subprocess
import sys
import time
from collections import Counter, defaultdict
from pathlib import Path

KIT = Path(__file__).resolve().parent
ROOT = KIT.parents[2]
OUT = ROOT / "build" / "lean"
sys.path.insert(0, str(ROOT / "tools"))
from name_batch import PRICES, price_of  # noqa: E402
from dread import runlock  # noqa: E402
import changed_paths  # noqa: E402  (unquoted file lists)
from dread.cost_line import COST_LINE, KINDS  # noqa: E402,F401  (COST_LINE: what tools/daily.py reads back)

KEYS = ("input_tokens", "cache_creation_input_tokens", "cache_read_input_tokens", "output_tokens")
ADDRESS = re.compile(r"Address: ([0-9a-f]{10}) \((\d+) bytes\)")
# what a filed draft's grade (coord.py file: drafts/INDEX.csv's `difference`) counts as; any other is a failure
FILED_STATUS = {"match": "matched", "registers or order": "registers"}
AGENT_TOOLS = ("Agent", "Task")   # the tools that start a worker: only the coordinator calls them
PROJECTS = Path.home() / ".claude" / "projects"
# which requests each cost line priced, under the main checkout (ledger_path)
LEDGER = Path("build") / "cost_line" / "ledger.json"
UNPRICED = "(unpriced model, priced at the dearest rate)"
NO_MODEL = "no model id"
# the columns that make a family_reads.csv row a read of its own (its notes may change without a new read)
READ_KEY = ("family", "scope", "generator_commit", "date", "seed")
# a member name that is no name (CLAUDE.md, "Names")
PLACEHOLDER = re.compile(r"^(?:field_0x|unk_|vf_|pad_|Unk)")


def stop_line_matched(e: dict) -> bool:
    """Whether a function is among the matches the headline and the stop line count: the queue's `matched`, as
    before 2026-12-05, less a rebuilt (RECOVERED) match land has not graded again (before, such a job stayed
    `running`). A draft filing graded as a match is not among them (status_of; reported on its own)."""
    last = e["attempts"][-1] if e.get("attempts") else {}
    return e["status"] == "matched" and (not last.get("recovered") or bool(last.get("regraded")))


def beside_the_line(s: dict) -> list[str]:
    """The lines usage.py and coord.py's STOP LINE print beside the stop line's figure, each labelled: the workers
    alone, the coordinator's overhead, and the matches the figure leaves out."""
    out = []
    w, c = s.get("workers") or {}, s.get("coordinator") or {}
    if c.get("jobs"):
        per_kb = f"${w['usd_per_kb']:.2f}" if w.get("usd_per_kb") is not None else "no match yet"
        out.append(f"workers only (not the stop line's figure): {w['jobs']} jobs, ${w['usd']:.2f}, per matched KB "
                   f"{per_kb}")
        out.append(f"coordinator overhead (inside the stop line's figure, as before): {c['jobs']} transcript"
                   f"{'s' if c['jobs'] != 1 else ''} ({', '.join(c['models'])}), ${c['usd']:.2f}")
    f = s.get("filed_match") or {}
    if f.get("functions"):
        out.append(f"filed as match, not landed (not in the matched count): {f['functions']} function"
                   f"{'s' if f['functions'] != 1 else ''}, {f['kb']:.1f} KB; drafts.py promote lands them")
    if s.get("recovered_match"):
        out.append(f"rebuilt (RECOVERED) matches not yet graded again by coord.py land (not in the matched count): "
                   f"{s['recovered_match']}")
    return out


def status_of(e: dict) -> str:
    """The status a queue entry counts as: the grade coord.py file gave its text when it was filed as a draft (a
    worker whose budget was spent may leave a final text try.py never graded, and filing grades it), else the
    queue's status."""
    filed = e.get("filed")
    if filed:
        return FILED_STATUS.get(filed.get("difference"), "failed")
    return e["status"]


def message_text(message: dict) -> str:
    """The text of a user message: the brief, or a tool's result (a brief passed as a file arrives as the
    output of the command that printed it)."""
    def text(c):
        if isinstance(c, str):
            return c
        return " ".join(text(x.get("text", x.get("content", ""))) for x in c or [] if isinstance(x, dict))
    return text(message.get("content"))


def read_job(path: Path) -> dict | None:
    """One worker transcript: the functions its brief names ({addr: size}, from the first user message that
    names any), its model, and its requests' usage, one entry per request in order. None when no message
    names a function (not a lean worker). `coordinator` is True for the run's coordinator: it names the
    functions too (coord.py wave prints the briefs, as JSON with an "addrs" list) and it starts the workers
    (an Agent or Task call), which no worker does."""
    addrs, model, requests, index, coordinator = None, None, [], {}, False
    with open(path, encoding="utf-8", errors="replace") as f:
        lines = f.readlines()
    for line in lines:
        try:
            ev = json.loads(line)
        except json.JSONDecodeError:
            continue
        msg = ev.get("message") or {}
        if not addrs and ev.get("type") == "user":
            text = message_text(msg)
            addrs = {a: int(n) for a, n in ADDRESS.findall(text)}
            coordinator = coordinator or bool(addrs and '"addrs":' in text)
        if ev.get("type") == "assistant" and isinstance(msg.get("content"), list):
            coordinator = coordinator or any(isinstance(c, dict) and c.get("type") == "tool_use"
                                             and c.get("name") in AGENT_TOOLS for c in msg["content"])
        usage = msg.get("usage")
        if ev.get("type") != "assistant" or not usage:
            continue
        model = msg.get("model") or model
        key = msg.get("id") or ev.get("requestId") or ev.get("uuid")
        if key in index:  # another content block of the same request: the same usage again
            requests[index[key]] = usage
        else:
            index[key] = len(requests)
            requests.append(usage)
    if not addrs or not requests:
        return None
    return {"file": str(path), "addrs": addrs, "model": model, "requests": requests, "coordinator": coordinator}


def context(usage: dict) -> int:
    return sum(usage.get(k) or 0 for k in KEYS[:3])


def dollars(job: dict, rates: dict | None = None) -> dict:
    """API-equivalent dollars of one job, by part, at its model's prices (an unknown model at the dearest), or at
    `rates` when given."""
    p = rates or price_of(job["model"])
    out = Counter()
    for u in job["requests"]:
        split = u.get("cache_creation") or {}
        w1 = split.get("ephemeral_1h_input_tokens") or 0
        w5 = (u.get("cache_creation_input_tokens") or 0) - w1
        out["cache write"] += (w5 * p["cache_write_5m"] + w1 * p["cache_write_1h"]) / 1e6
        out["cache read"] += (u.get("cache_read_input_tokens") or 0) * p["cache_read"] / 1e6
        out["output"] += (u.get("output_tokens") or 0) * p["output"] / 1e6
        out["input"] += (u.get("input_tokens") or 0) * p["input"] / 1e6
    # the start is written once and then read by every later request of the job
    out["of which the start"] = context(job["requests"][0]) * (
        p["cache_write_5m"] + (len(job["requests"]) - 1) * p["cache_read"]) / 1e6
    out["total"] = out["cache write"] + out["cache read"] + out["output"] + out["input"]
    return out


def started() -> float:
    """When the run was prepared: config.json's `started`, else the file's own time, else never."""
    cfg = OUT / "config.json"
    if not cfg.exists():
        return 0.0
    try:
        return float(json.loads(cfg.read_text(encoding="utf-8")).get("started") or cfg.stat().st_mtime)
    except (ValueError, OSError):
        return cfg.stat().st_mtime


def transcripts(directory: Path | None = None, since: float | None = None) -> list[Path]:
    if directory is not None:
        return sorted(directory.glob("*.jsonl"))
    since = started() if since is None else since
    found = (Path.home() / ".claude" / "projects").glob("*/*/subagents/*.jsonl")
    return sorted(p for p in found if p.stat().st_mtime >= since)


def tied_jobs(queue: list[dict], paths: list[Path]) -> list[dict]:
    """The jobs among `paths` whose functions are all in the queue."""
    known = {e["addr"] for e in queue}
    jobs = []
    for p in paths:
        job = read_job(p)
        if job and set(job["addrs"]) <= known:
            jobs.append(job)
    return jobs


def summary(queue: list[dict], jobs: list[dict]) -> dict:
    """The run's figures. The headline (`jobs`, `matched`, `matched_kb`, `usd`, `usd_per_match`, `usd_per_kb`,
    `usd_no_match`, `models`) counts as it did before 2026-12-05, and `usd_per_kb` is what coord.py wave's stop
    line reads: every transcript in `jobs`, the coordinator's included when it is tied, over the KB of the queue's
    `matched` functions (stop_line_matched). Beside it, never in it: the workers alone (`workers`), the
    coordinator's overhead (`coordinator`), the functions filing graded as a match that are not landed
    (`filed_match`), and rebuilt (RECOVERED) matches land has not graded again (`recovered_match`)."""
    by_addr = {e["addr"]: e for e in queue}
    overhead = [j for j in jobs if j.get("coordinator")]
    matched = [e for e in queue if stop_line_matched(e)]
    kb = sum(e.get("size") or 0 for e in matched) / 1024
    usd = Counter()
    wasted = 0.0
    models = defaultdict(lambda: {"jobs": 0, "requests": [], "start": [], "last": [], **{k: 0 for k in KEYS},
                                  "usd": 0.0})
    for job in jobs:
        d = dollars(job)
        usd += d
        if not any(stop_line_matched(by_addr[a]) for a in job["addrs"]):
            wasted += d["total"]
        m = models[(job["model"] or "?").replace("claude-", "")]
        m["jobs"] += 1
        m["requests"].append(len(job["requests"]))
        m["start"].append(context(job["requests"][0]))
        m["last"].append(context(job["requests"][-1]))
        for u in job["requests"]:
            for k in KEYS:
                m[k] += u.get(k) or 0
        m["usd"] += d["total"]
    total = usd["total"]
    extra = sum(dollars(j)["total"] for j in overhead)
    filed = [e for e in queue if status_of(e) == "matched" and e["status"] != "matched"]
    rebuilt = [e for e in queue if e["status"] == "matched" and not stop_line_matched(e)]
    return {
        "jobs": len(jobs),
        "finished": sum(1 for e in queue if e["attempts"]),
        "matched": len(matched),
        "matched_kb": round(kb, 2),
        "usd": {k: round(v, 4) for k, v in usd.items()},
        "usd_per_match": round(total / len(matched), 4) if matched else None,
        "usd_per_kb": round(total / kb, 4) if kb else None,
        "usd_no_match": round(wasted, 4),
        "workers": {"jobs": len(jobs) - len(overhead), "usd": round(total - extra, 4),
                    "usd_per_kb": round((total - extra) / kb, 4) if kb else None},
        "coordinator": {"jobs": len(overhead), "models": sorted({(j["model"] or "?").replace("claude-", "")
                                                                 for j in overhead}),
                        "usd": round(extra, 4)},
        "filed_match": {"functions": len(filed), "kb": round(sum(e.get("size") or 0 for e in filed) / 1024, 2)},
        "recovered_match": len(rebuilt),
        "models": {name: {"jobs": m["jobs"],
                          "median_requests": statistics.median(m["requests"]),
                          "median_start": statistics.median(m["start"]),
                          "median_last": statistics.median(m["last"]),
                          **{k: m[k] for k in KEYS},
                          "usd": round(m["usd"], 4)}
                   for name, m in models.items()},
    }


def report(s: dict, line: float | None = None) -> str:
    c = s.get("coordinator") or {}
    out = [f"{s['jobs']} jobs tied to the queue" + (f" ({c['jobs']} of them the coordinator's own transcript)"
                                                     if c.get("jobs") else "") +
           f"; {s['finished']} functions finished, {s['matched']} matched ({s['matched_kb']:.1f} KB). Each request "
           "counted once."]
    for name, m in s["models"].items():
        out.append(f"  {name}: {m['jobs']} jobs, median {m['median_requests']:.0f} requests, median start "
                   f"{m['median_start']:,.0f} tokens, median last context {m['median_last']:,.0f}; cache reads "
                   f"{m['cache_read_input_tokens']:,}, cache writes {m['cache_creation_input_tokens']:,}, output "
                   f"{m['output_tokens']:,}, uncached input {m['input_tokens']:,}; ${m['usd']:.2f}")
    u = s["usd"]
    total = u.get("total") or 0.0
    if not total:
        return "\n".join(out + [f"  {x}" for x in beside_the_line(s)])
    share = {k: u.get(k, 0.0) / total for k in ("cache write", "cache read", "output", "input", "of which the start")}
    out.append(f"API-equivalent dollars (tools/name_batch.py's prices; no bill, not in the ledger): ${total:.2f}: "
               f"cache writes {share['cache write']:.0%}, cache reads {share['cache read']:.0%}, output "
               f"{share['output']:.0%}, uncached input {share['input']:.0%}; the starts {share['of which the start']:.0%}")
    per_kb = f"${s['usd_per_kb']:.2f}" if s["usd_per_kb"] is not None else "no match yet"
    per_match = f"${s['usd_per_match']:.2f}" if s["usd_per_match"] is not None else "no match yet"
    out.append(f"  the stop line's figure: per matched function {per_match}, per matched KB {per_kb}"
               + (f" (stop line ${line:.2f} per matched KB)" if line else ""))
    out += [f"  {x}" for x in beside_the_line(s)]
    out.append(f"  on jobs where nothing matched: ${s['usd_no_match']:.2f} ({s['usd_no_match'] / total:.0%})")
    return "\n".join(out)


def when_of(ev: dict) -> float | None:
    """A transcript line's time (its `timestamp`, ISO 8601), as seconds since the epoch; None when it has none."""
    ts = ev.get("timestamp")
    if not isinstance(ts, str):
        return None
    try:
        t = dt.datetime.fromisoformat(ts.replace("Z", "+00:00"))
    except ValueError:
        return None
    return (t if t.tzinfo else t.replace(tzinfo=dt.timezone.utc)).timestamp()


def requests_of(path: Path) -> list[tuple[str, str | None, dict, float | None]]:
    """(key, model, usage, time) of each API request in a transcript, once each, in order (the request's message id
    is its key: Claude Code writes one line per content block and every line repeats the request's usage; the time
    is its first line's)."""
    out, index = [], {}
    with open(path, encoding="utf-8", errors="replace") as f:
        for line in f:
            try:
                ev = json.loads(line)
            except json.JSONDecodeError:
                continue
            if not isinstance(ev, dict) or ev.get("type") != "assistant":
                continue
            msg = ev.get("message") or {}
            usage = msg.get("usage") if isinstance(msg, dict) else None
            if not usage:
                continue
            key = msg.get("id") or ev.get("requestId") or ev.get("uuid") or f"{path}:{len(out)}"
            if key in index:
                old = out[index[key]]
                out[index[key]] = (key, msg.get("model") or old[1], usage, old[3] if old[3] is not None else
                                   when_of(ev))
            else:
                index[key] = len(out)
                out.append((key, msg.get("model"), usage, when_of(ev)))
    return out


def session_files(path: Path) -> list[Path]:
    """A session's transcript and its subagents' (<session>/subagents/*.jsonl); a subagent's transcript alone."""
    sub = path.parent / path.stem / "subagents"
    if path.parent.name == "subagents" or not sub.is_dir():
        return [path]
    return [path, *sorted(sub.glob("*.jsonl"))]


def project_folder(root: Path) -> str:
    """The folder name Claude Code gives a working directory under ~/.claude/projects/."""
    return re.sub(r"[^A-Za-z0-9]", "-", str(root))


def transcript_cwd(path: Path) -> str | None:
    """The working directory a transcript records (its first lines that name one)."""
    try:
        with open(path, encoding="utf-8", errors="replace") as f:
            for _, line in zip(range(50), f):
                try:
                    ev = json.loads(line)
                except json.JSONDecodeError:
                    continue
                if isinstance(ev, dict) and isinstance(ev.get("cwd"), str):
                    return ev["cwd"]
    except OSError:
        return None
    return None


def inside(path, folder) -> bool:
    """Whether a path is the folder or inside it (letter case aside where the system ignores it)."""
    if not path or not folder:
        return False
    p, f = (os.path.normcase(os.path.abspath(str(x))).rstrip("\\/") for x in (path, folder))
    return p == f or p.startswith(f + os.sep)


def repository_transcripts(root: Path = ROOT, projects: Path | None = None) -> list[Path]:
    """The session transcripts (not subagents') of this repository, newest first: its own folder's, else those of
    any folder whose transcripts name a working directory inside the repository."""
    projects = PROJECTS if projects is None else projects
    own = projects / project_folder(root)
    if own.is_dir():
        found = list(own.glob("*.jsonl"))
    else:
        found = [p for p in projects.glob("*/*.jsonl") if inside(transcript_cwd(p), root)]
    return sorted(found, key=lambda p: p.stat().st_mtime, reverse=True)


def names_folder(text: str, folder: Path) -> bool:
    """Whether a text names a folder by its path, either slash, letter case aside: the whole path, ending at a path
    component's end (`.../dread-wt-x` is not named by `.../dread-wt-x2`)."""
    f = str(folder).replace("\\", "/").rstrip("/").lower()
    if not f:
        return False
    return re.search(rf"(?<![\w./-]){re.escape(f)}(?![\w-])", text.replace("\\", "/").lower()) is not None


def worker_transcripts(root: Path = ROOT, projects: Path | None = None, env: dict | None = None) -> list[Path]:
    """The subagent transcripts (<projects>/*/*/subagents/*.jsonl) a worker in this worktree may be: those of this
    shell's session ($CLAUDE_CODE_SESSION_ID: a subagent's shell carries its parent's), those whose recorded working
    directory is inside this worktree, and those whose brief (first user message) names it; newest first."""
    projects = PROJECTS if projects is None else projects
    env = os.environ if env is None else env
    current = env.get("CLAUDE_CODE_SESSION_ID") or ""
    found = []
    for p in projects.glob("*/*/subagents/*.jsonl"):
        if (re.fullmatch(r"[A-Za-z0-9_-]+", current) and p.parent.parent.name == current) \
                or inside(transcript_cwd(p), root) or names_folder(first_user_text(p), root):
            found.append(p)
    return sorted(found, key=lambda p: p.stat().st_mtime, reverse=True)


class NotThisSession(SystemExit):
    """The no-argument form run where it would price another session than the caller's (find_sessions)."""


class NotKnown(Exception):
    """A line that cannot be priced. `short` is the reason the body's line gives (never a path); the message is
    the detail, for standard error only."""

    def __init__(self, short: str, detail: str = ""):
        super().__init__(detail or short)
        self.short = short


def toplevel(path) -> str:
    """The git work tree a folder is in (its top), else the folder itself."""
    p = Path(path)
    return (git_or_none(p, "rev-parse", "--show-toplevel") if p.is_dir() else None) or str(p)


def same_folder(a, b) -> bool:
    return os.path.normcase(os.path.abspath(str(a))).rstrip("\\/") == \
        os.path.normcase(os.path.abspath(str(b))).rstrip("\\/")


def find_sessions(args: list[str], root: Path = ROOT, projects: Path | None = None,
                  env: dict | None = None, here: Path | None = None) -> list[Path]:
    """The transcripts to price: each argument a path or a session id; none, the session this runs in. A subagent's
    shell carries its parent's CLAUDE_CODE_SESSION_ID, so unless `here` (the current directory) and `root` are in the
    same work tree as that session's recorded working directory (a folder of its own when it is no work tree), this
    refuses (NotThisSession) rather than price the parent: a worker's worktree inside the parent's folder is
    refused too. A worker that runs in its parent's own work tree cannot be told apart and passes its transcript."""
    projects = PROJECTS if projects is None else projects
    env = os.environ if env is None else env
    here = Path.cwd() if here is None else here
    out = []
    for a in args:
        p = Path(a)
        if p.is_file():
            out.append(p)
            continue
        named = sorted(projects.glob(f"*/{a}.jsonl"))
        if not named:
            raise SystemExit(f"usage.py session: no transcript {a!r} (a path, or a session id under {projects})")
        out += named
    if args:
        return out
    current = env.get("CLAUDE_CODE_SESSION_ID")
    if current and re.fullmatch(r"[A-Za-z0-9_-]+", current):
        named = sorted(projects.glob(f"*/{current}.jsonl"))
        if named:
            worked = transcript_cwd(named[0])
            top = toplevel(worked) if worked else None
            if top and not (same_folder(toplevel(here), top) and same_folder(toplevel(root), top)):
                raise NotThisSession(
                    f"usage.py session: this shell's session ({current}) worked in {worked}, and this runs in "
                    f"{here}: a subagent's shell carries its parent's session id, so this would price the parent. "
                    "A worker passes its own transcript (`usage.py session --list` finds it); the session itself "
                    "passes its id (`usage.py session <id>`).")
            return named[:1]
    return repository_transcripts(root, projects)[:1]


def rates_of(model: str | None) -> tuple[dict, bool]:
    """A model id's rates from tools/name_batch.py's PRICES and whether it is listed there; a missing or unlisted id
    gets the dearest listed rates (never invented ones)."""
    if model:
        for known, p in PRICES.items():
            if model == known or model.startswith(known + "-"):
                return p, True
    return max(PRICES.values(), key=lambda p: p["output"]), False


def canonical(path) -> Path:
    """A transcript's one spelling for the ledger: absolute (against the current directory), normalised, and in the
    letter case the system compares by, so the same file typed two ways is one transcript."""
    return Path(os.path.normcase(os.path.normpath(os.path.abspath(str(path)))))


def normal_transcripts(recorded: dict[str, dict]) -> dict[str, dict]:
    """A branch's recorded transcripts with each key canonical where it can be resolved: an absolute key always, a
    relative one (as the first versions recorded what was typed) only when it names a file from the current
    directory; any other stays as it is. Two keys for one file keep the figures with more requests."""
    out: dict[str, dict] = {}
    for t, v in recorded.items():
        key = str(canonical(t)) if os.path.isabs(t) or Path(t).is_file() else t
        old = out.get(key)
        if old is None or int((v or {}).get("requests") or 0) > int((old or {}).get("requests") or 0):
            out[key] = v
    return out


def price_session(paths: list[Path], owned: dict[str, str] | None = None, owner: str | None = None,
                  since: float | None = None, start: tuple[float, str] | None = None,
                  recorded: dict[str, dict] | None = None) -> dict:
    """API-equivalent dollars of the requests this branch's line prices (module docstring), every request once: the
    given transcripts' (each with its subagents'), and the requests the ledger already gives this branch in the
    transcripts it recorded for it (`recorded`: transcript -> its figures), so the line is the branch's total. A
    recorded transcript that can no longer be read counts by its stored figures.

    `owned`: the ledger's request -> branch; requests another branch owns are left out. `since`: price only new
    requests after it (seconds since the epoch); when None, after the last request of the transcripts named that
    another branch owns, else after `start` ((time, how): the branch's start), which a transcript named that is not
    a subagent's needs (NotKnown without it). A request this branch owns is priced whatever its time. `keys` and
    `figures` (transcript -> models, requests, unpriced) are what the ledger records for this line."""
    owned, recorded = owned or {}, normal_transcripts(recorded or {})
    paths = [canonical(p) for p in paths]
    files = []
    for p in paths:
        files += [f for f in session_files(p) if f not in files]
    named_files = set(files)
    for t in [t for t in recorded if not os.path.isabs(t)]:   # a relative key the current directory did not resolve
        parts = Path(os.path.normcase(os.path.normpath(t))).parts
        ends = [f for f in files if ".." not in parts and f.parts[-len(parts):] == parts]
        if len(ends) == 1:   # it ends the path of one transcript being priced: that transcript, counted once
            figures = recorded.pop(t)
            recorded.setdefault(str(ends[0]), figures)
    files += [Path(t) for t in recorded if Path(t) not in named_files and Path(t).is_file()]
    stored = {t: v for t, v in recorded.items() if Path(t) not in files and isinstance(v, dict) and v.get("models")}
    reqs = {f: requests_of(f) for f in files}
    how = "--since" if since is not None else None
    if since is None:
        named = set(paths)
        prior = [w for f in named for k, _, _, w in reqs.get(f, [])
                 if w is not None and owned.get(k) not in (None, owner)]
        if prior:
            since, how = max(prior), "previous line"
        elif any(Path(p).parent.name != "subagents" for p in paths):
            if start is None:
                raise NotKnown("no branch start", "usage.py session: the branch has no reflog entry of its creation "
                               "and no commit past the base, so where this session's work began is not known; "
                               "pass --since <time>")
            since, how = start
    seen, keys, left = set(), [], Counter()
    by_file = defaultdict(lambda: defaultdict(list))
    for f in files:
        for key, model, use, when in reqs[f]:
            if key in seen or (model or "").startswith("<"):   # "<synthetic>": no request was made
                continue
            seen.add(key)
            o = owned.get(key)
            if o is not None and o != owner:
                left["another line"] += 1
                continue
            if f not in named_files and o != owner:   # a recorded transcript: only what this branch was given
                continue
            if o is None and since is not None and when is not None and when <= since:
                left["before"] += 1
                continue
            keys.append(key)
            by_file[f][model or ""].append(use)
    figures = {}
    for f, by_model in by_file.items():
        models, unpriced = {}, []
        for m, r in by_model.items():
            rates, known = rates_of(m or None)
            name = m.replace("claude-", "") if m else NO_MODEL
            models[name] = dollars({"model": m or None, "requests": r}, rates)["total"]
            if not known:
                unpriced.append(name)
        figures[str(f)] = {"models": models, "requests": sum(len(r) for r in by_model.values()),
                           "unpriced": sorted(unpriced)}
    total, unpriced, requests = Counter(), set(), 0
    for fig in [*figures.values(), *stored.values()]:
        total.update({m: float(v) for m, v in fig["models"].items()})
        unpriced |= set(fig.get("unpriced") or ())
        requests += int(fig.get("requests") or 0)
    return {"files": len(figures) + len(stored), "requests": requests, "usd": sum(total.values()),
            "models": dict(sorted(total.items(), key=lambda kv: -kv[1])), "unpriced": sorted(unpriced),
            "since": since, "since_how": how, "keys": keys, "figures": {**figures, **stored},
            "stored": sorted(stored), "left_out": dict(left)}


def git_at(root: Path, *args: str) -> str:
    return subprocess.run(["git", *args], cwd=root, capture_output=True, check=True, encoding="utf-8",
                          errors="replace").stdout


def git_or_none(root: Path, *args: str) -> str | None:
    try:
        return git_at(root, *args).strip()
    except (subprocess.CalledProcessError, OSError):
        return None


def ledger_path(root: Path = ROOT) -> Path:
    """build/cost_line/ledger.json in the main checkout (the parent of git's common directory), so every worktree
    shares one; this checkout's own build/ when git cannot say."""
    common = git_or_none(root, "rev-parse", "--path-format=absolute", "--git-common-dir")
    return (Path(common).parent if common else Path(root)) / LEDGER


def read_ledger(path: Path) -> dict:
    """The ledger: {"owners": {branch: {"keys": [request keys], "transcripts": {transcript: its figures}, ...}}};
    empty when there is none. One that exists but cannot be read, or has another shape, is refused (NotKnown) and
    left as it is: resetting it would let every request it records be priced again."""
    if not path.exists():
        return {"owners": {}}
    detail = f"usage.py session: the ledger {path} is unreadable"
    try:
        data = json.loads(path.read_text(encoding="utf-8"))
    except (OSError, ValueError) as e:
        raise NotKnown("ledger unreadable", f"{detail} ({e}); it is left as it is: mend it or move it aside")
    owners = data.get("owners") if isinstance(data, dict) else None
    if not isinstance(owners, dict) or not all(
            isinstance(e, dict) and isinstance(e.get("keys", []), list)
            and isinstance(e.get("transcripts", {}), (dict, list)) for e in owners.values()):
        raise NotKnown("ledger unreadable", f"{detail} (not the shape this tool writes); it is left as it is: mend "
                       "it or move it aside")
    for e in owners.values():   # before 2026-12-12 an entry listed its transcripts without their figures
        if isinstance(e.get("transcripts"), list):
            e["transcripts"] = {t: {} for t in e["transcripts"]}
        e["transcripts"] = normal_transcripts(e.get("transcripts") or {})
    return data


def owned_by(ledger: dict) -> dict[str, str]:
    """request key -> the branch whose line priced it."""
    return {k: o for o, e in ledger["owners"].items() for k in e.get("keys", [])}


def record(ledger: dict, owner: str, price: dict) -> dict:
    """The ledger with this line's requests added to its branch's entry (keys only ever join) and each transcript's
    figures for the branch, so a later line can count a transcript that is gone."""
    e = ledger["owners"].setdefault(owner, {"keys": [], "transcripts": {}})
    e["keys"] = sorted(set(e.get("keys", [])) | set(price["keys"]))
    e["transcripts"] = {**(e.get("transcripts") or {}), **price["figures"]}
    e["usd"] = round(price["usd"], 4)
    e["priced"] = dt.datetime.now(dt.timezone.utc).isoformat(timespec="seconds")
    return ledger


def owner_of(root: Path = ROOT, base: str = "origin/main") -> str:
    """The branch a line is for: the current branch's upstream without its remote when it has one other than the
    base (a worker's local branch that pushes to the pull request's), else the branch's name."""
    branch = git_or_none(root, "symbolic-ref", "--short", "-q", "HEAD")
    if not branch:
        sha = git_or_none(root, "rev-parse", "--short", "HEAD")
        return f"HEAD@{sha}" if sha else "unknown"
    up = git_or_none(root, "rev-parse", "--abbrev-ref", f"{branch}@{{upstream}}")
    plain = lambda ref: ref.split("/", 1)[1] if "/" in ref else ref   # noqa: E731
    if up and plain(up) not in (plain(base), "main"):
        return plain(up)
    return branch


def branch_start(root: Path = ROOT, base: str = "origin/main") -> tuple[float, str] | None:
    """(time, how) the current branch's work began: the time of the oldest "branch: Created" entry of its reflog
    (the entry's own time, not its commit's), else the author time of its first commit past the merge base with
    `base` ("first commit", which the line says), else None."""
    branch = git_or_none(root, "symbolic-ref", "-q", "HEAD")
    if branch:
        log = git_or_none(root, "reflog", "show", "--date=unix", "--format=%gd%x09%gs", branch) or ""
        created = [m.group(1) for ln in log.splitlines() if "\tbranch: Created" in ln
                   for m in [re.search(r"@\{(\d+)\}\t", ln)] if m]
        if created:
            return float(created[-1]), "branch created"
    mb = git_or_none(root, "merge-base", base, "HEAD")
    first = git_or_none(root, "log", "--reverse", "--format=%at", f"{mb}..HEAD") if mb else None
    return (float(first.split()[0]), "first commit") if first else None


def rows_at(root: Path, ref: str | None, rel: str) -> list[dict]:
    """A CSV's rows at a commit, or in the working tree when ref is None; none when it is not there."""
    if ref is None:
        p = root / rel
        text = p.read_text(encoding="utf-8") if p.is_file() else ""
    else:
        try:
            text = git_at(root, "show", f"{ref}:{rel}")
        except subprocess.CalledProcessError:
            text = ""
    return list(csv.DictReader(io.StringIO(text)))


def function_rows_at(root: Path, ref: str | None) -> list[dict]:
    if ref is None:
        names = sorted(p.relative_to(root).as_posix() for p in (root / "data" / "functions").glob("*.csv"))
    else:
        # unquoted (tools/changed_paths.py): a non-ASCII name is the file's own, not git's quoted form
        names = [n for n in changed_paths.own_files(root, ref, "data/functions") if n.endswith(".csv")]
    return [r for n in names for r in rows_at(root, ref, n)]


def bought(base: str = "origin/main", root: Path = ROOT) -> dict | None:
    """What the working tree adds against its merge base with `base` (module docstring); None when that base
    cannot be read here."""
    try:
        mb = git_at(root, "merge-base", base, "HEAD").strip()
    except (subprocess.CalledProcessError, OSError):
        return None

    def matched(ref):
        return {r["address"]: int(r.get("size") or 0) for r in function_rows_at(root, ref)
                if r.get("status") == "O"}
    before, now = matched(mb), matched(None)
    new = {a: n for a, n in now.items() if a not in before}

    def read_key(r):
        return tuple(r.get(k) or "" for k in READ_KEY)
    reads_before = {read_key(r) for r in rows_at(root, mb, "data/family_reads.csv")
                    if r.get("verdict") in ("pass", "fail")}
    read = sum(int(r.get("sample_size") or 0) for r in rows_at(root, None, "data/family_reads.csv")
               if r.get("verdict") in ("pass", "fail") and read_key(r) not in reads_before)

    def named(ref):
        out = {}
        for r in rows_at(root, ref, "data/member_names.csv"):
            out[("view", r.get("path"), r.get("struct"), r.get("placeholder"))] = r.get("name") or ""
        for r in rows_at(root, ref, "data/class_members.csv"):
            out[("class", r.get("class"), r.get("offset"))] = r.get("name") or ""
        return {k for k, v in out.items() if v and not PLACEHOLDER.match(v)}
    members = len(named(None) - named(mb))
    fn_before = {r.get("address") for r in rows_at(root, mb, "data/names.csv")}
    functions = len({r.get("address") for r in rows_at(root, None, "data/names.csv")} - fn_before)
    return {"base": base, "kb_matched": round(sum(new.values()) / 1024, 2), "functions_matched": len(new),
            "functions_read": read, "members_named": members, "functions_named": functions}


def kind_of(b: dict | None) -> str:
    """The kind of work a session's purchases suggest, when it gives none."""
    if not b:
        return "other"
    if b["functions_matched"]:
        return "matching"
    if b["members_named"] or b["functions_named"]:
        return "naming"
    if b["functions_read"]:
        return "reading"
    return "other"


def cost_line(price: dict, b: dict | None, kind: str | None = None) -> str:
    """The one line of a pull request body (module docstring); COST_LINE reads it back."""
    kind = kind or kind_of(b)
    unpriced = set(price.get("unpriced") or ())
    parts = ", ".join(f"{m} ${usd:.2f}" + (f" {UNPRICED}" if m in unpriced else "")
                      for m, usd in price["models"].items())
    since = price.get("since")
    stamp = dt.datetime.fromtimestamp(since, dt.timezone.utc).strftime("%Y-%m-%d %H:%M UTC") \
        if since is not None else ""
    when = ("" if since is None else f" since first commit ({stamp})" if price.get("since_how") == "first commit"
            else f" since {stamp}")
    spent = (f"Cost: ${price['usd']:.2f} API-equivalent (kind: {kind}; " + (parts + "; " if parts else "") +
             f"{price['requests']:,} request{'s' if price['requests'] != 1 else ''}{when}, {price['files']} "
             f"transcript{'s' if price['files'] != 1 else ''}; usage.py session, no bill).")
    if b is None:
        return spent + " Bought: not known (no merge base with the base branch here)."
    return (spent + f" Bought: {b['kb_matched']:.1f} KB matched ({b['functions_matched']} "
            f"function{'s' if b['functions_matched'] != 1 else ''}), {b['functions_read']} functions read, "
            f"{b['members_named']} members named, {b['functions_named']} functions named.")


FROM_GIT = object()   # priced_line's start: read it from git (branch_start)


def priced_line(paths: list[Path], base: str = "origin/main", root: Path = ROOT, ledger: Path | None = None,
                since: float | None = None, write: bool = True, owner: str | None = None, start=FROM_GIT) -> dict:
    """Price the transcripts against the ledger and, with `write`, record what this line priced, holding the
    ledger's lock throughout so two sessions pricing at once do not both take a request. Without `write` it only
    reads: no folder made, no lock taken. NotKnown when the ledger is unreadable or busy, or the start not known."""
    ledger = ledger_path(root) if ledger is None else ledger
    owner = owner or owner_of(root, base)
    start = branch_start(root, base) if start is FROM_GIT else start

    def price():
        data = read_ledger(ledger)
        mine = data["owners"].get(owner) or {}
        return data, price_session(paths, owned_by(data), owner, since, start, mine.get("transcripts"))
    if not write:
        return dict(price()[1], owner=owner, ledger=str(ledger))
    ledger.parent.mkdir(parents=True, exist_ok=True)
    say = lambda msg: print(msg, file=sys.stderr, flush=True)   # noqa: E731
    try:
        with runlock.RunLock(ledger.parent, "usage.py session", wait=120, worktree=root, say=say,
                             name=ledger.name + ".lock", export=False):
            data, p = price()
            tmp = ledger.with_suffix(".tmp")
            tmp.write_text(json.dumps(record(data, owner, p), indent=0), encoding="utf-8")
            os.replace(tmp, ledger)
    except runlock.Busy as e:
        raise NotKnown("ledger busy", f"usage.py session: {e}")
    return dict(p, owner=owner, ledger=str(ledger))


def not_known(reason: str) -> str:
    """A body's line when there is no figure. `reason` is one of a few fixed phrases, never a path: the line goes
    into a public pull request body."""
    return f"Cost: not known ({reason}): TO FILL with `usage.py session <transcript>`."


def session_cost_line(args: list[str] | None = None, kind: str | None = None, base: str = "origin/main",
                      root: Path = ROOT, projects: Path | None = None, env: dict | None = None,
                      here: Path | None = None, ledger: Path | None = None, since: float | None = None,
                      write: bool = True, start=FROM_GIT) -> str:
    """The cost line of the session this runs in (or of the transcripts named), or one that says why there is
    none (a body is never left without its line). The details of a "not known" line go to standard error only."""
    def warn(msg):
        print(msg, file=sys.stderr, flush=True)
    try:
        paths = find_sessions(args or [], root, projects, env, here)
    except NotThisSession as e:
        warn(e.code)
        return not_known("this shell's session is another's; a worker passes its own transcript")
    except SystemExit as e:
        warn(e.code)
        return not_known("no transcript for this session")
    if not paths:
        warn("usage.py session: found no transcript of this session on this machine")
        return not_known("no transcript for this session")
    try:
        price = priced_line(paths, base, root, ledger, since, write, start=start)
    except NotKnown as e:
        warn(str(e))
        return not_known(e.short)
    return cost_line(price, bought(base, root), kind)


def first_user_text(path: Path) -> str:
    """The text of a transcript's first user message (a subagent's brief), whitespace folded."""
    try:
        with open(path, encoding="utf-8", errors="replace") as f:
            for _, line in zip(range(200), f):
                try:
                    ev = json.loads(line)
                except json.JSONDecodeError:
                    continue
                if isinstance(ev, dict) and ev.get("type") == "user":
                    text = " ".join(message_text(ev.get("message") or {}).split())
                    if text:
                        return text
    except OSError:
        pass
    return ""


def first_user_line(path: Path) -> str:
    return first_user_text(path)[:100]


def list_transcripts(root: Path = ROOT, projects: Path | None = None, env: dict | None = None) -> list[Path]:
    """What --list shows: this repository's 20 newest session transcripts, then worker_transcripts, newest first."""
    out = repository_transcripts(root, projects)[:20]
    out += [p for p in worker_transcripts(root, projects, env) if p not in out]
    return sorted(out, key=lambda p: p.stat().st_mtime, reverse=True)


def session_main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser(prog="usage.py session", description="A session's cost since its last line, as a "
                                 "pull request's cost line (module docstring).")
    ap.add_argument("sessions", nargs="*", help="transcript paths or session ids (default: this session)")
    ap.add_argument("--kind", choices=KINDS, help="what the work was (default: from what it bought): " +
                    "; ".join(f"{k}, {v}" for k, v in KINDS.items()))
    ap.add_argument("--base", default="origin/main", help="the branch the work goes into (default origin/main)")
    ap.add_argument("--since", help="price only requests after this time (ISO 8601; UTC when it gives no zone)")
    ap.add_argument("--no-record", action="store_true", help="print the line without writing the ledger")
    ap.add_argument("--json", action="store_true", help="the figures as JSON")
    ap.add_argument("--list", action="store_true", help="this repository's transcripts and this worktree's "
                    "workers', newest first")
    a = ap.parse_args(argv)
    if a.list:
        for f in list_transcripts():
            when = time.strftime("%Y-%m-%d %H:%M", time.localtime(f.stat().st_mtime))
            print(f"{when}  {f.stat().st_size / 1e6:6.1f} MB  {f}\n    {first_user_line(f)}")
        return 0
    since = None
    if a.since:
        since = when_of({"timestamp": a.since})
        if since is None:
            ap.error(f"--since {a.since!r} is not an ISO 8601 time")
    try:
        paths = find_sessions(a.sessions)
    except NotThisSession as e:
        print(e.code, file=sys.stderr)
        return 2
    if not paths:
        print(session_cost_line(a.sessions, a.kind, a.base))
        return 1
    try:
        price = priced_line(paths, a.base, since=since, write=not a.no_record)
    except NotKnown as e:
        print(e, file=sys.stderr)
        print(not_known(e.short))
        return 1
    b = bought(a.base)
    if a.json:
        shown = {k: v for k, v in price.items() if k != "keys"}
        print(json.dumps({"price": shown, "bought": b, "kind": a.kind or kind_of(b),
                          "line": cost_line(price, b, a.kind)}, indent=1))
    else:
        print(cost_line(price, b, a.kind))
    return 0


def main(argv: list[str]) -> int:
    if argv and argv[0] == "session":
        return session_main(argv[1:])
    args = [a for a in argv if not a.startswith("--")]
    queue = json.loads((OUT / "queue.json").read_text(encoding="utf-8"))
    paths = transcripts(Path(args[0]) if args else None)
    jobs = tied_jobs(queue, paths)
    if not jobs:
        when = time.strftime("%Y-%m-%d %H:%M", time.localtime(started()))
        print(f"no lean worker transcripts tied to build/lean/queue.json ({len(paths)} read, since {when})")
        return 1
    s = summary(queue, jobs)
    if "--json" in argv:
        print(json.dumps(s, indent=1))
        return 0
    cfg = OUT / "config.json"
    line = json.loads(cfg.read_text(encoding="utf-8")).get("stop_usd_per_kb") if cfg.exists() else None
    print(report(s, line))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
