#!/usr/bin/env python3
"""Merge a keyed table (one CSV row per line) row by row, as a git merge driver.

Two branches that each add, change or remove rows of a sorted table touch neighbouring lines, so git's
line merge stops on a conflict although no row was changed on both sides (`data/class_members.csv` and
`data/equivalence.csv` often; the drafts' rows were one such table until 2026-12-15 and are one file each now,
tools/dread/drafts_index.py). This driver merges by the row's key instead:

  a row only one side added, changed or removed   that side's row
  a row both sides changed to the same text       that row
  a row both sides changed differently, or that   a conflict: both rows between markers, exit status 1
  one side changed and the other removed

A table KEYS gives an order for, and that is in that order on all three sides, stays in it (the order its writer
keeps). Otherwise rows keep the order of our side, and a row the other side added goes after the row it follows
there and after the rows we added at the same place (two branches that both append end with ours, then theirs).

It fails closed: whatever it cannot merge for certain goes to `git merge-file`, which is what git does without a
driver (a line merge that stops on a conflict where lines meet). That is any path not in KEYS, and a table where
  - the header line differs between the sides (a column added, renamed or removed; a file emptied), or a row has
    a different number of fields than its header, so no merged file mixes rows of two widths;
  - a line ends in a carriage return, or the file does not end in a line feed (the tables are LF throughout:
    `.gitattributes`, `eol=lf`);
  - a key is on two rows of one side, or two different keys spell the same number (0x10, 0X10, 16) anywhere in
    the three sides: keys are the same row only when their text is identical, and a merge never puts two
    spellings of one address in a table;
  - a field holds a quoted line break, or the text is not UTF-8.

Once per clone (the tracked `.gitattributes` names the driver; git keeps the command in the clone's own
config, as it does `core.hooksPath`, shared by all its worktrees):

  git config merge.table.name "keyed table merge"
  git config merge.table.driver "<python> tools/table_merge.py %O %A %B %P"

<python> is a Python 3.9 or later that starts from any worktree: on Windows the absolute path to the main
checkout's `.venv/Scripts/python.exe` (worktrees have no `.venv`); `tools/table_merge.py` is found from the top of
the worktree being merged, where git runs the driver. If the command cannot start, git reports a conflict on the
file and leaves our side in it, so check the result before committing it.

Usage: python tools/table_merge.py <base> <ours> <theirs> <path>     # the driver: writes <ours>
       python tools/table_merge.py --check                           # is the driver set up in this clone?
"""

from __future__ import annotations

import csv
import fnmatch
import io
import subprocess
import sys
from pathlib import Path
from typing import Callable

ROOT = Path(__file__).resolve().parent.parent


def rank(key: tuple) -> tuple:
    """A key's place in a sorted table: a field that is a number (an address, an offset) sorts as one."""
    out = []
    for field in key:
        try:
            out.append((0, int(field, 0), field))
        except ValueError:
            out.append((1, 0, field))
    return tuple(out)


def ceiling_rank(key: tuple) -> tuple:
    """data/reloc_ceiling.csv's order (tools/dread/reloc_ceiling.py, _order): the generated rows first (the pooled
    `generated` row, then `generated:<address>` by address), then the hand-written scopes by address, then kind."""
    scope, kind = key
    generated = scope == "generated" or scope.startswith("generated:")
    bare = scope[len("generated:"):] if scope.startswith("generated:") else scope
    return (not generated, scope != "generated", int(bare, 16) if bare.startswith("0x") else 0, scope, kind)


# path pattern, the number of leading columns that identify a row, the order the tool that writes the table keeps
# (None: no order, a hand-kept table)
KEYS: list[tuple[str, int, Callable[[tuple], tuple] | None]] = [
    ("data/functions/main_*.csv", 1, rank),        # address
    ("data/equivalence.csv", 1, rank),             # address
    ("data/equivalence_kept.csv", 2, rank),        # rules, address
    ("data/verdict_runs.csv", 1, rank),            # address
    ("data/names.csv", 1, rank),                   # address
    ("data/global_names.csv", 1, rank),            # address
    ("data/inline_statics.csv", 1, rank),          # symbol
    ("data/class_members.csv", 2, None),           # class, offset
    ("data/class_member_types.csv", 1, None),      # spelling
    ("data/documented_unknowns.csv", 3, None),     # class, member, kind
    ("data/reloc_ceiling.csv", 2, ceiling_rank),   # scope, kind
]
OURS, SEP, THEIRS = "<<<<<<< ours\n", "=======\n", ">>>>>>> theirs\n"


def table(path: str) -> tuple[int, Callable[[tuple], tuple] | None] | None:
    """(key columns, order) of a listed table, or None."""
    path = path.replace("\\", "/")
    for pattern, n, order in KEYS:
        if fnmatch.fnmatchcase(path, pattern):
            return n, order
    return None


def key_columns(path: str) -> int | None:
    found = table(path)
    return found[0] if found else None


class NotATable(Exception):
    """Why a file cannot be merged by key."""


def rows(text: str, n: int) -> tuple[str, dict[tuple, str], list[tuple]]:
    """(header line, {key: line}, keys in file order). Every line ends in a line feed; NotATable for anything
    the merge cannot take for certain (the module's docstring)."""
    if not text:
        return "", {}, []
    if "\r" in text:
        raise NotATable("a line ends in a carriage return")
    if not text.endswith("\n"):
        raise NotATable("the file does not end in a line feed")
    lines = [line + "\n" for line in text[:-1].split("\n")]
    records = list(csv.reader(io.StringIO(text, newline="")))
    if len(records) != len(lines):
        raise NotATable("a field holds a line break")
    width = len(records[0])
    by_key: dict[tuple, str] = {}
    order: list[tuple] = []
    for line, fields in zip(lines[1:], records[1:]):
        if len(fields) != width:
            raise NotATable(f"a row has {len(fields)} fields, the header {width}")
        if len(fields) < n:
            raise NotATable("a row is shorter than its key")
        key = tuple(fields[:n])
        if key in by_key:
            raise NotATable(f"the key {','.join(key)} is on two rows")
        by_key[key] = line
        order.append(key)
    return lines[0], by_key, order


def number_spelling(key: tuple) -> tuple:
    """The key with each field that is a number replaced by its value: two keys equal here but not in text spell
    the same number two ways."""
    out = []
    for field in key:
        try:
            out.append(int(field, 0))
        except ValueError:
            out.append(field)
    return tuple(out)


def merge(base: str, ours: str, theirs: str, n: int,
          order: Callable[[tuple], tuple] | None = None) -> tuple[str, list[tuple]]:
    """(merged text, keys in conflict). A key in conflict has both sides' rows between markers in the text.
    NotATable when the table cannot be merged by row for certain (the module's docstring)."""
    hb, b, order_b = rows(base, n)
    ha, a, order_a = rows(ours, n)
    ht, t, order_t = rows(theirs, n)
    if ha != ht or (base and hb != ha) or not ha:
        raise NotATable("the header line differs between the sides, or a side is empty")
    spelled: dict[tuple, tuple] = {}
    for key in (*order_b, *order_a, *order_t):
        if spelled.setdefault(number_spelling(key), key) != key:
            raise NotATable(f"the keys {','.join(spelled[number_spelling(key)])} and {','.join(key)} "
                            "spell one number two ways")
    conflicts: list[tuple] = []

    def pick(key, vb, va, vt):
        """The merged line or None (no row); a conflict is recorded and returned as its marked block."""
        if va == vt:
            return va
        if va == vb:
            return vt
        if vt == vb:
            return va
        conflicts.append(key)
        return OURS + (va or "") + SEP + (vt or "") + THEIRS

    merged: dict[tuple, str] = {}
    for key in set(b) | set(a) | set(t):
        line = pick(key, b.get(key), a.get(key), t.get(key))
        if line is not None:
            merged[key] = line
    if order and all(keys == sorted(keys, key=order) for keys in (order_b, order_a, order_t)):
        final = sorted(merged, key=order)            # a sorted table stays sorted
    else:
        # Our order; each row only the other side has goes after the row it follows there, and after the rows
        # we added at the same place (two branches that both append end with ours, then theirs).
        placed = {k for k in order_a if k in merged}
        after: dict[tuple | None, list[tuple]] = {}
        previous = None
        for key in order_t:
            if key in placed:
                previous = key
            elif key in merged:
                after.setdefault(previous, []).append(key)
        final = []
        waiting = list(after.get(None, []))
        for key in order_a:
            if key not in merged:
                continue
            if waiting and (key in b or key in t):   # the first row of ours that is not our own addition
                final.extend(waiting)
                waiting = []
            final.append(key)
            waiting.extend(after.get(key, []))
        final.extend(waiting)
    in_conflict = set(conflicts)                     # reported in the order they stand in the file
    conflicts = [k for k in final if k in in_conflict]
    return ha + "".join(merged[k] for k in final), conflicts


def fallback(base: str, ours: str, theirs: str) -> int:
    """git's own line merge, written to <ours>: what happens without a driver."""
    r = subprocess.run(["git", "merge-file", "-L", "ours", "-L", "base", "-L", "theirs", ours, base, theirs])
    return 1 if r.returncode else 0


def drive(base: str, ours: str, theirs: str, path: str) -> int:
    found = table(path)
    if found is None:
        return fallback(base, ours, theirs)
    try:
        texts = [Path(p).read_bytes().decode("utf-8") for p in (base, ours, theirs)]
        merged, conflicts = merge(*texts, *found)
    except (NotATable, UnicodeDecodeError) as e:
        print(f"table_merge: {path}: {e}; merged by line instead", file=sys.stderr)
        return fallback(base, ours, theirs)
    Path(ours).write_bytes(merged.encode("utf-8"))
    for key in conflicts:
        print(f"table_merge: {path}: both sides changed {','.join(key)}", file=sys.stderr)
    return 1 if conflicts else 0


def check() -> int:
    r = subprocess.run(["git", "config", "--get", "merge.table.driver"], cwd=ROOT, capture_output=True, text=True)
    if r.returncode or "table_merge.py" not in r.stdout:
        print('table_merge: not set up in this clone. Run (<python>: tools/table_merge.py\'s docstring):\n'
              '  git config merge.table.name "keyed table merge"\n'
              '  git config merge.table.driver "<python> tools/table_merge.py %O %A %B %P"')
        return 1
    print(f"table_merge: set up ({r.stdout.strip()})")
    return 0


def main(argv: list[str]) -> int:
    if argv == ["--check"]:
        return check()
    if len(argv) != 4:
        print(__doc__, file=sys.stderr)
        return 2
    return drive(*argv)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
