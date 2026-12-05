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
"""
import json
import re
import statistics
import sys
import time
from collections import Counter, defaultdict
from pathlib import Path

KIT = Path(__file__).resolve().parent
ROOT = KIT.parents[2]
OUT = ROOT / "build" / "lean"
sys.path.insert(0, str(ROOT / "tools"))
from name_batch import price_of  # noqa: E402

KEYS = ("input_tokens", "cache_creation_input_tokens", "cache_read_input_tokens", "output_tokens")
ADDRESS = re.compile(r"Address: ([0-9a-f]{10}) \((\d+) bytes\)")
# what a filed draft's grade (coord.py file: drafts/INDEX.csv's `difference`) counts as; any other is a failure
FILED_STATUS = {"match": "matched", "registers or order": "registers"}
AGENT_TOOLS = ("Agent", "Task")   # the tools that start a worker: only the coordinator calls them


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


def dollars(job: dict) -> dict:
    """API-equivalent dollars of one job, by part, at its model's prices (an unknown model at the dearest)."""
    p = price_of(job["model"])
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


def main(argv: list[str]) -> int:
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
