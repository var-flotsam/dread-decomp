#!/usr/bin/env python3
"""Regrade the held byte matches of drafts/ and list the ones that would land now, promoting nothing.

A draft graded `match` (or `wrong reference`) stays in drafts/ while tools/drafts.py promote holds it (a declaration
problem, a landing place src/ has already, a header still in drafts/) or check.py's tree-wide checks refuse it
(references over the reloc ceiling, statics, tags). Those blockers clear as the tree changes, and only a manual round
noticed (issue #1188). For each held byte match this runs the two judges a landing meets, in order: tools/trymatch.py
(the bytes, and check.py's per-object and tree-wide checks: every function the file defines has to pass) and then
tools/drafts.py promote without --write (the declarations and the landing place; its dry run puts each copy back).
It prints, for each, `lands` or `held` with the judge and the reason, and the command that promotes the ones that
land. `lands` is these two judges' word, not check.py's: a hold that only check.py's run over the tree sees (the
draft's landing raising another function's unchecked references, say) is not seen here, so a `lands` row also
prints the hold its index row recorded. With --all every other draft is graded again first (tools/drafts.py's
grade, nothing written to the index) and the ones that match now are judged too, as `newly`.

Nothing under drafts/ or src/ is changed; the report goes to --json (default build/drafts/regrade.json), and with
--summary FILE also as Markdown (the drafts that would land, then how many are held by which judge). The promotion
stays the coordinator's: tools/drafts.py promote FILE ... --write, then tools/check.py --update. The nightly report
(.github/workflows/nightly.yml, job `regrade`) runs it with --all on the heavy runner and writes the summary to its
run's page.

Usage:
  python tools/drafts_regrade.py --version 2.1.0 [--all] [--jobs N] [--json OUT] [--summary FILE.md]
"""

from __future__ import annotations

import argparse
import json
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import drafts  # noqa: E402
import nearcopy  # noqa: E402

BYTES_MATCH = ("match", "wrong reference")
OBJ_DIR = Path("build") / "drafts-regrade" / "obj"
PROMOTE_LINE = re.compile(r"^(would move|moved|held|not yet)\s+(0x[0-9a-f]+)\s")


def trymatch(version: str, rel: str) -> nearcopy.Judged:
    obj = ROOT / OBJ_DIR / re.sub(r"\W+", "_", rel)
    r = subprocess.run([sys.executable, str(ROOT / "tools" / "trymatch.py"), "--version", version, rel,
                        "--obj-dir", str(obj), "--no-alias-probe"],
                       cwd=ROOT, capture_output=True, text=True, encoding="utf-8", errors="replace")
    return nearcopy.parse_trymatch(r.stdout + r.stderr, r.returncode)


def bytes_verdict(row: dict, j: nearcopy.Judged) -> tuple[bool, str, list[str]]:
    """(passes, why, lines) of trymatch's verdict on a draft's file: every function it maps has to pass."""
    address = int(row["address"], 16)
    if j.error:
        return False, f"does not build: {j.error}", []
    if address not in j.lines:
        return False, "the file does not define its function", []
    failing = sorted(set(j.lines) - j.passing)
    if not failing:
        return True, "", []
    lines = [x for a in failing for x in j.lines[a]]
    first = next((x for x in lines if x.split()[0] in nearcopy.FAILING), lines[0])
    others = [f"{a:#x}" for a in failing if a != address]
    return False, first + (f" (and {', '.join(others)} of its file)" if others else ""), lines


def promote(version: str, files: list[str]) -> dict[int, tuple[str, str]]:
    """address -> (`would move`, `held` or `not yet`, why) from tools/drafts.py promote's dry run of these files."""
    if not files:
        return {}
    r = subprocess.run([sys.executable, str(ROOT / "tools" / "drafts.py"), "--version", version, "promote", *files],
                       cwd=ROOT, capture_output=True, text=True, encoding="utf-8", errors="replace")
    out, last = {}, None
    for line in r.stdout.splitlines():
        m = PROMOTE_LINE.match(line)
        if m:
            last = int(m.group(2), 16)
            out[last] = (m.group(1), "")
        elif last is not None and line.startswith("       ") and line.strip():
            out[last] = (out[last][0], line.strip())
            last = None
    if r.returncode and not out:
        tail = (r.stdout + r.stderr).strip().splitlines()
        out = {0: ("failed", tail[-1] if tail else f"exit {r.returncode}")}
    return out


def regrade_all(version: str, rows: list[dict], jobs: int) -> list[dict]:
    """The rows not graded a byte match whose draft matches now (tools/drafts.py's grade; the index is not written)."""
    drafts.init(version)
    others = [r for r in rows if r["difference"] not in BYTES_MATCH]

    def one(r):
        p = ROOT / r["file"]
        return drafts.grade(p, int(r["address"], 16)) if p.is_file() else {"difference": "build fails"}
    with ThreadPoolExecutor(jobs) as pool:
        graded = list(pool.map(one, others))
    return [r for r, g in zip(others, graded) if g["difference"] in BYTES_MATCH]


def summary(report: list[dict], version: str, all_: bool, held: int, newly: int) -> str:
    """The report as Markdown: the drafts that would land (with the promote command), then the held count by judge."""
    lands = [e for e in report if e["verdict"] == "lands"]
    out = ["## Drafts that would land now (tools/drafts_regrade.py" + (" --all" if all_ else "") + ")", "",
           f"{held} held byte matches" + (f" and {newly} drafts that match now" if all_ else "")
           + f": **{len(lands)} would land** ({sum(e['size'] for e in lands)} B), {len(report) - len(lands)} held "
           f"({sum(e['judge'] == 'trymatch' for e in report)} by trymatch, "
           f"{sum(e['judge'] == 'promote' for e in report)} by promote). Nothing was promoted.", ""]
    if lands:
        out += ["| address | size | file | graded | its row's hold |", "|---|---|---|---|---|"]
        for e in lands:
            held_by = e["note"].split("held:", 1)[1].strip() if "held:" in e["note"] else ""
            cell = held_by.replace("|", "/")[:160]
            out.append(f"| {e['address']} | {e['size']} B | `{e['file']}` | {e['graded']} | {cell} |")
        out += ["", "To land them (the coordinator's step):", "", "```",
                f"python tools/drafts.py --version {version} promote "
                + " ".join(sorted({e['file'] for e in lands})) + " --write",
                f"python tools/check.py --version {version} --update", "```"]
    return "\n".join(out) + "\n"


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--version", required=True)
    ap.add_argument("--all", action="store_true", help="grade every other draft again first and judge the new matches")
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--json", type=Path, default=ROOT / "build" / "drafts" / "regrade.json")
    ap.add_argument("--summary", type=Path, metavar="FILE",
                    help="append the report as Markdown (the nightly report: $GITHUB_STEP_SUMMARY)")
    a = ap.parse_args()
    rows = drafts.read_index()
    held = [r for r in rows if r["difference"] in BYTES_MATCH]
    newly = regrade_all(a.version, rows, a.jobs) if a.all else []
    chosen = held + newly
    fresh = {r["address"] for r in newly}
    with ThreadPoolExecutor(a.jobs) as pool:
        judged = list(pool.map(lambda r: trymatch(a.version, r["file"]), chosen))
    report = []
    for r, j in zip(chosen, judged):
        ok, why, lines = bytes_verdict(r, j)
        report.append({"address": r["address"], "size": int(r["size"]), "file": r["file"],
                       "graded": "newly" if r["address"] in fresh else r["difference"],
                       "verdict": "lands" if ok else "held", "judge": "" if ok else "trymatch", "why": why,
                       "lines": lines, "note": r.get("note", "")})
    passing = sorted({e["file"] for e in report if e["verdict"] == "lands"})
    verdicts = promote(a.version, passing) if passing else {}
    for e in report:
        if e["verdict"] != "lands":
            continue
        what, why = verdicts.get(int(e["address"], 16), verdicts.get(0, ("not judged", "promote printed no line")))
        if what not in ("would move", "moved"):
            e.update(verdict="held", judge="promote", why=f"{what}: {why}" if why else what)
    report.sort(key=lambda e: int(e["address"], 16))
    for e in report:
        tag = "newly " if e["graded"] == "newly" else ""
        held_by = e["note"].split("held:", 1)[1].strip() if "held:" in e["note"] else ""
        print(f"{tag}{e['verdict']:5}  {e['address']}  {e['size']} B  {e['file']}"
              + (f"\n       {e['judge']}: {e['why']}" if e["why"] else "")
              # a hold only check.py sees (another function's references) is not this run's to clear: say it
              + (f"\n       its row said it was held: {held_by}" if e["verdict"] == "lands" and held_by else ""))
    lands = [e for e in report if e["verdict"] == "lands"]
    print(f"drafts_regrade: {len(held)} held byte matches" + (f" and {len(newly)} new ones" if a.all else "")
          + f"; {len(lands)} would land now ({sum(e['size'] for e in lands)} B), {len(report) - len(lands)} held "
          f"({sum(e['judge'] == 'trymatch' for e in report)} by trymatch, {sum(e['judge'] == 'promote' for e in report)} "
          "by promote); nothing was promoted")
    if lands:
        print(f"next: python tools/drafts.py --version {a.version} promote "
              + " ".join(sorted({e['file'] for e in lands})) + " --write; then tools/check.py --update")
    a.json.parent.mkdir(parents=True, exist_ok=True)
    a.json.write_text(json.dumps(report, indent=1) + "\n", encoding="utf-8")
    if a.summary:
        with a.summary.open("a", encoding="utf-8") as fh:
            fh.write(summary(report, a.version, a.all, len(held), len(newly)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
