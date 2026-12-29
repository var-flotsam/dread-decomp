#!/usr/bin/env python3
"""Draw, record and check the sampled reads of the generated sub-families (data/family_reads.csv).

A generated sub-family (tools/refl_families.py) other than reflection-declared (progress.COUNTED_BY_CHECKS) counts
toward the headline once a sampled read of it passes
(CLAUDE.md, "Purpose and completion"). The owner's decision of 2026-12-15 (the friction audit's 2.8): a family's read
stands until the family's generated text or its membership changes. Each read records the sub-family's key
(refl_families.family_keys: the SHA-256 of each member's address, name, file and the text a reader judges, as
text_hash hashes it: its own text and what is in its reach, comments included), and tools/progress.py counts the
read while that is the sub-family's key. So:

- one read per key: a key that has a read (passed or failed) is never drawn again. A failed read stands until the
  family's text or membership changes (a fix merged); then the key is another, and a new read of it decides;
- the seed is derived from the family and its key (derive_seed), so a key has one sample, whoever draws it;
- a read of STANDARD_SIZE functions passes when none of them fails, and fails when any does. A family of fewer
  functions is read whole; a smaller sample of a larger family is never drawn, and tools/progress.py counts no pass
  of one (decision 8 replaced the pooled bound with one read of 20, not with one read of any size);
- nothing is written before the read: `draw` prints the sample, `record` checks that the read is of the key now (the
  draw's seed) and appends the complete row.

What a reader judges (owner, 2026-12-15, the audit's 2.14): the function's own text and its own class's declaration,
one level deep, base classes included (.claude/agents/family-reader.md), the reach tools/refl_families.py's rule
looks at (DEPTH 1).

  draw FAMILY     works out the sub-families' keys (from check.py's cache and the tree, memoised by
                  tools/progress.py), derives the seed of FAMILY's key, and prints the key, the seed and the sample
                  (`tools/refl_families.py --sample FAMILY --seed SEED` draws the same). It refuses when src/,
                  include/, data/ (data/family_reads.csv aside) or tools/ differ from HEAD, untracked files included
                  (a key must be a commit's), when the key already has a read, when FAMILY is not a sub-family or
                  never counts (progress.UNCOUNTED_SUBFAMILIES), a sample smaller than STANDARD_SIZE (a smaller
                  family is read whole at the standard size), and a larger one without --size-why. It writes
                  nothing tracked; --json writes the sample to a file too.
  record FAMILY   --seed SEED (the draw's) --failed N, one --failed-function NAME for each failure (a name of the
                  sample), --reader, --notes: works the key out again and refuses when SEED is not its seed (the text
                  or membership changed since the draw: draw again), when the key already has a read, or on any of
                  draw's refusals; then appends the row, verdict `pass` exactly when N is 0, the failed functions and
                  their addresses in the notes.
  check           the file: the header, the verdicts (pass, fail), a `failed` count within the sample and agreeing
                  with the verdict, a sample size of STANDARD_SIZE unless the notes say why (`sample size N because
                  ...`), dates that never decrease in file order, no seed used twice by one family; a keyed row has a
                  64-hex key, the seed derive_seed gives for it, a sub-family's name, no other read of the same
                  family and key, and a sample of STANDARD_SIZE or more unless it is the whole family (its notes, as
                  record writes them, say it drew over as many functions as it read). A row with no key is history
                  (the reads before 2026-12-15, counted then by generator release; tools/progress.py counts none of
                  them): only the first LEGACY_ROWS rows may have none. With --base REF (the policy job), also that
                  no read recorded at the merge base with REF is lost or changed in FIXED_COLUMNS (those both files
                  have).
  status          each sub-family's key now and what its reads mean (needs check.py's cache).
  migrate         rewrites a file in the columns used before 2026-12-15 (OLD_COLUMNS) in today's: the dropped
                  columns (seed_from, cause, failed_functions, rejudge, failed_addresses) go into the row's notes, a
                  pending draw is dropped, and the side files of text hashes under data/family_reads/ are deleted.
                  A file in today's columns is left as it is.

What this does not stop: a merged change to the family's text or membership (a regenerated file, a header that moves a
function to another sub-family) gives a new key and so a new sample, even when the change is trivial. A read is about
the text it read, so that is the rule working; but it is also the only way to draw again, and it takes a merge.

Usage: python tools/family_read.py draw reflection-functions [--count 20 | --count N>20 --size-why "..."] [--json PATH]
       python tools/family_read.py record reflection-functions --seed SEED --failed 0 --reader "independent subagent" \
           --notes "..."
       python tools/family_read.py record reflection-functions --seed SEED --failed 1 --reader "..." --notes "..." \
           --failed-function GUI::CCreditsButton::refl_GetClass
       python tools/family_read.py check [--base origin/main]
       python tools/family_read.py status
       python tools/family_read.py migrate
"""

from __future__ import annotations

import argparse
import csv
import datetime
import hashlib
import io
import json
import random
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

import progress  # noqa: E402
import changed_paths  # noqa: E402  (safe_console)

SCOPE = "src/reflection/*.cpp"   # the scope of a sub-family's row (the rule, not the glob, decides membership)
VERDICTS = ("pass", "fail")
STANDARD_SIZE = progress.STANDARD_READ   # CLAUDE.md: 20 random functions a read
# The rows written before reads were keyed (2026-11-23 to 2026-12-15): history, with no key. Every row after them is
# recorded by `record`, with its key.
LEGACY_ROWS = 29
# The columns a recorded read keeps for good (`check --base`): what it was of and what it found.
FIXED_COLUMNS = ("scope", "sample_size", "verdict", "failed", "key")
# The file's columns before 2026-12-15, which `migrate` reads.
OLD_COLUMNS = ["family", "scope", "generator_commit", "date", "sample_size", "verdict", "reader", "notes", "failed",
               "seed", "seed_from", "cause", "failed_functions", "rejudge", "failed_addresses"]
SIZE_WHY = re.compile(r"sample size (\d+) because \S")
POPULATION = re.compile(r"\.sample over the (\d+) functions\b")   # record's notes: what the sample was drawn over
KEY = re.compile(r"[0-9a-f]{64}$")
# What a key is computed from lives under these (the generated sources, the headers the rule reads, the data the rule
# and the generators read, the rule itself): draw and record want them as HEAD has them.
TREE_PATHS = ("src", "include", "data", "tools")
SEED_FORMAT = "family-read 2"


def derive_seed(family: str, key: str) -> int:
    """The seed of the read of `family` whose key is `key`: the first 8 bytes of the SHA-256 of both, read as an
    unsigned big-endian integer. One key, one sample."""
    return int.from_bytes(hashlib.sha256(f"{SEED_FORMAT}\n{family}\n{key}".encode("utf-8")).digest()[:8], "big")


def parse(line: str, columns: list[str] | None = None) -> dict:
    """One line of the file as a row (missing trailing columns empty)."""
    columns = columns or progress.FAMILY_COLUMNS
    values = next(csv.reader([line]))
    return {c: (values[i] if i < len(values) else "") for i, c in enumerate(columns)}


def serialize(row: dict) -> str:
    """A row as one line of the file (the columns in order, quoted only where needed)."""
    buf = io.StringIO()
    csv.writer(buf, lineterminator="").writerow([row.get(c, "") for c in progress.FAMILY_COLUMNS])
    return buf.getvalue()


def lines_of(path: Path) -> list[str]:
    return path.read_text(encoding="utf-8").splitlines()


def rows_of(path: Path) -> list[dict]:
    return [parse(ln) for ln in lines_of(path)[1:] if ln.strip()]


def side_dir(path: Path) -> Path:
    """Where the side files of text hashes were (data/family_reads/, beside the file; gone since 2026-12-15)."""
    return path.with_suffix("")


def problems(path: Path, legacy: int = LEGACY_ROWS, subfamilies: dict[str, str] | None = None) -> list[str]:
    """What is wrong with the file (the `check` command); `legacy` and `subfamilies` stand in for LEGACY_ROWS and
    progress.subfamilies() in tests."""
    subs = progress.subfamilies() if subfamilies is None else subfamilies
    lines = lines_of(path)
    if not lines or lines[0] != ",".join(progress.FAMILY_COLUMNS):
        return [f"{path.name}: the header is not {','.join(progress.FAMILY_COLUMNS)}"
                + (" (tools/family_read.py migrate)" if lines and lines[0] == ",".join(OLD_COLUMNS) else "")]
    out, seeds, keys, last_date, index = [], {}, {}, "", 0
    for n, line in enumerate(lines[1:], 2):
        if not line.strip():
            continue
        r = parse(line)
        index += 1
        family = r["family"].strip()
        where = f"{path.name}:{n} ({family}, {r['date']})"
        date = r["date"].strip()
        if date < last_date:
            out.append(f"{where}: its date is earlier than the row above's {last_date} (rows are appended in order)")
        last_date = max(last_date, date)
        if not family or not r["scope"].strip() or not date:
            out.append(f"{where}: family, scope and date are required")
        v = progress.verdict(r)
        if v not in VERDICTS:
            out.append(f"{where}: verdict {r['verdict']!r}, not one of {', '.join(VERDICTS)}")
        size = r["sample_size"].strip()
        if not size.isdigit() or int(size) == 0:
            out.append(f"{where}: sample_size {size!r} is not a positive number")
        elif int(size) != STANDARD_SIZE:
            why = SIZE_WHY.search(r["notes"] or "")
            if not why or why.group(1) != size:
                out.append(f"{where}: a sample of {size}, not {STANDARD_SIZE}, and the notes do not say why "
                           f"(`sample size {size} because ...`)")
        failed = r["failed"].strip()
        if not failed.isdigit():
            out.append(f"{where}: failed {failed!r} is not a number")
        elif size.isdigit() and int(failed) > int(size):
            out.append(f"{where}: {failed} failed of a sample of {size}")
        elif v == "pass" and int(failed) != 0:
            out.append(f"{where}: verdict pass with {failed} failed")
        elif v == "fail" and int(failed) == 0:
            out.append(f"{where}: verdict fail with 0 failed")
        seed = r["seed"].strip()
        if seed and not seed.isdigit():
            out.append(f"{where}: seed {seed!r} is not a number")
        elif seed and (family, seed) in seeds:
            out.append(f"{where}: seed {seed} already drawn for {family} (line {seeds[(family, seed)]})")
        elif seed:
            seeds[(family, seed)] = n
        key = r["key"].strip()
        if not key:
            if index > legacy:
                out.append(f"{where}: no key: a read after the first {legacy} rows records its family's key "
                           "(tools/family_read.py record writes it)")
            continue
        if not KEY.match(key):
            out.append(f"{where}: key {key!r} is not 64 lowercase hex digits")
            continue
        if family not in subs:
            out.append(f"{where}: {family} is not a sub-family ({', '.join(sorted(subs))})")
        if seed != str(derive_seed(family, key)):
            out.append(f"{where}: seed {seed or '(none)'} is not the one its family and key give "
                       f"({derive_seed(family, key)})")
        if (family, key) in keys:
            out.append(f"{where}: a second read of {family}'s key {key[:12]} (line {keys[(family, key)]}): a read "
                       "stands until the family's text or membership changes")
        else:
            keys[(family, key)] = n
        if size.isdigit() and 0 < int(size) < STANDARD_SIZE:
            drawn = POPULATION.search(r["notes"] or "")
            if not drawn or drawn.group(1) != size:
                out.append(f"{where}: a keyed read of {size} functions"
                           + (f" of the family's {drawn.group(1)}" if drawn else "")
                           + f": a read smaller than {STANDARD_SIZE} is of the whole family or none "
                             "(tools/family_read.py draw reads a smaller family whole), and its notes say what it was "
                             "drawn over")
    folder = side_dir(path)
    for p in sorted(folder.iterdir()) if folder.is_dir() else []:
        out.append(f"{folder.name}/{p.name}: side files of text hashes are no longer kept (2026-12-15: a read is "
                   "keyed on its family's text and membership); tools/family_read.py migrate removes them")
    return out


def base_problems(path: Path, base: str, git=None, rel: str = "data/family_reads.csv") -> list[str]:
    """What `check --base` adds: against the merge base of `base` and HEAD, every read recorded there (a pending draw
    of the columns before 2026-12-15 aside) is still in the file, found by family, generator_commit, date and seed,
    with the same FIXED_COLUMNS, those both files have. `rel` is the file's path in the repository; `git` stands in
    for progress._git in tests."""
    git = git or progress._git
    code, mb = git("merge-base", base, "HEAD")
    if code != 0 or not mb.strip():
        return [f"git cannot find the merge base of {base} and HEAD: fetch {base} first"]
    code, text = git("show", f"{mb.strip()}:{rel}")
    if code != 0:
        return []   # the file is new
    lines = [ln for ln in text.splitlines() if ln.strip()]
    if not lines:
        return []
    columns = next(csv.reader([lines[0]]))
    compared = [c for c in FIXED_COLUMNS if c in columns and c in progress.FAMILY_COLUMNS]
    key_of = lambda r: tuple((r.get(k) or "").strip() for k in ("family", "generator_commit", "date", "seed"))  # noqa: E731
    head: dict[tuple, list[dict]] = {}
    for r in rows_of(path):
        head.setdefault(key_of(r), []).append(r)
    out = []
    for n, ln in enumerate(lines[1:], 2):
        old = parse(ln, columns)
        if progress.verdict(old) == "pending":
            continue   # a draw of the columns before 2026-12-15, never a read
        where = f"{rel}:{n} at the base ({old.get('family', '')}, {old.get('date', '')})"
        match = head.get(key_of(old))
        if not match:
            out.append(f"{where}: no longer in the file with the same family, generator_commit, date and seed")
            continue
        new = match.pop(0)
        for c in compared:
            if (old.get(c) or "").strip() != (new.get(c) or "").strip():
                out.append(f"{where}: its {c} changed against the base ({(old.get(c) or '').strip()!r} -> "
                           f"{(new.get(c) or '').strip()!r}); a recorded read keeps it")
    return out


def sample(family: str, seed: int, count: int, classes: list) -> tuple[list[tuple[str, int, str]], int]:
    """(file, address, name) of the sample and the population's size: random.Random(seed).sample over the family's
    functions (classes' rows, sorted by address), as tools/refl_families.py --sample draws it."""
    pool = [c for c in classes if c[3] == family]
    picked = random.Random(seed).sample(pool, min(count, len(pool)))
    return [(c[0], c[1], c[2]) for c in picked], len(pool)


def tree_changes(git=None) -> list[str] | None:
    """The paths under TREE_PATHS that differ from HEAD or are untracked (data/family_reads.csv aside); None when git
    cannot tell."""
    git = git or progress._git
    code, out = git("status", "--porcelain=v1", "--untracked-files=all", "--", *TREE_PATHS,
                    ":(exclude)data/family_reads.csv")
    if code != 0:
        return None
    # `XY path` a line (the first line's leading space stripped by _git); a name git quotes is read back as itself
    return [changed_paths.unquote_path(ln.split(maxsplit=1)[-1]) for ln in out.splitlines() if ln.strip()]


def prepare(family: str, path: Path, count: int, version: str, size_why: str = "", git=None,
            classes: list | None = None) -> dict:
    """What draw and record both work out, or SystemExit with why a read cannot be drawn or recorded now:
    {"key", "seed", "commit", "sample", "population"}. `git` and `classes` (progress.split_classes) stand in for the
    real ones in tests."""
    git = git or progress._git
    subs = progress.subfamilies()
    if family not in subs:
        raise SystemExit(f"{family} is not a family this tool draws for: {', '.join(sorted(subs))}")
    if family in progress.UNCOUNTED_SUBFAMILIES:
        raise SystemExit(f"{family} never counts, whatever its reads say: {progress.UNCOUNTED_SUBFAMILIES[family]}")
    if family in progress.COUNTED_BY_CHECKS:
        raise SystemExit(f"{family} counts by the script checks hand-written code must pass, not by a read")
    if count < STANDARD_SIZE:
        raise SystemExit(f"a sample of {count}, fewer than {STANDARD_SIZE}, never counts: a family of fewer than "
                         f"{STANDARD_SIZE} functions is read whole by the standard draw (--count {STANDARD_SIZE})")
    if count != STANDARD_SIZE and not size_why.strip():
        raise SystemExit(f"a sample of {count}, not {STANDARD_SIZE}, needs --size-why (written into the notes)")
    changed = tree_changes(git)
    if changed is None:
        raise SystemExit("git could not list the working tree's changes")
    if changed:
        raise SystemExit(f"{len(changed)} file(s) under {', '.join(TREE_PATHS)} differ from HEAD or are untracked "
                         f"({', '.join(changed[:5])}{', ...' if len(changed) > 5 else ''}): a read's key must be a "
                         "commit's; commit them or set them aside first")
    code, head = git("rev-parse", "--short=12", "HEAD")
    if code != 0 or not head:
        raise SystemExit("git could not name HEAD")
    classes = progress.split_classes(version, memo=True) if classes is None else classes
    key = progress.split_keys(classes).get(family)
    if not key:
        raise SystemExit(f"{family} has no functions in check.py's cache for {version}: run check.py first")
    prior = next((r for r in rows_of(path) if r["family"].strip() == family and r["key"].strip() == key), None)
    if prior:
        raise SystemExit(f"{family}'s key {key[:12]} already has a read ({prior['date']}, {prior['verdict']}, seed "
                         f"{prior['seed']}): it stands until the family's generated text or membership changes")
    seed = derive_seed(family, key)
    picked, population = sample(family, seed, count, classes)
    return {"key": key, "seed": seed, "commit": head.strip(), "sample": picked, "population": population}


def draw(family: str, path: Path, count: int, version: str, size_why: str = "", git=None,
         classes: list | None = None) -> dict:
    """prepare's figures for a new read of `family`: nothing is written."""
    return prepare(family, path, count, version, size_why, git, classes)


def record(family: str, path: Path, seed: int, failed: int, reader: str, notes: str,
           failed_functions: list[str] | tuple = (), count: int = STANDARD_SIZE, size_why: str = "",
           version: str = "2.1.0", git=None, classes: list | None = None, today: str | None = None) -> dict:
    """Append the read of `family` drawn with `seed`: prepare again (the same refusals), then the seed must be the
    key's (else the text or membership changed since the draw), `failed` must be 0 to the sample's size with one
    `failed_functions` name each, a name of the sample, and `reader` is required. Returns the row."""
    got = prepare(family, path, count, version, size_why, git, classes)
    if seed != got["seed"]:
        raise SystemExit(f"seed {seed} is not the seed of {family}'s key now ({got['seed']}, key {got['key'][:12]}): "
                         "its generated text or membership changed since the draw, so the sample read is not this "
                         "key's; draw again and read the new sample")
    picked = got["sample"]
    if not 0 <= failed <= len(picked):
        raise SystemExit(f"--failed {failed} is not between 0 and the sample's {len(picked)}")
    if not reader.strip():
        raise SystemExit("--reader is required: who read it, and whether independent of the change")
    names = list(dict.fromkeys(n.strip() for n in failed_functions if n.strip()))
    if len(names) != failed:
        raise SystemExit(f"--failed {failed} with {len(names)} --failed-function: name each sampled function that "
                         "failed, once")
    in_sample = {n: a for _, a, n in picked}
    for n in names:
        if n not in in_sample:
            like = [s for s in in_sample if s.endswith("::" + n)]
            raise SystemExit(f"--failed-function {n} is not a function of this read's sample: give each name exactly "
                             "as draw printed it" + (f" (did you mean {', '.join(like)}?)" if like else ""))
    text = (f"drawn by tools/family_read.py: random.Random({seed}).sample over the {got['population']} functions "
            f"tools/refl_families.py puts in {family}, sorted by address, at key {got['key'][:12]}")
    if len(picked) != STANDARD_SIZE:
        text += f"; sample size {len(picked)} because " + (
            size_why.strip() if count != STANDARD_SIZE else f"the family has only {got['population']} functions")
    if names:
        text += "; failed: " + ", ".join(f"{n} ({in_sample[n]:#x})" for n in names)
    if notes.strip():
        text += f"; {notes.strip()}"
    row = {"family": family, "scope": SCOPE, "generator_commit": got["commit"],
           "date": today or datetime.date.today().isoformat(), "sample_size": str(len(picked)),
           "verdict": "fail" if failed else "pass", "reader": reader.strip(), "notes": text, "failed": str(failed),
           "seed": str(seed), "key": got["key"]}
    body = path.read_text(encoding="utf-8")
    path.write_text(body + ("" if body.endswith("\n") else "\n") + serialize(row) + "\n", encoding="utf-8",
                    newline="\n")
    return row


def migrate(path: Path) -> tuple[int, int, list[str]]:
    """Rewrite a file of OLD_COLUMNS in today's (module docstring): (rows kept, pending draws dropped, side files
    deleted). (0, 0, []) when the file is in today's columns already."""
    lines = lines_of(path)
    header = next(csv.reader([lines[0]])) if lines else []
    if header == progress.FAMILY_COLUMNS:
        return 0, 0, []
    if header != OLD_COLUMNS:
        raise SystemExit(f"{path.name}: the header is neither today's nor the one before 2026-12-15")
    out, kept, dropped = [",".join(progress.FAMILY_COLUMNS)], 0, 0
    for line in lines[1:]:
        if not line.strip():
            continue
        old = parse(line, OLD_COLUMNS)
        if progress.verdict(old) == "pending":
            dropped += 1
            continue
        extra = []
        if old["seed_from"].strip():
            extra.append(f"seed derived with origin/main at {old['seed_from'].strip()}")
        if old["cause"].strip():
            extra.append(f"cause {old['cause'].strip()}")
        if old["failed_functions"].strip():
            extra.append(f"failed functions {old['failed_functions'].strip()}"
                         + (f" (at {old['failed_addresses'].strip()})" if old["failed_addresses"].strip() else ""))
        if old["rejudge"].strip():
            extra.append(f"re-judged first {old['rejudge'].strip()}")
        row = {c: old.get(c, "") for c in progress.FAMILY_COLUMNS}
        if extra:
            row["notes"] = f"{old['notes']} [columns dropped 2026-12-15: {'; '.join(extra)}]"
        row["key"] = ""
        out.append(serialize(row))
        kept += 1
    path.write_text("\n".join(out) + "\n", encoding="utf-8", newline="\n")
    folder = side_dir(path)
    deleted = []
    for p in sorted(folder.glob("*.csv")) if folder.is_dir() else []:
        p.unlink()
        deleted.append(f"{folder.name}/{p.name}")
    if folder.is_dir() and not any(folder.iterdir()):
        folder.rmdir()
    return kept, dropped, deleted


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    sub = ap.add_subparsers(dest="command", required=True)
    d = sub.add_parser("draw", help="work out the family's key and seed and print the sample; writes nothing tracked")
    d.add_argument("family")
    d.add_argument("--count", type=int, default=STANDARD_SIZE)
    d.add_argument("--size-why", default="", help=f"why a sample larger than {STANDARD_SIZE} (into the notes)")
    d.add_argument("--version", default="2.1.0")
    d.add_argument("--json", type=Path, help="also write the sample here (a path under build/)")
    r = sub.add_parser("record", help="append the read of a family drawn with --seed")
    r.add_argument("family")
    r.add_argument("--seed", type=int, required=True, help="the seed draw printed")
    r.add_argument("--failed", type=int, required=True, help="functions of the sample that failed the read")
    r.add_argument("--failed-function", action="append", default=[], metavar="NAME",
                   help="a sampled function that failed, by the sample's name (one for each of --failed)")
    r.add_argument("--reader", required=True)
    r.add_argument("--notes", default="")
    r.add_argument("--count", type=int, default=STANDARD_SIZE, help="the draw's --count")
    r.add_argument("--size-why", default="", help="the draw's --size-why")
    r.add_argument("--version", default="2.1.0")
    c = sub.add_parser("check", help="check data/family_reads.csv on its own, and with --base against a base")
    c.add_argument("--base", help="also: no recorded read of the merge base with REF lost or changed in "
                                  f"{', '.join(FIXED_COLUMNS)}")
    s = sub.add_parser("status", help="each sub-family's key now and what its reads mean")
    s.add_argument("--version", default="2.1.0")
    sub.add_parser("migrate", help="rewrite the file of the columns before 2026-12-15 in today's")
    args = ap.parse_args(argv)
    changed_paths.safe_console()
    path = progress.FAMILY_READS
    rel = path.relative_to(ROOT).as_posix()
    if args.command == "check":
        found = problems(path)
        if args.base:
            found += base_problems(path, args.base)
        for p in found:
            print(f"FAMILY-READS  {p}")
        print(f"{len(found)} problem(s) in {rel}" if found else f"{rel}: ok")
        return 1 if found else 0
    if args.command == "migrate":
        kept, dropped, deleted = migrate(path)
        if not (kept or dropped or deleted):
            print(f"{rel}: in today's columns already; nothing to do")
            return 0
        print(f"{rel}: {kept} read(s) rewritten in today's columns, with no key (history); {dropped} pending draw(s) "
              f"dropped; {len(deleted)} side file(s) deleted" + (f" ({', '.join(deleted)})" if deleted else ""))
        return 0
    if args.command == "status":
        classes = progress.split_classes(args.version, memo=True)
        keys = progress.split_keys(classes)
        sizes = progress.split_sizes(classes)
        states, history = progress.split_states(progress.family_states(progress.read_family_reads(path), keys, sizes))
        for f in sorted(progress.subfamilies()):
            v = states.get(f)
            n = sizes.get(f, 0)
            what = ("not read" if not v else f"changed ({v['date']}; {v['detail']})" if v["state"] == "changed"
                    else f"{v['state']} ({progress.read_text(v)}" + (f"; {v['detail']})" if v["detail"] else ")"))
            print(f"{f}: key {keys[f][:12] if f in keys else '(none: no functions)'}, {n:,} functions: {what}"
                  + (f"; never counts: {progress.UNCOUNTED_SUBFAMILIES[f]}" if f in progress.UNCOUNTED_SUBFAMILIES
                     else ""))
        if history:
            print(f"history (not sub-families): {', '.join(history)}")
        return 0
    if args.command == "draw":
        got = draw(args.family, path, args.count, args.version, size_why=args.size_why)
        print(f"{args.family} at {got['commit']}: key {got['key']}, seed {got['seed']}; {len(got['sample'])} of its "
              f"{got['population']:,} functions, random.Random({got['seed']}).sample over them sorted by address. "
              f"Read them, then: tools/family_read.py record {args.family} --seed {got['seed']} --failed N ... "
              "(nothing is recorded until then)")
        for f, a, n in got["sample"]:
            print(f"{f}\t{a:#x}\t{n}")
        if args.json:
            args.json.parent.mkdir(parents=True, exist_ok=True)
            args.json.write_text(json.dumps({"family": args.family, "key": got["key"], "seed": got["seed"],
                                             "commit": got["commit"],
                                             "sample": [{"file": f, "address": f"{a:#x}", "name": n}
                                                        for f, a, n in got["sample"]]}, indent=1), encoding="utf-8")
        return 0
    row = record(args.family, path, args.seed, args.failed, args.reader, args.notes, args.failed_function,
                 args.count, args.size_why, args.version)
    print(f"recorded {args.family} ({row['date']}, seed {row['seed']}, key {row['key'][:12]}): {row['failed']} of "
          f"{row['sample_size']} failed, verdict {row['verdict']}; commit {rel}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
