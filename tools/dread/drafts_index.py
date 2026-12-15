"""The drafts index: one small file a row, under drafts/index/, one loader for every tool.

drafts/ holds hand-written functions that neither match nor are verified equivalent (drafts/README.md). Each has a
row: address, size, file, difference, similarity, differing_instructions, from, note (tools/drafts.py writes them).
The rows used to be one table, drafts/INDEX.csv. Every pull request that filed, graded or retired a draft changed
it, and GitHub's conflict check, which merges by line and cannot use the keyed table merge (tools/table_merge.py),
reported two such pull requests as conflicting although they changed different rows: 56 hand resolutions in 30
days, the most of any file (friction audit B59, package 9). Now each row is a file of its own,
drafts/index/<address>.csv (the header line and the row, as the csv module writes them), so two pull requests
conflict only where both change one draft's row.

The whole table is a view, generated and never tracked: `python tools/drafts.py index` writes it to
build/drafts/INDEX.csv. A branch cut before the split that still changes drafts/INDEX.csv carries its rows across
with `python tools/drafts.py index --import drafts/INDEX.csv --base <the merge base>` (legacy_changes()); a row that
main changed too since the merge base stops it, as the table driver conflicts on one (legacy_conflicts()).

Standard library only.
"""

from __future__ import annotations

import csv
import io
import os
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent.parent
FIELDS = ["address", "size", "file", "difference", "similarity", "differing_instructions", "from", "note"]
DIR = ROOT / "drafts" / "index"
ROW_FILE = re.compile(r"0x(?:0|[1-9a-f][0-9a-f]*)\.csv")   # file_name()'s form: lower-case hex, no leading zero
LEGACY = "drafts/INDEX.csv"   # the one table the rows were before the split (read by --import and by tools/daily.py)


class Malformed(ValueError):
    """A row file (or a table) the tools could not write back as it is: str() names the file and what is wrong."""


def directory(root: Path | str = ROOT) -> Path:
    """The folder of the row files of the tree at `root`."""
    return Path(root) / "drafts" / "index"


def file_name(address: str | int) -> str:
    """The row file of the draft at `address` (an int, or the row's `0x...` text): `0x<lower-case hex>.csv`."""
    value = address if isinstance(address, int) else int(str(address), 16)
    return f"0x{value:x}.csv"


def text_of(row: dict) -> str:
    """A row as its file holds it: the header line and the row, line feeds, quoted where csv quotes."""
    out = io.StringIO()
    w = csv.DictWriter(out, FIELDS, lineterminator="\n", extrasaction="raise")
    w.writeheader()
    w.writerow({k: row.get(k, "") for k in FIELDS})
    return out.getvalue()


def table_text(rows: list[dict]) -> str:
    """Every row as one table (the view tools/drafts.py index writes), in address order."""
    out = io.StringIO()
    w = csv.DictWriter(out, FIELDS, lineterminator="\n", extrasaction="raise")
    w.writeheader()
    for r in sorted(rows, key=lambda r: int(r["address"], 16)):
        w.writerow({k: r.get(k, "") for k in FIELDS})
    return out.getvalue()


def parse_table(text: str, where: str) -> list[dict]:
    """The rows of a table in the old one-file form (drafts/INDEX.csv, or the view). A row with more or fewer fields
    than the header (an unquoted comma in a note) is refused, naming its line: it could not be written back."""
    reader = csv.DictReader(io.StringIO(text, newline=""))
    rows = []
    for row in reader:
        if None in row or None in row.values():
            n = len(reader.fieldnames or []) + len(row.get(None) or []) - sum(v is None for v in row.values())
            raise Malformed(f"{where} line {reader.line_num}: {n} fields where the header has "
                            f"{len(reader.fieldnames or [])} (an unquoted comma?); quote that field and run again")
        rows.append(row)
    if rows and list(reader.fieldnames or []) != FIELDS:
        raise Malformed(f"{where}: its header is {','.join(reader.fieldnames or [])}, not {','.join(FIELDS)}")
    return rows


def parse_file(text: str, where: str) -> dict:
    """The one row of a row file. Refused (Malformed): another header, no row or more than one, a row of another
    width."""
    rows = parse_table(text, where)
    if len(rows) != 1:
        raise Malformed(f"{where}: {len(rows)} rows; a row file holds the header and one row")
    return rows[0]


def read(folder: Path | None = None) -> list[dict]:
    """Every row, in address order ([] when there is no folder). The folder holds row files only, each named for its
    row's address (file_name()) and that address written the same way in the row; anything else in it (another name,
    `.CSV`, a leftover `.tmp` of an interrupted put(), a folder) or a malformed file is refused (Malformed), before a
    caller changes anything: a reader that skipped it would lose a row, and `git add drafts/index` would track it."""
    folder = DIR if folder is None else Path(folder)
    if not folder.is_dir():
        return []
    rows = []
    for entry in sorted(os.scandir(folder), key=lambda e: e.name):
        where = f"drafts/index/{entry.name}"
        if not ROW_FILE.fullmatch(entry.name) or not entry.is_file():
            raise Malformed(f"{where}: not a row file (drafts/index/0x<address in lower-case hex>.csv, a file; a "
                            "<name>.tmp is left by an interrupted write: remove it)")
        with open(entry.path, encoding="utf-8", newline="") as fh:
            row = parse_file(fh.read(), where)
        try:
            want = file_name(row["address"])
        except ValueError:
            raise Malformed(f"{where}: its address {row['address']!r} is not a hexadecimal number") from None
        if want != entry.name:
            raise Malformed(f"{where}: its row is of {row['address']}, whose file is drafts/index/{want}")
        if row["address"] != want[:-len(".csv")]:
            raise Malformed(f"{where}: its address is written {row['address']!r}, not {want[:-len('.csv')]!r}")
        rows.append(row)
    return sorted(rows, key=lambda r: int(r["address"], 16))


def put(folder: Path, name: str, text: str | None) -> bool:
    """Write (or with None remove) one row file; whether the disk changed. Written beside it first and then put in
    its place, so an interruption leaves the old file whole, never a truncated one."""
    path = folder / name
    if text is None:
        if path.is_file():
            path.unlink()
            return True
        return False
    try:
        if path.read_bytes() == text.encode("utf-8"):
            return False
    except OSError:
        pass
    folder.mkdir(parents=True, exist_ok=True)
    tmp = folder / (name + ".tmp")
    tmp.write_bytes(text.encode("utf-8"))
    os.replace(tmp, path)
    return True


def write(rows: list[dict], folder: Path | None = None) -> int:
    """Make the folder hold exactly these rows: a row whose file differs is written, a file whose row is not among
    them is removed, the others are left as they are (so a pull request changes only the rows it changed). Two
    rows of one address are refused before anything is written. Returns how many files changed."""
    folder = DIR if folder is None else Path(folder)
    want: dict[str, str] = {}
    for r in rows:
        name = file_name(r["address"])
        if name in want:
            raise Malformed(f"two rows of {r['address']}: one row a draft's function")
        want[name] = text_of(r)
    have = {e.name for e in os.scandir(folder) if e.name.endswith(".csv")} if folder.is_dir() else set()
    changed = sum(put(folder, name, None) for name in sorted(have - set(want)))
    changed += sum(put(folder, name, text) for name, text in sorted(want.items()))
    return changed


def legacy_changes(mine: list[dict], base: list[dict] | None) -> tuple[list[dict], list[str]]:
    """What a branch's copy of the old table changes, to be carried into the row files: (rows to write, addresses
    whose row to remove). With `base` (the table at the branch's merge base) only the rows the branch added or
    changed are written and the rows it removed are removed, so rows main changed since are left as main has them;
    without it, every row of `mine` is written and nothing removed."""
    if base is None:
        return list(mine), []
    before = {file_name(r["address"]): r for r in base}
    now = {file_name(r["address"]): r for r in mine}
    put_rows = [r for name, r in now.items() if name not in before or text_of(before[name]) != text_of(r)]
    removed = [before[name]["address"] for name in before if name not in now]
    return put_rows, removed


def legacy_conflicts(put_rows: list[dict], removed: list[str], base: list[dict],
                     current: list[dict]) -> list[str]:
    """The rows both sides changed since `base`, as a three-way merge (tools/table_merge.py) conflicts on them: of
    the rows a branch's old table changes (legacy_changes(): `put_rows` to write, `removed` addresses), each whose
    row file now (`current`, main's rows after the merge) differs from the base's row and from the branch's. One line
    each, `<address>: main <added|changed|removed> it, this branch <added|changed|removed> it`, in address order.
    The same change on both sides is no conflict."""
    before = {file_name(r["address"]): text_of(r) for r in base}
    now = {file_name(r["address"]): text_of(r) for r in current}
    mine: dict[str, tuple[str, str | None]] = {file_name(r["address"]): (r["address"], text_of(r)) for r in put_rows}
    mine.update({file_name(a): (a, None) for a in removed})

    def did(old: str | None, new: str | None) -> str:
        return "added" if old is None else "removed" if new is None else "changed"

    out = []
    for name, (address, want) in sorted(mine.items(), key=lambda kv: int(kv[0][2:-4], 16)):
        b, m = before.get(name), now.get(name)
        if m != b and m != want:
            out.append(f"{address}: main {did(b, m)} it, this branch {did(b, want)} it")
    return out
