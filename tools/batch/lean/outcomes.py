#!/usr/bin/env python3
"""What the lean runs' own record says about where their money buys nothing (#1184): the figures behind
prepare.py's admission line, try.py's early stop and coord.py's Opus retry and escalation line.

  outcomes.py [RUN_DIR ...] [--model sonnet|opus] [--json]

A RUN_DIR is a run's build/lean/ folder (the default) or a copy of one set aside after its run: its queue.json
(every job of every function: model, outcome, try.py's graded scores and the attempt a match came on) and its
attempts/<addr>.json (try.py's count of a function's latest job, with each graded run's score and whether it
matched). A job in both is read from attempts/, which says which run matched; a job only try.py counted (a
queue no longer there) is read from attempts/ alone, its model from the count's `model` (try.py records it; a
count an older try.py wrote has none, and its model reads `?`). Nothing game-derived is printed: addresses' counts and
scores only. Standard library only.

Four tables:

  Admission   the functions with a recorded attempt whose queue entry has both `nearest` (the best `lined` score
              against a matched hand-written function) and `refs` (the reference matches prepare.py gave), by
              lined band, with and without a reference match: how many matched, how many came out registers or
              order only. Then, for each candidate line, what prepare.py --admit-lined would have kept out (no
              reference match and lined under the line): functions, the matches and registers-only results among
              them, and the graded attempts they used.
  Early stop  for N = 1 and 2: the jobs that had more than N graded attempts and no match in the first N, by
              the best score of those N: how many matched later and how many graded attempts came after N. Then,
              for each candidate line S, what try.py would have done with early_stop {"after": N, "under": S}:
              jobs ended, attempts not spent, matches lost. A line is worth setting where the attempts saved are
              many and the matches lost are few; the dollars follow the attempts (a graded attempt costs about
              2.3 requests: tools/batch/README.md).
  Retry       Sonnet jobs that did not match, by their best (try.py's graded runs, as coord.py reads it; the
              worker's own `best` only for a job try.py did not count): how many got an Opus job after it and how
              many of those matched. It is what coord.py's retry_at (75 by default) and a --model sonnet run's
              escalation line (prepare.py --escalate-at) are set from.
  Models      the jobs try.py counted, by model: jobs, matched, the match rate, graded attempts and graded
              attempts per match. Graded attempts are the cost the record holds; the dollars by model are
              usage.py's (the worker transcripts), which this does not read.

A job a run's early stop ended (`ended_early`, try.py's count and the queue's attempt) never went on, so what it
would have done is unknown: the Admission and Early stop tables count such jobs (and their functions) on rows of
their own and measure no line on them, so a run with the stop on does not make its own line look free.
"""
from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
OUT = ROOT / "build" / "lean"
LINES = (0.35, 0.40, 0.45, 0.50, 0.55, 0.60)          # candidate admission lines
LINED_BANDS = (0.0, 0.30, 0.40, 0.45, 0.50, 0.55, 0.60, 1.01)
SCORE_BANDS = (0, 20, 40, 60, 70, 80, 90, 100.01)    # best-score bands, percent
STOPS = (20, 30, 40, 50, 60, 70)                     # candidate early-stop lines, percent
MATCHED = ("matched", "held")                        # queue statuses of a byte match (held: land kept it back)
REGISTERS = ("registers",)


def read_json(path):
    try:
        return json.loads(Path(path).read_text(encoding="utf-8"))
    except (OSError, ValueError):
        return None


def jobs_of(run, queue, states):
    """Every job of a run as {"run", "addr", "job", "model", "scores", "matched_on"} (matched_on: the 1-based
    graded attempt that matched, or None). `queue`: the run's queue.json entries (or []); `states`: its
    attempts/<addr>.json counts (try.py's). A job is read from its count when there is one, else from the queue."""
    by_key = {}
    for e in queue or []:
        for i, a in enumerate(e.get("attempts") or []):
            if "graded" not in a:
                continue   # a job no try.py counted (an older run)
            by_key[(e["addr"], i)] = {"run": run, "addr": e["addr"], "job": i, "model": a.get("model", "?"),
                                      "scores": [float(x) for x in a["graded"]], "matched_on": a.get("matched_on"),
                                      "ended_early": bool(a.get("ended_early"))}
    for st in states or []:
        if not isinstance(st, dict) or "addr" not in st or "graded" not in st:
            continue
        key = (st["addr"], st.get("job", 0))
        runs = st["graded"]
        known = by_key.get(key, {})
        by_key[key] = {"run": run, "addr": st["addr"], "job": key[1],
                       "model": known.get("model") or st.get("model") or "?",
                       "scores": [float(g.get("score", 0.0)) for g in runs],
                       "matched_on": next((i for i, g in enumerate(runs, 1) if g.get("match")), None),
                       "ended_early": bool(st.get("ended_early") or known.get("ended_early"))}
    return [by_key[k] for k in sorted(by_key)]


def load_run(path):
    """(queue entries, jobs) of one run folder."""
    path = Path(path)
    queue = read_json(path / "queue.json") or []
    states = [read_json(p) for p in sorted((path / "attempts").glob("*.json")) if not p.name.endswith(".seen.json")]
    return queue, jobs_of(str(path), queue, states)


def band(value, edges):
    for lo, hi in zip(edges, edges[1:]):
        if lo <= value < hi:
            return lo, hi
    return edges[-2], edges[-1]


def cut_short(e):
    """Whether a queue entry has a job try.py's early stop ended (`ended_early`): its outcome is not what the
    whole budget would have given, so the tables report it apart instead of measuring a line on it."""
    return any(a.get("ended_early") for a in e.get("attempts") or [])


def admission(entries, lines=LINES, edges=LINED_BANDS):
    """The Admission table from queue entries (each with the run's `status`): {"bands": [...], "lines": [...],
    "ended_early": {...}}. A function with a job the early stop ended is on the ended_early row only."""
    seen = [e for e in entries if e.get("attempts") and "nearest" in e and "refs" in e]
    short = [e for e in seen if cut_short(e)]
    seen = [e for e in seen if not cut_short(e)]
    bands = {}
    for e in seen:
        lined = (e.get("nearest") or {}).get("lined", 0.0)
        key = (band(lined, edges), bool(e["refs"]))
        b = bands.setdefault(key, {"functions": 0, "matched": 0, "registers": 0})
        b["functions"] += 1
        b["matched"] += e.get("status") in MATCHED
        b["registers"] += e.get("status") in REGISTERS
    rows = [{"lined": f"{lo:.2f}-{min(hi, 1.0):.2f}", "reference": ref, **v}
            for ((lo, hi), ref), v in sorted(bands.items())]
    out = []
    for line in lines:
        kept_out = [e for e in seen if not e["refs"] and (e.get("nearest") or {}).get("lined", 0.0) < line]
        out.append({"line": line, "functions": len(seen), "kept_out": len(kept_out),
                    "matched_lost": sum(e.get("status") in MATCHED for e in kept_out),
                    "registers_lost": sum(e.get("status") in REGISTERS for e in kept_out),
                    "matched_kept": sum(e.get("status") in MATCHED for e in seen) -
                    sum(e.get("status") in MATCHED for e in kept_out),
                    "attempts_saved": sum(len(a.get("graded") or []) for e in kept_out for a in e["attempts"])})
    return {"bands": rows, "lines": out,
            "ended_early": {"functions": len(short), "matched": sum(e.get("status") in MATCHED for e in short),
                            "registers": sum(e.get("status") in REGISTERS for e in short)}}


def early_stop(jobs, after, stops=STOPS, edges=SCORE_BANDS):
    """The Early stop table for N = `after`: jobs with more than N graded attempts and no match in the first N.
    A job the early stop ended is never measured (what it would have done is unknown): it is counted on the
    ended_early row only."""
    short = [j for j in jobs if j.get("ended_early")]
    jobs = [j for j in jobs if not j.get("ended_early")]
    open_ = [j for j in jobs if len(j["scores"]) > after and not (j["matched_on"] and j["matched_on"] <= after)]
    bands = {}
    for j in open_:
        b = bands.setdefault(band(max(j["scores"][:after]), edges),
                             {"jobs": 0, "matched_later": 0, "attempts_after": 0})
        b["jobs"] += 1
        b["matched_later"] += bool(j["matched_on"])
        b["attempts_after"] += len(j["scores"]) - after
    rows = [{"best": f"{lo:g}-{min(hi, 100):g}", **v, "rate": round(v["matched_later"] / v["jobs"], 3)}
            for (lo, hi), v in sorted(bands.items())]
    out = []
    for s in stops:
        ended = [j for j in open_ if max(j["scores"][:after]) < s]
        out.append({"under": s, "jobs_ended": len(ended),
                    "attempts_saved": sum(len(j["scores"]) - after for j in ended),
                    "matches_lost": sum(bool(j["matched_on"]) for j in ended),
                    "matches_after_n": sum(bool(j["matched_on"]) for j in open_)})
    return {"after": after, "jobs": len(open_), "bands": rows, "lines": out,
            "ended_early": {"jobs": len(short), "attempts": sum(len(j["scores"]) for j in short)}}


def job_best(job):
    """A closed queue job's best: the highest of try.py's graded runs (`graded`), as coord.py's retry and
    escalation read it, else the worker's reported `best` (a job try.py did not count)."""
    scores = job.get("graded") or []
    return max(float(x) for x in scores) if scores else float(job.get("best") or 0)


def retry(entries, edges=SCORE_BANDS):
    """The Retry table: the first job of each function that was a Sonnet non-match, by its best (job_best)."""
    bands = {}
    for e in entries:
        att = e.get("attempts") or []
        if not att or att[0].get("model") != "sonnet" or att[0].get("outcome") in ("match", "registers", "order"):
            continue
        b = bands.setdefault(band(job_best(att[0]), edges), {"sonnet_non_matches": 0, "opus_retries": 0,
                                                             "retry_matched": 0})
        b["sonnet_non_matches"] += 1
        if len(att) > 1 and att[1].get("model") == "opus":
            b["opus_retries"] += 1
            b["retry_matched"] += att[1].get("outcome") == "match"
    return [{"best": f"{lo:g}-{min(hi, 100):g}", **v} for (lo, hi), v in sorted(bands.items())]


def models(jobs):
    """The Models table: the jobs try.py counted, by model (a job the early stop ended included: it was paid for)."""
    out = {}
    for j in jobs:
        m = out.setdefault(j["model"], {"model": j["model"], "jobs": 0, "matched": 0, "attempts": 0})
        m["jobs"] += 1
        m["matched"] += bool(j["matched_on"])
        m["attempts"] += len(j["scores"])
    for m in out.values():
        m["rate"] = round(m["matched"] / m["jobs"], 3)
        m["attempts_per_match"] = round(m["attempts"] / m["matched"], 1) if m["matched"] else None
    return [out[k] for k in sorted(out)]


def report(dirs, model=None):
    entries, jobs = [], []
    for d in dirs:
        q, j = load_run(d)
        entries += q
        jobs += j
    by_model = models(jobs)   # every model's jobs, whatever --model picks for the early-stop tables
    if model:
        jobs = [j for j in jobs if j["model"] == model]
    return {"runs": [str(d) for d in dirs], "functions": len(entries), "jobs": len(jobs),
            "ended_early": sum(bool(j.get("ended_early")) for j in jobs),
            "admission": admission(entries), "early_stop": [early_stop(jobs, 1), early_stop(jobs, 2)],
            "retry": retry(entries), "models": by_model}


def show(r):
    p = print
    p(f"{len(r['runs'])} run(s), {r['functions']} queue entries, {r['jobs']} jobs try.py counted"
      + (f"; {r['ended_early']} ended early by a run's early stop, on rows of their own" if r["ended_early"] else ""))
    a = r["admission"]
    p("\nAdmission: functions with an attempt, by lined band and reference match")
    p("  lined       ref  functions  matched  registers")
    for b in a["bands"]:
        p(f"  {b['lined']:<10}  {'yes' if b['reference'] else 'no':<3}  {b['functions']:>9}  {b['matched']:>7}  "
          f"{b['registers']:>9}")
    if a["ended_early"]["functions"]:
        x = a["ended_early"]
        p(f"  ended early (any band; not in the lines below)  {x['functions']:>4}  {x['matched']:>7}  "
          f"{x['registers']:>9}")
    p("  line   kept out  matches lost  registers lost  matches kept  attempts saved")
    for x in a["lines"]:
        p(f"  {x['line']:.2f}  {x['kept_out']:>9}  {x['matched_lost']:>12}  {x['registers_lost']:>14}  "
          f"{x['matched_kept']:>12}  {x['attempts_saved']:>14}")
    for t in r["early_stop"]:
        p(f"\nEarly stop after {t['after']} graded attempt(s): {t['jobs']} jobs went on past it without a match yet")
        p("  best after N  jobs  matched later  rate   attempts after N")
        for b in t["bands"]:
            p(f"  {b['best']:<12}  {b['jobs']:>4}  {b['matched_later']:>13}  {b['rate']:.3f}  {b['attempts_after']:>16}")
        if t["ended_early"]["jobs"]:
            p(f"  ended early   {t['ended_early']['jobs']:>4}  (not measured: the run's early stop ended them, "
              f"{t['ended_early']['attempts']} graded attempts)")
        p("  under  jobs ended  attempts saved  matches lost")
        for x in t["lines"]:
            p(f"  {x['under']:>4}%  {x['jobs_ended']:>10}  {x['attempts_saved']:>14}  {x['matches_lost']:>12}")
    p("\nRetry: Sonnet first jobs that did not match, by best")
    p("  best     non-matches  opus retries  retry matched")
    for b in r["retry"]:
        p(f"  {b['best']:<7}  {b['sonnet_non_matches']:>11}  {b['opus_retries']:>12}  {b['retry_matched']:>13}")
    p("\nModels: jobs try.py counted, by model (dollars by model: usage.py session)")
    p("  model    jobs  matched  rate   graded attempts  attempts per match")
    for m in r["models"]:
        per = "n/a" if m["attempts_per_match"] is None else f"{m['attempts_per_match']:g}"
        p(f"  {m['model']:<7}  {m['jobs']:>4}  {m['matched']:>7}  {m['rate']:.3f}  {m['attempts']:>15}  {per:>18}")


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("dirs", nargs="*", type=Path, help="run folders (default build/lean)")
    ap.add_argument("--model", choices=("sonnet", "opus"), help="the early-stop table for one model's jobs only")
    ap.add_argument("--json", action="store_true")
    a = ap.parse_args(argv)
    dirs = a.dirs or [OUT]
    missing = [d for d in dirs if not (Path(d) / "queue.json").exists() and not (Path(d) / "attempts").is_dir()]
    if missing:
        sys.exit("outcomes: no queue.json or attempts/ in " + ", ".join(map(str, missing)))
    r = report(dirs, a.model)
    if a.json:
        print(json.dumps(r, indent=1))
    else:
        show(r)


if __name__ == "__main__":
    main()
