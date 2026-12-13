#!/usr/bin/env python3
"""The per-function text hash of a sampled read (owner, 2026-12-11, R2-6 step 1): a function whose text changed
since it was read counts as unread, within a generator release.

The hash covers the function's definition plus the class headers in its reach, comments included (the owner's
words). It does not carry a read across generator releases: the release rule of 2026-12-09 stands, and the hash
only makes a function changed within a release count as unread. The hashes of a read live in a side file of their
own, `data/family_reads/<family>-<seed>.csv`, not in a column of data/family_reads.csv.

How it is applied (2026-12-13, a design of the cloud session's, not the owner's words):

- The text hashed. The comment lines its source opens with (the generated header comment, about every function of
  the file), the function's own text as tools/refl_families.py finds it (own_text: its definition, or for
  refl_GetClass and the descriptor constructor the class macro's line and the `refl_Description` block), each piece
  with the comment lines right above it (`//` lines and `/* */` blocks; a blank line ends them), unstripped. Then,
  whole, every header the source includes, directly or not: the reach a reader follows (refl_families.reach: the
  class and its bases, the types its members hold, the declarations, macros and bodies its text names) is looked up
  only in those headers, so they hold all of it. More than the reach: an edit to an included header the function
  does not reach counts too, which is stricter, never looser. Line ends are normalised to `\n`. A function whose
  class macro or file is no longer found has no hash, and counts as changed. Not hashed: the rest of the source
  (other functions, and a class block declared in the source itself, which the generator writes), and functions a
  read re-judges (the `rejudge` column).
- When. `tools/family_read.py draw` writes the side file with the sample (the text as drawn, which the reader is
  to read). A function edited between the draw and the record counts as unread like any later edit. `record`
  refuses a side file whose functions are not the sample drawn again from the row's seed, and
  `family_read.py check --base` one changed since the commit that first added it or since the base. A side file edited
  before its first commit is not caught: committing the draw before reading is the convention, as for the row.
- What it changes. `tools/progress.py` pools a release's counted reads (pooled): each function of a passed read
  whose hash differs now (the working tree) is taken out of that read's sampled count, and is reported. A failed
  read is left as it is: it fails the release until its cause or the release changes (owner, 2026-12-12).
- Reads drawn before this (data/family_reads.csv's first HASHES_FROM_ROW - 1 rows) have no side file and keep
  counting whole.

Usage: python tools/read_hash.py FILE NAME        # the hash and the headers of one function, as draw records it
"""

from __future__ import annotations

import csv
import hashlib
import io
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
COLUMNS = ("function", "address", "file", "hash", "headers")
HASHES_FROM_ROW = 27   # the first row of data/family_reads.csv (counted as family_read.py's LEGACY_ROWS is) with one
FORMAT = "read-text-hash 1"   # hashed first, so a change of what is hashed is a new format, not a silent one
HEX64 = re.compile(r"[0-9a-f]{64}$")
ADDRESS = re.compile(r"0x[0-9a-f]+$")
FAMILY = re.compile(r"[a-z0-9][a-z0-9_-]*$")
_COMMENT_LINE = re.compile(r"\s*(//|/\*|\*)")
_ENDS_BLOCK = re.compile(r"\*/\s*(//.*)?$")   # a line that closes a block comment, a `//` comment after it or not
SEP = " | "


def side_dir(reads: Path) -> Path:
    """Where the side files of a reads file live: `data/family_reads/` beside `data/family_reads.csv`."""
    return reads.with_suffix("")


def side_file(row: dict, folder: Path) -> Path | None:
    """The side file of a drawn row in `folder` (side_dir), or None for a row with no seed or an odd family name."""
    family = (row.get("family") or "").strip()
    seed = (row.get("seed") or "").strip()
    if not seed.isdigit() or not FAMILY.match(family):
        return None
    return folder / f"{family}-{seed}.csv"


def _with_comments(text: str, start: int) -> int:
    """`start` moved back over the comment lines right above it, none blank between: `//` lines, and `/* */` blocks
    whole (from the line their `/*` is on)."""
    line_start = text.rfind("\n", 0, start) + 1
    while line_start > 0:
        prev = text.rfind("\n", 0, line_start - 1) + 1
        line = text[prev:line_start - 1]
        if _ENDS_BLOCK.search(line):
            opened = text.rfind("/*", 0, prev + line.rindex("*/"))
            if opened == -1:
                break
            line_start = text.rfind("\n", 0, opened) + 1
            continue
        if not line.strip() or not _COMMENT_LINE.match(line):
            break
        line_start = prev
    return min(line_start, start)


def _opening_comment(text: str) -> str:
    """The comment lines a source opens with (its generated header comment), or ""."""
    end = 0
    for line in text.splitlines(keepends=True):
        if not (_COMMENT_LINE.match(line) or line.rstrip().endswith("*/")):
            break
        end += len(line)
    return text[:end]


def text_hash(file: str, name: str, root: Path = ROOT, headers=None) -> tuple[str, list[str]] | None:
    """(the hash, the headers hashed, relative) of the function `name` (as check.py's cache names it) of the source
    `file` (relative to `root`), or None when its file or its class macro is not found. `headers` is a
    refl_families.Headers to reuse across calls. The headers hashed are every header the source includes, directly
    or not (Headers.visible): the reach refl_families.reach follows (the class and its bases, the types of its
    members, the declarations and macros its text names, the bodies it calls) is looked up only there, so this
    holds all of it, and more: an edit to an included header outside the function's reach counts too."""
    import refl_families as rf
    src = root / file
    if not src.is_file():
        return None
    headers = headers or rf.Headers(root)
    text, code, macros = headers.source(src, src.read_text(encoding="utf-8", errors="replace"))
    who = rf.class_of(name)
    macro = next((m for m in macros if who and m.group(2) == who[0]), None)
    if macro is None:
        return None
    line_end = code.find("\n", macro.start())
    spans = rf.own_text(code, who[0], who[1], (macro.start(), len(code) if line_end == -1 else line_end))
    own = [text[_with_comments(text, a):b] for a, b in spans] if spans else [text]
    own.insert(0, _opening_comment(text))
    here, top = src.resolve(), root.resolve()
    rels = sorted(p.relative_to(top).as_posix() for p in headers.visible(src) if p != here and p.is_relative_to(top))
    texts = headers.__dict__.setdefault("_read_hash_texts", {})   # each header read once per Headers
    h = hashlib.sha256()
    for piece in [FORMAT, file, name, *own]:
        h.update(piece.encode("utf-8") + b"\0")
    for rel in rels:
        if rel not in texts:
            texts[rel] = (root / rel).read_text(encoding="utf-8", errors="replace").replace("\r\n", "\n")
        h.update(rel.encode("utf-8") + b"\0" + texts[rel].encode("utf-8") + b"\0")
    return h.hexdigest(), rels


def write(path: Path, picked: list[tuple[str, int, str]], hashes: list[tuple[str, list[str]]]) -> None:
    """The side file of a draw: one line per sampled function (file, address, name), in the sample's order."""
    out = io.StringIO()
    w = csv.writer(out, lineterminator="\n")
    w.writerow(COLUMNS)
    for (f, a, n), (digest, rels) in zip(picked, hashes):
        w.writerow([n, f"{a:#x}", f, digest, SEP.join(rels)])
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(out.getvalue().encode("utf-8"))   # `\n` line ends on every system


def read(path: Path) -> list[dict]:
    with path.open(encoding="utf-8", newline="") as fh:
        return list(csv.DictReader(fh))


def problems(path: Path, size: int | None) -> list[str]:
    """What is wrong with one side file: its header, a row's form, and its count against the row's `size`."""
    text = path.read_text(encoding="utf-8")
    lines = text.splitlines()
    name = path.name
    if not lines or lines[0] != ",".join(COLUMNS):
        return [f"{name}: the header is not {','.join(COLUMNS)}"]
    out = []
    rows = read(path)
    for n, r in enumerate(rows, 2):
        if None in r or any(r.get(c) is None for c in COLUMNS):
            out.append(f"{name}:{n}: not {len(COLUMNS)} columns")
            continue
        if not r["function"].strip():
            out.append(f"{name}:{n}: no function")
        if not ADDRESS.match(r["address"]):
            out.append(f"{name}:{n}: address {r['address']!r} is not 0x and lowercase hex")
        if not r["file"].startswith("src/") or ".." in r["file"].split("/"):
            out.append(f"{name}:{n}: file {r['file']!r} is not a path under src/")
        if not HEX64.match(r["hash"]):
            out.append(f"{name}:{n}: hash {r['hash']!r} is not 64 lowercase hex digits")
        for h in [p.strip() for p in r["headers"].split("|") if p.strip()]:
            if not h.startswith(("include/", "src/")) or ".." in h.split("/"):
                out.append(f"{name}:{n}: header {h!r} is not a path under include/ or src/")
    names = [r.get("function") for r in rows]
    twice = sorted({x for x in names if x and names.count(x) > 1})
    if twice:
        out.append(f"{name}: functions listed twice: {', '.join(twice)}")
    if size is not None and len(rows) != size:
        out.append(f"{name}: {len(rows)} functions for a sample of {size}")
    return out


def changed(row: dict, folder: Path, root: Path = ROOT, headers=None) -> list[str] | None:
    """The functions of the read `row` whose text hash differs now from its side file's in `folder` (or that are not
    found any more), in the file's order; None when the read has no side file."""
    path = side_file(row, folder)
    if path is None or not path.is_file():
        return None
    if headers is None:
        import refl_families as rf
        headers = rf.Headers(root)
    out = []
    for r in read(path):
        now = text_hash(r["file"], r["function"], root, headers)
        if now is None or now[0] != r["hash"]:
            out.append(r["function"])
    return out


def main(argv: list[str] | None = None) -> int:
    args = sys.argv[1:] if argv is None else argv
    if len(args) != 2:
        print(__doc__.strip().splitlines()[-1], file=sys.stderr)
        return 2
    found = text_hash(args[0], args[1])
    if found is None:
        print(f"{args[1]}: no class macro of {args[0]} names its class (or no such file)")
        return 1
    print(found[0])
    for rel in found[1]:
        print(f"  {rel}")
    return 0


if __name__ == "__main__":
    sys.path.insert(0, str(ROOT / "tools"))
    sys.exit(main())
