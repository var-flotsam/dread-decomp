#!/usr/bin/env python3
"""Draw, record and check the sampled reads of generated families (data/family_reads.csv).

A generated family counts toward the headline once its sampled reads pass (CLAUDE.md, "Purpose and completion").
The owner's decision of 2026-12-09 (the second review's R2-6; docs/reference.md, "Decisions made"): the reads of a
family are counted all together per generator release, with an upper bound on the failing share
(tools/progress.py: family_states, upper_bound, READ_THRESHOLD); after a failed read no re-read counts until the
generator or its data changes; and each read's seed is drawn once, so a read cannot be repeated until it passes.
The owner's decision of 2026-12-12: a failed read also clears when a file named as its cause changes. Its row
records in `cause` the file or files its failures were caused by, and a new read of the same family and release
may be drawn once one of them differs by content from the failed read's commit (progress.cause_changed; a change
taken back again clears nothing). The cleared read stays recorded; it and the reads before it leave the release's
pool, so the family needs its usual clean reads after it (progress.pooled). A failed row with no cause (the rows
before CAUSE_FROM_ROW) keeps the old rule. How it is applied (the coordinator's, 2026-12-12, on the reviews of #1219):
a failed row also records its failed functions (`failed_functions`, each a name of its sample drawn again from its
seed) and their addresses (`failed_addresses`), and the next read of the family judges them first (`rejudge`,
written by draw) beside its own sample, whatever cleared the failure, a cause or a release change; it passes only if
every one of them passes too, so a change that fixes nothing (whitespace, a comment, a move) clears the draw but not
the failure. With several causes, one changing is enough to draw, and every earlier failure must pass for the read
to count. A function to re-judge is found by its name; failing that, by its address (renamed: re-judged under its
name now); it is resolved without a judgement (gone) only when, after a release change, neither is in the family and
no generated function of any sub-family has its address (moved to another sub-family is not gone), never by a name
that no longer matches; anything else stops the draw for the coordinator. Before this tool
the rows were added by hand, seed and all. Now:

  draw FAMILY     derives the seed from committed state (derive_seed: the first 8 bytes of the SHA-256 of the
                  family, the release (the blobs of its generator and data files at HEAD), the commit origin/main
                  names at the draw, the number of earlier rows of the family and the seeds of the cleared failed
                  reads of the release it follows, cleared_seeds), samples the family with it as
                  `tools/refl_families.py --sample FAMILY --seed SEED` does, prints the functions to re-judge first
                  (rejudge_for, found by rejudge_entries: REJUDGE or GONE lines) and the sample, and appends a row
                  with verdict `pending` (the release's commit, the date, the sample size, the seed, in
                  `seed_from` the origin/main commit and in `rejudge` the functions to re-judge). Discarding the
                  working tree and drawing again gives the
                  same seed. It refuses when the generator's or its data's files differ from HEAD (the release
                  would not be the one recorded), when a draw of the same family and release is still pending
                  (record it first), when a read of the same release has failed and is not cleared (no re-read
                  counts: change a file named as its cause, or the generator or its data), when a function to
                  re-judge cannot be found (tell the coordinator), and a sample size other than STANDARD_SIZE without
                  --size-why.
  record FAMILY   fills the pending row in: the sampled functions that failed (`--failed N` and one
                  `--failed-function NAME` each, a name of the sample drawn again from the row's seed), the verdict of
                  each function to re-judge (`--rejudged NAME=pass|fail`, or `NAME=gone` for a GONE one), the reader,
                  a note and for a fail its cause (`--cause PATH`, one or more). The verdict is `pass` exactly when
                  nothing failed, sampled or re-judged; a fail needs a cause, a pass takes none. It writes the failed
                  functions' addresses. The only way a pending row becomes a read.
  check           the file: the columns, verdicts pass/fail/pending, a `failed` count no larger than the sample and
                  agreeing with the verdict, a pending row with a seed and no count, at most one pending row per
                  family, no seed used twice by one family, dates that never decrease in file order, a sample size of
                  STANDARD_SIZE unless the notes say why (`sample size N because ...`), for every row after the
                  first LEGACY_ROWS (the rows written by hand before this tool) a seed that derive_seed gives again
                  from its row and the `rejudge` that rejudge_for gives, and a cause, failed functions and their
                  addresses only on a failed drawn row (all required from CAUSE_FROM_ROW on, an address for each
                  function), each cause a canonical path under
                  CAUSE_ROOTS (not CAUSE_EXCLUDED) of a file tracked and not generated at the row's generator_commit.
                  With `--base REF` (the policy job), also that no read recorded at the merge base with REF is lost
                  or changed in FIXED_COLUMNS. The policy job has the whole history; no game data.
  status          each family's pooled reads of the current release, its bound and state (no game data).

What this enforces and what it does not: a seed cannot be re-drawn for the same family, release, origin/main commit
and position in the file, and `check` fails a row whose seed is not the derived one. A session can still choose the
commit it draws on (draw again after origin/main moves, or after another row is added), and committing the pending row
before the sample is read is the convention, not enforced: a draw discarded before it is committed leaves no trace
but its untracked side file of text hashes, which `check` reports until it is removed or the same draw is made again.
The cause files' content is not an input of the seed (the cleared rows' seeds are), so editing a cause file in a
working tree, or committing several edits on a branch, does not change the sample. Merging an edit does: it moves
origin/main, which is an input, as any merge does. So a session could clear a read and redraw after each merged
edit; what holds then is the re-judge (a trivial edit leaves the failed functions failing, and the read with them).

Each draw also writes the sample's text hashes to a side file, data/family_reads/<family>-<seed>.csv
(tools/read_hash.py; owner, 2026-12-11, R2-6 step 1): within a release, a function whose text changed since its draw
counts as unread (tools/progress.py's pooled). `check` wants one for every drawn row from read_hash.HASHES_FROM_ROW on
and none that no row names; `check --base` fails one of the base that changed or is gone.

The sub-families of src/reflection/ (tools/refl_families.py) are the families this draws for; a family read whole
has no sampler here.

Usage: python tools/family_read.py draw reflection-declared [--count 20 | --count N --size-why "..."] [--json PATH]
       python tools/family_read.py record reflection-declared --failed 0 --reader "independent subagent" --notes "..."
       python tools/family_read.py record reflection-declared --failed 1 --reader "..." --notes "..." \
           --failed-function GUI::CCreditsButton::refl_GetClass --cause include/base/DeferredSet.h
       python tools/family_read.py record reflection-declared --failed 0 --reader "..." --notes "..." \
           --rejudged GUI::CCreditsButton::refl_GetClass=pass
       python tools/family_read.py check [--base origin/main]
       python tools/family_read.py status
"""

from __future__ import annotations

import argparse
import csv
import datetime
import hashlib
import io
import json
import posixpath
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

import progress  # noqa: E402
import changed_paths  # noqa: E402  (unquote_path, CONTROL, shown, safe_console)
import read_hash  # noqa: E402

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
# after the owner's decision of that day) a failed read names its cause, its failed functions and their addresses
# (#1217's backfilled from its sample, drawn again from its seed); the failed rows before it may not, and keep
# the old rule (only a release change clears them).
CAUSE_FROM_ROW = 23
# Where a cause may be (the coordinator's review of #1219): the sources, headers, tools and data a fix touches; not
# the record of the reads itself, which every read changes, nor documents the merging session rewrites.
CAUSE_ROOTS = ("include/", "src/", "tools/", "data/")
CAUSE_EXCLUDED = ("data/family_reads.csv",)
CAUSE_EXCLUDED_DIRS = ("data/family_reads/",)
# The columns a recorded read keeps for good (`check --base`): what it found and what it blamed.
FIXED_COLUMNS = ("verdict", "sample_size", "failed", "cause", "failed_functions", "rejudge", "failed_addresses")
SIZE_WHY = re.compile(r"sample size (\d+) because \S")
ADDRESS = re.compile(r"0x[0-9a-f]+$")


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
    """What is wrong with `paths` as the cause of a read drawn at `commit`. Each must be:
    - canonical: relative, forward slashes, no `.`, `..`, `./`, doubled or trailing slash (posixpath.normpath gives
      it back unchanged), so one file has one spelling;
    - under CAUSE_ROOTS and not one of CAUSE_EXCLUDED: a file that changes for its own reasons on every read or sync
      (this file, the journal, the handoff) would clear the read by itself;
    - a file tracked at that commit;
    - not generated at that commit (its `.gitattributes`, linguist-generated: data/functions/, the unit table and
      the generated sources change with every match or regeneration, which fixes nothing the reader faulted; name
      the generator or a hand-kept file it reads instead)."""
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
        if ("\\" in p or p.startswith("/") or re.match(r"^[A-Za-z]:", p) or posixpath.normpath(p) != p
                or p in (".", "..") or p.startswith("../")):
            out.append(f"cause {p!r} is not a canonical repository path (relative, forward slashes, no ./, .. or "
                       "doubled slash)")
            continue
        if not p.startswith(CAUSE_ROOTS) or p in CAUSE_EXCLUDED or p.startswith(CAUSE_EXCLUDED_DIRS):
            out.append(f"cause {p} is not allowed: a cause is a file under {', '.join(CAUSE_ROOTS)} other than "
                       f"{', '.join(CAUSE_EXCLUDED + CAUSE_EXCLUDED_DIRS)}")
            continue
        code, kind = git("cat-file", "-t", f"{commit}:{p}")
        if code != 0 or kind.strip() != "blob":
            out.append(f"cause {p} is not a file tracked at {commit}")
            continue
        code, attr = git("check-attr", f"--source={commit}", "linguist-generated", "--", p)
        if code != 0:
            out.append(f"git could not read the attributes of {p} at {commit}")
        elif attr.strip().endswith(": true"):
            out.append(f"cause {p} is a generated file at {commit}: name its generator or a hand-kept file it reads")
    return out


def function_problems(names: list[str], what: str) -> list[str]:
    """What is wrong with a list column of function names (`failed_functions`, `rejudge`): a name given twice."""
    seen, out = set(), []
    for n in names:
        if n in seen:
            out.append(f"{what} names {n} twice")
        seen.add(n)
    return out


def carried(earlier: list[dict]) -> dict | None:
    """The read whose failed functions a draw after `earlier` (rows of one family, in file order) re-judges first:
    the family's latest recorded read, when it failed, whatever cleared it (a cause file changed, or the release:
    the coordinator's application of the owner's rule of 2026-12-12, second review of #1219), so no read after a
    failure counts unless they now pass. None when the latest recorded read passed (it re-judged them, or there were
    none) or there is no recorded read."""
    for e in reversed(earlier):
        if progress.verdict(e) == "fail":
            return e
        if progress.verdict(e) == "pass":
            return None
    return None


def rejudge_for(earlier: list[dict]) -> list[str]:
    """The functions a draw after `earlier` must re-judge first: the failed functions of carried(earlier), or []. Read
    from the file alone, so `check` derives it again anywhere."""
    row = carried(earlier)
    return progress.list_items(row, "failed_functions") if row else []


def generated(version: str) -> list[tuple[str, int, str, str]]:
    """(file, address, name, sub-family) of every generated function tools/refl_families.py classifies, in every
    sub-family of src/reflection/ (check.py's cache)."""
    import refl_families
    return [(s.relative_to(ROOT).as_posix(), a, n, fam) for s, a, n, fam, *_ in refl_families.classified(version)]


def release_moved(row: dict, commit: str, paths: list[str], git) -> bool | None:
    """Whether the release at `commit` differs from the one `row` was read at (None when git cannot tell)."""
    then = release_id((row.get("generator_commit") or "").strip(), paths, git)
    now = release_id(commit, paths, git)
    return None if then is None or now is None else then != now


def resolve_rejudge(names: list[str], addresses: list[str], family: str, found: list[tuple[str, int, str, str]],
                    moved: bool) -> tuple[list[tuple[str, str, str, int, str]], list[str]]:
    """Find each function to re-judge (`names`, with the `addresses` its failed read recorded, in order) in `family`,
    among the generated functions `found` ((file, address, name, sub-family) of every sub-family, generated(), check.py's
    cache). Returns (entries, problems); an entry is (recorded name, how, file, address, name now), `how` one of:
    - `found`: by its name in the family, at its recorded address;
    - `renamed`: not by its name, but its address is in the family: renamed since, and re-judged under its name now (a
      name that no longer matches resolves nothing; the coordinator's second review of #1219);
    - `gone`: no generated function of any sub-family has its address any more (it is hand-written now, say) and the
      release changed since the failed read (`moved`): nothing generated is left to fix, so it is resolved (record
      `NAME=gone`).
    Anything else is a problem, and draw and record refuse: the address now in another sub-family (moved there by the
    release change, not fixed; the coordinator's review of #1219's follow-up), the name found at another address, a
    name and address both missing from the release the failed read was of (check.py's cache stale, or a name the sample
    never had), or no address recorded."""
    by_name: dict[str, list[tuple[str, int]]] = {}
    by_addr: dict[int, tuple[str, str]] = {}
    elsewhere: dict[int, tuple[str, str]] = {}   # address -> (sub-family, name) outside `family`
    for f, a, n, fam in found:
        if fam == family:
            by_name.setdefault(n, []).append((f, a))
            by_addr.setdefault(a, (f, n))
        else:
            elsewhere.setdefault(a, (fam, n))
    entries, bad = [], []
    for i, name in enumerate(names):
        text = addresses[i] if i < len(addresses) else ""
        if not ADDRESS.match(text):
            bad.append(f"{name}: its failed read records no address for it ({text!r})")
            continue
        addr = int(text, 16)
        hits = by_name.get(name, [])
        if hits:
            here = [f for f, a in hits if a == addr]
            if here:
                entries.append((name, "found", here[0], addr, name))
            else:
                bad.append(f"{name} is in the family at {', '.join(f'{a:#x}' for _, a in hits)}, not at {addr:#x} "
                           "where its failed read found it")
        elif addr in by_addr:
            entries.append((name, "renamed", by_addr[addr][0], addr, by_addr[addr][1]))
        elif addr in elsewhere:
            bad.append(f"{name} ({addr:#x}) is now in the sub-family {elsewhere[addr][0]}"
                       + (f" as {elsewhere[addr][1]}" if elsewhere[addr][1] != name else "")
                       + f", not in {family}: moved by the generator, not fixed, so it is not gone")
        elif moved:
            entries.append((name, "gone", "", addr, ""))
        else:
            bad.append(f"{name} ({addr:#x}) is generated neither by name in {family} nor by address in check.py's "
                       "cache, and "
                       "the release is the failed read's (run check.py; a name the sample never had cannot be found)")
    return entries, bad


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
             cause_from: int = CAUSE_FROM_ROW, hashes_from: int = read_hash.HASHES_FROM_ROW) -> list[str]:
    """What is wrong with the file (the `check` command) and with its side files of text hashes (read_hash; one for
    each drawn row from `hashes_from` on, none that no row names); `git` stands in for progress._git in tests, and
    `legacy`, `imports_from`, `cause_from` and `hashes_from` for LEGACY_ROWS, IMPORTS_FROM_ROW, CAUSE_FROM_ROW and
    read_hash.HASHES_FROM_ROW."""
    git = git or progress._git
    lines = lines_of(path)
    if not lines or lines[0] != ",".join(progress.FAMILY_COLUMNS):
        return [f"{path.name}: the header is not {','.join(progress.FAMILY_COLUMNS)}"]
    out, pending, seeds, last_date, index = [], {}, {}, "", 0
    folder = read_hash.side_dir(path)
    named_sides: set[str] = set()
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
        v = progress.verdict(r)
        cause = progress.cause_paths(r)
        named = progress.list_items(r, "failed_functions")
        rejudge = progress.list_items(r, "rejudge")
        addresses = progress.list_items(r, "failed_addresses")
        if index > legacy:
            why = seed_problem(r, before, git, imports=index >= imports_from, earlier=list(mine))
            if why:
                out.append(f"{where}: {why}")
            want = rejudge_for(list(mine))
            if rejudge != want:
                out.append(f"{where}: rejudge {progress.LIST_SEP.join(rejudge) or '(none)'} is not the failed "
                           f"functions of the failed read it follows ({progress.LIST_SEP.join(want) or 'none'}): "
                           "draw writes it")
        elif cause or named or rejudge or addresses:
            out.append(f"{where}: a cause, failed functions or re-judged functions on a hand-written row: its "
                       "generator_commit is the release's commit, not the read's, so a change of the cause cannot be "
                       "measured from it")
        mine.append(r)
        side = read_hash.side_file(r, folder)
        if side is not None:
            named_sides.add(side.name)
        if index >= hashes_from and r["seed"].strip():
            if side is None or not side.is_file():
                out.append(f"{where}: no side file of text hashes ({read_hash.side_dir(Path(path.name)).name}/"
                           f"{side.name if side else '?'}; tools/family_read.py draw writes it)")
            else:
                size_n = r["sample_size"].strip()
                out += [f"{where}: {p}" for p in read_hash.problems(side, int(size_n) if size_n.isdigit() else None)]
        if cause and v != "fail":
            out.append(f"{where}: a cause on a {v or 'blank'} row: only a failed read names one")
        elif cause:
            if index > legacy:
                out += [f"{where}: {p}" for p in cause_problems(cause, r["generator_commit"].strip(), git)]
        elif v == "fail" and index >= cause_from:
            out.append(f"{where}: a failed read with no cause: name the file or files its failures were caused by "
                       "(tools/family_read.py record --cause PATH)")
        out += [f"{where}: {p}" for p in function_problems(named, "failed_functions")
                + function_problems(rejudge, "rejudge")]
        again = [fn for fn in rejudge if fn in named]   # re-judged and failing again
        if named and v != "fail":
            out.append(f"{where}: failed functions on a {v or 'blank'} row: only a failed read names them")
        elif v == "fail" and index >= cause_from and not named:
            out.append(f"{where}: a failed read with no failed functions: name each (tools/family_read.py record "
                       "--failed-function NAME)")
        out += [f"{where}: failed address {x!r} is not 0x and lowercase hex" for x in addresses if not ADDRESS.match(x)]
        if addresses and v != "fail":
            out.append(f"{where}: failed addresses on a {v or 'blank'} row: only a failed read records them")
        elif (addresses or (v == "fail" and index >= cause_from)) and len(addresses) != len(named):
            out.append(f"{where}: {len(addresses)} failed addresses for {len(named)} failed functions: one each, in "
                       "order (record writes them)")
        size = r["sample_size"].strip()
        failed = r["failed"].strip()
        seed = r["seed"].strip()
        if v == "fail" and named and failed.isdigit() and not int(failed) <= len(named) <= int(failed) + len(again):
            out.append(f"{where}: {len(named)} failed functions for {failed} failed in the sample and {len(again)} "
                       "re-judged failing again")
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
        elif failed and v == "fail" and int(failed) == 0 and not again:
            out.append(f"{where}: verdict fail with 0 failed and no re-judged function failing again")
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
    if folder.is_dir():
        for p in sorted(folder.iterdir()):
            if p.name not in named_sides:
                out.append(f"{folder.name}/{p.name}: no drawn row of {path.name} names this side file "
                           "(<family>-<seed>.csv)")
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


def base_problems(path: Path, base: str, git=None, rel: str = "data/family_reads.csv") -> list[str]:
    """What `check --base` adds: against the merge base of `base` and HEAD, every read recorded there is still in the
    file (found by family, generator_commit, date and seed) with the same FIXED_COLUMNS, those the base's file
    has, and a draw pending there keeps its `rejudge`. So a cause or a failed function cannot be edited after the
    read (coordinator's review of #1219). Every side file of text hashes the base has (read_hash) is still there,
    unchanged. `rel` is the file's path in the repository; `git` stands in for
    progress._git in tests."""
    git = git or progress._git
    code, mb = git("merge-base", base, "HEAD")
    if code != 0 or not mb.strip():
        return [f"git cannot find the merge base of {base} and HEAD: fetch {base} first"]
    out = side_problems(path, mb.strip(), git, rel)
    code, text = git("show", f"{mb.strip()}:{rel}")
    if code != 0:
        return out   # the file is new
    lines = [ln for ln in text.splitlines() if ln.strip()]
    if not lines:
        return out
    columns = next(csv.reader([lines[0]]))
    key_of = lambda r: tuple((r.get(k) or "").strip() for k in ("family", "generator_commit", "date", "seed"))  # noqa: E731
    head: dict[tuple, list[dict]] = {}
    for ln in lines_of(path)[1:]:
        if ln.strip():
            r = parse(ln)
            head.setdefault(key_of(r), []).append(r)
    for n, ln in enumerate(lines[1:], 2):
        values = next(csv.reader([ln]))
        old = {c: (values[i] if i < len(values) else "") for i, c in enumerate(columns)}
        where = f"{rel}:{n} at the base ({old.get('family', '')}, {old.get('date', '')})"
        match = head.get(key_of(old))
        if not match:
            out.append(f"{where}: no longer in the file with the same family, generator_commit, date and seed")
            continue
        new = match.pop(0)
        fixed = FIXED_COLUMNS if progress.verdict(old) in ("pass", "fail") else ("rejudge",)
        for c in fixed:
            if c in columns and (old.get(c) or "").strip() != (new.get(c) or "").strip():
                out.append(f"{where}: its {c} changed against the base ({(old.get(c) or '').strip()!r} -> "
                           f"{(new.get(c) or '').strip()!r}); a recorded read keeps it")
    return out


def side_problems(path: Path, mb: str, git, rel: str = "data/family_reads.csv") -> list[str]:
    """The side files of text hashes that differ in the working tree from the commit that first added them (renames
    read as a delete and an add, so a file moved away and back, or deleted and added again, is held to its first
    version), and those
    at the commit `mb` (base_problems) that are gone from, or differ in, the working tree: a read's hashes are
    written once, at its draw, and committed with its pending row."""
    folder = posixpath.splitext(rel)[0]
    out = []
    here = read_hash.side_dir(path)
    for p in sorted(here.iterdir()) if here.is_dir() else []:
        code, adds = git("log", "--no-renames", "--diff-filter=A", "--format=%H", "HEAD", "--",
                         f"{folder}/{p.name}")
        added = adds.split()[-1] if code == 0 and adds.split() else ""   # the oldest: a later add-again counts not
        if not added:
            continue   # not committed yet
        code, first = git("show", f"{added}:{folder}/{p.name}")
        if code == 0 and p.is_file() and p.read_text(encoding="utf-8").splitlines() != first.splitlines():
            out.append(f"{folder}/{p.name}: a side file of text hashes changed since the commit that first added it "
                       f"({added[:12]}); draw writes it once")
    # Quoted on purpose (core.quotePath=true, git's default) and unquoted here: the quoted text is ASCII, so it
    # survives `git` decoding stdout in the locale's encoding, which a raw non-ASCII name does not. Read as it was,
    # a quoted name made `git show` fail and the loop skipped that side file.
    code, names = git("-c", "core.quotePath=true", "ls-tree", "--name-only", f"{mb}:{folder}")
    if code != 0:
        return out   # no side file at the base
    for name in [changed_paths.unquote_path(n) for n in names.splitlines() if n.strip()]:
        if changed_paths.CONTROL.search(name):
            out.append(f"{folder}/{changed_paths.shown(name)}: control character (a newline, say) in the file name")
            continue
        code, old = git("show", f"{mb}:{folder}/{name}")
        if code != 0:
            continue
        now = read_hash.side_dir(path) / name
        if not now.is_file():
            out.append(f"{folder}/{name}: a side file of text hashes at the base is gone")
        elif now.read_text(encoding="utf-8").splitlines() != old.splitlines():
            out.append(f"{folder}/{name}: a side file of text hashes changed against the base; draw writes it once")
    return out


def rejudge_entries(family: str, earlier: list[dict], commit: str, paths: list[str], git, version: str,
                    index) -> list[tuple[str, str, str, int, str]]:
    """resolve_rejudge's entries for a read after `earlier` (the family's rows above it) drawn at `commit`; SystemExit,
    for the coordinator, when a function to re-judge cannot be found (draw and record share it)."""
    names = rejudge_for(earlier)
    if not names:
        return []
    prev = carried(earlier)
    moved = release_moved(prev, commit, paths, git)
    if moved is None:
        raise SystemExit(f"git cannot name the release of the failed read of {prev['date']} "
                         f"({prev['generator_commit']}): fetch the whole history")
    entries, bad = resolve_rejudge(names, progress.list_items(prev, "failed_addresses"), family, index(version),
                                   moved)
    if bad:
        raise SystemExit(f"a failed function of the read of {prev['date']} (seed {prev['seed']}) cannot be found to "
                         "re-judge or resolved, so nothing is drawn or recorded; tell the coordinator, who decides: "
                         + "; ".join(bad))
    return entries


def draw(family: str, path: Path, count: int, version: str, git=None, state=None, sampler=None,
         today: str | None = None, size_why: str = "", base_ref: str = "origin/main",
         index=None, hasher=None) -> tuple[dict, list, list]:
    """Append a pending row for a new read of `family` and return (row, sample, the rejudge_entries); SystemExit with
    the reason when a draw is refused (the module docstring). `git`, `state`, `sampler`, `index` (generated) and
    `today` stand in for the real ones in tests. The seed is derive_seed's, never given. The sample's text hashes
    (`hasher`, read_hash.text_hash's by default) go into the read's side file (read_hash.side_file)."""
    git = git or progress._git
    sampler = sampler or sample
    index = index or generated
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
    rejudge = rejudge_for(family_rows)
    entries = rejudge_entries(family, family_rows, head, paths, git, version, index)
    picked, population = sampler(family, seed, count, version)
    if not picked:
        raise SystemExit(f"{family} has no functions in check.py's cache for {version}: run check.py first")
    side = read_hash.side_file({"family": family, "seed": str(seed)}, read_hash.side_dir(path))
    if side is None:
        raise SystemExit(f"{family!r} cannot name a side file of text hashes (lowercase letters, digits, - and _)")
    if hasher is None:
        import refl_families
        shared = refl_families.Headers(ROOT)
        hasher = lambda f, n: read_hash.text_hash(f, n, ROOT, shared)  # noqa: E731
    hashes = []
    for f, a, n in picked:
        found = hasher(f, n)
        if found is None:
            raise SystemExit(f"no text hash for {n} ({f}, {a:#x}): its file or class macro is not found")
        hashes.append(found)
    notes = (f"drawn by tools/family_read.py: random.Random({seed}).sample over the {population} functions "
             f"tools/refl_families.py puts in {family}, sorted by address")
    if len(picked) != STANDARD_SIZE:
        notes += f"; sample size {len(picked)} because " + (
            size_why.strip() if count != STANDARD_SIZE else f"the family has only {population} functions")
    if rejudge:
        notes += (f"; re-judge first the {len(rejudge)} failed function{'s' if len(rejudge) != 1 else ''} of the "
                  "failed read it follows (column rejudge): the read passes only if they pass too")
    row = {"family": family, "scope": SCOPE, "generator_commit": head, "date": today or datetime.date.today().isoformat(),
           "sample_size": str(len(picked)), "verdict": "pending", "reader": "", "notes": notes,
           "failed": "", "seed": str(seed), "seed_from": base.strip(), "rejudge": progress.LIST_SEP.join(rejudge)}
    read_hash.write(side, picked, hashes)
    text = path.read_text(encoding="utf-8")
    path.write_text(text + ("" if text.endswith("\n") else "\n") + serialize(row) + "\n", encoding="utf-8")
    return row, picked, entries


def split_items(values) -> list[str]:
    """Items given apart or joined with `|`, each once, in order."""
    return list(dict.fromkeys(p.strip() for c in values for p in c.split("|") if p.strip()))


def record(family: str, path: Path, failed: int, reader: str, notes: str, cause: list[str] | tuple = (),
           git=None, failed_functions: list[str] | tuple = (), rejudged: list[str] | tuple = (),
           version: str = "2.1.0", sampler=None, index=None) -> dict:
    """Fill in the family's pending row: the count of the sample's failures, the reader, the note, and:
    `failed_functions`, the sample's functions that failed (one per counted failure), each a name of the sample drawn
    again from the row's seed (`sampler`), so a made-up or shortened name is refused;
    `rejudged`, `NAME=pass`, `NAME=fail` or `NAME=gone` for each function of the row's `rejudge` (draw wrote it),
    every one, as rejudge_entries finds it (`gone` exactly for one it resolves as gone);
    `cause`, the repository paths the failures were caused by (each may hold several separated by `|`).
    The verdict is `pass` exactly when no sampled function failed and every re-judged one passed or is gone; a failed
    read needs a cause, a passed one takes none. The row's `failed_functions` are the sample's failures and the
    re-judged functions that failed again, and `failed_addresses` their addresses. `git`, `sampler` and `index`
    (generated) stand in for the real ones in tests."""
    git = git or progress._git
    sampler = sampler or sample
    index = index or generated
    paths = split_items(cause)
    sampled_failed = split_items(failed_functions)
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
    if len(sampled_failed) != failed:
        raise SystemExit(f"--failed {failed} with {len(sampled_failed)} --failed-function: name each sampled function "
                         "that failed, once")
    address: dict[str, int] = {}
    side = read_hash.side_file(row, read_hash.side_dir(path))
    row_no = sum(1 for ln in lines[1:at[0] + 1] if ln.strip())
    wants_side = row_no >= read_hash.HASHES_FROM_ROW or (side is not None and side.is_file())
    if wants_side and (side is None or not side.is_file()):
        raise SystemExit(f"no side file of text hashes for this draw ({read_hash.side_dir(Path(path.name)).name}/"
                         f"{side.name if side else '?'}): draw writes it; draw again if it was lost before a commit")
    picked = sampler(family, int(row["seed"]), size, version)[0] if sampled_failed or wants_side else []
    if wants_side:
        listed = [(r["file"], r["address"], r["function"]) for r in read_hash.read(side)]
        if listed != [(f, f"{a:#x}", n) for f, a, n in picked]:
            raise SystemExit(f"{side.name} does not list the sample drawn again from seed {row['seed']} (file, "
                             "address and name, in order): it is draw's, never edited")
    if sampled_failed:
        in_sample = {n: a for _, a, n in picked}
        for n in sampled_failed:
            if n not in in_sample:
                like = [s for s in in_sample if s.endswith("::" + n)]
                raise SystemExit(f"--failed-function {n} is not a function of this read's sample (drawn again from "
                                 f"seed {row['seed']}): give each name exactly as draw printed it"
                                 + (f" (did you mean {', '.join(like)}?)" if like else ""))
            address[n] = in_sample[n]
    rejudge = progress.list_items(row, "rejudge")
    verdicts: dict[str, str] = {}
    for item in rejudged:
        name, _, v = item.rpartition("=")
        name, v = name.strip(), v.strip().lower()
        if not name or v not in ("pass", "fail", "gone"):
            raise SystemExit(f"--rejudged {item!r} is not NAME=pass, NAME=fail or NAME=gone")
        if name not in rejudge:
            raise SystemExit(f"--rejudged {name} is not in the row's rejudge list ({', '.join(rejudge) or 'empty'})")
        if name in verdicts:
            raise SystemExit(f"--rejudged {name} is given twice")
        verdicts[name] = v
    missing = [fn for fn in rejudge if fn not in verdicts]
    if missing:
        raise SystemExit("the row lists functions to re-judge first; give --rejudged NAME=pass|fail for each of: "
                         + ", ".join(missing))
    if rejudge:
        earlier = [parse(ln) for ln in lines[1:at[0]] if ln.strip() and parse(ln)["family"].strip() == family]
        entries = rejudge_entries(family, earlier, row["generator_commit"].strip(), progress.release_paths(row), git,
                                  version, index)
        if [e[0] for e in entries] != rejudge:
            raise SystemExit("the row's rejudge is not the failed functions of the failed read it follows: run "
                             "tools/family_read.py check")
        for name, how, _, addr, now in entries:
            if (verdicts[name] == "gone") != (how == "gone"):
                raise SystemExit(
                    f"--rejudged {name}={verdicts[name]}: " + (
                        f"it is gone ({addr:#x} is no longer generated after a release change): give {name}=gone"
                        if how == "gone" else
                        f"it is in {family} at {addr:#x}" + (f" as {now}" if now != name else "")
                        + ": judge it, pass or fail"))
            address.setdefault(name, addr)
    again = [fn for fn in rejudge if verdicts[fn] == "fail"]
    gone = [fn for fn in rejudge if verdicts[fn] == "gone"]
    fails = bool(failed or again)
    if fails and not paths:
        raise SystemExit("a failed read names its cause: --cause PATH for each file whose text failed (the header "
                         "or source, the generator or a hand-kept file it reads), so that a change to it clears the "
                         "read")
    if not fails and paths:
        raise SystemExit("--cause is for a failed read only")
    why = cause_problems(paths, row["generator_commit"].strip(), git) if paths else []
    if why:
        raise SystemExit("; ".join(why))
    named = list(dict.fromkeys(sampled_failed + again))
    judged = (f"; re-judged first: {sum(v == 'pass' for v in verdicts.values())} pass, {len(again)} fail"
              + (f", {len(gone)} gone (no longer generated after a release change: "
                 f"{', '.join(gone)})" if gone else "")) if rejudge else ""
    row.update(failed=str(failed), verdict="fail" if fails else "pass", reader=reader,
               notes=row["notes"] + judged + (f"; {notes}" if notes else ""), cause=progress.LIST_SEP.join(paths),
               failed_functions=progress.LIST_SEP.join(named),
               failed_addresses=progress.LIST_SEP.join(f"{address[n]:#x}" for n in named))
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
    r.add_argument("--failed-function", action="append", default=[], metavar="NAME",
                   help="a sampled function that failed, by the sample's name (one for each of --failed)")
    r.add_argument("--rejudged", action="append", default=[], metavar="NAME=pass|fail|gone",
                   help="the verdict of a function the row lists to re-judge first (one for each; gone only where "
                        "draw printed GONE)")
    r.add_argument("--version", default="2.1.0")
    r.add_argument("--cause", action="append", default=[], metavar="PATH",
                   help="a file whose text failed the read (repeat for each; required for a failed read)")
    c = sub.add_parser("check", help="check data/family_reads.csv on its own, and with --base against a base")
    c.add_argument("--base", help="also: no recorded read of the merge base with REF lost or changed in "
                                  f"{', '.join(FIXED_COLUMNS)}")
    sub.add_parser("status", help="each family's pooled reads of the current release")
    args = ap.parse_args(argv)
    changed_paths.safe_console()
    path = progress.FAMILY_READS
    if args.command == "check":
        found = problems(path)
        if args.base:
            found += base_problems(path, args.base)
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
        row, picked, entries = draw(args.family, path, args.count, args.version, size_why=args.size_why)
        print(f"drew seed {row['seed']} for {args.family} at {row['generator_commit']} (derived with origin/main at "
              f"{row['seed_from'][:12]}): {len(picked)} functions "
              f"({row['notes']}); recorded as pending in {path.relative_to(ROOT).as_posix()}: commit that row before "
              "the sample is read")
        if entries:
            print("re-judge first (the failed functions of the failed read this one follows; the read passes only if "
                  "every one passes; record each with --rejudged NAME=pass|fail by its recorded name, the fourth column, "
                  "and a GONE one, no longer in the family, with --rejudged NAME=gone):")
        for name, how, f, a, now in entries:
            tag = "GONE" if how == "gone" else "REJUDGE"
            print(f"{tag}\t{f}\t{a:#x}\t{name}" + (f"\t(now {now})" if how == "renamed" else ""))
        for f, a, n in picked:
            print(f"{f}\t{a:#x}\t{n}")
        if args.json:
            args.json.parent.mkdir(parents=True, exist_ok=True)
            first = [{"file": f, "address": f"{a:#x}", "name": name, "rejudge": how, "now": now}
                     for name, how, f, a, now in entries]
            args.json.write_text(json.dumps(first + [{"file": f, "address": f"{a:#x}", "name": n}
                                                     for f, a, n in picked], indent=1), encoding="utf-8")
        return 0
    row = record(args.family, path, args.failed, args.reader, args.notes, args.cause,
                 failed_functions=args.failed_function, rejudged=args.rejudged, version=args.version)
    print(f"recorded {args.family} ({row['date']}, seed {row['seed']}): {row['failed']} of {row['sample_size']} "
          f"failed, verdict {row['verdict']}" + (f"; failed functions {row['failed_functions']}"
                                                 if row["failed_functions"] else "")
          + (f"; cause {row['cause']}" if row["cause"] else ""))
    return 0


if __name__ == "__main__":
    sys.exit(main())
