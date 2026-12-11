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

usage.py session [<transcript or session id> ...] [--kind K] [--base REF] [--json] [--list]: any session's
cost, as the one line every pull request body carries (issue #1186; .github/pull_request_template.md, "Cost").
With no argument it prices the session it runs in: $CLAUDE_CODE_SESSION_ID's transcript when that is set, else the
newest transcript of this repository's folder under ~/.claude/projects/ (or of any folder whose transcript names
a working directory inside this repository). A session's transcript is priced with its subagents'
(<session>/subagents/*.jsonl); a subagent's own transcript passed by path is priced alone. Each request is
counted once across all the files. --list prints this repository's transcripts, newest first, with their first
user line, to find a subagent's own. The line:

  Cost: $12.34 API-equivalent (kind: matching; opus-5-5 $11.80, sonnet-5-5 $0.54; 312 requests, 4 transcripts;
  usage.py session, no bill). Bought: 4.2 KB matched (12 functions), 20 functions read, 9 members named,
  3 functions named.

What it bought is read from the tree against the merge base with --base (default origin/main), the working tree
included: matched, the functions that are `O` in data/functions/ now and were not (their size); read, the
functions of the sampled reads data/family_reads.csv gained (`pass` or `fail` rows); members named, the rows of
data/member_names.csv and data/class_members.csv that now give a real name where there was none or a
placeholder; functions named, the addresses data/names.csv gained. --kind (KINDS) says what the work was; by
default matching when anything matched, else naming when anything was named, else reading when anything was
read, else other. tools/daily.py adds the lines of the merged pull requests up by week and kind. The dollars
compare work; they are no bill (sessions run on the subscription).
"""
import argparse
import csv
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
from name_batch import price_of  # noqa: E402

KEYS = ("input_tokens", "cache_creation_input_tokens", "cache_read_input_tokens", "output_tokens")
ADDRESS = re.compile(r"Address: ([0-9a-f]{10}) \((\d+) bytes\)")
# what a filed draft's grade (coord.py file: drafts/INDEX.csv's `difference`) counts as; any other is a failure
FILED_STATUS = {"match": "matched", "registers or order": "registers"}
AGENT_TOOLS = ("Agent", "Task")   # the tools that start a worker: only the coordinator calls them
PROJECTS = Path.home() / ".claude" / "projects"
# what a session's work was, for tools/daily.py's dollars by kind of work
KINDS = ("matching", "naming", "reading", "layout", "tools", "docs", "review", "other")
# the cost line as cost_line writes it; tools/daily.py reads pull request bodies with it
COST_LINE = re.compile(r"Cost: \$([0-9][0-9,]*(?:\.[0-9]+)?) API-equivalent \(kind: ([a-z]+)")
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


def requests_of(path: Path) -> list[tuple[str, str | None, dict]]:
    """(key, model, usage) of each API request in a transcript, once each, in order (the request's message id is
    its key: Claude Code writes one line per content block and every line repeats the request's usage)."""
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
                out[index[key]] = (key, msg.get("model") or out[index[key]][1], usage)
            else:
                index[key] = len(out)
                out.append((key, msg.get("model"), usage))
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


def repository_transcripts(root: Path = ROOT, projects: Path | None = None) -> list[Path]:
    """The session transcripts (not subagents') of this repository, newest first: its own folder's, else those of
    any folder whose transcripts name a working directory inside the repository."""
    projects = PROJECTS if projects is None else projects
    own = projects / project_folder(root)
    if own.is_dir():
        found = list(own.glob("*.jsonl"))
    else:
        inside = lambda cwd: cwd and Path(cwd).resolve().is_relative_to(Path(root).resolve())   # noqa: E731
        found = [p for p in projects.glob("*/*.jsonl") if inside(transcript_cwd(p))]
    return sorted(found, key=lambda p: p.stat().st_mtime, reverse=True)


def find_sessions(args: list[str], root: Path = ROOT, projects: Path | None = None,
                  env: dict | None = None) -> list[Path]:
    """The transcripts to price: each argument a path or a session id; none, the session this runs in."""
    projects = PROJECTS if projects is None else projects
    env = os.environ if env is None else env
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
            return named[:1]
    return repository_transcripts(root, projects)[:1]


def price_session(paths: list[Path]) -> dict:
    """API-equivalent dollars of the given transcripts, each with its subagents', every request once."""
    seen, by_model, files = set(), defaultdict(list), []
    for p in paths:
        for f in session_files(Path(p)):
            if f in files:
                continue
            files.append(f)
            for key, model, usage in requests_of(f):
                if key in seen or (model or "").startswith("<"):   # "<synthetic>": no request was made
                    continue
                seen.add(key)
                by_model[model or "?"].append(usage)
    models = {(m or "?").replace("claude-", ""): dollars({"model": None if m == "?" else m, "requests": r})["total"]
              for m, r in by_model.items()}
    return {"files": len(files), "requests": len(seen), "usd": sum(models.values()),
            "models": dict(sorted(models.items(), key=lambda kv: -kv[1]))}


def git_at(root: Path, *args: str) -> str:
    return subprocess.run(["git", *args], cwd=root, capture_output=True, check=True, encoding="utf-8",
                          errors="replace").stdout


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
        names = [n for n in git_at(root, "ls-tree", "--name-only", ref, "data/functions/").split()
                 if n.endswith(".csv")]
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

    def read_rows(ref):
        return {tuple(r.values()) for r in rows_at(root, ref, "data/family_reads.csv")
                if r.get("verdict") in ("pass", "fail")}
    reads_before = read_rows(mb)
    read = sum(int(r.get("sample_size") or 0) for r in rows_at(root, None, "data/family_reads.csv")
               if r.get("verdict") in ("pass", "fail") and tuple(r.values()) not in reads_before)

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
    parts = ", ".join(f"{m} ${usd:.2f}" for m, usd in price["models"].items())
    spent = (f"Cost: ${price['usd']:.2f} API-equivalent (kind: {kind}; " + (parts + "; " if parts else "") +
             f"{price['requests']:,} request{'s' if price['requests'] != 1 else ''}, {price['files']} "
             f"transcript{'s' if price['files'] != 1 else ''}; usage.py session, no bill).")
    if b is None:
        return spent + " Bought: not known (no merge base with the base branch here)."
    return (spent + f" Bought: {b['kb_matched']:.1f} KB matched ({b['functions_matched']} "
            f"function{'s' if b['functions_matched'] != 1 else ''}), {b['functions_read']} functions read, "
            f"{b['members_named']} members named, {b['functions_named']} functions named.")


def session_cost_line(args: list[str] | None = None, kind: str | None = None, base: str = "origin/main",
                      root: Path = ROOT, projects: Path | None = None, env: dict | None = None) -> str:
    """The cost line of the session this runs in (or of the transcripts named), or one that says why there is
    none (a body is never left without its line)."""
    paths = find_sessions(args or [], root, projects, env)
    if not paths:
        return ("Cost: not known (usage.py session found no transcript of this session on this machine): TO FILL "
                "with `usage.py session <transcript>`.")
    return cost_line(price_session(paths), bought(base, root), kind)


def first_user_line(path: Path) -> str:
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
                        return text[:100]
    except OSError:
        pass
    return ""


def session_main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser(prog="usage.py session", description="Any session's cost as a pull request's "
                                 "cost line (module docstring).")
    ap.add_argument("sessions", nargs="*", help="transcript paths or session ids (default: this session)")
    ap.add_argument("--kind", choices=KINDS, help="what the work was (default: from what it bought)")
    ap.add_argument("--base", default="origin/main", help="the branch the work goes into (default origin/main)")
    ap.add_argument("--json", action="store_true", help="the figures as JSON")
    ap.add_argument("--list", action="store_true", help="this repository's transcripts, newest first")
    a = ap.parse_args(argv)
    if a.list:
        for p in repository_transcripts()[:20]:
            when = time.strftime("%Y-%m-%d %H:%M", time.localtime(p.stat().st_mtime))
            for f in session_files(p):
                print(f"{when}  {f.stat().st_size / 1e6:6.1f} MB  {f}\n    {first_user_line(f)}")
        return 0
    paths = find_sessions(a.sessions)
    if not paths:
        print(session_cost_line(a.sessions, a.kind, a.base))
        return 1
    price, b = price_session(paths), bought(a.base)
    if a.json:
        print(json.dumps({"files": [str(f) for p in paths for f in session_files(p)], "price": price, "bought": b,
                          "kind": a.kind or kind_of(b), "line": cost_line(price, b, a.kind)}, indent=1))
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
