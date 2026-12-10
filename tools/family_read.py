#!/usr/bin/env python3
"""Draw, record and check the sampled reads of generated families (data/family_reads.csv).

A generated family counts toward the headline once its sampled reads pass (CLAUDE.md, "Purpose and completion").
The owner's decision of 2026-12-09 (the second review's R2-6; docs/reference.md, "Decisions made"): the reads of a
family are counted all together per generator release, with an upper bound on the failing share
(tools/progress.py: family_states, upper_bound, READ_THRESHOLD); after a failed read no re-read counts until the
generator or its data changes; and each read's seed is drawn once, so a read cannot be repeated until it passes.
Before this tool the rows were added by hand, seed and all. Now:

  draw FAMILY     draws a seed (from the operating system, once), samples the family with it as
                  `tools/refl_families.py --sample FAMILY --seed SEED` does, prints the sample, and appends a row
                  with verdict `pending` (the release's commit, the date, the sample size, the seed). It refuses
                  when the generator's or its data's files differ from HEAD (the release would not be the one
                  recorded), when a draw of the same family and release is still pending (record it first), and
                  when a read of the same release has failed (no re-read counts: change the generator or its data).
  record FAMILY   fills the pending row in: the functions that failed (`--failed N`: verdict `pass` exactly when 0),
                  the reader and a note. The only way a pending row becomes a read.
  check           the file on its own: the columns, verdicts pass/fail/pending, a `failed` count no larger than the
                  sample and agreeing with the verdict, a pending row with a seed and no count, at most one pending
                  row per family, no seed used twice by one family (policy job; no game data).
  status          each family's pooled reads of the current release, its bound and state (no game data).

The sub-families of src/reflection/ (tools/refl_families.py) are the families this draws for; a family read whole
has no sampler here.

Usage: python tools/family_read.py draw reflection-declared [--count 20] [--version 2.1.0] [--json PATH]
       python tools/family_read.py record reflection-declared --failed 0 --reader "independent subagent" --notes "..."
       python tools/family_read.py check
       python tools/family_read.py status
"""

from __future__ import annotations

import argparse
import csv
import datetime
import io
import json
import secrets
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

import progress  # noqa: E402

SCOPE = "src/reflection/*.cpp"   # the scope of a sub-family's row (the rule, not the glob, decides membership)
VERDICTS = ("pass", "fail", "pending")


def parse(line: str) -> dict:
    """One line of the file as a row (missing trailing columns empty)."""
    values = next(csv.reader([line]))
    return {c: (values[i] if i < len(values) else "") for i, c in enumerate(progress.FAMILY_COLUMNS)}


def serialize(row: dict) -> str:
    """A row as one line of the file (the columns in order, quoted only where needed)."""
    buf = io.StringIO()
    csv.writer(buf, lineterminator="").writerow([row.get(c, "") for c in progress.FAMILY_COLUMNS])
    return buf.getvalue()


def lines_of(path: Path) -> list[str]:
    return path.read_text(encoding="utf-8").splitlines()


def problems(path: Path) -> list[str]:
    """What is wrong with the file on its own (the `check` command)."""
    lines = lines_of(path)
    if not lines or lines[0] != ",".join(progress.FAMILY_COLUMNS):
        return [f"{path.name}: the header is not {','.join(progress.FAMILY_COLUMNS)}"]
    out, pending, seeds = [], {}, {}
    for n, line in enumerate(lines[1:], 2):
        if not line.strip():
            continue
        r = parse(line)
        where = f"{path.name}:{n} ({r['family']}, {r['date']})"
        v = progress.verdict(r)
        size = r["sample_size"].strip()
        failed = r["failed"].strip()
        seed = r["seed"].strip()
        if not r["family"].strip() or not r["scope"].strip() or not r["date"].strip():
            out.append(f"{where}: family, scope and date are required")
        if v not in VERDICTS:
            out.append(f"{where}: verdict {r['verdict']!r}, not one of {', '.join(VERDICTS)}")
        if not size.isdigit() or int(size) == 0:
            out.append(f"{where}: sample_size {size!r} is not a positive number")
        if failed and not failed.isdigit():
            out.append(f"{where}: failed {failed!r} is not a number")
        elif failed and size.isdigit() and int(failed) > int(size):
            out.append(f"{where}: {failed} failed of a sample of {size}")
        elif failed and v == "pass" and int(failed) != 0:
            out.append(f"{where}: verdict pass with {failed} failed")
        elif failed and v == "fail" and int(failed) == 0:
            out.append(f"{where}: verdict fail with 0 failed")
        if v == "pending":
            if failed:
                out.append(f"{where}: a pending draw with a count: record it (tools/family_read.py record)")
            if not seed:
                out.append(f"{where}: a pending draw with no seed")
            pending.setdefault(r["family"], []).append(n)
        if seed:
            if not seed.isdigit():
                out.append(f"{where}: seed {seed!r} is not a number")
            elif (r["family"], seed) in seeds:
                out.append(f"{where}: seed {seed} already drawn for {r['family']} (line {seeds[(r['family'], seed)]})")
            else:
                seeds[(r["family"], seed)] = n
    for family, ns in pending.items():
        if len(ns) > 1:
            out.append(f"{path.name}: {family} has {len(ns)} pending draws (lines {', '.join(map(str, ns))}); one at "
                       "a time")
    return out


def subfamilies() -> dict[str, str]:
    """Sub-family -> its generated directory, for every directory read as sub-families (progress.SPLIT)."""
    return {s: d for d in progress.SPLIT for s in progress.split_module(d).SUBFAMILIES}


def sample(family: str, seed: int, count: int, version: str) -> tuple[list[tuple[str, int, str]], int]:
    """(file, address, name) of the sample and the population's size: random.Random(seed).sample over the family's
    functions sorted by address, as tools/refl_families.py --sample draws it (that command reproduces it)."""
    import random
    import refl_families
    pool = [r for r in refl_families.classified(version) if r[3] == family]
    picked = random.Random(seed).sample(pool, min(count, len(pool)))
    return [(s.relative_to(ROOT).as_posix(), a, n) for s, a, n, *_ in picked], len(pool)


def draw(family: str, path: Path, count: int, version: str, git=None, state=None, sampler=sample,
         today: str | None = None, seed: int | None = None) -> tuple[dict, list]:
    """Append a pending row for a new read of `family` and return (row, sample); SystemExit with the reason when
    a draw is refused (the module docstring). `git`, `state`, `sampler`, `today` and `seed` stand in for the real
    ones in tests."""
    git = git or progress._git
    state = state or (lambda r: progress.generator_state(r, git=git))
    if family not in subfamilies():
        raise SystemExit(f"{family} is not a family this tool draws for: {', '.join(sorted(subfamilies()))}")
    template = {"family": family, "scope": SCOPE}
    paths = progress.release_paths(template)
    code, _ = git("diff", "--quiet", "HEAD", "--", *paths)
    if code != 0:
        raise SystemExit("the generator or its data differ from HEAD (" + ", ".join(paths) + "): commit them first, "
                         "so the read is of a release a commit records")
    code, head = git("rev-parse", "--short=12", "HEAD")
    if code != 0 or not head:
        raise SystemExit("git could not name HEAD")
    rows = [parse(ln) for ln in lines_of(path)[1:] if ln.strip()]
    mine = [r for r in rows if r["family"].strip() == family and state(r)[0] == "current"]
    late = [r for r in mine if progress.verdict(r) == "pending"]
    if late:
        raise SystemExit(f"a draw of {family} for this release is pending (seed {late[0]['seed']}, "
                         f"{late[0]['date']}): record it first (tools/family_read.py record {family} --failed N ...)")
    pool = progress.pooled(mine)
    if any(progress.verdict(r) == "fail" for r in pool["counted"]):
        raise SystemExit(f"a read of {family} for this release failed: no re-read counts until the generator or its "
                         f"data changes (owner, 2026-12-09); files: {', '.join(paths)}")
    seed = seed if seed is not None else secrets.randbelow(10 ** 10)
    picked, population = sampler(family, seed, count, version)
    if not picked:
        raise SystemExit(f"{family} has no functions in check.py's cache for {version}: run check.py first")
    row = {"family": family, "scope": SCOPE, "generator_commit": head, "date": today or datetime.date.today().isoformat(),
           "sample_size": str(len(picked)), "verdict": "pending", "reader": "",
           "notes": f"drawn by tools/family_read.py: random.Random({seed}).sample over the {population} functions "
                    f"tools/refl_families.py puts in {family}, sorted by address",
           "failed": "", "seed": str(seed)}
    text = path.read_text(encoding="utf-8")
    path.write_text(text + ("" if text.endswith("\n") else "\n") + serialize(row) + "\n", encoding="utf-8")
    return row, picked


def record(family: str, path: Path, failed: int, reader: str, notes: str) -> dict:
    """Fill in the family's pending row: the count, the verdict it implies, the reader and the note."""
    lines = lines_of(path)
    at = [i for i, ln in enumerate(lines) if i and ln.strip() and parse(ln)["family"].strip() == family
          and progress.verdict(parse(ln)) == "pending"]
    if len(at) != 1:
        raise SystemExit(f"{family} has {len(at)} pending draws; draw one first (tools/family_read.py draw {family})"
                         if not at else f"{family} has {len(at)} pending draws: fix the file by hand")
    row = parse(lines[at[0]])
    size = int(row["sample_size"])
    if not 0 <= failed <= size:
        raise SystemExit(f"--failed {failed} is not between 0 and the sample's {size}")
    if not reader.strip():
        raise SystemExit("--reader is required: who read it, and whether independent of the change")
    row.update(failed=str(failed), verdict="pass" if failed == 0 else "fail", reader=reader,
               notes=row["notes"] + (f"; {notes}" if notes else ""))
    lines[at[0]] = serialize(row)
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")
    return row


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    sub = ap.add_subparsers(dest="command", required=True)
    d = sub.add_parser("draw", help="draw a seed once, print the sample, append a pending row")
    d.add_argument("family")
    d.add_argument("--count", type=int, default=20)
    d.add_argument("--version", default="2.1.0")
    d.add_argument("--json", type=Path, help="also write the sample here")
    r = sub.add_parser("record", help="fill in the pending row of a family")
    r.add_argument("family")
    r.add_argument("--failed", type=int, required=True, help="functions of the sample that failed the read")
    r.add_argument("--reader", required=True)
    r.add_argument("--notes", default="")
    sub.add_parser("check", help="check data/family_reads.csv on its own")
    sub.add_parser("status", help="each family's pooled reads of the current release")
    args = ap.parse_args(argv)
    path = progress.FAMILY_READS
    if args.command == "check":
        found = problems(path)
        for p in found:
            print(f"FAMILY-READS  {p}")
        print(f"{len(found)} problem(s) in {path.relative_to(ROOT).as_posix()}" if found
              else f"{path.relative_to(ROOT).as_posix()}: ok")
        return 1 if found else 0
    if args.command == "status":
        states, history = progress.split_states(progress.family_states(progress.read_family_reads(path)))
        for f, v in sorted(states.items()):
            print(f"{f}: {v['state']}" + (f" ({progress.pool_text(v)})" if v["state"] in ("passed", "failed")
                                           else f" ({v['date']}; {v['detail']})"))
        if history:
            print(f"history (a directory read as sub-families): {', '.join(history)}")
        return 0
    if args.command == "draw":
        row, picked = draw(args.family, path, args.count, args.version)
        print(f"drew seed {row['seed']} for {args.family} at {row['generator_commit']}: {len(picked)} functions "
              f"({row['notes']}); recorded as pending in {path.relative_to(ROOT).as_posix()}")
        for f, a, n in picked:
            print(f"{f}\t{a:#x}\t{n}")
        if args.json:
            args.json.parent.mkdir(parents=True, exist_ok=True)
            args.json.write_text(json.dumps([{"file": f, "address": f"{a:#x}", "name": n} for f, a, n in picked],
                                            indent=1), encoding="utf-8")
        return 0
    row = record(args.family, path, args.failed, args.reader, args.notes)
    print(f"recorded {args.family} ({row['date']}, seed {row['seed']}): {row['failed']} of {row['sample_size']} "
          f"failed, verdict {row['verdict']}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
