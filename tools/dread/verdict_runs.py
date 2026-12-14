"""Run records of the verdicts in data/equivalence.csv (issue #1171): the ledger data/verdict_runs.csv.

The problem. A row of data/equivalence.csv is a claim: this code (its digest) got this verdict under these rules.
Before this module nothing tied a row to a run of tools/equiv_test.py: a row written by hand with the right fields
was accepted by every check that needs no dump, and only the pull request's re-judge on the self-hosted runner
(tools/equiv_audit.py) could catch it.

The record. Every row equiv_test.py writes gets one record in data/verdict_runs.csv, keyed by address like the table
(one record per row; a row written again replaces its record). A record says:

  address       the row's address, spelled as the table spells it
  row           ROW_FORMAT and the first 32 hex digits of the SHA-256 of the row's fields, in the table's column
                order (TABLE_FIELDS), joined by U+001F: the row the record vouches for, whole (row_hash())
  mode          how the row was made:
                  judge      a verdict judged by equiv_test.py: the run's stamp, taken in the process that judged it
                             (stamp()) and carried in its --json / .jsonl entry, so --write-from and --resume keep the
                             judging run's stamp, not the writer's
                  restamp    equiv_test.py --restamp rewrote the digest of a row (nothing judged)
                  evidence   equiv_test.py --evidence-from filled a proved row's proof and crosscheck columns
                  backfill   tools/verdict_runs.py backfill: a row that was in the table before records existed
                             (grandfathered: it says only that the row was there, unchanged, when the record was made)
                  unstamped  a verdict entry with no stamp (judged by an older equiv_test.py, or a --write-from file
                             no run of today's tool wrote): written so the table and the ledger agree, and refused by
                             the policy check for any row a pull request adds or changes
  run           an id of the process that made the record (12 hex digits; random)
  at            when, UTC, to the minute
  tool          the git blob id of tools/equiv_test.py as that process read it (`git hash-object`): a committed
                version, so the policy check can read its RULES
  source        for `judge`: the file under src/ the function was judged from, and
  source_blob   its git blob id when it was read for judging
  prior         for `restamp` and `evidence`: the row hash of the row before the rewrite
  compile       for `judge` (since #1256, 2026-12-14): the object file the function was judged from (the first 32 hex
                digits of its SHA-256) and the function's digest in it, `o1:<hash>@<digest>`. Required of every
                `judge` record naming a tools/equiv_test.py that writes it (COMPILE_LINE), and its digest must be the
                row's; and the source blob must name the function (names_function(): its fn_<address>, or the
                identifier of its data/functions/ name), so a record cannot name an unrelated file's blob

What the policy check (tools/verdict_runs.py check, check_change()) then refuses, with no game data: a row added or
changed against the merge base without a record new in the same change; a record that does not hash to its row; a
`judge` record whose tool blob is not a version of tools/equiv_test.py reachable from HEAD, whose RULES is not the
row's rules, or whose source blob is not one its path held at the merge base, at HEAD or in a commit between; a
`restamp` that changed more than the digest, an `evidence` that changed more than the proof and crosscheck columns,
or either whose prior is neither the base row nor a row an earlier commit of the branch recorded and a run backs
(judged, or restamped or filled from such a row); a `backfill` or `unstamped` record for an added or changed row; a
record new for a row the change did not touch that fails the same checks, or a `backfill` or `unstamped` record put
in place of the base's record; and a record taken out while its row stays.

What it does not do. The record is a commitment, not a signature: whoever reads this module can compute a record by
hand, naming a real tool version and a real source. So it stops a row edited by hand on its own, a verdict copied to
another function, a field changed after the run (a `tested` made `proved`, a detail shortened), and a row that names
rules its tool did not have; it does not stop someone who forges the record too, nor a `run` stamp edited into the
--json file that equiv_test.py --write-from then writes (it takes the stamp as the file has it). That one the pull request's
re-judge still catches, as before. A record signed with a key that only the judging machine holds would close it
(the design note of the pull request that added this module; a decision for the owner).

Standard library only (the policy job runs check_change() without the dump).
"""

from __future__ import annotations

import csv
import datetime
import hashlib
import io
import re
import secrets
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent.parent
LEDGER = ROOT / "data" / "verdict_runs.csv"
LEDGER_REL = "data/verdict_runs.csv"
TABLE_REL = "data/equivalence.csv"
TOOL_REL = "tools/equiv_test.py"
# The columns of data/equivalence.csv, in order: equiv_test.FIELDS (tools/tests/test_verdict_runs.py keeps the two
# the same). Not imported: the policy job reads this module without equiv_test.py's engine.
TABLE_FIELDS = ["address", "digest", "verdict", "rules", "detail", "proof", "crosscheck"]
FIELDS = ["address", "row", "mode", "run", "at", "tool", "source", "source_blob", "prior", "compile"]
MODES = ("judge", "restamp", "evidence", "backfill", "unstamped")
ROW_FORMAT = "r1"
ROW = re.compile(rf"^{ROW_FORMAT}:[0-9a-f]{{32}}$")
BLOB = re.compile(r"^[0-9a-f]{40}$")
RUN = re.compile(r"^[0-9a-f]{12}$")
AT = re.compile(r"^\d{4}-\d\d-\d\dT\d\d:\d\dZ$")
ADDRESS = re.compile(r"^0x[0-9a-f]+$")
RULES_LINE = re.compile(rb"^RULES = (\d+)\b", re.M)   # (tools/equiv_test.py's own line)
# `compile` (2026-12-14, #1256): COMPILE_FORMAT, the first 32 hex digits of the SHA-256 of the object file the verdict
# was judged from, then `@` and the function's digest in that object (equiv_test.digest_of()). A version of
# tools/equiv_test.py that writes it says so in a line of its own (COMPILE_LINE); the check then requires it of every
# `judge` record naming that version, and requires its digest to be the row's.
COMPILE_FORMAT = "o1"
COMPILE = re.compile(rf"^{COMPILE_FORMAT}:[0-9a-f]{{32}}@(a\d+:[0-9a-f]+)$")
COMPILE_LINE = re.compile(rb"^RECORDS_COMPILE = True\b", re.M)
RESTAMP_COLUMNS = frozenset({"digest"})
EVIDENCE_COLUMNS = frozenset({"proof", "crosscheck"})


# --- hashes -------------------------------------------------------------------------------------------------------

def row_hash(row: dict) -> str:
    """The record's `row`: every field of the table row in TABLE_FIELDS order (a missing one as empty)."""
    text = "\x1f".join(str(row.get(f) or "") for f in TABLE_FIELDS)
    return f"{ROW_FORMAT}:{hashlib.sha256(text.encode('utf-8')).hexdigest()[:32]}"


def blob_id(data: bytes) -> str:
    """git's blob id of these bytes (what `git hash-object` gives for a file git stores as it is)."""
    return hashlib.sha1(b"blob %d\0" % len(data) + data).hexdigest()


def git_blob(data: bytes, rel: str, root: Path = ROOT) -> str:
    """The blob id git gives these bytes as the content of `rel` (`git hash-object --path`: the repository's
    .gitattributes applied, so a checkout's line endings do not change it); blob_id() of the bytes when git cannot."""
    try:
        r = subprocess.run(["git", "hash-object", "--stdin", f"--path={rel}"], cwd=root, input=data,
                           capture_output=True, timeout=60)
        out = r.stdout.decode().strip()
        if r.returncode == 0 and BLOB.match(out):
            return out
    except (OSError, subprocess.TimeoutExpired):
        pass
    return blob_id(data)


def utc_minute(now: datetime.datetime | None = None) -> str:
    now = now or datetime.datetime.now(datetime.timezone.utc)
    return now.astimezone(datetime.timezone.utc).strftime("%Y-%m-%dT%H:%MZ")


# --- the stamp a judging run carries ------------------------------------------------------------------------------

_RUN: dict | None = None


def begin(root: Path = ROOT) -> dict:
    """This process's run: its id and the blob of tools/equiv_test.py as it is now (call it before judging; later
    calls return the same run)."""
    global _RUN
    if _RUN is None:
        tool = root / TOOL_REL
        _RUN = {"id": secrets.token_hex(6), "tool": git_blob(tool.read_bytes(), TOOL_REL, root)}
    return _RUN


def stamp(source: str, source_blob: str, root: Path = ROOT, compile: str = "") -> dict:
    """The stamp of one verdict reached in this process: the run, the time, the source it was judged from, and (since
    #1256) the compile: compile_id() of the object and the function's digest in it. It goes into the verdict's entry
    ("run"), and with it into --json and the .jsonl, so the run that writes the table later (--write-from, --resume, a
    supervisor) records the judging run, not itself."""
    run = begin(root)
    out = {"id": run["id"], "tool": run["tool"], "at": utc_minute(), "source": source, "source_blob": source_blob}
    if compile:
        out["compile"] = compile
    return out


def compile_id(obj_sha256: str, digest: str) -> str:
    """The record's `compile` of a function whose digest in an object file is `digest`; `obj_sha256`, the hex
    SHA-256 of that file's bytes."""
    return f"{COMPILE_FORMAT}:{obj_sha256[:32]}@{digest}"


# --- records ------------------------------------------------------------------------------------------------------

def record(row: dict, mode: str, run: dict | None = None, prior: dict | None = None, root: Path = ROOT) -> dict:
    """The ledger record of a row just written. `run`: the verdict's stamp (mode `judge`; without one a `judge`
    is written `unstamped`), or the run to name (`backfill`); otherwise this process's run. `prior`: the row before
    (`restamp`, `evidence`)."""
    if mode == "judge" and not (isinstance(run, dict) and run.get("id") and run.get("tool")):
        mode, run = "unstamped", None
    if run is None:   # (restamp, evidence, unstamped: this process's own run; a backfill passes HEAD's tool)
        own = begin(root)
        run = {"id": own["id"], "tool": own["tool"], "at": utc_minute()}
    return {"address": row["address"], "row": row_hash(row), "mode": mode, "run": str(run.get("id", "")),
            "at": str(run.get("at", "")) or utc_minute(), "tool": str(run.get("tool", "")),
            "source": str(run.get("source", "")) if mode == "judge" else "",
            "source_blob": str(run.get("source_blob", "")) if mode == "judge" else "",
            "prior": row_hash(prior) if prior is not None and mode in ("restamp", "evidence") else "",
            "compile": str(run.get("compile", "")) if mode == "judge" else ""}


def same_record(a: dict | None, b: dict | None) -> bool:
    """Whether two records are the same, over FIELDS (a column a ledger of an older header lacks reads as empty)."""
    if a is None or b is None:
        return a is b
    return all((a.get(f) or "") == (b.get(f) or "") for f in FIELDS) and not a.get("_duplicate") \
        and not b.get("_duplicate")


def parse(text: str) -> dict[int, dict]:
    """address -> record, from the ledger's text ({} for none). A row with a bad address is kept under -1 - its
    line number, so that form() reports it."""
    out: dict[int, dict] = {}
    for n, r in enumerate(csv.DictReader(io.StringIO(text))):
        try:
            a = int(r.get("address") or "", 16)
        except ValueError:
            a = -1 - n
        if a in out:   # (a second record of one address: form() refuses it)
            out[-1 - n] = {**r, "_duplicate": "1"}
            continue
        out[a] = r
    return out


def read(path: Path = LEDGER) -> dict[int, dict]:
    return parse(path.read_text(encoding="utf-8")) if path.is_file() else {}


def write(records: dict[int, dict], path: Path = LEDGER) -> None:
    with path.open("w", newline="", encoding="utf-8") as fh:
        w = csv.DictWriter(fh, FIELDS, lineterminator="\n")
        w.writeheader()
        for a in sorted(a for a in records if a >= 0):
            w.writerow({k: records[a].get(k, "") for k in FIELDS})


def sync(table: dict[int, dict], new: dict[int, dict], path: Path = LEDGER) -> None:
    """After a writer of the table rewrote it (under its lock): the ledger keeps the records of rows still in the
    table, with `new` (address -> record) in place of theirs. No file is made when there is nothing to record."""
    if not new and not path.is_file():
        return
    old = read(path)
    keep = {a: r for a, r in old.items() if a in table}
    keep.update({a: r for a, r in new.items() if a in table})
    write(keep, path)


def record_for_rows(rows: dict[int, dict], mode: str, priors: dict[int, dict] | None = None,
                    runs: dict[int, dict] | None = None) -> dict[int, dict]:
    """{address: record} for these table rows (equiv_test.py's writers)."""
    priors, runs = priors or {}, runs or {}
    return {a: record(rows[a], mode, runs.get(a), priors.get(a)) for a in rows}


# --- the checks (no dump) -----------------------------------------------------------------------------------------

def table_rows(text: str) -> dict[int, dict]:
    """address -> row of data/equivalence.csv's text ({} for none)."""
    out = {}
    for r in csv.DictReader(io.StringIO(text)):
        try:
            out[int(r["address"], 16)] = {f: r.get(f) or "" for f in TABLE_FIELDS}
        except (KeyError, TypeError, ValueError):
            continue
    return out


def form(records: dict[int, dict]) -> list[str]:
    """Problems with the ledger's own form: columns, one record per address, each field in its shape."""
    out = []
    for a, r in sorted(records.items()):
        where = r.get("address") or "(no address)"
        if a < 0:
            out.append(f"{where}: " + ("a second record of this address" if r.get("_duplicate")
                                       else "not an address"))
            continue
        if not ADDRESS.match(r.get("address") or ""):
            out.append(f"{where}: the address is not spelled 0x and lower-case hex")
        if not ROW.match(r.get("row") or ""):
            out.append(f"{where}: `row` is not {ROW_FORMAT}: and 32 hex digits")
        mode = r.get("mode") or ""
        if mode not in MODES:
            out.append(f"{where}: unknown mode {mode!r}")
        if not RUN.match(r.get("run") or ""):
            out.append(f"{where}: `run` is not 12 hex digits")
        if not AT.match(r.get("at") or ""):
            out.append(f"{where}: `at` is not a UTC minute (YYYY-MM-DDTHH:MMZ)")
        if not BLOB.match(r.get("tool") or ""):
            out.append(f"{where}: `tool` is not a blob id")
        if mode == "judge":
            if not (r.get("source") or "").startswith("src/"):
                out.append(f"{where}: a `judge` record names no source under src/")
            if not BLOB.match(r.get("source_blob") or ""):
                out.append(f"{where}: a `judge` record without its source's blob id")
            if r.get("compile") and not COMPILE.match(r["compile"]):
                out.append(f"{where}: `compile` is not {COMPILE_FORMAT}:, 32 hex digits, @ and a digest")
        elif r.get("source") or r.get("source_blob"):
            out.append(f"{where}: a source on a `{mode}` record (only `judge` names one)")
        if mode != "judge" and r.get("compile"):
            out.append(f"{where}: a compile on a `{mode}` record (only `judge` names one)")
        if mode in ("restamp", "evidence"):
            if not ROW.match(r.get("prior") or ""):
                out.append(f"{where}: a `{mode}` record without the row it rewrote (`prior`)")
        elif r.get("prior"):
            out.append(f"{where}: a `prior` on a `{mode}` record (only `restamp` and `evidence` name one)")
    return out


def check_tree(table: dict[int, dict], records: dict[int, dict]) -> tuple[list[str], list[int], list[int]]:
    """(problems, rows with no record, records with no row) of one tree: the form, and every record of a row that
    is in the table hashing to it. A record whose row was taken out (equiv_test.py --prune, permute.py) is left
    over, not a problem: the next writer of the table drops it."""
    out = form(records)
    for a, r in sorted(records.items()):
        if a in table and ROW.match(r.get("row") or "") and r["row"] != row_hash(table[a]):
            out.append(f"{table[a]['address']}: its record ({r.get('mode')}, run {r.get('run')}) does not describe "
                       "the row (the row was changed after the run, or the record by hand)")
    missing = sorted(a for a in table if a not in records)
    leftover = sorted(a for a in records if a >= 0 and a not in table)
    return out, missing, leftover


def changed_columns(old: dict, new: dict) -> set[str]:
    return {f for f in TABLE_FIELDS if (old.get(f) or "") != (new.get(f) or "")}


CHAIN = 20   # how many `restamp` / `evidence` records back a branch may chain before its judged row


class Hooks:
    """The checks of #1256 that read more than the two callables above (check_change()'s keyword arguments):
    `tool_compiles(blob)` whether that version of tools/equiv_test.py writes `compile` (COMPILE_LINE), and
    `source_names(path, blob, address)` a problem when the source text at that blob does not name the function
    at `address`, else None. Either None: that check is not made (a caller that cannot read git)."""

    def __init__(self, tool_compiles=None, source_names=None):
        self.tool_compiles, self.source_names = tool_compiles, source_names


NO_HOOKS = Hooks()


def unqualified(name: str) -> str:
    """The identifier a source spells a data/functions/ name with: templates' arguments dropped, the last `::` part,
    its leading identifier (`ns::C<T>::~C` -> `C`, `A::operator==` -> `operator`); '' when there is none."""
    while True:
        bare = re.sub(r"<[^<>]*>", "", name)
        if bare == name:
            break
        name = bare
    m = re.search(r"[A-Za-z_]\w*", name.split("::")[-1])
    return m.group() if m else ""


def names_function(text: str, address: int, name: str | None) -> bool:
    """Whether a source's text names the function at `address`: its placeholder `fn_<address>` (a definition, an
    alias or a `// fn_` comment), or the identifier of its data/functions/ name (unqualified()) as a whole word
    (#1256: a record cannot name an unrelated file's blob for a row)."""
    if re.search(rf"\bfn_{address:x}\b", text):
        return True
    word = unqualified(name or "")
    return bool(word) and re.search(rf"(?<![\w]){re.escape(word)}(?![\w])", text) is not None


def judge_problems(where: str, r: dict, row: dict, tool_rules, source_held, hooks: Hooks = NO_HOOKS) -> list[str]:
    """What is wrong with a `judge` record of `row` (it describes the row: checked by the caller)."""
    out = []
    rules = tool_rules(r.get("tool") or "")
    if rules is None:
        out.append(f"{where}: its record names a tools/equiv_test.py ({r.get('tool')}) that is no version of it "
                   "reachable from HEAD (judged with an uncommitted or unmerged tool: commit it, or judge again)")
    elif str(rules) != row["rules"]:
        out.append(f"{where}: the row says rules {row['rules']}, the tool its record names has RULES {rules}")
    held = source_held(r.get("source") or "", r.get("source_blob") or "")
    if not held:
        out.append(f"{where}: its record's source ({r.get('source')} at {(r.get('source_blob') or '')[:12]}) is no "
                   "version of that file at the merge base, at HEAD or in a commit between (judged on uncommitted "
                   "text: commit it, or judge again)")
    # #1256: the record ties the row to its compile, and its source to the function
    compiled = r.get("compile") or ""
    if compiled:
        m = COMPILE.match(compiled)
        if m and m.group(1) != row.get("digest"):
            out.append(f"{where}: its record's compile is of the digest {m.group(1)}, not the row's {row.get('digest')} "
                       "(the row was not judged on the build its record names)")
    elif rules is not None and hooks.tool_compiles is not None and hooks.tool_compiles(r.get("tool") or ""):
        out.append(f"{where}: its record names no compile, though the tools/equiv_test.py it names records one")
    if held and hooks.source_names is not None:
        why = hooks.source_names(r.get("source") or "", r.get("source_blob") or "", row.get("address") or "")
        if why:
            out.append(f"{where}: {why}")
    return out


def derived_problems(where: str, address: int, r: dict, row: dict, base_row: dict | None, tool_rules, source_held,
                     branch_row, depth: int = 0, hooks: Hooks = NO_HOOKS) -> list[str]:
    """What is wrong with a `restamp` or `evidence` record of `row`: its prior must be the merge base's row, or a row
    recorded earlier in this branch that a run backs (judged, or itself restamped or filled from a backed row), and
    the row may differ from that prior only in the mode's columns."""
    mode = r.get("mode")
    allowed = RESTAMP_COLUMNS if mode == "restamp" else EVIDENCE_COLUMNS
    out = []
    prior = r.get("prior") or ""
    before = None
    if base_row is not None and prior == row_hash(base_row):
        before = base_row
    else:
        found = branch_row(address, prior) if branch_row and ROW.match(prior) else None
        if found is None:
            out.append(f"{where}: a `{mode}` record whose prior row is neither the merge base's nor one recorded "
                       "earlier in this branch")
        else:
            before, before_record = found
            if depth >= CHAIN:
                out.append(f"{where}: a `{mode}` record more than {CHAIN} rewrites from the row its branch judged")
            else:
                backing = backed_problems(where, address, before_record, before, base_row, tool_rules, source_held,
                                          branch_row, depth + 1, hooks)
                if backing:
                    out.append(f"{where}: a `{mode}` record whose prior row, from earlier in this branch, no run "
                               f"backs: {backing[0].removeprefix(where + ': ')}")
                    before = None
    if before is not None and mode == "evidence" and before.get("verdict") != "proved":
        out.append(f"{where}: an `evidence` record on a row whose prior verdict is {before.get('verdict')!r}, "
                   "not `proved` (only a proved row is filled in with evidence)")
    if before is not None:
        extra = sorted(changed_columns(before, row) - allowed)
        if extra:
            out.append(f"{where}: a `{mode}` record, but the row changed in {', '.join(extra)} too "
                       f"(it may change only {', '.join(sorted(allowed))})")
    if tool_rules(r.get("tool") or "") is None:
        out.append(f"{where}: its record names a tools/equiv_test.py ({r.get('tool')}) that is no version of it "
                   "reachable from HEAD")
    return out


def backed_problems(where: str, address: int, r: dict, row: dict, base_row: dict | None, tool_rules, source_held,
                    branch_row, depth: int, hooks: Hooks = NO_HOOKS) -> list[str]:
    """Whether a row recorded earlier in the branch is backed by a run: judged, or derived from a backed row."""
    mode = r.get("mode")
    if mode == "judge":
        return judge_problems(where, r, row, tool_rules, source_held, hooks)
    if mode in ("restamp", "evidence"):
        return derived_problems(where, address, r, row, base_row, tool_rules, source_held, branch_row, depth, hooks)
    return [f"{where}: its record there is `{mode}`"]


def check_change(base_table: dict[int, dict], head_table: dict[int, dict], base_records: dict[int, dict],
                 head_records: dict[int, dict], tool_rules, source_held, branch_row=None, tool_compiles=None,
                 source_names=None) -> list[str]:
    """The policy rule for a change (merge base -> HEAD), as problems. `tool_rules(blob)` is the RULES number of a
    version of tools/equiv_test.py reachable from HEAD with that blob id, or None when the blob is no such version;
    `source_held(path, blob)` says whether `path` held that blob at the merge base, at HEAD or in a commit between;
    `branch_row(address, row_hash)` is (row, its record) when a commit after the merge base (up to HEAD) had that
    row at that address with a record describing it, else None (a `restamp` or `evidence` of a row the branch
    judged earlier). `tool_compiles` and `source_names` (#1256): Hooks."""
    hooks = Hooks(tool_compiles, source_names)
    out = []
    for a in sorted(head_table):
        row, base_row = head_table[a], base_table.get(a)
        if base_row == row:
            continue
        where = row["address"]
        what = "added" if base_row is None else "changed"
        r = head_records.get(a)
        if r is None:
            out.append(f"{where}: a row {what} with no run record in {LEDGER_REL}: write rows with "
                       "tools/equiv_test.py --write (or --write-from of its own --json), never by hand")
            continue
        if same_record(r, base_records.get(a)):
            out.append(f"{where}: a row {what}, but its record is the merge base's: the run that wrote it made none")
            continue
        if r.get("row") != row_hash(row):
            out.append(f"{where}: a row {what}, and its record ({r.get('mode')}, run {r.get('run')}) does not "
                       "describe it (the row was changed after the run, or the record by hand)")
            continue
        mode = r.get("mode")
        if mode == "judge":
            out += judge_problems(where, r, row, tool_rules, source_held, hooks)
        elif mode in ("restamp", "evidence"):
            out += derived_problems(where, a, r, row, base_row, tool_rules, source_held, branch_row, hooks=hooks)
        elif mode == "backfill":
            out.append(f"{where}: a row {what} with a `backfill` record: a backfill grandfathers only rows the merge "
                       "base already had, unchanged")
        else:   # unstamped (and any unknown mode, which form() names)
            out.append(f"{where}: a row {what} whose record says no run stamped its verdict (mode {mode}: judged by "
                       "an older tools/equiv_test.py, or taken from a file no run of it wrote): judge it again")
    for a, r in sorted(head_records.items()):
        if a < 0 or a not in head_table or head_table[a] != base_table.get(a) or same_record(r, base_records.get(a)):
            continue
        # a record new in this change for a row it did not change (a backfill, a run that judged the row the same):
        # checked as a changed row's record is, so that no record is swapped for a weaker or a made-up one
        row = head_table[a]
        where = row["address"]
        if r.get("row") != row_hash(row):
            out.append(f"{where}: a record added or changed for a row that did not change, and it does not describe "
                       "that row")
            continue
        mode = r.get("mode")
        if mode == "judge":
            out += judge_problems(where, r, row, tool_rules, source_held, hooks)
        elif mode in ("restamp", "evidence"):
            out += derived_problems(where, a, r, row, base_table.get(a), tool_rules, source_held, branch_row,
                                    hooks=hooks)
        elif mode == "backfill":
            if a in base_records:
                out.append(f"{where}: a `backfill` record in place of the merge base's record: a backfill only "
                           "fills a missing record")
            elif tool_rules(r.get("tool") or "") is None:
                out.append(f"{where}: its `backfill` record names a tools/equiv_test.py ({r.get('tool')}) that is "
                           "no version of it reachable from HEAD")
        elif a in base_records:   # unstamped
            out.append(f"{where}: an `{mode}` record in place of the merge base's record of a row that did not "
                       "change")
        else:   # unstamped, with no record at the base: only the backfill may grandfather an unchanged row
            out.append(f"{where}: an `{mode}` record added for a row that did not change: only a `backfill` "
                       "(on main, in its own pull request) records an unchanged row")
    for a, r in sorted(base_records.items()):
        if a >= 0 and a not in head_records and a in head_table and head_table[a] == base_table.get(a):
            out.append(f"{head_table[a]['address']}: its record was taken out while its row stays")
    return out
