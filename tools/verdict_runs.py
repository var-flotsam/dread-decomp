#!/usr/bin/env python3
"""Check the run records of data/equivalence.csv (data/verdict_runs.csv), and grandfather the rows made before them.

Issue #1171: a verdict row is accepted only with a record of the run of tools/equiv_test.py that wrote it. The record,
what it holds and what it does and does not prove are in tools/dread/verdict_runs.py's docstring; equiv_test.py
writes it beside every row it writes (--write, --write-from, --restamp --write, --evidence-from --write).

  check             the tree: the ledger's form, and every record of a row in the table describing that row
                    (`row`, its hash). Rows with no record are counted, not refused, until the backfill has run;
                    --strict refuses them too. Records whose row was taken out (--prune, permute.py) are counted as
                    left over: the next writer of the table drops them.
  check --base REF  also the change since the merge base with REF (the policy job): every row it adds or changes
                    has a record new in it that describes it; a `judge` record names a version of tools/equiv_test.py
                    reachable from HEAD whose RULES is the row's rules, and a source blob its path held at the merge
                    base, at HEAD or in a commit between, and that names the function (#1256), with its compile
                    (`compile`, whose digest is the row's) when that version of the tool records one; a `restamp` changed only the digest and an `evidence` only
                    the proof and crosscheck columns, of the merge base's row or of a row an earlier commit of the
                    branch judged (or restamped or filled from one); no `backfill` or `unstamped` record for a row
                    it adds or changes; a record new for a row it did not change is checked the same way, and a
                    `backfill` only fills a missing record; no record taken out while its row stays. Standard library and
                    git only: no game data. It needs the history from the merge base (the policy job fetches it all).
  backfill          the one-time grandfathering (the coordinator, on main, locally): a `backfill` record for every row
                    of data/equivalence.csv that has none, naming the tools/equiv_test.py of HEAD. It refuses when
                    data/equivalence.csv or data/verdict_runs.csv differs from HEAD (only committed rows are
                    grandfathered). Dry unless --write; commit data/verdict_runs.csv alone, in its own pull request,
                    which `check --base` passes because every record it adds is a backfill of an unchanged row.

Usage:
  python tools/verdict_runs.py check [--base REF] [--strict]
  python tools/verdict_runs.py backfill [--write]
Exit status 1 when check finds a problem (or backfill refuses).
"""

from __future__ import annotations

import argparse
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
from dread import verdict_runs as vr  # noqa: E402
from equiv_audit import git, git_ok  # noqa: E402  (replace refs and grafts ignored, paths unquoted)


def show(root: Path, rev: str, rel: str) -> str:
    """`rel`'s text at `rev`, '' when it is not there."""
    r = git(root, "show", f"{rev}:{rel}")
    return r.stdout if r.returncode == 0 else ""


def blob_at(root: Path, rev: str, rel: str) -> str | None:
    r = git(root, "rev-parse", "--verify", "--quiet", f"{rev}:{rel}")
    return r.stdout.strip() if r.returncode == 0 and r.stdout.strip() else None


def raw_blobs(root: Path, revs: list[str], paths: list[str]) -> set[tuple[str, str]]:
    """{(path, blob)}: every blob any commit of `revs` (a rev-list range) gave these paths, merges against each
    parent (`git log -m --raw`)."""
    if not paths:
        return set()
    out = git_ok(root, "log", "-m", "--no-renames", "--raw", "--no-abbrev", "-z", "--format=", *revs, "--", *paths)
    found = set()
    fields = out.split("\0")
    i = 0
    while i + 1 < len(fields):
        f = fields[i].lstrip("\n")
        if not f.startswith(":"):
            i += 1
            continue
        parts = f.split()
        if len(parts) >= 4 and parts[3].strip("0"):
            found.add((fields[i + 1], parts[3]))
        i += 2
    return found


class History:
    """What check_change() asks of git, answered lazily: the versions of tools/equiv_test.py reachable from HEAD and
    their RULES, and the blobs a source held from the merge base to HEAD."""

    def __init__(self, root: Path, mb: str, head: str = "HEAD"):
        self.root, self.mb, self.head = root, mb, head
        self._tools: set[str] | None = None
        self._rules: dict[str, int | None] = {}
        self._sources: dict[str, set[str]] = {}
        self._branch: dict[tuple[int, str], tuple[dict, dict]] | None = None
        self._compiles: dict[str, bool] = {}
        self._names: dict[int, str] | None = None

    def tool_rules(self, blob: str) -> int | None:
        if not vr.BLOB.match(blob):
            return None
        if self._tools is None:
            self._tools = {b for _, b in raw_blobs(self.root, [self.head], [vr.TOOL_REL])}
            now = blob_at(self.root, self.head, vr.TOOL_REL)
            if now:
                self._tools.add(now)
        if blob not in self._tools:
            return None
        if blob not in self._rules:
            r = git(self.root, "cat-file", "blob", blob)
            text = r.stdout.encode("utf-8", "surrogateescape") if r.returncode == 0 else b""
            m = vr.RULES_LINE.search(text)
            self._rules[blob] = int(m.group(1)) if m else None
            self._compiles[blob] = bool(vr.COMPILE_LINE.search(text))
        return self._rules[blob]

    def tool_compiles(self, blob: str) -> bool:
        """Whether that version of tools/equiv_test.py (reachable from HEAD) writes `compile` (#1256)."""
        return self.tool_rules(blob) is not None and self._compiles.get(blob, False)

    def function_names(self) -> dict[int, str]:
        """address -> name, from data/functions/ at HEAD (read once)."""
        if self._names is None:
            import csv
            import io
            self._names = {}
            listed = git_ok(self.root, "ls-tree", "--name-only", self.head, "data/functions/").split("\n")
            for rel in (p for p in listed if p.endswith(".csv")):
                for r in csv.DictReader(io.StringIO(show(self.root, self.head, rel))):
                    try:
                        self._names[int(r["address"], 16)] = r.get("name") or ""
                    except (KeyError, TypeError, ValueError):
                        continue
        return self._names

    def source_names(self, path: str, blob: str, address: str) -> str | None:
        """#1256: a problem when the source text at `blob` does not name the function at `address`
        (verdict_runs.names_function()), else None."""
        try:
            a = int(address, 16)
        except ValueError:
            return f"not an address: {address!r}"
        r = git(self.root, "cat-file", "blob", blob)
        if r.returncode != 0:
            return f"its record's source blob {blob[:12]} cannot be read"
        name = self.function_names().get(a)
        if vr.names_function(r.stdout, a, name):
            return None
        return (f"its record's source ({path} at {blob[:12]}) does not name the function (fn_{a:x}"
                + (f" or {vr.unqualified(name)}" if name and vr.unqualified(name) else "") + ")")

    def preload_sources(self, paths: list[str]) -> None:
        todo = sorted({p for p in paths if p and p not in self._sources})
        if not todo:
            return
        held = raw_blobs(self.root, [f"{self.mb}..{self.head}"], todo)
        for p in todo:
            s = {b for q, b in held if q == p}
            for rev in (self.mb, self.head):
                b = blob_at(self.root, rev, p)
                if b:
                    s.add(b)
            self._sources[p] = s

    def branch_row(self, address: int, row: str) -> tuple[dict, dict] | None:
        """(the row, its record) when a commit after the merge base, up to HEAD, had a row at `address` that hashes
        to `row` and a record describing it: the earlier row a `restamp` or `evidence` record of the branch may
        name as its prior. Read once, from each commit that changed the table or the ledger."""
        if self._branch is None:
            self._branch = {}
            revs = git_ok(self.root, "rev-list", f"{self.mb}..{self.head}", "--", vr.TABLE_REL, vr.LEDGER_REL).split()
            for rev in revs:
                table = vr.table_rows(show(self.root, rev, vr.TABLE_REL))
                for a, r in vr.parse(show(self.root, rev, vr.LEDGER_REL)).items():
                    if a in table and r.get("row") == vr.row_hash(table[a]):
                        self._branch.setdefault((a, r["row"]), (table[a], r))
        return self._branch.get((address, row))

    def source_held(self, path: str, blob: str) -> bool:
        if not path.startswith("src/") or not vr.BLOB.match(blob):
            return False
        self.preload_sources([path])
        return blob in self._sources[path]


def check(root: Path, base: str | None, strict: bool) -> int:
    table = vr.table_rows((root / vr.TABLE_REL).read_text(encoding="utf-8")
                          if (root / vr.TABLE_REL).is_file() else "")
    records = vr.read(root / vr.LEDGER_REL)
    problems, missing, leftover = vr.check_tree(table, records)
    if strict:
        problems += [f"{table[a]['address']}: a row with no run record (run the backfill first)" for a in missing]
    if base:
        mb = git_ok(root, "merge-base", base, "HEAD").strip()
        head_table = vr.table_rows(show(root, "HEAD", vr.TABLE_REL))
        head_records = vr.parse(show(root, "HEAD", vr.LEDGER_REL))
        if head_table != table or head_records != records:
            print("verdict_runs: the working tree's table or ledger differs from HEAD's; the change is checked at HEAD")
        history = History(root, mb)
        history.preload_sources([r.get("source") or "" for r in head_records.values() if r.get("mode") == "judge"])
        problems += vr.check_change(vr.table_rows(show(root, mb, vr.TABLE_REL)), head_table,
                                    vr.parse(show(root, mb, vr.LEDGER_REL)), head_records,
                                    history.tool_rules, history.source_held, history.branch_row,
                                    history.tool_compiles, history.source_names)
    for p in problems:
        print(f"verdict_runs: {p}")
    print(f"verdict_runs: {len(table)} rows, {len(table) - len(missing)} with a run record, {len(missing)} without"
          + (" (refused: --strict)" if strict and missing else " (the backfill grandfathers them)" if missing else "")
          + (f"; {len(leftover)} records left over from rows taken out" if leftover else "")
          + (f"; the change since {base} checked" if base else "")
          + f"; {len(problems)} problem{'s' if len(problems) != 1 else ''}")
    return 1 if problems else 0


def backfill(root: Path, write: bool) -> int:
    for rel in (vr.TABLE_REL, vr.LEDGER_REL):
        r = git(root, "status", "--porcelain", "--", rel)
        if r.returncode or r.stdout.strip():
            print(f"verdict_runs backfill: refused: {rel} differs from HEAD (only committed rows are grandfathered)")
            return 1
    tool = blob_at(root, "HEAD", vr.TOOL_REL)
    if not tool:
        print(f"verdict_runs backfill: refused: HEAD has no {vr.TOOL_REL}")
        return 1
    import equiv_test   # (its table lock: no writer of the table runs while the records are made)
    with equiv_test.table_lock(root / vr.TABLE_REL) if write else _nothing():
        table = vr.table_rows((root / vr.TABLE_REL).read_text(encoding="utf-8"))
        records = vr.read(root / vr.LEDGER_REL)
        problems, missing, _ = vr.check_tree(table, records)
        if problems:
            for p in problems:
                print(f"verdict_runs backfill: {p}")
            print("verdict_runs backfill: refused: the ledger has problems; fix them first")
            return 1
        run = {"id": vr.begin(root)["id"], "tool": tool, "at": vr.utc_minute()}
        new = {a: vr.record(table[a], "backfill", run) for a in missing}
        print(f"verdict_runs backfill: {len(new)} rows {'grandfathered' if write else 'would be grandfathered'} "
              f"(tool {tool[:12]}), {len(table) - len(missing)} already recorded"
              + ("" if write else "; dry run (--write writes " + vr.LEDGER_REL + ")"))
        if write and new:
            vr.sync(table, new, root / vr.LEDGER_REL)
    return 0


class _nothing:
    def __enter__(self):
        return self

    def __exit__(self, *exc):
        return False


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    c = sub.add_parser("check", help="the ledger against the table; with --base, the change since the merge base")
    c.add_argument("--base", help="the ref whose merge base with HEAD the change is checked against")
    c.add_argument("--strict", action="store_true", help="refuse a row with no record (after the backfill)")
    b = sub.add_parser("backfill", help="grandfather the committed rows with no record (dry unless --write)")
    b.add_argument("--write", action="store_true")
    args = ap.parse_args(argv)
    if args.cmd == "check":
        return check(ROOT, args.base, args.strict)
    return backfill(ROOT, args.write)


if __name__ == "__main__":
    sys.exit(main())
