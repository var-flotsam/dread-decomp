#!/usr/bin/env python3
"""Find functions whose code is a matched function's under other targets, and land the exact copies.

Hand-matching starting points (the dread-match skill): a function whose normalised instructions equal an
O function's is usually that function's source under another name. Normalising masks branch and call
targets, page addresses and the immediates of add and unsigned-offset loads/stores, so struct offsets and
element sizes may still differ. The functions ranked are U, m, M and W (--status): an m or M function whose
code is an O function's matches as a copy of that function's source. --partners adds m, M or W partners,
marked: a starting point for a draft, never a source to land.

The refs column counts call and data (adrp + add/ldr) targets that differ between the two. tools/check.py
checks each relocation's target, so a copy with refs > 0 has to name its own callees and data where they
differ (--refs lists them).

--land takes the exact copies: those whose words equal an O partner's once the relocated fields (calls and
branches out of the function, page addresses and the offsets added to them) are masked, so struct offsets
are equal too. Each copy is written from its partner's source, in the partner's file:

  macro    the partner is a line of a macro family (`UNK_SM_APPLY_B59B(7100987fe8, 2, 3)`): one more line,
           the copy's address in the partner's place.
  wrapper  the partner's body is a few lines (most often a call of a shared helper): a second definition of
           the same text under the copy's name, after the partner's.
  family   a longer body: the partner's definition becomes a macro of the address that the partner and its
           copies are each a line of, so the code is written once (the hand-written families' form; an
           inline helper is not inlined into two callers at this size). --no-family leaves these.

A target the copy has of its own (refs > 0) is put in place of the partner's where the partner's text names
it by address (`fn_`, `g_unk_`, `unk_`), and declared as the partner's is; one named otherwise is hand
work. An m, M or W copy's own definition, with the comment directly above it, leaves its file (a file left
defining nothing goes). Every file it changes is compiled with tools/trymatch.py, the judge of a source short
of check.py: a copy lands only when it matches with every check trymatch runs, every function of those files
that matched still matches, and tools/decl_check.py's file_problems finds nothing new. Without --write each
file is put back as it was; with --write the landed text stays and the draft of a landed U function leaves
drafts/ with its row. It never raises a reloc ceiling: a copy over its ceiling is held with trymatch's line, or
with --over-ceiling lands and is listed with it, for whoever may raise that ceiling. A family body with a
barrier or goto is held (its `//` comment cannot stay one in a macro), and a copy's steering forms (tools/
fakematch.py) are listed beside it. After --write, tools/check.py --update (the judge), as after any change of
src/.

Usage:
  python tools/nearcopy.py --version 2.1.0 LO HI [--min 4] [--top 200] [--status U,m,M,W] [--partners O]
  python tools/nearcopy.py --version 2.1.0 --refs U O
  python tools/nearcopy.py --version 2.1.0 --land [ADDR ...] [--write] [--no-family] [--over-ceiling] [--json OUT]
Output is addresses and scores only; never commit it. Don't run it while check.py --update rewrites
data/functions/.
"""

from __future__ import annotations

import argparse
import csv
import json
import re
import struct
import subprocess
import sys
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass, field
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import asmdiff  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
GENERATED = ("src/lifted/", "src/reflection", "src/clones/", "src/tables/")
COPY_STATUSES = ("U", "m", "M", "W")
WRAPPER_LINES = 3          # a body of at most this many lines is written twice (wrapper); a longer one once (family)
FAILING = {"RELOC", "TAG", "STATIC", "UNCHECKED"}   # trymatch's lines under a MATCH that count it as not matching
OBJ_DIR = Path("build") / "nearcopy" / "obj"
PREFIXES = ("fn_", "g_unk_", "unk_")


def norm(code: bytes) -> list[int]:
    out = []
    for (w,) in struct.iter_unpack("<I", code):
        if w & 0x9F000000 == 0x90000000: w &= 0x9F00001F          # adrp page
        elif w & 0x7C000000 == 0x14000000: w &= 0xFC000000         # b / bl target
        elif w & 0xFF000010 == 0x54000000: w &= 0xFF00001F         # b.cond
        elif w & 0x7E000000 in (0x34000000, 0x36000000): w &= 0xFF00001F  # cbz/cbnz/tbz/tbnz
        elif w & 0x7F800000 == 0x11000000: w &= 0xFFC003FF         # add #imm (lo12)
        elif w & 0x3B000000 == 0x39000000: w &= 0xFFC003FF         # ldr/str unsigned offset
        out.append(w)
    return out


def refs(addr: int, code: bytes) -> list[int]:
    """Absolute targets in order: calls/tail calls outside the function, adrp+add/ldr addresses."""
    out, page = [], {}
    for i, (w,) in enumerate(struct.iter_unpack("<I", code)):
        pc = addr + 4 * i
        if w & 0x7C000000 == 0x14000000:
            t = pc + (((w & 0x3FFFFFF) ^ 0x2000000) - 0x2000000) * 4
            if not addr <= t < addr + len(code): out.append(t)
        elif w & 0x9F000000 == 0x90000000:
            imm = ((w >> 29) & 3) | ((w >> 3) & 0x1FFFFC)
            page[w & 31] = (pc & ~0xFFF) + ((imm ^ 0x100000) - 0x100000) * 4096
        elif w & 0x7F800000 == 0x11000000 and (w >> 5) & 31 in page:
            out.append(page[(w >> 5) & 31] + ((w >> 10) & 0xFFF))
            page.pop(w & 31, None)  # the destination no longer holds a page
        elif w & 0x3B000000 == 0x39000000 and (w >> 5) & 31 in page:
            simd = (w >> 26) & 1
            scale = 4 if simd and (w >> 23) & 1 else w >> 30   # ldr/str q: 16 bytes, else the size bits
            out.append(page[(w >> 5) & 31] + (((w >> 10) & 0xFFF) << scale))
            if w & 0x400000 and not simd:  # a load overwrites its target register (a SIMD one is v<n>)
                page.pop(w & 31, None)
    return out


def masked(addr: int, code: bytes) -> list[int]:
    """The words with only the relocated fields masked, where refs() finds them: the target of a call or branch
    out of the function, an adrp's page, and the offset of an add or load/store whose base holds that page. Two
    functions equal under this are the same code apart from what they name: their struct offsets are equal."""
    out, page = [], set()
    for i, (w,) in enumerate(struct.iter_unpack("<I", code)):
        if w & 0x7C000000 == 0x14000000:
            t = addr + 4 * i + (((w & 0x3FFFFFF) ^ 0x2000000) - 0x2000000) * 4
            out.append(w if addr <= t < addr + len(code) else w & 0xFC000000)
        elif w & 0x9F000000 == 0x90000000:
            out.append(w & 0x9F00001F)
            page.add(w & 31)
        elif w & 0x7F800000 == 0x11000000 and (w >> 5) & 31 in page:
            out.append(w & 0xFFC003FF)
            page.discard(w & 31)
        elif w & 0x3B000000 == 0x39000000 and (w >> 5) & 31 in page:
            out.append(w & 0xFFC003FF)
            if w & 0x400000 and not (w >> 26) & 1:
                page.discard(w & 31)
        else:
            out.append(w)
    return out


_defining: dict[int, str] = {}


def defining_file(addr: int) -> str:
    """The src/ file that defines addr: hand-written files first, then generated ones."""
    if addr in _defining:
        return _defining[addr]
    out = subprocess.run(["git", "grep", "-n", f"{addr:x}", "--", "src/"], capture_output=True, text=True, cwd=ROOT).stdout
    found = []
    for line in out.splitlines():
        path, _, text = line.split(":", 2)
        t = text.split("//", 1)[0].strip()  # an address in a trailing comment is not a definition
        if f"{addr:x}" not in t:
            continue
        clone = t.startswith("template ") and f"UnkClone_fn_{addr:x}" in t
        if not clone and (t.endswith(";") or "callee" in t):
            continue
        found.append(path)
    found.sort(key=lambda p: p.startswith(GENERATED))
    _defining[addr] = found[0] if found else "?"
    return _defining[addr]


def load_rows() -> list[dict]:
    rows = []
    for f in sorted((ROOT / "data" / "functions").glob("main_*.csv")):
        with f.open(newline="", encoding="utf-8") as fh:
            rows += list(csv.DictReader(fh))
    return rows


def differing(ru: list[int], ro: list[int]) -> int:
    return sum(x != y for x, y in zip(ru, ro)) + abs(len(ru) - len(ro))


# ---- the exact copies -------------------------------------------------------------------------------------

@dataclass
class Copy:
    """A function (`status` U, m, M or W) whose normalised code is one or more O functions' (`partners`, best
    first: (address, targets that differ, struct offsets equal))."""
    address: int
    size: int
    status: str
    partners: list[tuple[int, int, bool]]


def exact_copies(orig, rows: list[dict], statuses=COPY_STATUSES, min_size: int = 4) -> list[Copy]:
    """Every function of these statuses whose normalised code equals an O function's of the same size. Its
    partners come best first: offsets equal (masked() equal) before not, then the fewest differing targets."""
    def key(code: bytes) -> bytes:
        return struct.pack(f"<{len(code) // 4}I", *norm(code))
    by_norm = defaultdict(list)
    for r in rows:
        if r["status"] == "O" and int(r["size"]) >= min_size:
            a = int(r["address"], 16)
            if a in orig.sizes:
                by_norm[key(orig.function(a))].append(a)
    out = []
    for r in rows:
        if r["status"] not in statuses or int(r["size"]) < min_size:
            continue
        a = int(r["address"], 16)
        if a not in orig.sizes:
            continue
        code = orig.function(a)
        hits = by_norm.get(key(code), [])
        if not hits:
            continue
        ru, mu = refs(a, code), masked(a, code)
        partners = []
        for o in hits:
            oc = orig.function(o)
            partners.append((o, differing(ru, refs(o, oc)), masked(o, oc) == mu))
        partners.sort(key=lambda p: (not p[2], p[1], p[0]))
        out.append(Copy(a, len(code), r["status"], partners))
    return out


# ---- reading sources --------------------------------------------------------------------------------------

MACRO_LINE = re.compile(r"^([A-Z_][A-Z0-9_]*)\s*\((.*)\)\s*;?\s*(//.*)?$")
DIRECTIVE = re.compile(r"^\s*#")
WORD_ADDR = re.compile(r"\b[0-9a-f]{10}\b")


def comment_start(line: str) -> int:
    """Where the line's `//` comment starts (len(line) when it has none), string and character literals skipped."""
    quote, i = None, 0
    while i < len(line):
        c = line[i]
        if quote:
            if c == "\\":
                i += 2
                continue
            if c == quote:
                quote = None
        elif c in "\"'":
            quote = c
        elif line.startswith("//", i):
            return i
        i += 1
    return len(line)


def code_part(line: str) -> str:
    """The line without its `//` comment, and with string and character literals emptied."""
    return re.sub(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'', '""', line[:comment_start(line)])


def at_margin(line: str) -> bool:
    return bool(line[:1].strip()) and not line.startswith(("#", "/", "}"))


def macro_line_at(lines: list[str], addr: int) -> int | None:
    """The line (0-based) of a macro family's line for addr: `NAME(<addr>, ...)` at the margin, addr the first
    address among its arguments (a later one is a target the line names)."""
    for i, line in enumerate(lines):
        m = MACRO_LINE.match(line)
        if m and WORD_ADDR.findall(m.group(2))[:1] == [f"{addr:x}"]:
            return i
    return None


def definition_at(lines: list[str], addr: int) -> tuple[int, int] | None:
    """(first line, last line), 0-based, of the definition of fn_<addr> at the margin: from the line that names it
    to the brace that closes its body. None when the file only declares or calls it."""
    name = re.compile(rf"\bfn_{addr:x}\s*\(")
    for i, line in enumerate(lines):
        code = code_part(line)
        if not at_margin(line) or not name.search(code):
            continue
        if re.match(r"\s*return\b", code) or "=" in code[:name.search(code).start()]:
            continue
        depth, opened = 0, False
        for j in range(i, len(lines)):
            c = code_part(lines[j])
            if not opened and ";" in c and "{" not in c:
                break   # a declaration
            for ch in c:
                if ch == "{":
                    depth, opened = depth + 1, True
                elif ch == "}":
                    depth -= 1
                    if opened and depth == 0:
                        return i, j
    return None


def comment_above(lines: list[str], start: int) -> int:
    """The first line of the `//` comment directly above line `start` (start itself when there is none)."""
    i = start
    while i > 0 and lines[i - 1].lstrip().startswith("//"):
        i -= 1
    return i


def substitute(text: str, subst: dict[int, int]) -> str:
    """Each address of `subst` that the text names (bare, or after fn_, g_unk_ or unk_) replaced, in one pass."""
    if not subst:
        return text
    by_hex = {f"{x:x}": f"{y:x}" for x, y in subst.items()}
    pattern = re.compile(rf"\b((?:{'|'.join(PREFIXES)})?)({'|'.join(by_hex)})\b")
    return pattern.sub(lambda m: m.group(1) + by_hex[m.group(2)], text)


def names_by_address(text: str, addr: int) -> bool:
    """Whether the text's code (not its comments) names addr as fn_, g_unk_ or unk_, or bare in a macro line."""
    pattern = re.compile(rf"\b(?:{'|'.join(PREFIXES)})?{addr:x}\b")
    return any(pattern.search(code_part(line)) for line in text.split("\n"))


def declaration_lines(lines: list[str], x: int, skip: tuple[int, int] | None) -> list[int]:
    """The lines (0-based) at the margin that declare fn_<x>, g_unk_<x> or unk_<x> (one statement ending in `;`),
    outside the lines `skip`."""
    word = re.compile(rf"\b(?:{'|'.join(PREFIXES)}){x:x}\b")
    out = []
    for i, line in enumerate(lines):
        if skip and skip[0] <= i <= skip[1]:
            continue
        c = code_part(line).rstrip()
        if at_margin(line) and word.search(c) and c.endswith(";") and not MACRO_LINE.match(line):
            out.append(i)
    return out


def as_macro_body(lines: list[str]) -> list[str] | None:
    """The lines fit to sit in a macro: each `//` comment made a `/* */` one. None when one cannot (a directive, a
    line already continued, a comment that holds `*/`)."""
    out = []
    for line in lines:
        line = line.rstrip()
        if DIRECTIVE.match(line) or line.endswith("\\"):
            return None
        at = comment_start(line)
        if at < len(line):
            comment = line[at + 2:].strip()
            if "*/" in comment:
                return None
            code = line[:at].rstrip()
            line = (code + " " if code.strip() else line[:at]) + f"/* {comment} */"
        out.append(line)
    return out


def continued(lines: list[str]) -> list[str]:
    """The lines with a backslash one column after the longest, the last line without one."""
    width = max(len(x) for x in lines) + 1
    return [x.ljust(width) + "\\" for x in lines[:-1]] + [lines[-1]]


def defines_global(text: str) -> bool:
    """Whether a source defines a global object at the margin (`g_...` given a value or a size, not extern)."""
    for line in text.split("\n"):
        c = code_part(line)
        if at_margin(line) and not re.match(r"(extern|typedef|using|static_assert|template)\b", c) \
                and re.search(r"\bg_\w+\s*(\[[^\]]*\]\s*)*(=|\{|;)", c) and "(" not in c.split("g_", 1)[0]:
            return True
    return False


# ---- planning ---------------------------------------------------------------------------------------------

@dataclass
class Plan:
    """How one copy lands: `form` macro, wrapper or family, in `file` (its partner's); `own`, the file whose
    definition of it goes (an m, M or W copy's); `subst`, the partner's targets -> the copy's. `why`, when held."""
    copy: int
    size: int
    status: str
    partner: int = 0
    form: str = ""
    file: str = ""
    own: str | None = None
    draft: str | None = None
    subst: dict[int, int] = field(default_factory=dict)
    decls: dict[int, str] = field(default_factory=dict)   # a target's declaration in include/, the file having none
    forms: list[str] = field(default_factory=list)        # the steering forms the partner's text has (fakematch)
    over: list[str] = field(default_factory=list)         # --over-ceiling: the UNCHECKED lines it lands with
    why: str = ""
    detail: list[str] = field(default_factory=list)

    def row(self) -> dict:
        return {"address": f"{self.copy:#x}", "size": self.size, "status": self.status,
                "partner": f"{self.partner:#x}" if self.partner else "", "form": self.form, "file": self.file,
                "own": self.own or "", "draft": self.draft or "", "steering": self.forms, "over_ceiling": self.over,
                "held": self.why, "detail": self.detail}


def read(rel: str, texts: dict[str, str]) -> list[str]:
    if rel not in texts:
        texts[rel] = (ROOT / rel).read_text(encoding="utf-8").replace("\r\n", "\n")
    return texts[rel].split("\n")


def definition_file(addr: int, texts: dict[str, str]) -> str | None:
    """The file of src/ that defines fn_<addr> (a definition at the margin, or a macro family's line), hand-written
    files first; None when none does. defining_file() takes any line that names it without a `;`, which a call
    split over lines is too."""
    out = subprocess.run(["git", "grep", "-l", f"{addr:x}", "--", "src/"], capture_output=True, text=True,
                         cwd=ROOT).stdout.split()
    for rel in sorted(out, key=lambda p: (p.startswith(GENERATED), p)):
        lines = read(rel, texts)
        if macro_line_at(lines, addr) is not None or definition_at(lines, addr) is not None:
            return rel
    return None


def header_declaration(addr: int) -> str | None:
    """A declaration of fn_<addr>, g_unk_<addr> or unk_<addr> in a header under include/: one statement on one line
    at the margin. None when there is none."""
    out = subprocess.run(["git", "grep", "-h", "-E", rf"\b({'|'.join(PREFIXES)}){addr:x}\b", "--", "include/"],
                         capture_output=True, text=True, cwd=ROOT).stdout
    for line in out.splitlines():
        c = code_part(line).rstrip()
        if at_margin(line) and c.endswith(";") and c.count(";") == 1 and not MACRO_LINE.match(line):
            return line.rstrip()
    return None


def steering_forms(rel: str, text: str, addr: int) -> list[str]:
    """The steering forms (tools/progress.py STEERING) tools/fakematch.py finds in the function fn_<addr> of a file."""
    try:
        import fakematch
        from progress import STEERING
        return sorted({h.kind for h in fakematch.scan_text(rel, text) if h.kind in STEERING
                       and str(getattr(h, "function", "") or "").endswith(f"fn_{addr:x}")})
    except Exception:   # a report only: a scan that fails says nothing
        return []


def target_map(ro: list[int], ru: list[int]) -> dict[int, int] | None:
    """The partner's targets -> the copy's, where they differ; None unless each target maps to one target only."""
    if len(ro) != len(ru):
        return None
    pairs = set(zip(ro, ru))
    subst = {x: y for x, y in pairs if x != y}
    if len({x for x, _ in pairs}) != len(pairs):
        return None
    return subst


def plan_copy(c: Copy, orig, texts: dict[str, str], drafts: dict[int, str], family: bool = True) -> Plan:
    """The first of the copy's partners it can land beside, or a held plan saying why there is none."""
    p = Plan(c.address, c.size, c.status, draft=drafts.get(c.address))
    if c.status != "U":
        own = definition_file(c.address, texts)
        if own is None or own.startswith(GENERATED):
            p.why = (f"src/ defines it only in {own}" if own else
                     f"no file of src/ defines it as fn_{c.address:x} (a named function lands by hand)")
            return p
        p.own = own
    reasons = []
    for o, _, same in c.partners:
        if not same:
            reasons.append(f"{o:#x}: struct offsets differ")
            continue
        rel = definition_file(o, texts)
        if rel is None or rel.startswith(GENERATED):
            reasons.append(f"{o:#x}: defined in {rel}" if rel else f"{o:#x}: no file of src/ defines it as fn_{o:x}")
            continue
        subst = target_map(refs(o, orig.function(o)), refs(c.address, orig.function(c.address)))
        if subst is None:
            reasons.append(f"{o:#x}: the targets do not map one to one")
            continue
        lines = read(rel, texts)
        at = macro_line_at(lines, o)
        if at is not None:
            text, form = lines[at], "macro"
        else:
            span = definition_at(lines, o)
            if span is None:
                reasons.append(f"{o:#x}: {rel} does not define it as fn_{o:x}")
                continue
            text = "\n".join(lines[span[0]:span[1] + 1])
            body = [x for x in lines[span[0] + 1:span[1]] if x.strip()]
            form = "wrapper" if span[0] == span[1] or len(body) <= WRAPPER_LINES else "family"
            if form == "family" and not family:
                reasons.append(f"{o:#x}: a body of {len(body)} lines (--no-family)")
                continue
            if form == "family" and as_macro_body(lines[span[0]:span[1] + 1]) is None:
                reasons.append(f"{o:#x}: its body cannot sit in a macro (a directive or a continued line)")
                continue
            if form == "family" and re.search(r"\basm\b|\bgoto\b", "\n".join(map(code_part, lines[span[0]:span[1] + 1]))):
                # its `//` comment would be a `/* */` one in the macro, which fakematch's ratchet does not take
                reasons.append(f"{o:#x}: a barrier or goto in a body that would become a macro")
                continue
        unnamed = [x for x in subst if not names_by_address(text, x)]
        if unnamed:
            reasons.append(f"{o:#x}: names " + ", ".join(f"{x:#x}" for x in unnamed)
                           + " (the copy has its own) other than by address in its definition")
            continue
        skip = definition_at(lines, o) if form != "macro" else None
        decls = {}
        for x in subst:
            if not declaration_lines(lines, x, skip):
                found = header_declaration(x)
                if found:
                    decls[x] = found
        p.partner, p.form, p.file, p.subst, p.decls = o, form, rel, subst, decls
        p.forms = steering_forms(rel, texts[rel], o)
        return p
    p.why = "; ".join(reasons) or "no partner"
    return p


# ---- rendering a file -------------------------------------------------------------------------------------

def macro_name(partner: int) -> str:
    return f"COPIES_OF_FN_{partner:X}"


def render(rel: str, original: str, plans: list[Plan]) -> str:
    """The file's text with these plans' copies landed in it (their file) and taken out of it (their own)."""
    lines = original.split("\n")
    replace: dict[int, tuple[int, list[str]]] = {}
    insert: dict[int, list[tuple[int, list[str]]]] = defaultdict(list)
    drop: set[int] = set()
    for p in plans:   # copies taken out of their own file
        if p.own != rel:
            continue
        at = macro_line_at(lines, p.copy)
        span = (at, at) if at is not None else definition_at(lines, p.copy)
        if span is None:
            continue
        first = comment_above(lines, span[0])
        drop.update(range(first, span[1] + 1))
        if span[1] + 1 < len(lines) and not lines[span[1] + 1].strip() and (first == 0 or not lines[first - 1].strip()):
            drop.add(span[1] + 1)   # the blank line it leaves
    by_partner: dict[int, list[Plan]] = defaultdict(list)
    for p in plans:
        if p.file == rel:
            by_partner[p.partner].append(p)
    declared: set[int] = set()
    for partner, ps in sorted(by_partner.items()):
        ps.sort(key=lambda p: p.copy)
        skip = None
        if ps[0].form == "macro":
            at = macro_line_at(lines, partner)
            name = MACRO_LINE.match(lines[at]).group(1)
            first = last = at
            while first > 0 and (m := MACRO_LINE.match(lines[first - 1])) and m.group(1) == name:
                first -= 1
            while last + 1 < len(lines) and (m := MACRO_LINE.match(lines[last + 1])) and m.group(1) == name:
                last += 1
            # a type the macro names after the address (`UnkTag_##addr`) is declared for each line
            tags = [k for k, x in enumerate(lines)
                    if re.match(rf"(struct|class|union|enum)\s+\w*_{partner:x}\s*;\s*$", code_part(x))]
            for p in ps:
                spot = at   # the family's lines stay in address order where they are in it
                for k in range(first, last + 1):
                    found = WORD_ADDR.findall(MACRO_LINE.match(lines[k]).group(2))
                    if found and int(found[0], 16) < p.copy:
                        spot = max(spot, k)
                insert[spot].append((p.copy, [substitute(lines[at], {partner: p.copy, **p.subst})]))
                for k in tags:
                    tag = lines[k].replace(f"_{partner:x}", f"_{p.copy:x}")
                    if tag not in lines:
                        insert[k].append((p.copy, [tag]))
        else:
            start, end = skip = definition_at(lines, partner)
            definition = lines[start:end + 1]
            if ps[0].form == "wrapper":
                for p in ps:
                    insert[end].append((p.copy, ["", f"// The same code as fn_{partner:x}, at another address.",
                                                 *(substitute(x, {partner: p.copy, **p.subst}) for x in definition)]))
            else:
                name = macro_name(partner)
                targets = sorted({x for p in ps for x in p.subst})
                params = ["addr"] + [f"ref{i + 1}" for i in range(len(targets))]
                body = []
                for x in as_macro_body(definition):
                    x = re.sub(rf"\bfn_{partner:x}\b", "fn_##addr", x)
                    for i, t in enumerate(targets):
                        x = re.sub(rf"\b({'|'.join(PREFIXES)}){t:x}\b", rf"\g<1>##ref{i + 1}", x)
                    body.append("    " + x if x else "")
                copies = ", ".join(f"fn_{p.copy:x}" for p in ps)
                out = [f"// One text for fn_{partner:x} and {'its exact copies' if len(ps) > 1 else 'its exact copy'} "
                       f"{copies}, the same code at other addresses:",
                       *continued([f"#define {name}({', '.join(params)})", *body])]
                for addr, subst in [(partner, {})] + [(p.copy, p.subst) for p in ps]:
                    out.append(f"{name}(" + ", ".join([f"{addr:x}"] + [f"{subst.get(t, t):x}" for t in targets]) + ")")
                replace[start] = (end, out)
        for p in ps:   # the copy's own targets, declared as the partner's are (here, or in a header)
            for x, y in sorted(p.subst.items()):
                if y in declared or names_by_address(original, y):
                    continue
                declared.add(y)
                here = declaration_lines(lines, x, skip)
                for k in here:
                    insert[k].append((p.copy, [substitute(lines[k], {x: y})]))
                if not here and x in p.decls:   # under the includes, a blank line between
                    k = max((i for i, line in enumerate(lines) if DIRECTIVE.match(line) and "include" in line), default=0)
                    if (-1, [""]) not in insert[k]:
                        insert[k].append((-1, [""]))
                    insert[k].append((p.copy, [substitute(p.decls[x], {x: y})]))
    out, i = [], 0
    while i < len(lines):
        if i in replace:
            stop, new = replace[i]
            out += new
            i = stop
        elif i not in drop:
            out.append(lines[i])
        for _, extra in sorted(insert.get(i, []), key=lambda t: t[0]):
            out += extra
        i += 1
    return "\n".join(out)


# ---- judging and landing ----------------------------------------------------------------------------------

@dataclass
class Judged:
    """tools/trymatch.py's verdict on a file: the `passing` functions (MATCH and no failing line under it), each
    function's lines, how many functions it defines (`count`, `unmapped`), `error` when it did not build."""
    passing: set[int] = field(default_factory=set)
    lines: dict[int, list[str]] = field(default_factory=dict)
    count: int = 0
    unmapped: int = 0
    error: str = ""


FUNC_LINE = re.compile(r"^\s*(MATCH|\d+\.\d%)\s+0x([0-9a-f]+)\s")
SUMMARY = re.compile(r"^(\d+)/(\d+) functions match(?: \((\d+) not mapped)?")


def parse_trymatch(out: str, code: int) -> Judged:
    j = Judged()
    current = None
    for line in out.splitlines():
        m = FUNC_LINE.match(line)
        if m:
            current = int(m.group(2), 16)
            j.lines.setdefault(current, []).append(line.strip())
            if m.group(1) == "MATCH":
                j.passing.add(current)
            continue
        if current is not None and line.startswith("  ") and line.strip():
            j.lines[current].append(line.strip())
            if line.split()[0] in FAILING:
                j.passing.discard(current)
            continue
        current = None
        s = SUMMARY.match(line)
        if s:
            j.unmapped = int(s.group(3) or 0)
    j.count = len(j.lines)
    if code == 2:
        errors = [x for x in out.splitlines() if "error" in x]
        j.error = (errors or out.strip().splitlines() or ["no output"])[0].strip()[:300]
        j.passing.clear()
    return j


def trymatch(version: str, rel: str) -> Judged:
    obj = ROOT / OBJ_DIR / re.sub(r"\W+", "_", rel)
    r = subprocess.run([sys.executable, str(ROOT / "tools" / "trymatch.py"), "--version", version, rel,
                        "--obj-dir", str(obj), "--no-alias-probe"],
                       cwd=ROOT, capture_output=True, text=True, encoding="utf-8", errors="replace")
    return parse_trymatch(r.stdout + r.stderr, r.returncode)


DEFINE = re.compile(r"^\s*#\s*define\s+([A-Z_][A-Z0-9_]*)\(([^)]*)\)(.*)$")


def split_args(text: str) -> list[str]:
    """A macro call's arguments: split at the commas outside parentheses, as the preprocessor does."""
    out, depth, cur = [], 0, ""
    for ch in text:
        if ch == "," and depth == 0:
            out.append(cur.strip())
            cur = ""
            continue
        depth += (ch == "(") - (ch == ")")
        cur += ch
    return out + [cur.strip()]


def expand_macros(text: str) -> str:
    """The text with each line at the margin that calls a function-like macro the file defines replaced by the
    macro's lines, its parameters put in and `##` pasted: the definitions a family of macro lines makes, written
    out for tools/decl_check.py, which reads source text and does not expand macros."""
    lines = text.split("\n")
    macros: dict[str, tuple[list[str], list[str]]] = {}
    i = 0
    while i < len(lines):
        m = DEFINE.match(lines[i])
        if m:
            body = [m.group(3)]
            while body[-1].rstrip().endswith("\\") and i + 1 < len(lines):
                body[-1] = body[-1].rstrip()[:-1]
                i += 1
                body.append(lines[i])
            body[-1] = body[-1].rstrip().removesuffix("\\")
            macros[m.group(1)] = ([x.strip() for x in m.group(2).split(",") if x.strip()], body)
        i += 1
    if not macros:
        return text
    out = []
    for line in lines:
        m = MACRO_LINE.match(line)
        if not m or m.group(1) not in macros:
            out.append(line)
            continue
        params, body = macros[m.group(1)]
        args = split_args(m.group(2))
        body = [x for x in body if x.strip()]
        indent = min((len(x) - len(x.lstrip()) for x in body), default=0)
        for x in body:   # at the margin, where a definition is read as one
            for name, value in zip(params, args):
                x = re.sub(rf"\b{re.escape(name)}\b", lambda _m, v=value: v, x)
            out.append(re.sub(r"\s*##\s*", "", x[indent:]).rstrip())
    return "\n".join(out)


def file_problems(files: set[str], tree: dict[str, str]) -> set[str]:
    """tools/decl_check.py's file_problems for these files, read with their macro lines expanded
    (expand_macros) and without line numbers (an edit moves them)."""
    import decl_check
    present = {f for f in files if f in tree}
    if not present:
        return set()
    view = {**tree, **{f: expand_macros(tree[f]) for f in present}}
    return {re.sub(r"^(\S+?):\d+ ", r"\1 ", x) for x in decl_check.file_problems(present, view)}


def hold_new_problems(live: list[Plan], new: set[str]) -> bool:
    """Hold each plan a new declaration problem names (its copy or one of its own targets); a problem that names
    none holds the plans of the file it is in. Whether any was held."""
    held = False
    for x in sorted(new):
        mine = [p for p in live if re.search(r"\b(?:fn_|g_unk_|unk_)?(" + "|".join(
            f"{a:x}" for a in [p.copy, *p.subst.values()]) + r")\b", x)]
        mine = mine or [p for p in live if x.split(" ", 1)[0] in (p.file, p.own)] or live
        for p in mine:
            if not p.why:
                p.why, p.detail = "a declaration problem: " + x, [x]
                held = True
    return held


def land(version: str, plans: list[Plan], write: bool, judge=trymatch, tree: dict[str, str] | None = None,
         jobs: int = 4, over_ceiling: bool = False) -> list[Plan]:
    """Land the plans that pass (the module's docstring says how they are judged) and return them; the others are
    given their `why`. Without write, or when nothing lands, every file is put back as it was. With over_ceiling a
    copy that matches but for trymatch's UNCHECKED lines (unresolved references over its reloc ceiling) lands too,
    with those lines in its `over`: whoever runs it decides on the ceiling (tools/check.py, the owner's rule)."""
    live = [p for p in plans if not p.why]
    files = sorted({p.file for p in live} | {p.own for p in live if p.own})
    raw = {rel: (ROOT / rel).read_bytes() for rel in files}   # put back byte for byte
    originals = {rel: b.decode("utf-8").replace("\r\n", "\n") for rel, b in raw.items()}
    with ThreadPoolExecutor(jobs) as pool:
        before = dict(zip(files, pool.map(lambda rel: judge(version, rel), files)))
    if tree is None:
        import decl_check
        tree = decl_check.tree_files(None)
    old = file_problems(set(files), tree)
    kept = False
    try:
        for _ in range(8):
            if not live:
                break
            texts = {rel: render(rel, originals[rel], live) for rel in files}
            tree2 = {**tree, **texts}
            if hold_new_problems(live, file_problems(set(files), tree2) - old):
                live = [p for p in live if not p.why]
                continue
            changed = [rel for rel in files if texts[rel] != originals[rel]]
            for rel in files:
                (ROOT / rel).write_text(texts[rel], encoding="utf-8", newline="\n")
            with ThreadPoolExecutor(jobs) as pool:
                after = {**before, **dict(zip(changed, pool.map(lambda rel: judge(version, rel), changed)))}
            for rel in changed:
                j, mine = after[rel], [p for p in live if rel in (p.file, p.own)]
                taken = {p.copy for p in live if p.own == rel}
                if j.error:
                    for p in mine:
                        p.why = f"{rel} does not build: {j.error}"
                    continue
                broken = sorted(before[rel].passing - taken - j.passing)
                if broken:
                    for p in mine:
                        p.why = f"{rel}: " + ", ".join(f"{a:#x}" for a in broken) + " no longer matches"
                        p.detail = [x for a in broken for x in j.lines.get(a, [])]
                    continue
                for p in mine:
                    if p.file == rel and p.copy not in j.passing:
                        p.detail = j.lines.get(p.copy, ["no function at its address"])
                        failing = [x for x in p.detail[1:] if x.split()[0] in FAILING]
                        if over_ceiling and p.detail[0].startswith("MATCH") and failing \
                                and all(x.startswith("UNCHECKED") for x in failing):
                            p.over = failing
                            continue
                        p.why = "does not match: " + " / ".join(p.detail[1:3] or p.detail[:1])
            if any(p.why for p in live):
                live = [p for p in live if not p.why]
                continue
            # a file that its copies leave defining nothing goes
            for rel in changed:
                j = after[rel]
                if any(p.own == rel for p in live) and not j.count and not j.unmapped \
                        and not defines_global(texts[rel]):
                    (ROOT / rel).unlink()
            kept = write
            return live
        for p in live:
            p.why = p.why or "no stable result in eight rounds"
        return []
    finally:
        if not kept:
            for rel, b in raw.items():
                (ROOT / rel).write_bytes(b)


def retire_drafts(landed: list[Plan]) -> list[str]:
    """--write: the drafts of landed U copies leave drafts/ with their rows (tools/drafts.py's index)."""
    files = sorted({p.draft for p in landed if p.draft})
    if not files:
        return []
    import drafts
    rows = drafts.read_index()
    for f in files:
        path = ROOT / f
        path.unlink(missing_ok=True)
        if path.parent.is_dir() and not any(path.parent.iterdir()):
            path.parent.rmdir()
    drafts.write_index([r for r in rows if r["file"] not in files])
    return files


def draft_files() -> dict[int, str]:
    """{address: its draft's file} from the drafts' rows (drafts/index/); {} without them."""
    from dread import drafts_index
    return {int(r["address"], 16): r["file"] for r in drafts_index.read(drafts_index.directory(ROOT))}


def cmd_land(a, orig) -> int:
    copies = exact_copies(orig, load_rows())
    if a.addresses:
        want = {int(x.replace("fn_", ""), 16) for x in a.addresses}
        for x in sorted(want - {c.address for c in copies}):
            print(f"not a copy  {x:#x}: no O function has its normalised code (or it is O already)")
        copies = [c for c in copies if c.address in want]
    texts: dict[str, str] = {}
    drafts = draft_files()
    plans = [plan_copy(c, orig, texts, drafts, not a.no_family) for c in copies]
    landed = land(a.version, plans, a.write, jobs=a.jobs, over_ceiling=a.over_ceiling) \
        if any(not p.why for p in plans) else []
    retired = retire_drafts(landed) if a.write else []
    verb = "landed" if a.write else "lands"
    for p in sorted(plans, key=lambda p: p.copy):
        if p.why:
            print(f"held    {p.copy:#x}  {p.size} B  {p.status}  {p.why}")
            continue
        print(f"{verb:7} {p.copy:#x}  {p.size} B  {p.status}  copy of {p.partner:#x}  {p.form}  {p.file}"
              + (f"  (out of {p.own})" if p.own else "") + (f"  (draft {p.draft})" if p.draft else "")
              + (f"  (steering: {', '.join(p.forms)})" if p.forms else ""))
        for line in p.over:
            print(f"        over its ceiling: {line}")
    forms: dict[str, int] = defaultdict(int)
    for p in landed:
        forms[p.form] += 1
    print(f"nearcopy: {len(plans)} exact copies; {len(landed)} {verb} ({sum(p.size for p in landed)} B"
          + "".join(f", {n} {k}" for k, n in sorted(forms.items())) + f"), {len(plans) - len(landed)} held"
          + (f"; {len(retired)} drafts retired" if retired else "")
          + ("" if a.write else "; every file was put back (--write keeps what lands)"))
    if landed and a.write:
        print(f"next: python tools/check.py --version {a.version} --update")
    if a.json:
        Path(a.json).write_text(json.dumps([p.row() for p in sorted(plans, key=lambda p: p.copy)], indent=1) + "\n",
                                encoding="utf-8")
    return 0


# ---- the ranking ------------------------------------------------------------------------------------------

def cmd_rank(a, orig) -> int:
    lo, hi = int(a.lo, 16), int(a.hi, 16)
    rows = load_rows()
    statuses, partner_statuses = set(a.status.split(",")), set(a.partners.split(","))
    K = 4  # chunk length in instructions
    index, code, status = defaultdict(list), {}, {}
    for r in rows:
        if r["status"] in partner_statuses and int(r["size"]) >= a.min:
            ad = int(r["address"], 16)
            if ad not in orig.sizes:
                continue
            code[ad] = n = norm(orig.function(ad))
            status[ad] = r["status"]
            for i in range(0, len(n), K):
                index[(len(n), i, tuple(n[i:i + K]))].append(ad)
    best = []
    for r in rows:
        ad, sz = int(r["address"], 16), int(r["size"])
        if r["status"] not in statuses or not lo <= ad < hi or sz < a.min or (a.max and sz > a.max) \
                or ad not in orig.sizes:
            continue
        u = norm(orig.function(ad))
        hits = defaultdict(int)
        for i in range(0, len(u), K):
            for oa in index.get((len(u), i, tuple(u[i:i + K])), ()):
                if oa != ad:
                    hits[oa] += 1
        if not hits:
            continue
        cands = sorted(hits, key=lambda x: (-hits[x], status[x] != "O", x))[:5]
        # the best score; among equal ones an O partner, then the lowest address
        score, _, src = max((sum(x == y for x, y in zip(u, code[oa])) / len(u), status[oa] == "O", -oa) for oa in cands)
        best.append((score, sz, ad, -src, r["status"]))
    best.sort(key=lambda t: (-t[0], -t[1]))
    full = sum(s == 1 for s, *_ in best)
    near = sum(0.9 <= s < 1 for s, *_ in best)
    print(f"{len(best)} candidates: {full} at 100%, {near} at 90-99%", file=sys.stderr)
    print("score  size  copy  partner  refs-differ  partner-source")
    for score, sz, ad, src, st in best[:a.top]:
        nd = differing(refs(ad, orig.function(ad)), refs(src, orig.function(src)))
        print(f"{score:6.1%} {sz:5} {st}=0x{ad:x}  {status[src]}=0x{src:x}  refs={nd}  {defining_file(src)}")
    return 0


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--version", required=True)
    ap.add_argument("lo", nargs="?")
    ap.add_argument("hi", nargs="?")
    ap.add_argument("--min", type=int, default=4, help="smallest function ranked, in bytes (default 4)")
    ap.add_argument("--max", type=int, default=0, help="largest function ranked, in bytes (default: no limit)")
    ap.add_argument("--top", type=int, default=200)
    ap.add_argument("--status", default=",".join(COPY_STATUSES),
                    help="the statuses ranked against the partners (default U,m,M,W)")
    ap.add_argument("--partners", default="O",
                    help="the statuses a partner may have (default O; an m, M or W partner is a starting point only)")
    ap.add_argument("--refs", nargs=2, metavar=("U", "O"))
    ap.add_argument("--land", nargs="*", metavar="ADDR", dest="addresses",
                    help="write each exact copy's source from its partner's (every one, or these addresses)")
    ap.add_argument("--write", action="store_true", help="with --land: keep what lands (default: put every file back)")
    ap.add_argument("--no-family", action="store_true",
                    help="with --land: leave the copies whose partner's body is longer than a wrapper's")
    ap.add_argument("--over-ceiling", action="store_true",
                    help="with --land: land a copy whose only failing lines are UNCHECKED (over its reloc ceiling), "
                         "printing them; the ceiling is check.py's and the owner's rule's to decide")
    ap.add_argument("--json", help="with --land: write each copy's plan and verdict here")
    ap.add_argument("--jobs", type=int, default=4, help="with --land: trymatch runs at once (default 4)")
    a = ap.parse_args()
    orig = asmdiff.Original(a.version)
    if a.refs:
        u, o = (int(x, 16) for x in a.refs)
        ru, ro = refs(u, orig.function(u)), refs(o, orig.function(o))
        for i, (x, y) in enumerate(zip(ru, ro)):
            print(f"{i:3} U 0x{x:x}  O 0x{y:x}" + ("" if x == y else "   <- differs"))
        if len(ru) != len(ro): print(f"ref counts differ: {len(ru)} vs {len(ro)}")
        return 0
    if a.addresses is not None:
        return cmd_land(a, orig)
    if not (a.lo and a.hi):
        ap.error("give LO HI, --refs U O or --land")
    return cmd_rank(a, orig)


if __name__ == "__main__":
    sys.exit(main())
