#!/usr/bin/env python3
"""Draw, record and check the sampled reads of generated families (data/family_reads.csv).

A generated family counts toward the headline once its sampled reads pass (CLAUDE.md, "Purpose and completion").
The owner's decision of 2026-12-09 (the second review's R2-6; docs/reference.md, "Decisions made"): the reads of a
family are counted all together per generator release, with an upper bound on the failing share
(tools/progress.py: family_states, upper_bound, READ_THRESHOLD); after a failed read no re-read counts until the
generator or its data changes; and each read's seed is drawn once, so a read cannot be repeated until it passes.
The owner's decision of 2026-12-12: a failed read also clears when a file named as its cause changes. Its row
records in `cause` the file or files its failures were caused by, and a new read of the same family and release
counts once one of them differs by content from the failed read's commit (progress.cause_changed; a change taken
back again clears nothing). The cleared read stays recorded; it and the reads before it leave the release's pool, so
the family needs its usual clean reads after it (progress.pooled). A failed row with no cause (the rows before
CAUSE_FROM_ROW) keeps the old rule. Before this tool the rows were added by hand, seed and all. Now:

  draw FAMILY     derives the seed from committed state (derive_seed: the first 8 bytes of the SHA-256 of the
                  family, the release (the blobs of its generator and data files at HEAD), the commit origin/main
                  names at the draw, the number of earlier rows of the family and the seeds of the cleared failed
                  reads of the release it follows, cleared_seeds), samples the family with it as
                  `tools/refl_families.py --sample FAMILY --seed SEED` does, prints the sample, and appends a row
                  with verdict `pending` (the release's commit, the date, the sample size, the seed and in
                  `seed_from` the origin/main commit). Discarding the working tree and drawing again gives the
                  same seed. It refuses when the generator's or its data's files differ from HEAD (the release
                  would not be the one recorded), when a draw of the same family and release is still pending
                  (record it first), when a read of the same release has failed and is not cleared (no re-read
                  counts: change a file named as its cause, or the generator or its data), and a sample size other
                  than STANDARD_SIZE without --size-why.
  record FAMILY   fills the pending row in: the functions that failed (`--failed N`: verdict `pass` exactly when 0),
                  the reader, a note and for a fail its cause (`--cause PATH`, one or more; required for a fail,
                  refused for a pass). The only way a pending row becomes a read.
  check           the file: the columns, verdicts pass/fail/pending, a `failed` count no larger than the sample and
                  agreeing with the verdict, a pending row with a seed and no count, at most one pending row per
                  family, no seed used twice by one family, dates that never decrease in file order, a sample size of
                  STANDARD_SIZE unless the notes say why (`sample size N because ...`), for every row after the
                  first LEGACY_ROWS (the rows written by hand before this tool) a seed that derive_seed gives again
                  from its row, and a cause only on a failed drawn row (required from CAUSE_FROM_ROW on), each path a
                  file tracked at the row's generator_commit and not generated (policy job, which has the whole
                  history; no game data).
  status          each family's pooled reads of the current release, its bound and state (no game data).

What this enforces and what it does not: a seed cannot be re-drawn for the same family, release, origin/main commit
and position in the file, and `check` fails a row whose seed is not the derived one. A session can still choose the
commit it draws on (draw again after origin/main moves, or after another row is added), and committing the pending row
before the sample is read is the convention, not enforced: a draw discarded before it is committed leaves no trace.
A cleared read changes the next draw's seed only through the cleared rows' own seeds, never through the cause files'
content, so editing a cause file again (or taking the edit back and making another) cannot draw a new sample.

The sub-families of src/reflection/ (tools/refl_families.py) are the families this draws for; a family read whole
has no sampler here.

Usage: python tools/family_read.py draw reflection-declared [--count 20 | --count N --size-why "..."] [--json PATH]
       python tools/family_read.py record reflection-declared --failed 0 --reader "independent subagent" --notes "..."
       python tools/family_read.py record reflection-declared --failed 1 --reader "..." --notes "..." \
           --cause include/base/DeferredSet.h
       python tools/family_read.py check
       python tools/family_read.py status
"""

from __future__ import annotations

import argparse
import csv
import datetime
import hashlib
import io
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

import progress  # noqa: E402

SCOPE = "src/reflection/*.cpp"   # the scope of a sub-family's row (the rule, not the glob, decides membership)
VERDICTS = ("pass", "fail", "pending")
STANDARD_SIZE = 20   # CLAUDE.md: 20 random functions a read
# The boundary of the derived seeds, explicit: the first LEGACY_ROWS rows of data/family_reads.csv were written by hand
# before tools/family_read.py (2026-11-23 to 2026-12-09); their seeds are what each reader recorded and `check`
# does not recompute them. Every row after them was drawn by `draw` and must carry the seed derive_seed gives.
LEGACY_ROWS = 18
# Rows up to this one (counted as LEGACY_ROWS is) were drawn while a release was the generators and their data alone,
# before the modules they import joined it (progress.GENERATOR_IMPORTS, 2026-12-10): their seeds are derived over
# that shorter list, as they were drawn.
IMPORTS_FROM_ROW = 20
# From this row on (counted as LEGACY_ROWS is: the read of 2026-12-12 at 9ef7876a39d0, #1217, the first failed read
# after the owner's decision of that day) a failed read names its cause; the failed rows before it may not, and keep
# the old rule (only a release change clears them).
CAUSE_FROM_ROW = 23
SIZE_WHY = re.compile(r"sample size (\d+) because \S")


def release_id(commit: str, paths: list[str], git) -> str | None:
    """The release a read is about, as text: each release path and its blob at `commit` (`missing` when the path is
    not there). None when git cannot name the commit."""
    out = []
    for p in paths:
        code, blob = git("rev-parse", f"{commit}:{p}")
        if code != 0:
            code2, _ = git("rev-parse", "--verify", "--quiet", f"{commit}^{{commit}}")
            if code2 != 0:
                return None
            blob = "missing"
        out.append(f"{p}:{blob.strip()}")
    return "\n".join(out)


def derive_seed(family: str, release: str, base: str, prior: int, cleared: list[str] | tuple = ()) -> int:
    """The seed of a draw: the first 8 bytes (big-endian) of the SHA-256 of the family, the release (release_id),
    the origin/main commit at the draw, the number of earlier rows of the family in the file and, when the draw
    follows cleared failed reads of the release, their seeds (cleared_seeds; nothing is added when there are none,
    so the seeds drawn before 2026-12-12 derive as they were drawn)."""
    text = f"{family}\n{release}\n{base}\n{prior}" + (f"\ncleared {' '.join(cleared)}" if cleared else "")
    return int.from_bytes(hashlib.sha256(text.encode("utf-8")).digest()[:8], "big")


def cleared_seeds(earlier: list[dict], commit: str, paths: list[str], git) -> list[str]:
    """The seeds of the failed reads among `earlier` (rows of one family, in file order) that a draw at `commit`
    follows as cleared: of the same release at `commit` (release_id over `paths`) and with a cause file changed by
    content between the read's commit and `commit` (progress.cause_changed). They are part of the draw's seed, fixed
    by the file, so the derivation stays deterministic: a draw discarded and drawn again gets the same seed, and
    the cause files' content (which a session could vary) is not an input."""
    here = release_id(commit, paths, git)
    out = []
    for e in earlier:
        if progress.verdict(e) != "fail" or not progress.cause_paths(e):
            continue
        if release_id((e.get("generator_commit") or "").strip(), paths, git) != here:
            continue
        if progress.cause_changed(e, git=git, target=commit):
            out.append((e.get("seed") or "").strip())
    return out


def seed_problem(r: dict, prior: int, git, imports: bool = True, earlier: list[dict] | None = None) -> str | None:
    """Why a drawn row's seed is not the derived one (None when it is); `imports`: whether its release includes the
    modules the generators import (IMPORTS_FROM_ROW); `earlier`: the family's rows above it (for cleared_seeds)."""
    base = (r.get("seed_from") or "").strip()
    commit = (r.get("generator_commit") or "").strip()
    if not base:
        return "no seed_from: a row after the hand-written ones is drawn by tools/family_read.py draw"
    paths = progress.release_paths(r, imports=imports)
    release = release_id(commit, paths, git)
    if release is None:
        return f"git cannot name its generator_commit {commit!r} (a full clone is needed to check the seed)"
    code, full = git("rev-parse", "--verify", "--quiet", f"{base}^{{commit}}")
    if code != 0:
        return f"git cannot name its seed_from {base!r}"
    want = derive_seed(r["family"].strip(), release, full.strip(), prior,
                       cleared_seeds(earlier or [], commit, paths, git))
    if (r.get("seed") or "").strip() != str(want):
        return f"seed {r.get('seed')!r} is not the one derived from its row ({want}): a seed is drawn once, by draw"
    return None


def cause_problems(paths: list[str], commit: str, git) -> list[str]:
    """What is wrong with `paths` as the cause of a read drawn at `commit`: each must be a repository path (forward
    slashes, relative, no `..`) of a file tracked at that commit, and not a generated file (`.gitattributes`
    linguist-generated: such a file is regenerated by changes that are no fix of what the reader faulted; name the
    generator, its data or the hand-written header instead)."""
    out = []
    code, _ = git("rev-parse", "--verify", "--quiet", f"{commit}^{{commit}}")
    if code != 0:
        return [f"git cannot name its generator_commit {commit!r} (a full clone is needed to check the cause)"]
    seen = set()
    for p in paths:
        if p in seen:
            out.append(f"cause {p} is named twice")
            continue
        seen.add(p)
        if "\\" in p or p.startswith("/") or re.match(r"^[A-Za-z]:", p) or ".." in p.split("/"):
            out.append(f"cause {p!r} is not a repository path (relative, forward slashes)")
            continue
        code, kind = git("cat-file", "-t", f"{commit}:{p}")
        if code != 0 or kind.strip() != "blob":
            out.append(f"cause {p} is not a file tracked at {commit}")
            continue
        code, attr = git("check-attr", "linguist-generated", "--", p)
        if code == 0 and attr.strip().endswith(": true"):
            out.append(f"cause {p} is a generated file: name its generator, its data or the hand-written file")
    return out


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


def problems(path: Path, git=None, legacy: int = LEGACY_ROWS, imports_from: int = IMPORTS_FROM_ROW,
             cause_from: int = CAUSE_FROM_ROW) -> list[str]:
    """What is wrong with the file (the `check` command); `git` stands in for progress._git in tests, and `legacy`,
    `imports_from` and `cause_from` for LEGACY_ROWS, IMPORTS_FROM_ROW and CAUSE_FROM_ROW."""
    git = git or progress._git
    lines = lines_of(path)
    if not lines or lines[0] != ",".join(progress.FAMILY_COLUMNS):
        return [f"{path.name}: the header is not {','.join(progress.FAMILY_COLUMNS)}"]
    out, pending, seeds, last_date, index = [], {}, {}, "", 0
    earlier: dict[str, list[dict]] = {}   # family -> its rows above
    for n, line in enumerate(lines[1:], 2):
        if not line.strip():
            continue
        r = parse(line)
        index += 1
        where = f"{path.name}:{n} ({r['family']}, {r['date']})"
        mine = earlier.setdefault(r["family"].strip(), [])
        before = len(mine)
        date = r["date"].strip()
        if date < last_date:
            out.append(f"{where}: its date is earlier than the row above's {last_date} (rows are appended in order)")
        last_date = max(last_date, date)
        size_text = r["sample_size"].strip()
        if size_text.isdigit() and int(size_text) != STANDARD_SIZE:
            why = SIZE_WHY.search(r["notes"] or "")
            if not why or why.group(1) != size_text:
                out.append(f"{where}: a sample of {size_text}, not {STANDARD_SIZE}, and the notes do not say why "
                           f"(`sample size {size_text} because ...`)")
        if index > legacy:
            why = seed_problem(r, before, git, imports=index >= imports_from, earlier=list(mine))
            if why:
                out.append(f"{where}: {why}")
        mine.append(r)
        v = progress.verdict(r)
        cause = progress.cause_paths(r)
        if cause and v != "fail":
            out.append(f"{where}: a cause on a {v or 'blank'} row: only a failed read names one")
        elif cause and index <= legacy:
            out.append(f"{where}: a cause on a hand-written row: its generator_commit is the release's commit, not "
                       "the read's, so a change of the cause cannot be measured from it")
        elif cause:
            out += [f"{where}: {p}" for p in cause_problems(cause, r["generator_commit"].strip(), git)]
        elif v == "fail" and index >= cause_from:
            out.append(f"{where}: a failed read with no cause: name the file or files its failures were caused by "
                       "(tools/family_read.py record --cause PATH)")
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
         today: str | None = None, size_why: str = "", base_ref: str = "origin/main") -> tuple[dict, list]:
    """Append a pending row for a new read of `family` and return (row, sample); SystemExit with the reason when
    a draw is refused (the module docstring). `git`, `state`, `sampler` and `today` stand in for the real ones in
    tests. The seed is derive_seed's, never given."""
    git = git or progress._git
    state = state or (lambda r: progress.generator_state(r, git=git))
    if family not in subfamilies():
        raise SystemExit(f"{family} is not a family this tool draws for: {', '.join(sorted(subfamilies()))}")
    if count != STANDARD_SIZE and not size_why.strip():
        raise SystemExit(f"a sample of {count}, not {STANDARD_SIZE}, needs --size-why (written into the notes)")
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
    pool = progress.pooled(mine, lambda r: progress.cause_changed(r, git=git, target=head))
    failed = [r for r in pool["counted"] if progress.verdict(r) == "fail"]
    if failed:
        cause = progress.cause_paths(failed[0])
        raise SystemExit(
            f"a read of {family} for this release failed ({failed[0]['date']}, seed {failed[0]['seed']}): no re-read "
            "counts until " + (f"one of the files named as its cause changes by content since "
                               f"{failed[0]['generator_commit']} ({', '.join(cause)}; owner, 2026-12-12) or "
                               if cause else "") +
            f"the generator or its data changes (owner, 2026-12-09); files: {', '.join(paths)}")
    code, base = git("rev-parse", "--verify", "--quiet", f"{base_ref}^{{commit}}")
    if code != 0 or not base.strip():
        raise SystemExit(f"git could not name {base_ref}: fetch it first (the seed is derived from it)")
    release = release_id(head, paths, git)
    if release is None:
        raise SystemExit("git could not name HEAD's release files")
    family_rows = [r for r in rows if r["family"].strip() == family]
    seed = derive_seed(family, release, base.strip(), len(family_rows),
                       cleared_seeds(family_rows, head, paths, git))
    picked, population = sampler(family, seed, count, version)
    if not picked:
        raise SystemExit(f"{family} has no functions in check.py's cache for {version}: run check.py first")
    notes = (f"drawn by tools/family_read.py: random.Random({seed}).sample over the {population} functions "
             f"tools/refl_families.py puts in {family}, sorted by address")
    if len(picked) != STANDARD_SIZE:
        notes += f"; sample size {len(picked)} because " + (
            size_why.strip() if count != STANDARD_SIZE else f"the family has only {population} functions")
    row = {"family": family, "scope": SCOPE, "generator_commit": head, "date": today or datetime.date.today().isoformat(),
           "sample_size": str(len(picked)), "verdict": "pending", "reader": "", "notes": notes,
           "failed": "", "seed": str(seed), "seed_from": base.strip()}
    text = path.read_text(encoding="utf-8")
    path.write_text(text + ("" if text.endswith("\n") else "\n") + serialize(row) + "\n", encoding="utf-8")
    return row, picked


def record(family: str, path: Path, failed: int, reader: str, notes: str, cause: list[str] | tuple = (),
           git=None) -> dict:
    """Fill in the family's pending row: the count, the verdict it implies, the reader, the note and, for a failed
    read, `cause`: the repository paths its failures were caused by (required for a fail, refused for a pass;
    each may itself hold several paths separated by `|`). `git` stands in for progress._git in tests."""
    git = git or progress._git
    paths = list(dict.fromkeys(p.strip() for c in cause for p in c.split("|") if p.strip()))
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
    if failed and not paths:
        raise SystemExit("a failed read names its cause: --cause PATH for each file whose text failed (the header "
                         "or source, the generator or its data), so that a change to it clears the read")
    if not failed and paths:
        raise SystemExit("--cause is for a failed read only")
    why = cause_problems(paths, row["generator_commit"].strip(), git) if paths else []
    if why:
        raise SystemExit("; ".join(why))
    row.update(failed=str(failed), verdict="pass" if failed == 0 else "fail", reader=reader,
               notes=row["notes"] + (f"; {notes}" if notes else ""), cause=progress.CAUSE_SEP.join(paths))
    lines[at[0]] = serialize(row)
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")
    return row


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    sub = ap.add_subparsers(dest="command", required=True)
    d = sub.add_parser("draw", help="draw a seed once, print the sample, append a pending row")
    d.add_argument("family")
    d.add_argument("--count", type=int, default=STANDARD_SIZE)
    d.add_argument("--size-why", default="", help=f"why a sample of other than {STANDARD_SIZE} (into the notes)")
    d.add_argument("--version", default="2.1.0")
    d.add_argument("--json", type=Path, help="also write the sample here")
    r = sub.add_parser("record", help="fill in the pending row of a family")
    r.add_argument("family")
    r.add_argument("--failed", type=int, required=True, help="functions of the sample that failed the read")
    r.add_argument("--reader", required=True)
    r.add_argument("--notes", default="")
    r.add_argument("--cause", action="append", default=[], metavar="PATH",
                   help="a file whose text failed the read (repeat for each; required when --failed is above 0)")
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
        row, picked = draw(args.family, path, args.count, args.version, size_why=args.size_why)
        print(f"drew seed {row['seed']} for {args.family} at {row['generator_commit']} (derived with origin/main at "
              f"{row['seed_from'][:12]}): {len(picked)} functions "
              f"({row['notes']}); recorded as pending in {path.relative_to(ROOT).as_posix()}: commit that row before "
              "the sample is read")
        for f, a, n in picked:
            print(f"{f}\t{a:#x}\t{n}")
        if args.json:
            args.json.parent.mkdir(parents=True, exist_ok=True)
            args.json.write_text(json.dumps([{"file": f, "address": f"{a:#x}", "name": n} for f, a, n in picked],
                                            indent=1), encoding="utf-8")
        return 0
    row = record(args.family, path, args.failed, args.reader, args.notes, args.cause)
    print(f"recorded {args.family} ({row['date']}, seed {row['seed']}): {row['failed']} of {row['sample_size']} "
          f"failed, verdict {row['verdict']}" + (f"; cause {row['cause']}" if row["cause"] else ""))
    return 0


if __name__ == "__main__":
    sys.exit(main())
