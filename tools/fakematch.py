#!/usr/bin/env python3
"""Fake-match patterns in the hand-written sources: byte-identical code that a programmer would not
have written, which usually points at a missing helper, a wrong type or two variables merged into one.

A match proves the bytes; readability is the goal (CLAUDE.md). This lists the source forms that most
often match only by accident of codegen, so a reviewer can look at them. It reports; it changes
nothing. Scanned: src/ without the generated directories (tools/progress.py GENERATED_DIRS).

Kinds:
  offset-cast       a cast to a byte pointer or integer plus a constant, `*(u32*)((char*)p + 0x10)` or
                    `reinterpret_cast<char*>(p) + 8`: a struct field written as arithmetic. Not counted
                    on a global (`g_...`): `(char*)g_unk_<vtable> + 0x10` is how the tree writes an
                    unmodelled vtable's address point
  volatile          `volatile` on a variable or pointer (not `asm volatile`): usually steers codegen
                    rather than marks hardware or shared memory
  empty-block       `if (...) {}`, `else {}`, `switch (...) {}`, `do {} while`: usually a macro or a
                    helper's shape (empty loops are left out: a spin or hang loop the original has)
  barrier           an empty asm barrier; allowed by CLAUDE.md with a comment directly above
  barrier-no-comment  an empty asm barrier with no comment above it or at the end of its line (breaks
                    the CLAUDE.md rule)
  untyped-store     `__builtin_memcpy`/`__builtin_memset`: legitimate for bit casts and block copies,
                    but used for a single field store it often hides a field's wrong type
  inlining          an attribute that decides inlining, `__attribute__((always_inline))`, `noinline` or
                    `flatten` (or `[[gnu::...]]`): it steers the compiler's choice rather than saying what the
                    code does. A hit on a line just above a definition belongs to that definition. Also a
                    call of such a definition in a header (under include/) chosen by a tag: an empty struct
                    that is a parameter type of the definition (base::global::StrIdInline, which picks the
                    string-id constructors base/global/StrIdInline.h defines always inline). Building the tag,
                    `StrIdInline()` or `StrIdInline{}`, is a hit in the function it is in; in a type the file
                    defines (a constructor in its struct), a hit in each function of the file that builds an
                    object of that type
  union             a union that wraps a member or aliases one storage to change the loads: a union (named or
                    not) with one data member, `union { s32 ref_count; };` (Clang gives a union access no
                    type-based alias information, so it forces reloads; with a class member it also leaves the
                    member's lifetime to the code), or one whose members are all scalars of one width and none a
                    pointer to another's type, `union { void* object; u64 raw; };`, `union { A* a; B* b; };`
                    (a cast says that). Not counted: a value or a pointer to it (`u64 key; const u64* key_ref;`),
                    a float beside an integer (a bit cast), arrays and aggregates (storage of one of several
                    kinds). In a function, a hit in that function; in a type of the file, a hit in each function
                    of the file that reaches the union: by a member's name after `.` or `->` (by the union's own
                    name when it has one, or its variable's), or by the bare name in a function of that type

Each hit is attributed to the function definition it sits in. Hits in a function named fn_<addr>
are also totalled in bytes, so the report gives "matched bytes in functions with a fake-match form".

Usage:
  python tools/fakematch.py                     # counts per kind; exit 0
  python tools/fakematch.py --list [--kind K]   # every hit: file:line, kind, function
  python tools/fakematch.py --base origin/main  # only files changed since <ref> (a branch's or a PR's)
  python tools/fakematch.py --strict            # exit 1 on any barrier-no-comment
  python tools/fakematch.py --unset [PATH...]   # every read of a variable that is not set, by the project
                                                # compiler's own warnings: a text with no behaviour of its own,
                                                # whose byte match proves nothing. Needs the compiler; a minute
  python tools/fakematch.py --unset --strict --base origin/main
                                                # exit 1 on such a read in a changed file (CI, compile job),
                                                # unless its declaration says the original leaves it unset
                                                # (UNSET_MARK in a comment on or directly above it)
  python tools/fakematch.py --unneeded-barriers [--write] [--list] [PATH...]
                                                # compile each file without each barrier: one that changes no
                                                # function's code is not needed (--write removes it; --list also
                                                # shows what each needed one prevents). Needs the dump; a minute
  python tools/fakematch.py PATH...             # only these files or directories
"""

from __future__ import annotations

import argparse
import csv
import re
import subprocess
import sys
from collections import Counter, defaultdict
from dataclasses import dataclass
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
from progress import GENERATED_DIRS  # noqa: E402

KINDS = ("offset-cast", "volatile", "empty-block", "barrier", "barrier-no-comment", "untyped-store", "inlining",
         "union")
_BYTE_T = r"(?:const\s+)?(?:char|u8|s8|unsigned\s+char|signed\s+char|uintptr_t|uptr|intptr_t|size_t|u64|s64)"
PATTERNS = {
    "offset-cast": re.compile(
        r"\(\s*" + _BYTE_T + r"\s*\*?\s*\)\s*\(?\s*[A-Za-z_][\w.>\-\[\]]*\s*\)?\s*\+\s*(?:0x[0-9a-fA-F]+|\d+)\b"
        r"|reinterpret_cast\s*<\s*" + _BYTE_T + r"\s*\*?\s*>\s*\([^()]*\)\s*\+\s*(?:0x[0-9a-fA-F]+|\d+)\b"),
    "volatile": re.compile(r"(?<!asm )(?<!__asm__ )(?<!asm)\bvolatile\b(?!\s*\()"),
    "empty-block": re.compile(r"\b(?:if|switch)\s*\((?:[^(){}]|\([^(){}]*\))*\)\s*\{\s*\}"
                              r"|\belse\s*\{\s*\}|\bdo\s*\{\s*\}\s*while"),
    "barrier": re.compile(r"\b(?:asm|__asm__)\s*(?:volatile\s*|__volatile__\s*)?\(\s*\"\""),
    "untyped-store": re.compile(r"\b__builtin_mem(?:cpy|set)\s*\("),
    "inlining": re.compile(r"\b__attribute__\s*\(\(\s*(?:__)?(?:always_inline|noinline|flatten)(?:__)?\s*\)\)"
                           r"|\[\[\s*gnu\s*::\s*(?:always_inline|noinline|flatten)\s*\]\]"),
}
FUNC_RE = re.compile(r"^(?!(?:struct|class|union|enum|namespace|typedef|using|template|extern\s+\"C\"\s*\{|static_assert"
                     r"|#|//|/\*|\}|return)\b)[^;{}]*?([~\w:]+)\s*\([^;]*$")
_GLOBAL_BASE = re.compile(r"[(>]\s*\(?\s*g_\w*")
_ATTR = re.compile(r"__attribute__\s*\(\((?:[^()]|\([^()]*\))*\)\)\s*")
TYPE_RE = re.compile(r"^(?:template\s*<[^>]*>\s*)?(?:struct|class|union)\s+(?:__attribute__\S*\s+)?(\w+)[^;]*$")
ADDR_RE = re.compile(r"fn_([0-9a-f]{10})\b")
_EMPTY_TYPE = re.compile(r"\b(?:struct|class)\s+(\w+)\s*\{\s*\}\s*;")
_IDENT = re.compile(r"[A-Za-z_]\w*")


@dataclass
class Hit:
    path: str
    line: int
    kind: str
    function: str | None


def strip_comments(text: str) -> str:
    """Comments and string contents blanked to spaces (line breaks kept), except the empty string
    `""` that an asm barrier needs."""
    out, i, n = [], 0, len(text)
    while i < n:
        c = text[i]
        if text.startswith("//", i):
            j = text.find("\n", i)
            j = n if j < 0 else j
            out.append(" " * (j - i))
            i = j
        elif text.startswith("/*", i):
            j = text.find("*/", i + 2)
            j = n if j < 0 else j + 2
            out.append(re.sub(r"[^\n]", " ", text[i:j]))
            i = j
        elif c == '"' or c == "'":
            j = i + 1
            while j < n and text[j] != c and text[j] != "\n":
                j += 2 if text[j] == "\\" else 1
            j = min(j + 1, n)
            out.append(c + " " * max(0, j - i - 2) + (c if j - i >= 2 else ""))
            i = j
        else:
            out.append(c)
            i += 1
    return "".join(out)


def function_starts(code: str) -> list[tuple[int, str]]:
    """(line number, name) of each line at column 0 that starts a function definition, or a struct
    whose members are defined inside it (named `Struct::(member)`)."""
    starts = []
    lines = code.split("\n")
    for k, line in enumerate(lines, 1):
        if not line or line[0].isspace():
            continue
        t = TYPE_RE.match(line)
        if t and "{" in "\n".join(lines[k - 1:k + 2]).split(";")[0]:
            starts.append((k, f"{t.group(1)}::(member)"))  # a member defined inside its struct
            continue
        m = FUNC_RE.match(_ATTR.sub("", line).split("{")[0])   # a one-line definition too
        if not m:
            continue
        rest = "\n".join(lines[k - 1:k + 3])  # a definition reaches `{` before any `;`
        brace, semi = rest.find("{"), rest.find(";")
        if brace >= 0 and (semi < 0 or brace < semi):
            starts.append((k, m.group(1)))
    return starts


def inline_tags(texts) -> set[str]:
    """The tags of `texts` (headers): the empty structs that are a parameter type of a definition with an
    inlining attribute (module docstring, `inlining`)."""
    empty, params = set(), set()
    for text in texts:
        code = strip_comments(text)
        empty.update(_EMPTY_TYPE.findall(code))
        for m in PATTERNS["inlining"].finditer(code):
            head = code[m.end():]
            brace, semi = head.find("{"), head.find(";")
            paren = head.find("(", 0, brace)
            if brace >= 0 and paren >= 0 and not 0 <= semi < brace:   # a definition: its parameters, to its body
                params.update(_IDENT.findall(head[paren:brace]))
    return empty & params


_HEADER_TAGS: set[str] | None = None


def header_tags() -> set[str]:
    """inline_tags of the headers under include/, read once."""
    global _HEADER_TAGS
    if _HEADER_TAGS is None:
        _HEADER_TAGS = inline_tags(p.read_text(encoding="utf-8", errors="replace")
                                   for p in sorted((ROOT / "include").rglob("*.h")))
    return _HEADER_TAGS


# Unions (module docstring, `union`).
_TYPE_BLOCK = re.compile(r"^(?:template\s*<[^{}]*>\s*)?(?:typedef\s+)?(struct|class|union)\b\s*(?:" + _ATTR.pattern
                         + r")?((?:\w+\s*::\s*)*\w+)?")
_OTHER_BLOCK = re.compile(r"^(?:namespace|enum|extern)\b")
_BODY_END = re.compile(r"(?:\)|\bconst|\boverride|\bfinal|\bnoexcept|\bvolatile|&)\s*$")
_ACCESS = re.compile(r"^\s*(?:(?:public|private|protected)\s*:(?!:)\s*)+")
_WIDTHS = {"bool": 1, "char": 1, "u8": 1, "s8": 1, "int8_t": 1, "uint8_t": 1, "short": 2, "u16": 2, "s16": 2,
           "int16_t": 2, "uint16_t": 2, "int": 4, "u32": 4, "s32": 4, "int32_t": 4, "uint32_t": 4, "long": 8,
           "u64": 8, "s64": 8, "int64_t": 8, "uint64_t": 8, "uintptr_t": 8, "intptr_t": 8, "uptr": 8, "size_t": 8}


@dataclass
class Block:
    start: int        # the offset of its `{`
    end: int          # just past its `}`
    kind: str         # "function" (a body), "type" (struct, class, union), "other" (namespace, initializer...)
    name: str         # the function's or type's name as written ("" when none)
    head: int         # the offset its head starts at (after the `;`, `{` or `}` before it)
    parent: int       # the index of the block it is in, -1 at file scope


def blocks(code: str) -> list[Block]:
    """Every `{...}` block of `code` (comments stripped), in order of their `{`, with what each is: a function's
    body (its head ends with `)`, `const` and the like), a type, or other. A brace in a constructor's initializers
    (`: id{}`) is other, and the body after it keeps the constructor's head."""
    out: list[Block] = []
    stack: list[int] = []
    head = 0
    for i, c in enumerate(code):
        if c == ";":
            head = i + 1
        elif c == "{":
            h = _ACCESS.sub("", re.sub(r"(?m)^[ \t]*#.*$", "", code[head:i])).strip()   # not a directive
            t = _TYPE_BLOCK.match(h)
            if t and "(" not in h.split("{")[0].split(":")[0]:
                kind, name = "type", (t.group(2) or "")
            elif _OTHER_BLOCK.match(h) or "(" not in h:
                kind, name = "other", ""
            elif _BODY_END.search(h) or re.search(r"->\s*[\w:<>*&\s]+$", h):
                kind, m = "function", re.search(r"(~?[A-Za-z_][\w:~]*)\s*\(", _ATTR.sub("", h))
                name = m.group(1) if m else ""
            else:
                kind, name = "other", ""   # an initializer brace (`: id{}`, `x(1, {2})`)
            out.append(Block(i, len(code), kind, name, head, stack[-1] if stack else -1))
            stack.append(len(out) - 1)
            head = i + 1
        elif c == "}" and stack:
            b = out[stack.pop()]
            b.end = i + 1
            if b.kind == "other" and "(" in code[b.head:b.start] and not _OTHER_BLOCK.match(
                    code[b.head:b.start].strip()):
                head = b.head   # an initializer brace leaves its constructor's head as it was
            else:
                head = i + 1
    return out


def _declarators(stmt: str) -> list[tuple[str, str, bool]]:
    """(type, name, is an array) of each data member a member statement declares; [] for a function, a
    static, a type alias and the like. An aggregate's type is `{}`."""
    stmt = _ACCESS.sub("", stmt).strip()
    if not stmt or re.match(r"(?:static|using|typedef|friend|static_assert|template|enum|operator)\b", stmt):
        return []
    agg = re.match(r"(?:struct|class|union)\b[^{]*\{", stmt)
    if agg:   # a nested aggregate: its declarators after the block, or itself when it has none
        depth, j = 0, agg.end() - 1
        for j in range(agg.end() - 1, len(stmt)):
            depth += {"{": 1, "}": -1}.get(stmt[j], 0)
            if depth == 0:
                break
        names = _IDENT.findall(stmt[j + 1:])
        return [("{}", n, False) for n in names] or [("{}", "", False)]
    fp = re.search(r"\(\s*\*\s*([A-Za-z_]\w*)\s*\)\s*\(", stmt)
    if fp:
        return [("(*)", fp.group(1), False)]
    if "(" in stmt:
        return []   # a member function
    stmt = re.sub(r"\s*(?:=.*|\{.*\})$", "", stmt, flags=re.S)
    parts, depth, cur = [], 0, ""
    for ch in stmt:
        depth += {"<": 1, ">": -1}.get(ch, 0)
        if ch == "," and depth == 0:
            parts.append(cur)
            cur = ""
        else:
            cur += ch
    parts.append(cur)
    first = re.match(r"(.*?)([A-Za-z_]\w*)\s*((?:\[[^\]]*\]\s*)*)(?::\s*\w+\s*)?$", parts[0].strip(), re.S)
    if not first or not first.group(1).strip():
        return []
    base = re.sub(r"[\s*&]+$", "", first.group(1)).strip()
    out = [(first.group(1).strip(), first.group(2), bool(first.group(3)))]
    for p in parts[1:]:
        m = re.match(r"([\s*&]*)([A-Za-z_]\w*)\s*((?:\[[^\]]*\]\s*)*)", p.strip())
        if m:
            out.append((base + m.group(1).strip(), m.group(2), bool(m.group(3))))
    return out


def union_members(body: str) -> list[tuple[str, str, bool]]:
    """(type, name, is an array) of each data member of a union's body (its text between the braces)."""
    found, start, i = [], 0, 0
    inner = [b for b in blocks(body) if b.parent == -1]
    k = 0
    while i < len(body):
        if k < len(inner) and i == inner[k].start:
            b, k = inner[k], k + 1
            i = b.end
            if b.kind == "function":   # a member function's body ends its statement
                start = i
            continue
        if body[i] == ";":
            found += _declarators(body[start:i])
            start = i + 1
        i += 1
    return found


def _width(type_: str, array: bool) -> int | None:
    """A scalar member's size in bytes; None for an array, an aggregate or a type it does not know."""
    t = re.sub(r"\b(?:const|volatile|struct|class)\b", " ", type_).strip()
    if array or t == "{}":
        return None
    if t.endswith("*") or t == "(*)":
        return 8
    words = t.split()
    if words == ["unsigned"] or words == ["signed"]:
        return 4
    words = [w for w in words if w not in ("signed", "unsigned")]
    if words == ["long", "long"] or words == ["long", "int"]:
        return 8
    return _WIDTHS.get(words[-1].split("::")[-1]) if len(words) == 1 else None


def _plain(type_: str) -> str:
    return re.sub(r"\s+", "", re.sub(r"\b(?:const|volatile|struct|class)\b", "", type_))


def union_steers(members: list[tuple[str, str, bool]]) -> bool:
    """Whether a union with these data members is there to wrap a member or alias one storage (module
    docstring, `union`)."""
    if len(members) == 1:
        return True
    widths = {_width(t, a) for t, _, a in members}
    if len(members) < 2 or None in widths or len(widths) != 1:
        return False
    plain = [_plain(t) for t, _, _ in members]
    if any(p.endswith("*") and p[:-1] in plain for p in plain):
        return False   # a value or a pointer to it
    return True


def steering_unions(code: str) -> list[tuple[int, list[str], list[str], list[str]]]:
    """(offset, the names a function reaches it by after `.` or `->`, its type's names (reached by alone,
    anywhere), the names a function of the type it is in reaches it by alone) of each union of `code` (comments
    stripped) that wraps a member or aliases one storage."""
    out = []
    for m in re.finditer(r"\bunion\b\s*(?:" + _ATTR.pattern + r")?([A-Za-z_]\w*)?\s*\{", code):
        depth, j = 0, m.end() - 1
        for j in range(m.end() - 1, len(code)):
            depth += {"{": 1, "}": -1}.get(code[j], 0)
            if depth == 0:
                break
        members = union_members(code[m.end():j])
        if not union_steers(members):
            continue
        tail = re.match(r"\s*([^;{}()]*)", code[j + 1:]).group(1)
        names = [n for n in _IDENT.findall(re.sub(r"\[[^\]]*\]|=.*", "", tail)) if n not in ("const", "volatile")]
        typedef = re.search(r"\btypedef\s*$", code[max(0, m.start() - 40):m.start()])
        own = [m.group(1)] if m.group(1) else []
        if typedef:
            own += names
            names = []
        reach = names or ([] if own else [n for _, n, _ in members if n])
        out.append((m.start(), reach, own, reach))
    return out


def scan_text(path: str, text: str, tags: set[str] | None = None) -> list[Hit]:
    """The hits in `text` (the file `path`). `tags`: the tags that choose a header's inlining definition
    (header_tags() when None)."""
    tags = header_tags() if tags is None else tags
    text = text.replace("\r\n", "\n")
    code = strip_comments(text)
    raw = text.split("\n")
    starts = function_starts(code)
    line_of = [0]
    for k, ch in enumerate(code):
        if ch == "\n":
            line_of.append(k + 1)

    def lineno(pos: int) -> int:
        lo, hi = 0, len(line_of) - 1
        while lo < hi:
            mid = (lo + hi + 1) // 2
            if line_of[mid] <= pos:
                lo = mid
            else:
                hi = mid - 1
        return lo + 1

    def owner(line: int) -> str | None:
        name = None
        for k, n in starts:
            if k > line:
                break
            name = n
        return name

    hits = []
    for kind, rx in PATTERNS.items():
        for m in rx.finditer(code):
            ln = lineno(m.start())
            if kind == "offset-cast" and _GLOBAL_BASE.search(m.group(0)):
                continue
            if kind == "inlining":   # on its own line just above a definition: that definition's
                after = next((n for k, n in starts if ln <= k <= ln + 2), None)
                if after is not None:
                    hits.append(Hit(path, ln, kind, after))
                    continue
            if kind == "barrier":
                above = next((raw[k].strip() for k in range(ln - 2, -1, -1) if raw[k].strip()), "")
                if not above.startswith("//") and "//" not in raw[ln - 1]:
                    hits.append(Hit(path, ln, "barrier-no-comment", owner(ln)))
            hits.append(Hit(path, ln, kind, owner(ln)))
    if tags:   # a call of a header's inlining definition, by its tag
        carriers = set()
        for m in re.finditer(r"\b(?:" + "|".join(map(re.escape, sorted(tags))) + r")\b\s*(?:\(\s*\)|\{\s*\})", code):
            ln = lineno(m.start())
            hits.append(Hit(path, ln, "inlining", owner(ln)))
            if (owner(ln) or "").endswith("::(member)"):
                carriers.add(owner(ln)[:-len("::(member)")])
        if carriers:   # built in a type of this file: the functions that build an object of it
            types = r"\b(?:" + "|".join(map(re.escape, sorted(carriers))) + r")\b"
            built = re.compile(r"\bnew\b[^;]*?" + types + "|" + types + r"(?:\s*[({]|\s+[A-Za-z_]\w*\s*[;({=\[])")
            lines = code.split("\n")
            for k, (start, name) in enumerate(starts):
                if name.endswith("::(member)"):
                    continue
                end = starts[k + 1][0] - 1 if k + 1 < len(starts) else len(lines)
                body = "\n".join(lines[start - 1:end])
                m = built.search(body)
                if m:
                    hits.append(Hit(path, start + body[:m.start()].count("\n"), "inlining", name))
    hits += union_hits(path, code, lineno, owner)
    return sorted(hits, key=lambda h: (h.line, h.kind))


def union_hits(path: str, code: str, lineno, owner) -> list[Hit]:
    """The `union` hits of a file (module docstring): each steering union where it is, and in each function of
    the file that reaches it when it is in a type."""
    unions = steering_unions(code)
    if not unions:
        return []
    found = blocks(code)

    def chain(k: int):   # the blocks from `k` outwards
        while k >= 0:
            yield found[k]
            k = found[k].parent

    def inner(pos: int) -> int:
        k = -1
        for i, b in enumerate(found):
            if b.start > pos:
                break
            if pos < b.end:
                k = i
        return k

    funcs = [(i, b) for i, b in enumerate(found)
             if b.kind == "function" and not any(a.kind == "function" for a in list(chain(b.parent)))]
    hits = []
    for pos, dotted, own, bare in unions:
        ln = lineno(pos)
        outer = list(chain(inner(pos)))
        fn = next((b for b in reversed(outer) if b.kind == "function"), None)   # the outermost: not an `if`'s block
        if fn is not None:
            hits.append(Hit(path, ln, "union", fn.name or owner(ln)))
            continue
        home = next((b.name for b in outer if b.kind == "type" and b.name), "")
        hits.append(Hit(path, ln, "union", f"{home.split('::')[-1]}::(member)" if home else owner(ln)))
        rx = []
        if dotted:
            rx.append(r"(?:\.|->)\s*(?:" + "|".join(map(re.escape, dotted)) + r")\b")
        if own:
            rx.append(r"\b(?:" + "|".join(map(re.escape, own)) + r")\b")
        tail = home.split("::")[-1]
        # A member's name reaches it only in a function that names its type, or a type of the file that holds
        # one, derives from it or is an alias of it (a name such as `id` is no proof alone).
        carriers = {tail} if tail else set()
        while tail:
            more = {b.name.split("::")[-1] for b in found if b.kind == "type" and b.name
                    and re.search(r"\b(?:" + "|".join(map(re.escape, carriers)) + r")\b", code[b.head:b.end])}
            more |= set(re.findall(r"\busing\s+(\w+)\s*=[^;]*\b(?:" + "|".join(map(re.escape, carriers)) + r")\b", code))
            if more <= carriers:
                break
            carriers |= more
        named = re.compile(r"\b(?:" + "|".join(map(re.escape, sorted(carriers))) + r")\b") if carriers else None
        for i, b in funcs:
            if b.start <= pos < b.end:
                continue
            text = code[b.head:b.end]
            if dotted and not own and named is not None and not named.search(text) and not any(
                    a.kind == "type" and a.name.split("::")[-1] in carriers for a in chain(b.parent)):
                continue
            pats = list(rx)
            if bare and tail and (any(a.kind == "type" and a.name.split("::")[-1] == tail for a in chain(b.parent))
                                  or re.search(r"\b" + re.escape(tail) + r"\s*::\s*~?\w+\s*$", b.name)):
                pats.append(r"(?<![\w.>])(?:" + "|".join(map(re.escape, bare)) + r")\b")
            m = re.search("|".join(pats), text) if pats else None
            if m:
                hits.append(Hit(path, lineno(b.head + m.start()), "union", b.name or owner(lineno(b.start))))
    return hits


def hand_written(paths: list[Path]) -> list[Path]:
    out = []
    for p in paths:
        files = [p] if p.is_file() else sorted(p.rglob("*"))
        for f in files:
            if f.suffix not in (".cpp", ".h", ".hpp", ".c", ".inc"):
                continue
            rel = f.resolve().relative_to(ROOT)
            if rel.parts[0] == "src" and len(rel.parts) > 1 and rel.parts[1] in GENERATED_DIRS:
                continue
            out.append(f)
    return out


def changed_files(base: str) -> list[Path]:
    r = subprocess.run(["git", "diff", "--name-only", "--diff-filter=AM", f"{base}...HEAD"], cwd=ROOT,
                       capture_output=True, text=True, check=True)
    return [ROOT / p for p in r.stdout.split() if p.startswith("src/") and (ROOT / p).is_file()]


def sizes() -> dict[int, tuple[int, str]]:
    out = {}
    for f in sorted((ROOT / "data" / "functions").glob("*.csv")):
        with f.open(encoding="utf-8", newline="") as fh:
            for row in csv.DictReader(fh):
                out[int(row["address"], 16)] = (int(row["size"]), row["status"])
    return out


ALONE = re.compile(r'^\s*(?:asm|__asm__)\s*(?:volatile\s*|__volatile__\s*)?\(\s*""[^;]*\)\s*;\s*(//.*)?$')


def without_barrier(lines: list[str], line: int, commented: bool) -> list[str] | None:
    """The file's lines without the barrier on 1-based `line`, and without its comment when that is a block
    of `//` lines directly above it (a comment at the end of the barrier's own line goes with the line).
    None when the barrier does not stand alone on its line (inside a macro or beside other code)."""
    if not 0 < line <= len(lines) or not ALONE.match(lines[line - 1]):
        return None
    lo = line - 1
    if commented and "//" not in lines[line - 1]:
        while lo > 0 and lines[lo - 1].lstrip().startswith("//"):
            lo -= 1
    return lines[:lo] + lines[line:]


def unneeded_barriers(files: list[Path], version: str, write: bool, jobs: int = 8) -> list[dict]:
    """Try every barrier of these sources: take it out, compile, and compare each function of the file (its
    bytes and what its relocations name) with what it was. [{file, line, result, without}], result being
    `not needed` (nothing changed), `needed` (`without` says what the first changed function becomes) or
    `not tried` (not alone on its line; a header, whose includers would all have to be compared). With write,
    the barriers that are not needed stay out. Needs the dump."""
    from concurrent.futures import ThreadPoolExecutor
    import drafts
    drafts.init(version)
    rows: list[dict] = []
    todo = []
    for f in files:
        rel = f.relative_to(ROOT).as_posix()
        hits = scan_text(rel, f.read_text(encoding="utf-8", errors="replace"))
        bare = {h.line for h in hits if h.kind == "barrier-no-comment"}
        mine = sorted({h.line for h in hits if h.kind == "barrier"}, reverse=True)
        if mine and f.suffix != ".cpp":
            rows += [{"file": rel, "line": n, "result": "not tried", "without": "in a header"} for n in mine]
        elif mine:
            todo.append((f, rel, mine, bare))

    def one(item):
        f, rel, mine, bare = item
        raw = f.read_bytes()
        newline = "\r\n" if b"\r\n" in raw else "\n"
        lines = raw.decode("utf-8").replace("\r\n", "\n").split("\n")
        before = drafts.compiled(drafts.functions(f))
        if isinstance(before, str):
            return [{"file": rel, "line": n, "result": "not tried", "without": "the file does not build"} for n in mine]
        out = []
        for n in mine:  # bottom up: the lines above keep their numbers
            trial = without_barrier(lines, n, n not in bare)
            if trial is None:
                out.append({"file": rel, "line": n, "result": "not tried", "without": "not alone on its line"})
                continue
            f.write_bytes(newline.join(trial).encode("utf-8"))
            found = drafts.functions(f)
            after = drafts.compiled(found)
            if after == before:
                out.append({"file": rel, "line": n, "result": "not needed", "without": ""})
                lines = trial
            elif isinstance(found, str):
                out.append({"file": rel, "line": n, "result": "needed", "without": "does not build"})
            else:
                changed = next(x for x, a, b in zip(found, after, before) if a != b)
                out.append({"file": rel, "line": n, "result": "needed",
                            "without": f"{changed['name']}: {changed['difference']}, {changed['differing']} differing"})
        f.write_bytes(newline.join(lines).encode("utf-8") if write else raw)
        return out
    with ThreadPoolExecutor(jobs) as pool:
        for found in pool.map(one, todo):
            rows += found
    return sorted(rows, key=lambda r: (r["file"], r["line"]))


UNSET_FLAGS = ["-fsyntax-only", "-Wuninitialized", "-Wsometimes-uninitialized"]
UNSET_LINE = re.compile(r":(\d+):\d+: warning: (variable '.*' is (?:used )?uninitialized.*?) \[-W")
UNSET_DECL = re.compile(r":(\d+):\d+: note: initialize the variable '(.*)' to silence this warning")
# The words that mark a read the original program itself makes (CLAUDE.md, "No unset values": a variable the
# original leaves unset on a path stays, with a comment at its declaration saying so). --strict accepts a
# read whose declaration has them in a comment on its line or in the comment and declaration lines directly
# above it, so one comment can cover several declarations in a row.
UNSET_MARK = "unset in the original"
_DECL_ONLY = re.compile(r"^\s*[\w:<>,*&\s]+?[\s*&]\w+(\s*\[[^\]]*\])?\s*(,\s*\w+\s*)*;\s*(//.*)?$")


def unset_warnings(stderr: str) -> list[tuple[int, str]]:
    """(line, message) for each read of a variable that is not set, from the compiler's diagnostics."""
    return [(n, text) for n, text, _ in unset_diagnostics(stderr)]


def unset_diagnostics(stderr: str) -> list[tuple[int, str, int | None]]:
    """(line, message, declaration line) for each read of a variable that is not set: the declaration line is
    the one of the compiler's note "initialize the variable ... to silence this warning", which comes once per
    variable, after its last warning; None when there is none."""
    out: list[tuple[int, str, int | None]] = []
    for line in stderr.splitlines():
        if m := UNSET_LINE.search(line):
            out.append((int(m.group(1)), m.group(2), None))
        elif m := UNSET_DECL.search(line):
            name = f"variable '{m.group(2)}' "
            out = [(n, text, int(m.group(1)) if decl is None and text.startswith(name) else decl)
                   for n, text, decl in out]
    return out


def unset_in_original(lines: list[str], decl: int | None) -> bool:
    """Whether the declaration at 1-based line `decl` says the original leaves the variable unset: UNSET_MARK
    in a comment on that line, or in the run of comment and declaration-only lines directly above it."""
    if decl is None or not 1 <= decl <= len(lines):
        return False
    text = lines[decl - 1]
    if "//" in text and UNSET_MARK in text[text.index("//"):].lower():
        return True
    i = decl - 2
    while i >= 0:
        above = lines[i].strip()
        if above.startswith("//"):
            if UNSET_MARK in above.lower():
                return True
        elif not _DECL_ONLY.match(lines[i]):
            return False
        i -= 1
    return False


def unset_reads(files: list[Path], jobs: int = 8) -> list[tuple[str, int, str, bool]]:
    """Every read of a variable before it is set that the project compiler sees in these sources (syntax only,
    its -Wuninitialized and -Wsometimes-uninitialized): [(file, line, message, unset in the original)]. Such a
    text has no behaviour of its own, so a byte match of it proves nothing about what the source says: a local
    left unset and passed to a callee to reproduce an argument register the original does not load, a result
    left unset on one path, or a use moved above its assignment. The last field says the declaration is marked
    as one the original program itself leaves unset (unset_in_original). Needs the project compiler; no dump."""
    from concurrent.futures import ThreadPoolExecutor
    import buildcfg

    def one(f: Path):
        cmd = buildcfg.cxx_command(f, ROOT / "build" / "fakematch_unset.o")
        if "-o" in cmd:
            i = cmd.index("-o")
            del cmd[i:i + 2]
        cmd = [c for c in cmd if c != "-c"] + UNSET_FLAGS
        r = subprocess.run(cmd, capture_output=True, text=True)
        found = unset_diagnostics(r.stderr)
        lines = f.read_text(encoding="utf-8", errors="replace").splitlines() if found else []
        return [(f.relative_to(ROOT).as_posix(), n, text, unset_in_original(lines, decl))
                for n, text, decl in found]
    out: list[tuple[str, int, str, bool]] = []
    with ThreadPoolExecutor(jobs) as pool:
        for found in pool.map(one, [f for f in files if f.suffix == ".cpp"]):
            out += found
    return sorted(out)


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--unset", action="store_true",
                    help="list every read of a variable that is not set (the project compiler's own warnings)")
    ap.add_argument("--unneeded-barriers", action="store_true",
                    help="compile each file without each of its barriers and list the ones that change nothing")
    ap.add_argument("--write", action="store_true", help="with --unneeded-barriers: remove them")
    ap.add_argument("--version", default="2.1.0", help="with --unneeded-barriers: the dump to compare with")
    ap.add_argument("paths", nargs="*", type=Path)
    ap.add_argument("--base", help="only files added or changed since this ref")
    ap.add_argument("--list", action="store_true", help="every hit")
    ap.add_argument("--kind", choices=KINDS, help="with --list: only this kind")
    ap.add_argument("--strict", action="store_true",
                    help="exit 1 on a barrier without its comment; with --unset, on an unmarked read")
    args = ap.parse_args()

    files = changed_files(args.base) if args.base else [p.resolve() for p in args.paths] or [ROOT / "src"]
    files = hand_written(files)
    if args.unset:
        found = unset_reads(files)
        for path, line, text, original in found:
            print(f"{path}:{line}  {text}" + ("  (unset in the original)" if original else ""))
        bad = [r for r in found if not r[3]]
        print(f"{len(files)} files: {len(found)} reads of a variable that is not set, in "
              f"{len({r[0] for r in found})} files; {len(found) - len(bad)} marked as the original's own")
        if args.strict and bad:
            print(f"error: {len(bad)} unmarked: give the callee's parameter the type UnkNoArg, take it out of the "
                  f"declaration, or set the variable; only a read the original program itself makes stays, with "
                  f"'{UNSET_MARK}' in a comment at its declaration (CLAUDE.md, \"No unset values\")",
                  file=sys.stderr)
            return 1
        return 0
    if args.unneeded_barriers:
        rows = unneeded_barriers(files, args.version, args.write)
        for r in rows:
            if r["result"] != "needed" or args.list:
                print(f"{r['file']}:{r['line']}  {r['result']:10}  {r['without']}")
        n = Counter(r["result"] for r in rows)
        print(f"{len(rows)} barriers: {n['not needed']} not needed" + (" (removed)" if args.write and n["not needed"] else "")
              + f", {n['needed']} needed, {n['not tried']} not tried")
        return 0
    hits = []
    for f in files:
        hits += scan_text(f.relative_to(ROOT).as_posix(), f.read_text(encoding="utf-8", errors="replace"))

    if args.list:
        for h in hits:
            if args.kind in (None, h.kind):
                print(f"{h.path}:{h.line}  {h.kind:18}  {h.function or '?'}")
        return 1 if args.strict and any(h.kind == "barrier-no-comment" for h in hits) else 0

    table = sizes()
    by_kind: dict[str, Counter] = defaultdict(Counter)
    funcs: dict[str, set] = defaultdict(set)
    flagged: set[int] = set()
    for h in hits:
        by_kind[h.kind]["hits"] += 1
        funcs[h.kind].add((h.path, h.function))
        m = ADDR_RE.search(h.function or "")
        if m and h.kind not in ("barrier", "untyped-store"):
            flagged.add(int(m.group(1), 16))
    print(f"{len(files)} hand-written files scanned")
    print("| Kind | Hits | Functions | Files |")
    print("|---|---|---|---|")
    for k in KINDS:
        if by_kind[k]["hits"]:
            print(f"| {k} | {by_kind[k]['hits']:,} | {len(funcs[k]):,} | {len({p for p, _ in funcs[k]}):,} |")
    matched = [a for a in flagged if table.get(a, (0, ""))[1] in ("O", "m")]
    print(f"matched functions (O, m) named fn_<addr> with a fake-match form (not counting comment-carrying "
          f"barriers or untyped stores): {len(matched):,}, {sum(table[a][0] for a in matched):,} bytes")
    return 1 if args.strict and by_kind["barrier-no-comment"]["hits"] else 0


if __name__ == "__main__":
    sys.exit(main())
