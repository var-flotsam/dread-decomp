"""Documented unknowns, data/documented_unknowns.csv: members the binary gives no meaning for.

The owner's decision (2026-12-05, "yes to the documented unknown tier"): a member keeps a neutral name with a
comment recording the exhaustive search, counts as clean for the read, and is reported as its own figure, the
way inferred names are. The mechanics below are the coordinator's design (docs/reference.md, "Decisions made").

A row names one member or virtual slot of one class whose placeholder name stays in the source because a
whole-binary search for its readers and writers found nothing that says what it means. Columns:

  class     the class, qualified as the header declares it (base::reflection::CVariable)
  member    the member's or slot's neutral placeholder name as the source spells it: `field_0x..`, `unk_0x..`,
            `vf_0x..` or `vf_<slot>`. Never a function's own name (`fn_<addr>`), a class or type name (`Unk...`),
            a global (`g_unk_...`) or a `pad_` array: padding nothing describes stays a placeholder.
  header    the header under include/ that declares the class
  date      the day the row was added (YYYY-MM-DD)
  evidence  one sentence in words: who writes it, who reads it, what search was done

The member's declaration carries a comment directly above it that says "Documented unknown". A row is deleted
when a source for a name turns up (CLAUDE.md, "Names"). tools/documented_unknowns.py --check holds the table to
the source.

Every tool that tests names asks here, so the rule is written once: spans() finds the places in a text where a
listed name is a member of its listed class, and those are not placeholders. A name is tied to its class by
what the text itself shows, by name only (no scopes or overloads), and nothing else counts:
  - inside the block of a struct or class of that name (its declaration, and the bodies defined in the block);
  - qualified by the class (`CFunction::vf_0x20`);
  - bare, or after `this->`, in the body of a member function of the class defined out of its block
    (`bool CFunction::vf_0x20() const { return field_0xb1; }`);
  - after `->` or `.` on a variable the same text declares with the class as its type (`CVariable* path`,
    `base::reflection::CVariable& f`, a parameter or a local).
The same name on any other class, or on an object whose type the text does not show, stays a placeholder.

Standard library only (CI's policy job reads it).
"""

from __future__ import annotations

import csv
import re
from pathlib import Path

from dread.paths import DATA, ROOT

PATH = DATA / "documented_unknowns.csv"
COLUMNS = ["class", "member", "header", "date", "evidence"]
# The neutral placeholder forms a member or a virtual slot may keep (tools/progress.py's PLACEHOLDER, member
# forms only).
MEMBER = re.compile(r"(?:field|unk)_0x[0-9a-f]+|vf_0x[0-9a-f]+|vf_\d+")
CLASS = re.compile(r"(?:[A-Za-z_]\w*::)*[A-Za-z_]\w*")
DATE = re.compile(r"\d{4}-\d{2}-\d{2}")
MARK = "documented unknown"   # the comment directly above the member says this (any case)

_COMMENT_OR_STRING = re.compile(r"//[^\n]*|/\*.*?\*/|\"(?:\\.|[^\"\\\n])*\"|'(?:\\.|[^'\\\n])*'", re.S)
# What may stand between a definition's parameter list and its body: qualifiers and a constructor's initializers.
_DEF_TAIL = re.compile(r"(?:\s|\bconst\b|\bnoexcept\b|\boverride\b|\bfinal\b)*(?::(?!:)[^;{]*)?\s*")
_TYPE_HEAD = r"\b(?:struct|class|union)\s+(?:\w+\s*::\s*)*({cls})\b[^;{{}}()]*\{{"


def read(path: Path = PATH) -> list[dict]:
    """The table's rows in file order (an absent file is an empty table)."""
    if not path.is_file():
        return []
    with path.open(newline="", encoding="utf-8") as fh:
        return list(csv.DictReader(fh))


def short(cls: str) -> str:
    """The class's own name, without its namespaces: what a text spells it as."""
    return cls.rsplit("::", 1)[-1].strip()


def index(rows: list[dict]) -> dict[str, frozenset[str]]:
    """{class's own name: its listed members}."""
    out: dict[str, set[str]] = {}
    for r in rows:
        c, m = (r.get("class") or "").strip(), (r.get("member") or "").strip()
        if c and m:
            out.setdefault(short(c), set()).add(m)
    return {c: frozenset(ms) for c, ms in out.items()}


_DEFAULT: dict[str, frozenset[str]] | None = None


def default() -> dict[str, frozenset[str]]:
    """The index of data/documented_unknowns.csv, read once."""
    global _DEFAULT
    if _DEFAULT is None:
        _DEFAULT = index(read())
    return _DEFAULT


def strip(text: str) -> str:
    """`text` with comments and the contents of strings blanked; offsets kept."""
    return _COMMENT_OR_STRING.sub(lambda m: re.sub(r"[^\n]", " ", m.group(0)), text)


def _close(code: str, i: int, open_: str = "{", close: str = "}") -> int:
    """The offset just past the bracket that closes the one at `i` (the end of the text when none does)."""
    depth = 0
    for j in range(i, len(code)):
        if code[j] == open_:
            depth += 1
        elif code[j] == close:
            depth -= 1
            if depth == 0:
                return j + 1
    return len(code)


def spans(code: str, table: dict[str, frozenset[str]] | None = None) -> dict[int, str]:
    """{offset: "Class::member"} of each place in `code` (comments and strings already blanked) where a listed
    name is a member of its listed class, by the rules of the module docstring."""
    table = default() if table is None else table
    by_member: dict[str, list[str]] = {}
    for c, ms in table.items():
        for m in ms:
            if m in code:
                by_member.setdefault(m, []).append(c)
    if not by_member:
        return {}
    out: dict[int, str] = {}
    word = re.compile(r"\b(" + "|".join(map(re.escape, sorted(by_member))) + r")\b")
    classes = sorted({c for cs in by_member.values() for c in cs})

    def mark(a: int, b: int, cls: str) -> None:
        for m in word.finditer(code, a, b):
            if cls in by_member[m.group(1)]:
                out[m.start()] = f"{cls}::{m.group(1)}"

    # the class's own block
    for h in re.finditer(_TYPE_HEAD.format(cls="|".join(map(re.escape, classes))), code):
        mark(h.end() - 1, _close(code, h.end() - 1), h.group(1))
    for q in re.finditer(r"\b(\w+)\s*::\s*(?=(~?\w+)\b)", code):   # `a::b::c`: a::b, then b::c
        cls = q.group(1)
        if cls not in table:
            continue
        if q.group(2) in table[cls]:   # qualified by the class
            out[q.start(2)] = f"{cls}::{q.group(2)}"
        # a member function of the class defined out of its block: its body's bare members and this->members
        p = re.compile(r"\s*\(").match(code, q.end(2))
        if not p:
            continue
        end = _close(code, p.end() - 1, "(", ")")
        brace, semi = code.find("{", end), code.find(";", end)
        if brace == -1 or (semi != -1 and semi < brace) or not _DEF_TAIL.fullmatch(code, end, brace):
            continue   # a declaration or a call, not a definition
        body_end = _close(code, brace)
        for m in word.finditer(code, brace, body_end):
            if cls not in by_member[m.group(1)]:
                continue
            before = code[brace:m.start()].rstrip()
            if before.endswith("::"):
                continue
            if before.endswith("->") or before.endswith("."):
                if not re.search(r"\bthis\s*(?:->|\.)$", before):
                    continue   # another object: the variable rule decides
            out[m.start()] = f"{cls}::{m.group(1)}"
    # a variable the text declares with the class as its type
    declared: dict[tuple[str, str], bool] = {}
    for a in re.finditer(r"\b(\w+)\s*(?:->|\.)\s*(\w+)\b", code):
        var, m = a.group(1), a.group(2)
        for cls in by_member.get(m, ()):
            key = (cls, var)
            if key not in declared:
                declared[key] = bool(re.search(
                    r"(?<![\w])" + re.escape(cls) + r"\b(?:\s*const\b)?(?:\s*[*&]+(?:\s*const\b)?)*\s*\b"
                    + re.escape(var) + r"\b(?!\s*(?:::|\())", code))
            if declared[key]:
                out[a.start(2)] = f"{cls}::{m}"
    return out


def row_problems(rows: list[dict]) -> list[str]:
    """What is wrong with the table on its own: columns, the forms of its values, duplicates."""
    out, seen = [], set()
    for i, r in enumerate(rows, 2):
        where = f"data/documented_unknowns.csv:{i}"
        if set(r) != set(COLUMNS) or any(r[k] is None for k in COLUMNS):
            out.append(f"{where}: columns must be {','.join(COLUMNS)}")
            continue
        c, m, h, d, e = (r[k].strip() for k in COLUMNS)
        if not CLASS.fullmatch(c):
            out.append(f"{where}: class {c!r} is not a (qualified) class name")
        if not MEMBER.fullmatch(m):
            out.append(f"{where}: member {m!r} is not a neutral member or slot placeholder (field_0x.., unk_0x.., "
                       "vf_0x.., vf_<n>); a function's own name, a type, a global or a pad_ array is never listed")
        if not (h.startswith("include/") and h.endswith(".h")):
            out.append(f"{where}: header {h!r} is not a header under include/")
        if not DATE.fullmatch(d):
            out.append(f"{where}: date {d!r} is not YYYY-MM-DD")
        if len(e.split()) < 5:
            out.append(f"{where}: the evidence is empty or not a sentence (who writes, who reads, what search)")
        if (c, m) in seen:
            out.append(f"{where}: {c}::{m} is listed twice")
        seen.add((c, m))
    return out


def source_problems(rows: list[dict], root: Path = ROOT) -> list[str]:
    """What the source contradicts: the header is missing, does not declare the class (in its namespace), the
    class's block does not declare the member under that name, or the comment directly above the declaration
    does not say "Documented unknown"."""
    out = []
    for i, r in enumerate(rows, 2):
        where = f"data/documented_unknowns.csv:{i}"
        c, m, h = ((r.get(k) or "").strip() for k in ("class", "member", "header"))
        if not (c and m and h):
            continue
        path = root / h
        if not path.is_file():
            out.append(f"{where}: {h} does not exist")
            continue
        text = path.read_text(encoding="utf-8", errors="replace").replace("\r\n", "\n")
        code = strip(text)
        ns, _, name = c.rpartition("::")
        if ns and not all(re.search(r"\bnamespace\s+(?:\w+\s*::\s*)*" + re.escape(part) + r"\b", code)
                          for part in ns.split("::")):
            out.append(f"{where}: {h} has no namespace {ns}")
            continue
        head = re.search(_TYPE_HEAD.format(cls=re.escape(name)), code)
        if not head:
            out.append(f"{where}: {h} does not define class {name}")
            continue
        a, b = head.end(), _close(code, head.end() - 1)
        decl = re.compile(r"\b" + re.escape(m) + r"\s*(?:\[[^\]]*\]\s*)*(?::\s*\d+\s*)?[;=,{(]").search(code, a, b)
        if not decl:
            out.append(f"{where}: class {name} in {h} declares no member {m} (renamed or removed: delete the row "
                       "when a source names it)")
            continue
        line = code.count("\n", 0, decl.start())
        lines, raw = code.split("\n"), text.split("\n")
        above = []
        j = line - 1
        while j >= 0 and raw[j].strip().startswith("//") and not lines[j].strip():
            above.append(raw[j])
            j -= 1
        if MARK not in " ".join(above).lower():
            out.append(f"{where}: the comment directly above {name}::{m} in {h} does not say \"Documented unknown\"")
    return out


def problems(rows: list[dict] | None = None, root: Path = ROOT) -> list[str]:
    """Every problem of the table, on its own and against the source."""
    rows = read() if rows is None else rows
    return row_problems(rows) + source_problems(rows, root)
