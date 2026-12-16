#!/usr/bin/env python3
"""Which slow steps of the self-hosted check already passed with the inputs they have now (the runner's ledger).

The problem. The check job (.github/workflows/check-local.yml) skips as a whole when a run with the same inputs
already passed, by one hash over every DECOMP_PATHS file. Any change to one of those files, on the branch or on
main, makes it a new run, and its slow steps were decided by the pull request's own diff, so they ran again
every time the branch merged main: the result-used facts (about six minutes) and the re-judge of the verdict rows
the pull request changes (up to four minutes a row in pass 1). A branch that waited behind three merges paid for
them four times, with nothing they read having changed. (The function list's regeneration, once a third, runs on the
nightly and manual runs only since 2026-12-15, friction audit A39, so it keeps no record.)

The record. Each of those steps has an input set of its own, and a step that passed writes one line here, keyed by
the hash of that set at the commit under test:

  abi       the result-used facts: the tracked files ABI_PATHS matches
  verdict   one claim row of data/equivalence.csv judged again: the proof tools (below), the row's address and the
            hash of the whole row (row_hash(): digest, verdict, rules, detail, proof, cross-check), and for a
            `tested` or `behaves` row the path and git blob of the source file it was judged
            from (SOURCE_VERDICTS; the record's note names the path, so a later run can find the key again)

A later run whose step has the same key skips it. The steps still run only where they ran before (the workflow's
conditions are unchanged, and the nightly and manual runs never read a record), so a record can only take a run
away, never add a skip where the step would not have been asked for.

What a verdict record stands for: a fresh judgment on this runner of the code the row's digest names (the fresh
digest was the row's: a stale one is not recorded) came out at least as good as the row's verdict, under these
proof tools. The key holds the row, so a row changed in any column is judged again, and the proof tools, so a
changed tool judges every row again. The proof tools are every tracked file under tools/ or .github/ that
DECOMP_PATHS or EQUIV_TOOLS matches, and the data files EQUIV_TOOLS names; src/, include/ and the other tables are
left out on purpose: the digest is the judged function's code, what its relocations name, its read-only data and
its statics (tools/equiv_test.py digest()), and the project's own rule is that a row is current while its digest is
the code's (current()). The one exception: the mutation gate of a `tested` or `behaves` row mutates the source
text, so for those rows the key also holds the source file's blob, and a change to that file (one that still compiles
to the same code, say) judges the row again; a row with no source named (equiv_test.py's entry had no file) or one
not tracked is never recorded. What that leaves out: a header the source includes. Since 2026-12-15 (owner's
decision 6) no run judges every row again, nightly or by hand: a recorded row is judged again when its key changes.

Where. One text file on the runner, build/ci-records/passed.tsv under the checkout (build/ is gitignored and the
job checks out with clean: false, so it survives between runs; $DREAD_CI_RECORDS names another file). It never
leaves the runner: GitHub's Actions cache, which holds the whole check's record, cannot be shared between pull
requests (a cache written by one pull request's run is readable by that pull request alone), and a row judged in
one pull request's run is wanted in the run of the train that carries it (tools/train.py). A line: key, kind, a note
for the reader (an address or nothing), UTC time. A record older than MAX_AGE_DAYS does not count. A lost or damaged
file means every step runs, as before this tool.

Trust. The check job runs the pull request's own tools on the runner, so nothing here is a boundary against a
branch that means harm, as nothing in the job is (the workflow's header). Against mistakes: every key holds the git
blob of this file and of the workflow at the commit under test, so a run with a changed copy of either reads none
of the records the other copy wrote, and the reverse.

  have KIND                 exit 0 when the step's record exists (the workflow then skips it), 1 when it does not, on
                            any error, and on any event but pull_request and push ($GITHUB_EVENT_NAME: the nightly and
                            manual runs always run the step)
  record KIND               write the step's record (after it passed). Always exits 0: a record not written costs a
                            run, nothing else.
  judged                    take the rows with a verdict record out of the pull request's changed lists (--rows,
                            --formats: tools/equiv_audit.py `changed`'s files), in place, and list the rows of the
                            sample's order (--sample, left whole) that have one in --sample-recorded, for pr-rows
                            --recorded: they keep their place in the sample and are not judged again, so a record
                            never leaves the sample short. Always exits 0; on an error the lists stay as they are.
  record verdict --rows F   write a record for each row of F (tools/equiv_audit.py run --agreed-out: `ADDRESS
                            [SOURCE]` a line)
  list                      what the ledger holds, by kind (counts and ages; no key is a secret)

Everything is printed to standard output: Windows PowerShell 5.1 turns a native program's standard error into
error records, which ends a step that sets $ErrorActionPreference to stop.

Usage:
  python tools/ci_records.py have abi
  python tools/ci_records.py record abi
  python tools/ci_records.py judged --rows R.txt [--formats F.txt] [--sample S.txt --sample-recorded SR.txt]
  python tools/ci_records.py record verdict --rows AGREED.txt
  python tools/ci_records.py list
"""

from __future__ import annotations

import argparse
import datetime
import hashlib
import os
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import changed_paths  # noqa: E402  (tree_lines, quote_path: the hash of tracked entries, as the workflow's)
import equiv_audit  # noqa: E402    (workflow_pattern, read_table, read_addresses)

SELF = "tools/ci_records.py"
WORKFLOW = ".github/workflows/check-local.yml"
TABLE = ROOT / "data" / "equivalence.csv"
LEDGER = Path("build") / "ci-records" / "passed.tsv"
FORMAT = "c2"            # the key's format: raise it when a record's meaning changes (c2: the source of tested/behaves)
MAX_AGE_DAYS = 14        # a record older than this does not count
KEEP = 20_000            # lines kept when the ledger is trimmed (at twice this)
STEPS = {"abi": "ABI_PATHS"}   # kind -> the workflow's list of that step's inputs
SOURCE_VERDICTS = ("tested", "behaves")   # verdicts whose judge (the mutation gate) reads the source text
# The columns of data/equivalence.csv, in order: tools/equiv_test.py's FIELDS (tools/tests/test_ci_records.py keeps
# the two the same; not imported, as equiv_test.py loads the whole engine).
ROW_FIELDS = ("address", "digest", "verdict", "rules", "detail", "proof", "crosscheck")
ROW_FORMAT = "r1"
SKIPPING_EVENTS = ("pull_request", "push")
KEY = re.compile(r"^[0-9a-f]{64}$")


def ledger_path(root: Path = ROOT) -> Path:
    named = os.environ.get("DREAD_CI_RECORDS")
    return Path(named) if named else root / LEDGER


def now() -> datetime.datetime:
    return datetime.datetime.now(datetime.timezone.utc)


def stamp(t: datetime.datetime) -> str:
    return t.strftime("%Y-%m-%dT%H:%MZ")


def parse_stamp(text: str) -> datetime.datetime | None:
    try:
        return datetime.datetime.strptime(text, "%Y-%m-%dT%H:%MZ").replace(tzinfo=datetime.timezone.utc)
    except ValueError:
        return None


def read(path: Path, at: datetime.datetime | None = None) -> dict[str, tuple[str, str, str]]:
    """key -> (kind, note, time) of every well-formed line no older than MAX_AGE_DAYS; a later line wins. A missing
    file is an empty ledger, and a line that does not parse is skipped (a half-written last line, say)."""
    at = at or now()
    out: dict[str, tuple[str, str, str]] = {}
    try:
        text = path.read_text(encoding="utf-8", errors="replace")
    except OSError:
        return out
    for line in text.splitlines():
        parts = line.split("\t")
        if len(parts) != 4 or not KEY.match(parts[0]):
            continue
        when = parse_stamp(parts[3])
        if when is None or (at - when).days >= MAX_AGE_DAYS or when > at + datetime.timedelta(days=1):
            continue
        out[parts[0]] = (parts[1], parts[2], parts[3])
    return out


def append(path: Path, entries: list[tuple[str, str, str]], at: datetime.datetime | None = None) -> None:
    """Add (key, kind, note) lines; past twice KEEP lines the oldest are dropped (a replace, so a reader never
    sees half a file)."""
    if not entries:
        return
    at = at or now()
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open("a", encoding="utf-8", newline="\n") as fh:
        fh.write("".join(f"{k}\t{kind}\t{note}\t{stamp(at)}\n" for k, kind, note in entries))
    lines = path.read_text(encoding="utf-8", errors="replace").splitlines()
    if len(lines) > 2 * KEEP:
        tmp = path.with_suffix(".tmp")
        tmp.write_text("".join(ln + "\n" for ln in lines[-KEEP:]), encoding="utf-8", newline="\n")
        os.replace(tmp, path)


def entries(root: Path, rev: str = "HEAD") -> list[tuple[str, str]]:
    """(`<mode> <type> <object>`, path) of every tracked entry at `rev` (tools/changed_paths.py tree_lines)."""
    return changed_paths.tree_lines(root, rev)


def hash_of(tree: list[tuple[str, str]], wanted) -> str:
    """sha256 over the entries `wanted(path)` keeps: the lines tools/changed_paths.py inputs_hash() hashes."""
    text = "".join(f"{meta}\t{changed_paths.quote_path(path)}\n" for meta, path in tree if wanted(path))
    return hashlib.sha256(text.encode("utf-8")).hexdigest()


def blob(tree: list[tuple[str, str]], path: str) -> str:
    """The tree's entry for `path` (mode, type and object), or ValueError: a key needs it."""
    for meta, p in tree:
        if p == path:
            return meta
    raise ValueError(f"{path} is not tracked at the commit under test")


def patterns(root: Path, rev: str = "HEAD") -> dict[str, re.Pattern]:
    """The workflow's path lists at `rev`, read from the committed file (not the working tree's copy)."""
    text = equiv_audit.git_ok(root, "show", f"{rev}:{WORKFLOW}")
    return {k: re.compile(equiv_audit.workflow_pattern(text, k))
            for k in ("DECOMP_PATHS", "EQUIV_TOOLS", *STEPS.values())}


def proof_tool(path: str, pats: dict[str, re.Pattern]) -> bool:
    """Whether `path` is one of the proof tools of a verdict record (the module's docstring)."""
    if changed_paths.hits(path, pats["EQUIV_TOOLS"]):
        return True
    return path.startswith(("tools/", ".github/")) and changed_paths.hits(path, pats["DECOMP_PATHS"])


def key(kind: str, tree: list[tuple[str, str]], inputs: str, *more: str) -> str:
    """A record's key: the format, the kind, this file's and the workflow's entries at the commit under test, the
    hash of the step's inputs, and for a verdict the address and the row's hash."""
    text = "\x1f".join([FORMAT, kind, blob(tree, SELF), blob(tree, WORKFLOW), inputs, *more])
    return hashlib.sha256(text.encode("utf-8")).hexdigest()


def step_key(kind: str, root: Path = ROOT, rev: str = "HEAD") -> str:
    tree = entries(root, rev)
    rx = patterns_of(tree, root, rev)[STEPS[kind]]
    return key(kind, tree, hash_of(tree, lambda p: changed_paths.hits(p, rx)))


def row_hash(row: dict) -> str:
    """The hash of a whole row of data/equivalence.csv: every column in ROW_FIELDS order (a missing one as empty).
    The same text and format as the run records of #1171 hashed it (that ledger is gone since 2026-12-15), so a
    record the runner already holds keeps its key."""
    text = "\x1f".join(str(row.get(f) or "") for f in ROW_FIELDS)
    return f"{ROW_FORMAT}:{hashlib.sha256(text.encode('utf-8')).hexdigest()[:32]}"


def verdict_key(tree: list[tuple[str, str]], tools: str, address: int, row: dict, source: str = "") -> str | None:
    """One verdict record's key, or None when the row cannot have one: a SOURCE_VERDICTS row whose source file is
    not named or not tracked at the commit under test (its mutation gate reads the source text, so the key holds
    the file's path and blob: the module's docstring)."""
    more = [f"{address:#x}", row_hash(row)]
    if str(row.get("verdict", "")) in SOURCE_VERDICTS:
        if not source:
            return None
        try:
            more.append(f"{source}\x1f{blob(tree, source)}")
        except ValueError:
            return None
    return key("verdict", tree, tools, *more)


_PATTERNS: dict[str, dict[str, re.Pattern]] = {}


def patterns_of(tree: list[tuple[str, str]], root: Path, rev: str) -> dict[str, re.Pattern]:
    """patterns(), read once per workflow blob (its entry in `tree` names the content: one git process fewer each
    later call)."""
    wf = blob(tree, WORKFLOW)
    if wf not in _PATTERNS:
        _PATTERNS[wf] = patterns(root, rev)
    return _PATTERNS[wf]


def proof_hash(root: Path, rev: str) -> tuple[list[tuple[str, str]], str]:
    """(the tree at `rev`, the hash of its proof tools)."""
    tree = entries(root, rev)
    pats = patterns_of(tree, root, rev)
    return tree, hash_of(tree, lambda p: proof_tool(p, pats))


def verdict_keys(table: dict[int, dict], addresses, root: Path = ROOT, rev: str = "HEAD",
                 sources: dict[int, str] | None = None) -> dict[int, str]:
    """address -> key for each of `addresses` that has a row in `table` and can have a key (verdict_key(); `sources`:
    address -> the file under src/ it was judged from). The tree's proof tools are hashed once."""
    tree, tools = proof_hash(root, rev)
    sources = sources or {}
    out = {}
    for a in sorted(addresses):
        if a in table:
            k = verdict_key(tree, tools, a, table[a], sources.get(a, ""))
            if k:
                out[a] = k
    return out


def noted_sources(ledger: dict[str, tuple[str, str, str]]) -> dict[int, set[str]]:
    """address -> the source files the ledger's verdict records name for it (a note is `ADDRESS [SOURCE]`)."""
    out: dict[int, set[str]] = {}
    for kind, note, _ in ledger.values():
        if kind != "verdict":
            continue
        addr, _, source = note.partition(" ")
        try:
            a = int(addr, 16)
        except ValueError:
            continue
        if source.strip():
            out.setdefault(a, set()).add(source.strip())
    return out


def known_rows(table: dict[int, dict], addresses, ledger: dict[str, tuple[str, str, str]], root: Path = ROOT,
               rev: str = "HEAD") -> set[int]:
    """The rows of `addresses` with a verdict record under today's key: for a SOURCE_VERDICTS row, the key with any
    source file a record of it names, as that file is now (a changed file is a new key, so the row is judged
    again)."""
    tree, tools = proof_hash(root, rev)
    noted = noted_sources(ledger)
    out = set()
    for a in sorted(addresses):
        if a not in table:
            continue
        for source in sorted(noted.get(a, set())) or [""]:
            k = verdict_key(tree, tools, a, table[a], source)
            if k and ledger.get(k, ("",))[0] == "verdict":
                out.add(a)
                break
    return out


def have(kind: str, root: Path = ROOT, event: str | None = None) -> tuple[bool, str]:
    """(whether the step may be skipped, the line to print)."""
    event = os.environ.get("GITHUB_EVENT_NAME", "") if event is None else event
    if event not in SKIPPING_EVENTS:
        return False, f"ci_records: {kind}: the event is {event or 'not named'}: the step always runs"
    k = step_key(kind, root)
    hit = read(ledger_path(root)).get(k)
    if hit and hit[0] == kind:
        return True, (f"ci_records: {kind}: this step passed on this runner with the same inputs ({STEPS[kind]}, "
                      f"hash {k[:12]}, recorded {hit[2]}): skipped")
    return False, f"ci_records: {kind}: no record for these inputs ({STEPS[kind]}, hash {k[:12]}): the step runs"


def filter_file(path: Path | None, known: set[int]) -> tuple[int, int]:
    """Rewrite an address list (one line an address, perhaps with more words after it, as `changed --formats-out`
    writes) without the lines whose address is in `known`. (lines before, lines taken out)."""
    if path is None or not path.is_file():
        return 0, 0
    lines = [ln for ln in path.read_text(encoding="utf-8").splitlines() if ln.split()]
    kept = [ln for ln in lines if int(ln.split()[0], 16) not in known]
    if len(kept) != len(lines):
        path.write_text("".join(ln + "\n" for ln in kept), encoding="ascii")
    return len(lines), len(lines) - len(kept)


def listed(path: Path | None) -> set[int]:
    if path is None or not path.is_file():
        return set()
    return {int(ln.split()[0], 16) for ln in path.read_text(encoding="utf-8").splitlines() if ln.split()}


def judged(table_path: Path, files: list[Path | None], root: Path = ROOT, sample: Path | None = None,
           sample_recorded: Path | None = None) -> str:
    """Take the rows with a verdict record out of `files` (the changed and the format-only lists), in place; list the
    rows of `sample` with a record in `sample_recorded` and leave `sample` as it is (equiv_audit.py pr-rows
    --recorded: a recorded sampled row fills its place in the sample without being judged, so records never leave
    the sample short of rows, which pr-rows refuses); the line to print."""
    table = equiv_audit.read_table(table_path)
    in_sample = listed(sample)
    wanted = set().union(in_sample, *(listed(f) for f in files))
    if sample_recorded is not None:
        sample_recorded.parent.mkdir(parents=True, exist_ok=True)
        sample_recorded.write_text("", encoding="ascii")
    if not wanted:
        return "ci_records: verdict: no row listed"
    known = known_rows(table, wanted, read(ledger_path(root)), root)
    taken = sum(filter_file(f, known)[1] for f in files)
    sampled = sorted(known & in_sample) if sample_recorded is not None else []
    if sampled:
        sample_recorded.write_text("".join(f"{a:#x}\n" for a in sampled), encoding="ascii")
    return (f"ci_records: verdict: {len(known)} of {len(wanted)} listed rows were judged again on this runner under "
            f"the same proof tools, row for row: {taken} lines taken out of the changed lists, {len(sampled)} sampled "
            "rows listed as judged already")


def read_agreed(rows: Path) -> dict[int, str]:
    """address -> source file (or "") from equiv_audit.py run --agreed-out: `ADDRESS [SOURCE]` a line."""
    out = {}
    for line in rows.read_text(encoding="utf-8").splitlines():
        addr, _, source = line.strip().partition(" ")
        if addr:
            out[int(addr, 16)] = source.strip()
    return out


def record_verdicts(table_path: Path, rows: Path, root: Path = ROOT) -> str:
    if not rows.is_file():
        return f"ci_records: verdict: no {rows.name}: nothing recorded"
    table = equiv_audit.read_table(table_path)
    agreed = read_agreed(rows)
    keys = verdict_keys(table, agreed, root, sources=agreed)
    append(ledger_path(root), [(k, "verdict", f"{a:#x} {agreed[a]}".strip()) for a, k in keys.items()])
    skipped = sum(1 for a in agreed if a in table and a not in keys)
    return (f"ci_records: verdict: {len(keys)} rows recorded as judged again"
            + (f"; {skipped} tested or behaves rows with no tracked source named, not recorded" if skipped else ""))


def summary(root: Path = ROOT) -> list[str]:
    path = ledger_path(root)
    held = read(path)
    out = [f"ci_records: {path}: {len(held)} records no older than {MAX_AGE_DAYS} days"]
    for kind in sorted({v[0] for v in held.values()}):
        times = sorted(v[2] for v in held.values() if v[0] == kind)
        out.append(f"  {kind:8} {len(times):6}  {times[0]} to {times[-1]}")
    return out


def main(argv: list[str] | None = None) -> int:
    for s in (sys.stdout, sys.stderr):
        if hasattr(s, "reconfigure"):
            s.reconfigure(errors="backslashreplace")
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    sub = ap.add_subparsers(dest="cmd", required=True)
    h = sub.add_parser("have", help="exit 0 when the step's record exists")
    h.add_argument("kind", choices=sorted(STEPS))
    r = sub.add_parser("record", help="write a record (always exits 0)")
    r.add_argument("kind", choices=sorted(STEPS) + ["verdict"])
    r.add_argument("--rows", type=Path, help="with `verdict`: the rows that agreed (equiv_audit.py run --agreed-out)")
    r.add_argument("--table", type=Path, default=TABLE)
    j = sub.add_parser("judged", help="take the rows with a verdict record out of the lists (always exits 0)")
    j.add_argument("--rows", type=Path, required=True)
    j.add_argument("--formats", type=Path)
    j.add_argument("--sample", type=Path, help="the sample's order: left as it is (see --sample-recorded)")
    j.add_argument("--sample-recorded", type=Path,
                   help="write here the rows of --sample with a record (equiv_audit.py pr-rows --recorded)")
    j.add_argument("--table", type=Path, default=TABLE)
    sub.add_parser("list", help="what the ledger holds")
    try:
        args = ap.parse_args(argv)
    except SystemExit as e:   # a usage error is 2 from argparse: never the 0 of "skip the step"
        return 2 if e.code else 0
    if args.cmd == "have":
        try:
            ok, line = have(args.kind, ROOT)
        except Exception as e:   # any failure: the step runs
            print(f"ci_records: {args.kind}: {type(e).__name__}: {e}: the step runs")
            return 1
        print(line, flush=True)
        return 0 if ok else 1
    try:
        if args.cmd == "list":
            print("\n".join(summary(ROOT)))
        elif args.cmd == "judged":
            print(judged(args.table, [args.rows, args.formats], ROOT, args.sample, args.sample_recorded))
        elif args.kind == "verdict":
            if not args.rows:
                print("ci_records: record verdict needs --rows: nothing recorded")
            else:
                print(record_verdicts(args.table, args.rows, ROOT))
        else:
            k = step_key(args.kind, ROOT)
            append(ledger_path(ROOT), [(k, args.kind, "")])
            print(f"ci_records: {args.kind}: recorded as passed with these inputs ({STEPS[args.kind]}, hash {k[:12]})")
    except Exception as e:   # nothing here may fail the step it reports on
        print(f"ci_records: {args.cmd}: {type(e).__name__}: {e}: nothing changed")
    sys.stdout.flush()
    return 0


if __name__ == "__main__":
    sys.exit(main())
