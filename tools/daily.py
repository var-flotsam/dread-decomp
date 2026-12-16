#!/usr/bin/env python3
"""Daily progress from main's history: matched, clean in form, untouched and drafts, one row per day.

Nothing is stored or committed: each row is read with `git show` from the last first-parent commit of
that day on --ref (the committer's own date), so the record costs main no commit. A first row, `before` (or
`start` where history begins), is the day before, for the first day's change. Per day:

  matched      `O` bytes and their share of code (L excluded, as tools/progress.py counts)
  clean        matching and clean in form (tools/progress.py --quality, the project's headline since
               2026-11-23; before then the line said "byte-matching and readable", read the same way), read
               from the quality line under docs/HANDOFF.md's table as of that commit; the "as of" column
               says when that line was last regenerated, since only a run with check.py's cache writes it.
               The CSV keeps the column names finished_pct and finished_functions for its readers
  untouched    `U` bytes
  drafts       drafts with a row (drafts/index/; drafts/INDEX.csv before 2026-12-15)

Each day also shows the change from the day before. With --now, a last row "now" is added from the
working tree; when build/check/<version>/ is present its clean-in-form figure is computed fresh
(tools/progress.py's quality_report and names_report), otherwise it is HANDOFF's.

With --weeks N (default 0: none, and no network), dollars by week (issue #1186): the cost line of each pull
request merged into main in each of the last N weeks (Monday to Sunday, UTC), read from GitHub, added up by kind
of work. A body's cost line is the first non-blank line under its "Cost" heading (written by
tools/batch/lean/usage.py session under the pull request template's Cost heading until 2026-12-15, when the per-PR
cost line and that heading ended; the pattern and the kinds are tools/dread/cost_line.py's); a line of an unknown
kind is counted as other with a warning. Also per week: how many
of its merges had a line; the clean-in-form change over the week (HANDOFF's figure at the last first-parent commit
of the week against the week before's, both weeks by the commit's UTC date, as the merges are) and the dollars per
point of it. The dollars are API-equivalent and compare work, no bill; a merge without a line adds nothing.
GitHub token: $GH_TOKEN or $GITHUB_TOKEN, else `gh auth token`, else none (the repository is public).

Usage: python tools/daily.py [--ref origin/main] [--days 14] [--now] [--csv FILE] [--weeks 0]
"""

from __future__ import annotations

import argparse
import csv
import datetime as dt
import io
import json
import os
import re
import subprocess
import sys
import urllib.request
from collections import Counter
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

from dread import cost_line  # noqa: E402
from dread.cost_line import KINDS  # noqa: E402
import changed_paths  # noqa: E402  (unquoted file lists)

ROOT = Path(__file__).resolve().parent.parent
QUALITY = re.compile(r"(?:matching and clean in form|byte-matching and readable) \*\*([0-9.]+)%\*\* "
                     r"\(([0-9,]+) functions[;)]")
FIELDS = ["day", "commit", "matched_bytes", "matched_pct", "matched_functions", "finished_pct",
          "finished_functions", "finished_as_of", "untouched_bytes", "drafts"]


def git(*args: str) -> str:
    return subprocess.run(["git", *args], cwd=ROOT, capture_output=True, check=True,
                          encoding="utf-8").stdout


def show(ref: str, path: str) -> str:
    try:
        return git("show", f"{ref}:{path}")
    except subprocess.CalledProcessError:
        return ""


def status_totals(rows) -> dict:
    t: dict[str, list[int]] = {}
    for r in rows:
        if r["status"] == "L":
            continue
        v = t.setdefault(r["status"], [0, 0])
        v[0] += 1
        v[1] += int(r["size"])
    total = sum(b for _, b in t.values())
    o = t.get("O", [0, 0])
    return {"matched_bytes": o[1], "matched_functions": o[0], "matched_pct": 100 * o[1] / total if total else 0.0,
            "untouched_bytes": t.get("U", [0, 0])[1], "total_bytes": total}


def finished_from_handoff(text: str) -> tuple[float | None, int | None]:
    m = QUALITY.search(text)
    return (float(m.group(1)), int(m.group(2).replace(",", ""))) if m else (None, None)


def drafts_count(text: str) -> int:
    """The rows of a table in the old one-file form (drafts/INDEX.csv, before 2026-12-15)."""
    return max(0, sum(1 for ln in text.splitlines() if ln.strip()) - 1)


def drafts_at(ref: str) -> int:
    """How many drafts have a row at `ref`: one file a row under drafts/index/, or the old one table before the
    split (tools/dread/drafts_index.py)."""
    rows = [p for p in changed_paths.own_files(ROOT, ref, "drafts/index") if p.endswith(".csv")]
    return len(rows) if rows else drafts_count(show(ref, "drafts/INDEX.csv"))


def row_at(ref: str, day: str) -> dict:
    rows = []
    for name in changed_paths.own_files(ROOT, ref, "data/functions"):   # unquoted: a non-ASCII name as itself
        if name.endswith(".csv"):
            rows.extend(csv.DictReader(io.StringIO(show(ref, name))))
    pct, n = finished_from_handoff(show(ref, "docs/HANDOFF.md"))
    as_of = git("log", "-1", "--format=%cI", ref, "--", "docs/HANDOFF.md").strip()[:16].replace("T", " ")
    return {"day": day, "commit": git("rev-parse", "--short=8", ref).strip(), **status_totals(rows),
            "finished_pct": pct, "finished_functions": n, "finished_as_of": as_of,
            "drafts": drafts_at(ref)}


def history(ref: str, days: int) -> list[dict]:
    last: dict[str, str] = {}  # day -> last first-parent commit that day (log is newest first)
    for line in git("log", "--first-parent", "--format=%H %cs", ref).splitlines():
        h, d = line.split()
        last.setdefault(d, h)
    keep = sorted(last)[-days:]
    out = [row_at(last[d], d) for d in keep]
    # The day before the first row, for its change; history's own start when it begins that day.
    before = [h for h, d in (ln.split() for ln in git("log", "--first-parent", "--format=%H %cs", ref).splitlines())
              if d < keep[0]] if keep else []
    if before:
        out.insert(0, row_at(before[0], "before"))
    elif keep:
        first = git("rev-list", "--first-parent", "--max-parents=0", ref).split()[0]
        if first != last[keep[0]]:
            out.insert(0, row_at(first, "start"))
    return out


def now_row(version: str) -> dict:
    from dread import functions
    rows = functions.rows()
    r = {"day": "now", "commit": git("rev-parse", "--short=8", "HEAD").strip(), **status_totals(rows),
         "drafts": sum(1 for p in (ROOT / "drafts" / "index").glob("*.csv"))}
    if (ROOT / "build" / "check" / version).is_dir():
        import progress
        progress.VERIFIED = progress.verified_addresses()
        progress.TESTED = progress.tested_addresses()
        progress.FUNCTIONAL = progress.functional_addresses()
        counted = [x for x in rows if x["status"] != "L"]
        _, quality, names = progress.quality_names(version, counted)   # memoised: a second run on this tree is quick
        h = progress.headline(quality, names)
        r.update(finished_pct=100 * h["bytes"] / r["total_bytes"],
                 finished_functions=h["functions"], finished_as_of="computed now")
    else:
        pct, n = finished_from_handoff((ROOT / "docs" / "HANDOFF.md").read_text(encoding="utf-8"))
        r.update(finished_pct=pct, finished_functions=n, finished_as_of="HANDOFF.md")
    return r


def delta(cur, prev, fmt) -> str:
    return "" if cur is None or prev is None else f" ({fmt(cur - prev)})"


def table(rows: list[dict]) -> str:
    out = ["| Day | Matched | Clean in form | Untouched | Drafts |", "|---|---|---|---|---|"]
    p: dict = {}
    for r in rows:
        fin = "n/a" if r["finished_pct"] is None else f"{r['finished_pct']:.2f}%"
        out.append(f"| {r['day']} "
                   f"| {r['matched_pct']:.2f}%{delta(r['matched_bytes'], p.get('matched_bytes'), lambda v: f'{v / 1e3:+,.0f} KB')} "
                   f"| {fin}{delta(r['finished_pct'], p.get('finished_pct'), lambda v: f'{v:+.2f} pt')} "
                   f"| {r['untouched_bytes'] / 1e6:.2f} MB "
                   f"| {r['drafts']:,}{delta(r['drafts'], p.get('drafts'), lambda v: f'{v:+,}')} |")
        p = r
    return "\n".join(out)


REPO = "var-flotsam/dread-decomp"


def warn(msg: str) -> None:
    print(f"daily.py: {msg}", file=sys.stderr)


def body_cost(body: str | None, number=None, say=warn) -> tuple[float, str] | None:
    """(dollars, kind) of a pull request body's cost line (tools/dread/cost_line.py's read: the first line under its
    "Cost" heading); an unknown kind is counted as other, with a warning."""
    got = cost_line.read(body)
    if got and got[1] not in KINDS:
        say(f"pull request #{number if number is not None else '?'}: unknown kind {got[1]!r} in its cost line, "
            f"counted as other (kinds: {', '.join(KINDS)})")
        return got[0], "other"
    return got


def week_of(day: str) -> str:
    """The Monday (YYYY-MM-DD) of the week a day falls in."""
    d = dt.date.fromisoformat(day[:10])
    return (d - dt.timedelta(days=d.weekday())).isoformat()


def merged_pulls(since: str, auth: str | None, get=None) -> list[dict]:
    """{number, merged, body} of each pull request merged into main on or after `since` (YYYY-MM-DD, UTC), from
    GitHub's list of closed pull requests, most recently updated first (a merge on or after `since` was updated then
    too, so the pages stop at the first one updated before it)."""
    def fetch(url):
        req = urllib.request.Request(url, headers={"Accept": "application/vnd.github+json", "User-Agent": "daily"})
        if auth:
            req.add_header("Authorization", f"Bearer {auth}")
        with urllib.request.urlopen(req, timeout=30) as r:
            return json.load(r)
    get = get or fetch
    out, page = [], 1
    while True:
        batch = get(f"https://api.github.com/repos/{REPO}/pulls?state=closed&base=main&sort=updated"
                    f"&direction=desc&per_page=100&page={page}")
        for pr in batch:
            if pr.get("merged_at") and pr["merged_at"][:10] >= since:
                out.append({"number": pr["number"], "merged": pr["merged_at"][:10], "body": pr.get("body") or ""})
        if len(batch) < 100 or (batch[-1].get("updated_at") or "")[:10] < since:
            return out
        page += 1


def weekly(pulls: list[dict], weeks: list[str], say=warn) -> dict[str, dict]:
    """Per week (its Monday): dollars by kind, the total, and merges with a cost line of all merges."""
    out = {w: {"kinds": Counter(), "usd": 0.0, "priced": 0, "merged": 0} for w in weeks}
    for pr in pulls:
        w = out.get(week_of(pr["merged"]))
        if w is None:
            continue
        w["merged"] += 1
        got = body_cost(pr["body"], pr.get("number"), say)
        if got:
            w["priced"] += 1
            w["kinds"][got[1]] += got[0]
            w["usd"] += got[0]
    return out


def utc_day(epoch: str) -> str:
    return dt.datetime.fromtimestamp(int(epoch), dt.timezone.utc).date().isoformat()


def headline_by_week(ref: str, weeks: list[str]) -> dict[str, float | None]:
    """HANDOFF's clean-in-form figure at the last first-parent commit on or before each week's Sunday (by the
    commit's UTC date, as the merges are bucketed), and the week before the first ("before")."""
    log = [(h, utc_day(t)) for h, t in (ln.split() for ln in
                                       git("log", "--first-parent", "--format=%H %ct", ref).splitlines())]
    ends = {"before": (dt.date.fromisoformat(weeks[0]) - dt.timedelta(days=1)).isoformat()} if weeks else {}
    ends.update({w: (dt.date.fromisoformat(w) + dt.timedelta(days=6)).isoformat() for w in weeks})
    out = {}
    for w, end in ends.items():
        h = next((h for h, d in log if d <= end), None)
        out[w] = finished_from_handoff(show(h, "docs/HANDOFF.md"))[0] if h else None
    return out


def cost_table(by_week: dict[str, dict], headline: dict[str, float | None]) -> str:
    kinds = [k for k in KINDS if any(w["kinds"].get(k) for w in by_week.values())]
    out = ["| Week of | Dollars | " + "".join(f"{k} | " for k in kinds) + "Priced | Clean in form | Per point |",
           "|---|---|" + "---|" * len(kinds) + "---|---|---|"]
    prev = headline.get("before")
    for w, r in by_week.items():
        cur = headline.get(w)
        change = None if cur is None or prev is None else cur - prev
        per = f"${r['usd'] / change:,.0f}" if change and change > 0 and r["usd"] else "n/a"
        out.append(f"| {w} | ${r['usd']:,.2f} | " + "".join(f"${r['kinds'].get(k, 0):,.2f} | " for k in kinds) +
                   f"{r['priced']} of {r['merged']} | " +
                   ("n/a" if change is None else f"{change:+.2f} pt") + f" | {per} |")
        prev = cur if cur is not None else prev
    return "\n".join(out)


def token() -> str | None:
    for name in ("GH_TOKEN", "GITHUB_TOKEN"):
        if os.environ.get(name):
            return os.environ[name]
    try:
        t = subprocess.run(["gh", "auth", "token"], capture_output=True, text=True, timeout=20).stdout.strip()
        return t or None
    except (OSError, subprocess.SubprocessError):
        return None


def cost_report(ref: str, n: int, today: str | None = None) -> str:
    today = today or dt.datetime.now(dt.timezone.utc).date().isoformat()
    last = dt.date.fromisoformat(week_of(today))
    weeks = [(last - dt.timedelta(weeks=i)).isoformat() for i in range(n - 1, -1, -1)]
    try:
        pulls = merged_pulls(weeks[0], token())
    except (OSError, ValueError) as e:
        return f"Dollars by week: not read ({e.__class__.__name__}: {e})."
    return ("Dollars by week: API-equivalent (usage.py session's cost lines in the merged pull requests; no bill), "
            "by kind of work. Priced: merges with a cost line, of all merges. Per point: the week's dollars over "
            "its clean-in-form change.\n\n" + cost_table(weekly(pulls, weeks), headline_by_week(ref, weeks)))


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--ref", default="origin/main", help="branch whose first-parent history is read (default origin/main)")
    ap.add_argument("--days", type=int, default=14, help="days to show (default 14)")
    ap.add_argument("--now", action="store_true", help="add a row for the working tree")
    ap.add_argument("--version", default="2.1.0", help="version of check.py's cache for --now (default 2.1.0)")
    ap.add_argument("--csv", type=Path, help="also write the rows as CSV")
    ap.add_argument("--weeks", type=int, default=0,
                    help="weeks of dollars from the merged pull requests' cost lines, read from GitHub (default 0: "
                         "none, no network)")
    args = ap.parse_args()
    rows = history(args.ref, args.days)
    if args.now:
        rows.append(now_row(args.version))
    print(table(rows))
    hist = [r for r in rows if r["day"] != "now"]
    if hist and rows[-1]["finished_as_of"] != "computed now":
        print(f"\nClean in form is read from docs/HANDOFF.md, last regenerated {hist[-1]['finished_as_of']}; "
              "a day whose HANDOFF was not regenerated repeats the previous figure.")
    if args.csv:
        with args.csv.open("w", newline="", encoding="utf-8") as fh:
            w = csv.DictWriter(fh, fieldnames=FIELDS, extrasaction="ignore", lineterminator="\n")
            w.writeheader()
            w.writerows(rows)
    if args.weeks > 0:
        print("\n" + cost_report(args.ref, args.weeks))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
