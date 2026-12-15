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
  offset-form       the offset forms the batch screen refuses (tools/dread/forms.py, one definition for both):
                    a byte array, `reinterpret_cast<u8*>(p)[0x10]`; arithmetic on a cast, `(u32*)p + 4`,
                    `reinterpret_cast<u32*>(self + 0x58)`, `reinterpret_cast<char*>(p) + 0x1b00`; a member's address
                    cast to another pointer type and indexed or offset, `((Item*)&self->head)[1]`,
                    `reinterpret_cast<u32*>(&o.base) + 1` (any constant but 0; not `(T*)&p->items[1]`, nor the cast
                    address passed on as it is); a byte-pointer
                    parameter or local with a constant offset, `u8* self` and `self[0x50c]`. A constant counts in
                    hex or from 2 (`p + 1` is the element after p, `name[0]` a string's first character); one hit
                    a line, none inside an offset-cast
  offset-helper     an inline function of the file (any function of a header) that adds one of its parameters to
                    a cast of another to a byte pointer: `template <class T> T& At(void* base, u64 offset)`. Its
                    callers get the hit `via` it (below), so `At<u32>(self, 0x60) = 10;` is reported
  volatile         `volatile` on a variable or pointer (not `asm volatile`): usually steers codegen
                    rather than marks hardware or shared memory
  empty-block       `if (...) {}`, `else {}`, `switch (...) {}`, `do {} while`: usually a macro or a
                    helper's shape (empty loops are left out: a spin or hang loop the original has)
  barrier           an empty asm barrier; allowed by CLAUDE.md with a comment directly above
  barrier-no-comment  an empty asm barrier with no comment above it or at the end of its line (breaks
                    the CLAUDE.md rule)
  goto              a `goto`; CLAUDE.md allows one only where the original plausibly had one, with a comment
  goto-no-comment   a `goto` without its comment, decided as for a barrier: `//` on its line, or a comment as the
                    nearest non-blank line above; when that line is the `if`, `else`, loop or `case` it belongs
                    to, directly above that line (breaks the CLAUDE.md rule)
  untyped-store     `__builtin_memcpy`/`__builtin_memset`: legitimate for bit casts and block copies,
                    but used for a single field store it often hides a field's wrong type
  fixed-store       an untyped store of a constant size (integer literals and `sizeof` only): the compiler turns
                    it into plain loads and stores, so it stands for stores of members it does not name. One of a
                    variable size (a count, a template parameter) is a block copy, a call of memcpy or memset in
                    the original too, and is not one (tools/progress.py COUNT_FIXED_STORES decides whether the
                    headline counts it)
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
                    of the file that reaches the union: by a member's name after `.` or `->` when the function
                    names its type or a type of the file that holds one by value, derives from it or aliases it,
                    through a pointer the file declares to point at one (`counted->ref_count`), by the union's
                    own name when it has one, or by the bare name in a function of that type
  tag               a call of a form a header picks by a tag rather than by what the code does: an empty struct
                    that is a parameter type of an explicit specialization a header defines (`template <>`), the
                    one form of a member template the class declares for any tag (base::global::UnkCopyByPointer,
                    which picks CFilePathStrId's copy that reads the other id's pointer, in
                    game/sound/SoundPathCopyTag.h). Building the tag is a hit as for `inlining`'s tags
  padding           padding statics: the form tools/gen_reflection.py's padding_lines() writes (`alignas(8) char
                    unk_statics_<n>[...]` and `char unk_statics_anchor`), standing in for statics of the unit not
                    reconstructed yet so that the file's own statics sit at their original offsets in the unit's
                    merged globals (with a `refl_UnkStaticsUse_<tag>` function that takes their addresses, so
                    GlobalMerge keeps them). A hand-written file may use them (the 2026-12-15 audit, section 2.12).
                    Found by their names, which are the form's and nothing else's: any `unk_statics_<...>` name in
                    the code, of any type, size, initializer or array shape, or a `refl_UnkStaticsUse_` function
                    (padding under any other name is not seen: lean/worker.md requires these names). The hit, at
                    the first of them, is in each function of the file (the padding places every static the file
                    has), but the use function. Found by scan_text only (not a pattern of PATTERNS, which
                    tools/refl_families.py reads)

Each hit is attributed to the function definition it sits in. Hits in a function named fn_<addr>
are also totalled in bytes, so the report gives "matched bytes in functions with a fake-match form".

A steering form (tools/progress.py's STEERING) in an inline function of the file (defined in its type,
declared `inline` or always inline, or a template), or in any function of a file-local header (a header under
src/ the file includes, not one under include/), is also a hit in each function of the file that calls it,
`via` that helper, and a helper that calls one is a helper in turn, carrying its own forms and those of every
helper it calls. A call is the helper's name followed by `(`, with template arguments between or not
(`At<u32>(`); a constructor, destructor or operator, called without its name, is called by a function that names a
type of the file carrying the helper's type (holding one, deriving from it, an alias of it) and builds one
(a constructor), builds, deletes or destroys one (a destructor), or uses the operator; for `operator=`, on
something the text shows is of that type: a name declared with it, a pointer to it dereferenced, or a call's
result (`self->Element() = ...`). The text has no types, so these are a bound, not a proof: a helper of the
same name elsewhere, or an assignment through a call to another type, counts too.

The cleanup mark (the 2026-12-15 audit, section 2.12, the owner's decision 9). A byte match whose source needs a
steering form (a barrier, a union around a member, an inlining attribute) or padding statics lands as `O`: check.py
judges bytes only. tools/progress.py --quality counts it outside the clean headline (row "Byte-matching,
hand-written with a steering form") until the form goes. Its definition carries the mark, CLEANUP_MARK in the
comment directly above it, saying which form and what it reproduces:

    // CLEANUP(steering): barrier: keeps the second load of count after the call
    void CFoo::Update() {

(comment lines, attribute lines, a `template <...>` head and a line of only the return type or specifiers may
stand between the mark and the definition). The mark counts on its own: tools/progress.py --quality counts a
function whose definition carries it as steered wherever its form sits, so a form the scan cannot attribute to it
(a union in a layout or an inline helper in a header under include/, which the scan does not follow) still keeps it
out of the clean headline. The mark only ever moves a function out of the headline, never into it.

--cleanup lists every hand-written function with a steering form (progress.py's STEERING, `padding` among them),
marked or not, every function that carries the mark with no form the scan sees in its file, and the forms in the
hand-written headers under include/ (by default it reads src/ and include/, the generated sources and headers
aside), so the forms can be taken out later; it fails nothing.

Usage:
  python tools/fakematch.py                     # counts per kind; exit 0
  python tools/fakematch.py --list [--kind K]   # every hit: file:line, kind, function
  python tools/fakematch.py --cleanup [--base REF] [PATH...]
                                                # each function (or type) with a steering form or padding statics,
                                                # or with the cleanup mark: the line of its definition, `marked` or
                                                # `UNMARKED`, its name and its forms; src/ and include/ by default
                                                # (--base: the files of both changed since REF); a report, exit 0
  python tools/fakematch.py --base origin/main  # only files changed since <ref> (a branch's or a PR's)
  python tools/fakematch.py --strict            # exit 1 on any barrier-no-comment
  python tools/fakematch.py --unset [PATH...]   # every read of a variable that is not set, by the project
                                                # compiler's own warnings: a text with no behaviour of its own,
                                                # whose byte match proves nothing. Needs the compiler; a minute
  python tools/fakematch.py --unset --strict --base origin/main
                                                # exit 1 on such a read in a changed file (CI, compile job),
                                                # unless its declaration says the original leaves it unset
                                                # (UNSET_MARK in a comment on or directly above it), or on
                                                # a file that does not compile (UNSET-NOT-COMPILED line)
  python tools/fakematch.py --unneeded-barriers [--write] [--list] [PATH...]
                                                # compile each file without each barrier: one that changes no
                                                # function's code is not needed (--write removes it; --list also
                                                # shows what each needed one prevents). Needs the dump; a minute
  python tools/fakematch.py --unneeded-inlining [--write] [--list] [PATH...]
                                                # the same for inlining attributes: one whose removal leaves every
                                                # function of the object as it was (for a header, of every source
                                                # including it) is not needed; an always_inline that `inline` can
                                                # replace is replaced (--write). Needs the compiler, not the dump
  python tools/fakematch.py PATH...             # only these files or directories
  python tools/fakematch.py --ratchet           # barriers and gotos written in each file, with and without comment
                                                # (hand-written src/ and include/, not the generated sources; a
                                                # call of a helper that carries one is not counted)
  python tools/fakematch.py --ratchet --base origin/main   # exit 1 when uncommented ones grew (CI)
                                                # the total of uncommented barriers, or of uncommented gotos, higher
                                                # than at <ref> (policy job); when a file's count rose, every file
                                                # whose count changed is listed, so a form moved between files
                                                # shows as one down and one up, and passes
  python tools/fakematch.py --duplicates [--normalize] [--limit N] [--json] [PATH...]
                                                # repeated blocks of statements: the same run written twice or more
                                                # in one function, in two functions of a file, or in two files of
                                                # one directory under src/ (src/game, src/engine...), each usually
                                                # a helper inlined and never written once. Ranked by
                                                # (copies - 1) * tokens; --min-statements (6) and --min-tokens (50)
                                                # set the smallest block. Comments, layout and directives are left
                                                # out; --normalize also matches copies that rename their identifiers
                                                # and literals consistently. Advisory: always exit 0; ~10 s over src/
"""

from __future__ import annotations

import argparse
import bisect
import csv
import json
import re
import subprocess
import sys
from collections import Counter, defaultdict
from dataclasses import dataclass
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
from progress import GENERATED_DIRS  # noqa: E402
from dread import forms  # noqa: E402
import changed_paths  # noqa: E402  (unquoted file lists: a non-ASCII name is read like any other)

KINDS = ("offset-cast", "offset-form", "offset-helper", "volatile", "empty-block", "barrier", "barrier-no-comment",
         "goto", "goto-no-comment", "untyped-store", "fixed-store", "inlining", "union", "tag", "padding")
# Padding statics (module docstring, `padding`): gen_reflection.py's form. Not in PATTERNS: tools/refl_families.py
# turns every pattern of PATTERNS that progress.STEERING names into a sub-family rule, and the generated reflection
# sources all have padding, so a pattern here would move every one of them into another sub-family.
PADDING_USE = "refl_UnkStaticsUse_"   # the function that takes the padding's addresses: part of the form
# Any name of the form, in code (comments are blanked first): the names are reserved for padding, so a spelling other
# than gen_reflection's exact one (another type, an initializer, a second dimension, two declarators) is found too.
PADDING = re.compile(r"\bunk_statics_\w+|\b" + PADDING_USE + r"\w*")
CLEANUP_MARK = "CLEANUP(steering)"    # module docstring, "The cleanup mark"
_BYTE_T = r"(?:const\s+)?(?:char|u8|s8|unsigned\s+char|signed\s+char|uintptr_t|uptr|intptr_t|size_t|u64|s64)"
PATTERNS = {
    "offset-cast": re.compile(
        r"\(\s*" + _BYTE_T + r"\s*\*?\s*\)\s*\(?\s*[A-Za-z_][\w.>\-\[\]]*\s*\)?\s*\+\s*(?:0x[0-9a-fA-F]+|\d+)\b"
        r"|reinterpret_cast\s*<\s*" + _BYTE_T + r"\s*\*?\s*>\s*\([^()]*\)\s*\+\s*(?:0x[0-9a-fA-F]+|\d+)\b"),
    # every spelling (tools/dread/forms.py): volatile, __volatile, __volatile__; not the asm qualifier
    "volatile": re.compile(r"(?<!asm )(?<!asm__ )(?<!asm)" + forms.VOLATILE + r"(?!\s*\()"),
    "empty-block": re.compile(r"\b(?:if|switch)\s*\((?:[^(){}]|\([^(){}]*\))*\)\s*\{\s*\}"
                              r"|\belse\s*\{\s*\}|\bdo\s*\{\s*\}\s*while"),
    # asm, __asm or __asm__, with or without any spelling of volatile
    "barrier": re.compile(forms.ASM + r"\s*(?:" + forms.VOLATILE + r"\s*)?\(\s*\"\""),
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
    via: str | None = None   # for a hit by a call: the inline function of the file the form is in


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


_SPECIALIZATION = re.compile(r"\btemplate\s*<\s*>(?!\s*(?:struct|class|union)\b)")


def _tags_after(texts, rx: re.Pattern) -> set[str]:
    """The empty structs of `texts` that are a parameter type of a definition that follows a match of `rx`."""
    empty, params = set(), set()
    for text in texts:
        code = strip_comments(text)
        empty.update(_EMPTY_TYPE.findall(code))
        for m in rx.finditer(code):
            head = code[m.end():]
            brace, semi = head.find("{"), head.find(";")
            paren = head.find("(", 0, brace)
            if brace >= 0 and paren >= 0 and not 0 <= semi < brace:   # a definition: its parameters, to its body
                params.update(_IDENT.findall(head[paren:brace]))
    return empty & params


def inline_tags(texts) -> set[str]:
    """The tags of `texts` (headers): the empty structs that are a parameter type of a definition with an
    inlining attribute (module docstring, `inlining`)."""
    return _tags_after(texts, PATTERNS["inlining"])


def form_tags(texts) -> set[str]:
    """The tags of `texts` (headers) that pick a form: the empty structs that are a parameter type of an explicit
    specialization's definition (module docstring, `tag`)."""
    return _tags_after(texts, _SPECIALIZATION)


_HEADER_TAGS: dict[str, str] | None = None


def header_tags() -> dict[str, str]:
    """{tag: the kind building it is} of the headers under include/ (inline_tags: `inlining`, form_tags: `tag`),
    read once."""
    global _HEADER_TAGS
    if _HEADER_TAGS is None:
        texts = [p.read_text(encoding="utf-8", errors="replace") for p in sorted((ROOT / "include").rglob("*.h"))]
        _HEADER_TAGS = dict.fromkeys(form_tags(texts), "tag") | dict.fromkeys(inline_tags(texts), "inlining")
    return _HEADER_TAGS


# Unions (module docstring, `union`).
_TYPE_BLOCK = re.compile(r"^(?:template\s*<[^{}]*>\s*)?(?:typedef\s+)?(struct|class|union)\b\s*(?:" + _ATTR.pattern
                         + r")?((?:\w+\s*::\s*)*\w+)?")
_OTHER_BLOCK = re.compile(r"^(?:namespace|enum|extern)\b")
_BODY_END = re.compile(r"(?:\)|\bconst|\boverride|\bfinal|\bnoexcept|\bvolatile|&)\s*$")
_ACCESS = re.compile(r"^\s*(?:(?:public|private|protected)\s*:(?!:)\s*)+")
# A function's name in its head: qualified, a destructor, or an operator (`operator=`, `operator()`).
_FUNC_NAME = re.compile(r"((?:[A-Za-z_]\w*\s*::\s*)*(?:operator\s*(?:\(\)|[^\s(]+)|~?[A-Za-z_]\w*))\s*\(")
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


_NOT_A_FUNCTION = frozenset("void bool char short int long float double unsigned signed auto const if for while switch "
                            "return sizeof alignof decltype static_cast reinterpret_cast const_cast typeid".split())


def _function_name(head: str) -> str:
    """The name a function's head defines: after its attributes and its template parameters, the first name
    before a `(` that is not a type or keyword (`void (*f)(T*)` in a parameter is none)."""
    h = _ATTR.sub("", head).lstrip()
    while h.startswith("template"):
        i, depth = h.find("<"), 0
        if i < 0:
            break
        for j in range(i, len(h)):
            depth += {"<": 1, ">": -1}.get(h[j], 0)
            if depth == 0:
                break
        h = h[j + 1:].lstrip()
    for m in _FUNC_NAME.finditer(h):
        name = re.sub(r"\s+", "", m.group(1))
        if name.split("::")[-1] not in _NOT_A_FUNCTION:
            return name
    return ""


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
                kind, name = "function", _function_name(h)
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


def scan_text(path: str, text: str, tags: set[str] | dict[str, str] | None = None) -> list[Hit]:
    """The hits in `text` (the file `path`). `tags`: the tags that choose a header's definition, {tag: kind}, or a
    set of tags of inlining definitions (header_tags() when None)."""
    tags = header_tags() if tags is None else tags
    tags = tags if isinstance(tags, dict) else dict.fromkeys(tags, "inlining")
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
    cast_spans = []   # the offset casts', which offset-form leaves to them
    for kind, rx in PATTERNS.items():
        for m in rx.finditer(code):
            ln = lineno(m.start())
            if kind == "offset-cast" and _GLOBAL_BASE.search(m.group(0)):
                continue
            if kind == "offset-cast":
                cast_spans.append((m.start(), m.end()))
            if kind == "untyped-store":
                args = forms.call_arguments(code, m.end() - 1)
                if len(args) == 3 and forms.constant_size(args[2]):
                    hits.append(Hit(path, ln, "fixed-store", owner(ln)))
            if kind == "inlining":   # on its own line just above a definition: that definition's
                after = next((n for k, n in starts if ln <= k <= ln + 2), None)
                if after is not None:
                    hits.append(Hit(path, ln, kind, after))
                    continue
            if kind == "barrier" and not barrier_commented(raw, ln):
                hits.append(Hit(path, ln, "barrier-no-comment", owner(ln)))
            hits.append(Hit(path, ln, kind, owner(ln)))
    for m in GOTO.finditer(code):
        ln = lineno(m.start())
        hits.append(Hit(path, ln, "goto", owner(ln)))
        if not goto_commented(raw, ln):
            hits.append(Hit(path, ln, "goto-no-comment", owner(ln)))
    header = not path.endswith((".cpp", ".c"))
    hits += offset_hits(path, code, lineno, owner, cast_spans, header)
    if tags:   # a call of a header's definition, by its tag
        carriers: dict[str, str] = {}
        for m in re.finditer(r"\b(" + "|".join(map(re.escape, sorted(tags))) + r")\b\s*(?:\(\s*\)|\{\s*\})", code):
            ln, kind = lineno(m.start()), tags[m.group(1)]
            hits.append(Hit(path, ln, kind, owner(ln)))
            if (owner(ln) or "").endswith("::(member)"):
                carriers.setdefault(owner(ln)[:-len("::(member)")], kind)
        if carriers:   # built in a type of this file: the functions that build an object of it
            types = r"\b(" + "|".join(map(re.escape, sorted(carriers))) + r")\b"
            built = re.compile(r"\bnew\b[^;]*?" + types + "|" + types.replace("(", "(?P<b>", 1)
                               + r"(?:\s*[({]|\s+[A-Za-z_]\w*\s*[;({=\[])")
            lines = code.split("\n")
            for k, (start, name) in enumerate(starts):
                if name.endswith("::(member)"):
                    continue
                end = starts[k + 1][0] - 1 if k + 1 < len(starts) else len(lines)
                body = "\n".join(lines[start - 1:end])
                m = built.search(body)
                if m:
                    kind = carriers[m.group(1) or m.group("b")]
                    hits.append(Hit(path, start + body[:m.start()].count("\n"), kind, name))
    hits += union_hits(path, code, lineno, owner)
    hits += helpers_of(path, code, hits, header=header, given=local_header_helpers(path, text, tags), lineno=lineno)[1]
    pad = PADDING.search(code)
    if pad:   # after the helpers: the padding is the file's, not a form a call carries (module docstring, `padding`)
        ln = lineno(pad.start())
        hits += [Hit(path, ln, "padding", name) for _, name in starts if not name.startswith(PADDING_USE)]
    return sorted(hits, key=lambda h: (h.line, h.kind))


GOTO = re.compile(r"\bgoto\s+[A-Za-z_]\w*\s*;")
_HEADING = re.compile(r"^\s*(?:\}\s*)?(?:if|else|for|while|do|case|default|switch)\b")


def barrier_commented(raw: list[str], line: int) -> bool:
    """Whether the barrier on 1-based `line` of the file's lines `raw` has its comment: `//` on its line, or a `//`
    line as the nearest non-blank line above it."""
    above = next((raw[k].strip() for k in range(line - 2, -1, -1) if raw[k].strip()), "")
    return above.startswith("//") or "//" in raw[line - 1]


def goto_commented(raw: list[str], line: int) -> bool:
    """Whether the `goto` on 1-based `line` of the file's lines `raw` has its comment, as a barrier has (module
    docstring): `//` on its own line, or a comment line as the nearest non-blank line above it; when that line is
    the `if`, `else`, loop or `case` the goto belongs to, the comment may stand directly above that line instead."""
    def above(k: int) -> int:   # the 0-based index of the nearest non-blank line above 0-based k, or -1
        k -= 1
        while k >= 0 and not raw[k].strip():
            k -= 1
        return k
    if "//" in raw[line - 1]:
        return True
    k = above(line - 1)
    if k < 0:
        return False
    if raw[k].strip().startswith(("//", "/*", "*")):
        return True
    if _HEADING.match(raw[k]):
        if "//" in raw[k]:
            return True
        j = above(k)
        return j >= 0 and raw[j].strip().startswith(("//", "/*", "*"))
    return False


_HEAD_LINE = re.compile(r"(?:" + _ATTR.pattern + r"|\[\[[^\]]*\]\]\s*|template\s*<.*>\s*)+")
# A line of a definition's head before its name: only specifiers and the return type (`static inline u32`,
# `const CFoo*`), never a statement (`;`), a block, a call or a label (cleanup_marked refuses a line ending in a
# single `:`). One character class, so a long line that fails costs one pass, not a backtracking search.
_SPEC_LINE = re.compile(r"[\w\s:*&<>,]+")


def cleanup_marked(raw: list[str], line: int) -> bool:
    """Whether the definition on 1-based `line` of the file's lines `raw` carries the cleanup mark (module
    docstring): CLEANUP_MARK on its line, or in the comment lines directly above it (read upwards over comment
    lines and lines that hold only an attribute, a `template <...>` head, or specifiers and a return type, to the
    first other line)."""
    if not 0 < line <= len(raw):
        return False
    if CLEANUP_MARK in raw[line - 1]:
        return True
    k = line - 2
    while k >= 0:
        s = raw[k].strip()
        if s.startswith(("//", "/*", "*")):
            if CLEANUP_MARK in s:
                return True
        elif not s:
            return False
        elif not (_HEAD_LINE.fullmatch(s) or (_SPEC_LINE.fullmatch(s) and (s.endswith("::") or not s.endswith(":")))):
            return False   # a statement, a brace, a label or an access specifier: not this definition's head
        k -= 1
    return False


def marked_definitions(text: str) -> list[tuple[int, str]]:
    """(line, name) of each function definition of `text` that carries the cleanup mark (cleanup_marked), not a
    type's `(member)` entry: what tools/progress.py counts as steered whatever the scan finds (module docstring,
    "The cleanup mark")."""
    if CLEANUP_MARK not in text:
        return []
    text = text.replace("\r\n", "\n")
    raw = text.split("\n")
    return [(k, name) for k, name in function_starts(strip_comments(text))
            if not name.endswith("::(member)") and cleanup_marked(raw, k)]


def cleanup_rows(path: str, text: str, hits: list[Hit]) -> list[tuple[int, str, list[str], bool]]:
    """(the line of its definition, the function, its steering kinds, whether it carries the cleanup mark) of each
    function of the file `path` (its `text`, `hits` from scan_text) with a steering form (tools/progress.py's
    STEERING, `padding` among them), and of each function that carries the mark with no form here (its kinds
    empty: a form elsewhere, such as a header under include/), by line: what --cleanup lists. A type's entry is
    named `Type::(member)`. A function whose definition line the text does not show (a name the hit spells
    otherwise) is placed at its first hit."""
    steering = set(_steering_kinds())
    text = text.replace("\r\n", "\n")
    raw = text.split("\n")
    first: dict[str, int] = {}
    for k, name in function_starts(strip_comments(text)):
        first.setdefault(name, k)
        first.setdefault(name.split("::")[-1], k)
    kinds: dict[str, set[str]] = defaultdict(set)
    at: dict[str, int] = {}
    for h in hits:
        if h.kind in steering and h.function:
            kinds[h.function].add(h.kind)
            at.setdefault(h.function, h.line)
    rows = []
    for fn, ks in kinds.items():
        line = first.get(fn) or first.get(fn.split("::")[-1]) or at[fn]
        rows.append((line, fn, sorted(ks), cleanup_marked(raw, line)))
    seen = {line for line, *_ in rows}
    rows += [(line, fn, [], True) for line, fn in marked_definitions(text) if line not in seen]
    return sorted(rows)


RATCHET_KINDS = ("barrier-no-comment", "goto-no-comment")
# Generated headers (.gitattributes); the generated directories under src/ are progress.GENERATED_DIRS.
GENERATED_HEADERS = ("include/reflected/", "include/base/reflection/UnkClassGetters.h")
SOURCE_SUFFIXES = (".cpp", ".cc", ".cxx", ".h", ".hpp", ".c", ".inc")


def in_ratchet(path: str) -> bool:
    """Whether the repository path `path` is a hand-written source the ratchet counts: under src/ or include/,
    not generated (a generated source's forms are its generator's, fixed there)."""
    parts = path.split("/")
    return (parts[0] in ("src", "include") and path.endswith(SOURCE_SUFFIXES) and not path.startswith(GENERATED_HEADERS)
            and not (parts[0] == "src" and len(parts) > 2 and parts[1] in GENERATED_DIRS))


def written_forms(text: str) -> Counter:
    """The barriers and gotos written in `text` (a file), with and without their comment: Counter over `barrier`,
    `barrier-no-comment`, `goto`, `goto-no-comment`, decided as scan_text decides them. Only the forms the file
    itself has: a call of a helper that carries one is not counted (scan_text's `via` hits), so a form moved
    between files moves its count with it."""
    text = text.replace("\r\n", "\n")
    code = strip_comments(text)
    raw = text.split("\n")
    out: Counter = Counter()
    for rx, kind, commented in ((PATTERNS["barrier"], "barrier", barrier_commented), (GOTO, "goto", goto_commented)):
        for m in rx.finditer(code):
            ln = code.count("\n", 0, m.start()) + 1
            out[kind] += 1
            if not commented(raw, ln):
                out[kind + "-no-comment"] += 1
    return out


def ratchet(before: dict[str, str], after: dict[str, str]) -> tuple[Counter, list[tuple[str, Counter, Counter]]]:
    """The change in uncommented barriers and gotos from `before` to `after` ({path: text}, the ratchet's files):
    (the change in the total of each of RATCHET_KINDS, [(path, before, after)] of each file whose count of one of
    them changed). Only files whose text differs are read."""
    total: Counter = Counter()
    files = []
    for path in sorted(set(before) | set(after)):
        if before.get(path) == after.get(path):
            continue
        b, a = written_forms(before.get(path, "")), written_forms(after.get(path, ""))
        if any(a[k] != b[k] for k in RATCHET_KINDS):
            files.append((path, b, a))
        for k in RATCHET_KINDS:
            total[k] += a[k] - b[k]
    return total, files


def ratchet_files(ref: str | None) -> dict[str, str]:
    """{path: text} of the ratchet's files (in_ratchet) in the working tree (ref None) or at a git ref. The names
    come unquoted (tools/changed_paths.py), so a non-ASCII name is counted; one with a control character fails."""
    def git(*args: str, data: bytes | None = None) -> bytes:
        return subprocess.run(["git", *args], cwd=ROOT, input=data, capture_output=True, check=True).stdout
    listed = changed_paths.refuse_control(changed_paths.files(ROOT, ref, ("src", "include")), "fakematch --ratchet")
    if ref is None:
        return {p: (ROOT / p).read_bytes().decode("utf-8", "replace").replace("\r\n", "\n")
                for p in filter(in_ratchet, listed) if (ROOT / p).is_file()}
    paths = list(filter(in_ratchet, listed))
    blob = git("cat-file", "--batch", data="".join(f"{ref}:{p}\n" for p in paths).encode("utf-8", "surrogateescape"))
    out, pos = {}, 0
    for p in paths:
        nl = blob.index(b"\n", pos)
        header = blob[pos:nl].decode().split()
        if header[-1] in ("missing", "ambiguous"):
            pos = nl + 1
            continue
        size = int(header[2])
        out[p] = blob[nl + 1:nl + 1 + size].decode("utf-8", "replace").replace("\r\n", "\n")
        pos = nl + 1 + size + 1
    return out


def report_ratchet(base: str, total: Counter, files: list[tuple[str, Counter, Counter]]) -> int:
    """Print the ratchet's result; 1 when the total of uncommented barriers or of uncommented gotos grew. Each file
    whose count changed is listed when any count grew (a move shows as one file down and another up); otherwise
    only the totals."""
    if any(a[k] > b[k] for _, b, a in files for k in RATCHET_KINDS):
        for path, b, a in files:
            print(f"{changed_paths.shown(path)}: "
                  + ", ".join(f"{k} {b[k]} -> {a[k]}" for k in RATCHET_KINDS if a[k] != b[k]))
    grew = [k for k in RATCHET_KINDS if total[k] > 0]
    change = ", ".join(f"{k} {total[k]:+d}" for k in RATCHET_KINDS)
    if grew:
        print(f"FAIL fakematch ratchet: more {' and '.join(grew)} than at {base} ({change}). Give each new barrier or "
              "goto the one-line comment CLAUDE.md asks for (\"Readable source\"), directly above it, or take it out; "
              "the files above are where the counts changed")
        return 1
    print(f"PASS fakematch ratchet: no more uncommented barriers or gotos than at {base} ({change})")
    return 0


def offset_hits(path: str, code: str, lineno, owner, cast_spans: list[tuple[int, int]], header: bool) -> list[Hit]:
    """The `offset-form` and `offset-helper` hits of a file (module docstring; the forms are tools/dread/forms.py's,
    the ones the batch screen refuses): one offset-form hit per line, none inside an offset cast; an offset-helper
    hit where an inline function of the file (any function of a header) adds a parameter to a byte pointer."""
    found = blocks(code)
    spans = list(forms.offset_spans(code))
    out: list[Hit] = []
    for b in found:
        if b.kind != "function":
            continue
        k, nested = b.parent, False
        while k >= 0:
            nested |= found[k].kind == "function"
            k = found[k].parent
        if nested:
            continue
        spans += [b.head + s for s in forms.byte_local_spans(code[b.head:b.end])]
        if header or _is_inline(code, found, b):
            for s in forms.offset_helper_spans(code[b.head:b.start], code[b.start:b.end]):
                ln = lineno(b.start + s)
                out.append(Hit(path, ln, "offset-helper", owner(ln)))
    lines = set()
    for s in sorted(spans):
        if any(a <= s < e for a, e in cast_spans):
            continue
        ln = lineno(s)
        if ln not in lines:
            lines.add(ln)
            out.append(Hit(path, ln, "offset-form", owner(ln)))
    return out


def aliases_of(code: str, tail: str) -> set[str]:
    """`tail` (a type's name) and the names `code` declares as that very type (`using X = ns::T;`,
    `typedef const T X;`), not as a type built from it (`typedef Vector<T> Ts;`, `using P = T*;`)."""
    names = {tail}
    while True:
        any_ = r"(?:const\s+)?(?:[A-Za-z_]\w*\s*::\s*)*(?:" + "|".join(map(re.escape, sorted(names))) + r")(?:\s+const)?"
        more = set(re.findall(r"\busing\s+(\w+)\s*=\s*(?:typename\s+)?" + any_ + r"\s*;", code))
        more |= set(re.findall(r"\btypedef\s+(?:struct\s+|class\s+)?" + any_ + r"\s+(\w+)\s*;", code))
        if more <= names:
            return names
        names |= more


def carriers_of(code: str, found: list[Block], tail: str, by_value: bool = False) -> set[str]:
    """`tail` (a type's name) and the names of `code` that carry one: a type of the file whose block names one
    (holds one, derives from one), an alias of one (`using X = ...`, `typedef ... X;`). Empty for no type.
    by_value: only a type that holds one by value or derives from one, not one that holds a pointer to one."""
    carriers = {tail} if tail else set()
    while tail:
        any_ = r"\b(?:" + "|".join(map(re.escape, sorted(carriers))) + r")\b"
        held = re.compile(any_ + r"\s*(?:<[^<>;{}]*>\s*)?[A-Za-z_]\w*\s*[;\[=,{]"
                          if by_value else any_)
        base = re.compile(r":[^{;]*" + any_)
        more = {b.name.split("::")[-1] for b in found if b.kind == "type" and b.name
                and (held.search(code[b.start:b.end]) or base.search(code[b.head:b.start]))}
        more |= set(re.findall(r"\busing\s+(\w+)\s*=[^;]*" + any_, code))
        more |= set(re.findall(r"\btypedef\b[^;{}]*" + any_ + r"[^;{}]*?\b(\w+)\s*;", code))
        if more <= carriers:
            break
        carriers |= more
    return carriers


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
        rx = []   # what reaches it in any function
        gated = r"(?:\.|->)\s*(?:" + "|".join(map(re.escape, dotted)) + r")\b" if dotted else None
        if own:
            rx.append(r"\b(?:" + "|".join(map(re.escape, own)) + r")\b")
        tail = home.split("::")[-1]
        # A member's name reaches it only in a function that names its type, or a type of the file that holds
        # one by value, derives from it or is an alias of it (a name such as `id` is no proof alone), or through
        # a pointer of the file declared to point at one (`counted->ref_count`).
        carriers = carriers_of(code, found, tail, by_value=True)
        named = re.compile(r"\b(?:" + "|".join(map(re.escape, sorted(carriers))) + r")\b") if carriers else None
        if dotted and carriers:
            ptrs = set(re.findall(r"\b(?:" + "|".join(map(re.escape, sorted(carriers))) + r")\b\s*\*+\s*(?:const\s+)?"
                                  r"([A-Za-z_]\w*)\s*[;,=)\[]", code))
            if ptrs:
                rx.append(r"\b(?:" + "|".join(map(re.escape, sorted(ptrs))) + r")\s*->\s*(?:"
                          + "|".join(map(re.escape, dotted)) + r")\b")
        for i, b in funcs:
            if b.start <= pos < b.end:
                continue
            text = code[b.head:b.end]
            pats = list(rx)
            if gated and (own or named is None or named.search(text) or any(
                    a.kind == "type" and a.name.split("::")[-1] in carriers for a in chain(b.parent))):
                pats.append(gated)
            if bare and tail and (any(a.kind == "type" and a.name.split("::")[-1] == tail for a in chain(b.parent))
                                  or re.search(r"\b" + re.escape(tail) + r"\s*::\s*~?\w+\s*$", b.name)):
                pats.append(r"(?<![\w.>])(?:" + "|".join(map(re.escape, bare)) + r")\b")
            m = re.search("|".join(pats), text) if pats else None
            if m:
                hits.append(Hit(path, lineno(b.head + m.start()), "union", b.name or owner(lineno(b.start))))
    return hits


@dataclass(frozen=True)
class Helper:
    """An inline function with a steering form (directly, or by a call of another): what reaches its body."""
    name: str            # its own name, unqualified (`AssignId`, `operator=`, `~UnkElement`)
    type: str            # the type it is a member of ("" for a free function)
    kinds: frozenset     # the steering kinds in it


def _steering_kinds() -> tuple[str, ...]:
    from progress import STEERING
    return STEERING


def _is_inline(code: str, found: list[Block], b: Block) -> bool:
    """A function a call inlines as source would: defined in its type, or declared `inline` (or always inline),
    or a template."""
    k = b.parent
    while k >= 0:
        if found[k].kind == "type":
            return True
        k = found[k].parent
    return bool(re.search(r"\binline\b|\balways_inline\b|\btemplate\b", code[b.head:b.start]))


def _member_of(found: list[Block], b: Block) -> str:
    """The type `b` is a member function of: the type it is defined in, or its name's qualifier."""
    k = b.parent
    while k >= 0:
        if found[k].kind == "type" and found[k].name:
            return found[k].name.split("::")[-1]
        k = found[k].parent
    parts = b.name.split("::")
    return parts[-2] if len(parts) > 1 else ""


def _call(h: Helper, carriers: set[str], code: str):
    """How a function's text calls the helper `h` (a function of the text that gives the offset of the call, or
    None): by its name, or, for a constructor, destructor or operator (called without its name), by naming a
    type that carries `h.type` and doing what calls it: building one, destroying one, the operator."""
    if not h.name.startswith("operator") and h.name.lstrip("~") != h.type:
        # by its name, with template arguments or without (`At<u32>(self, 0x60)`)
        by_name = re.compile(r"(?<![\w~])" + re.escape(h.name) + r"\s*(?:<[^;{}]*?>\s*)?\(")
        return lambda text: (lambda m: m.start() if m else None)(by_name.search(text))
    if not carriers:
        return lambda text: None
    types = r"\b(?:" + "|".join(map(re.escape, sorted(carriers))) + r")\b"
    built = r"\bnew\b[^;]*?" + types + "|" + types + r"(?:\s*[({]|\s+[A-Za-z_]\w*\s*[;({=\[])"
    if h.name == h.type:   # a constructor: an object of it built
        rx = re.compile(built)
    elif h.name.startswith("~"):   # a destructor: built, deleted or destroyed by name
        rx = re.compile(built + r"|\bdelete\b|~\s*" + types)
    else:
        op = h.name[len("operator"):].strip()
        rx = re.compile({"=": r"(?<![=!<>+\-*/%&|^])=(?!=)", "()": r"\)\s*\("}.get(op, re.escape(op) or types))
    named = re.compile(types)
    # For an assignment: what it assigns to must be of the type, as far as the text shows: a name the file
    # declares with the type itself or an alias of it by value or reference (`x = `, `a.x = `), a pointer so
    # declared and dereferenced (`*p = `, `p[i] = `), or a call's result (`self->Element() = `: no declaration
    # says otherwise). A carrier that is not the type (a container of it, `typedef Vector<T> Ts;`) assigns with
    # its own operator, not the helper. A declaration with an initializer (`T* p = ...`) is no assignment.
    own = r"\b(?:" + "|".join(map(re.escape, sorted(aliases_of(code, h.type)))) + r")\b"
    declared = re.compile(own + r"\s*(?:<[^<>;{}]*>\s*)?(?:const\s*)?([*&]*)\s*(?:const\s+)?([A-Za-z_]\w*)\s*[;,=)({\[]")
    values = {n for s, n in declared.findall(code) if "*" not in s}
    pointers = {n for s, n in declared.findall(code) if "*" in s}

    def assigns(lhs: str) -> bool:
        if lhs.endswith(")"):
            return True
        indexed = lhs.endswith("]")
        if indexed:
            lhs = re.sub(r"\[[^\[\]]*\]$", "", lhs).rstrip()
        last = re.search(r"([A-Za-z_]\w*)$", lhs)
        if not last:
            return False
        name, before = last.group(1), lhs[:last.start()].rstrip()
        if before.endswith((".", "->")):
            return name in values or (indexed and name in pointers)
        if re.search(r"[\w>&*]$", before) and not re.search(r"(?:^|[^\w])(?:[;{}(,=?:]|return)\s*\*$", before):
            return False   # a declaration (`T x = `, `T* p = `)
        if before.endswith("*"):
            return name in pointers
        return name in values or (indexed and name in pointers)

    def find(text: str) -> int | None:
        if not named.search(text):
            return None
        if h.name != "operator=":
            m = rx.search(text)
            return m.start() if m else None
        for m in rx.finditer(text):
            if assigns(text[:m.start()].rstrip()):
                return m.start()
        return None
    return find


_LOCAL_HELPERS: dict[Path, list[Helper]] = {}


def local_header_helpers(path: str, code: str, tags: set[str] | None = None) -> list[Helper]:
    """The steering helpers of the file-local headers `code` (the file `path`) includes: a header under src/
    beside it, not one under include/ (whose forms the headline does not follow). `tags`: as scan_text's."""
    out: list[Helper] = []
    root = ROOT.resolve()
    base = (root / path).parent
    for inc in re.findall(r'^[ \t]*#[ \t]*include[ \t]+"([^"]+)"', code, re.M):
        p = (base / inc).resolve()
        try:
            p.relative_to(root / "src")
        except ValueError:
            continue
        if not p.is_file():
            continue
        if p not in _LOCAL_HELPERS:
            _LOCAL_HELPERS[p] = []   # an include cycle sees none
            text = p.read_text(encoding="utf-8", errors="replace").replace("\r\n", "\n")
            rel = p.relative_to(root).as_posix()
            _LOCAL_HELPERS[p] = helpers_of(rel, strip_comments(text), scan_text(rel, text, tags), header=True)[0]
        out += _LOCAL_HELPERS[p]
    return out


def helpers_of(path: str, code: str, hits: list[Hit], header: bool = False, given: list[Helper] | None = None,
               lineno=None) -> tuple[list[Helper], list[Hit]]:
    """(the steering helpers of `code`, the hits its functions get by calling one): a helper is an inline
    function of the file (every function of a header) with a steering form in it, or with a call of a helper
    (`given`: those of its file-local headers). Each function of the file that calls one gets a hit of each of
    its kinds, `via` the helper, at the call."""
    steering = set(_steering_kinds())
    found = blocks(code)
    line_of = [0] + [k + 1 for k, ch in enumerate(code) if ch == "\n"]
    if lineno is None:
        import bisect
        lineno = lambda pos: bisect.bisect_right(line_of, pos)   # noqa: E731
    funcs = []
    for b in found:
        if b.kind != "function":
            continue
        k, nested = b.parent, False
        while k >= 0:
            nested |= found[k].kind == "function"
            k = found[k].parent
        if not nested:
            first = b.head + len(code[b.head:b.start]) - len(code[b.head:b.start].lstrip())
            funcs.append((b, lineno(first), lineno(b.end - 1)))
    direct: dict[int, set[str]] = defaultdict(set)
    for h in hits:
        if h.kind in steering and h.via is None:
            for i, (b, lo, hi) in enumerate(funcs):
                if lo <= h.line <= hi:
                    direct[i].add(h.kind)
                    break
    given = list(given or [])
    mine: dict[int, Helper] = {}   # the file's own helpers, by function: direct kinds and the kinds it reaches
    for i, kinds in direct.items():
        b = funcs[i][0]
        if header or _is_inline(code, found, b):
            mine[i] = Helper(b.name.split("::")[-1], _member_of(found, b), frozenset(kinds))
    # kind -> (line, helper's name): what each function reaches by a call, first come. Run to a fixed point: a
    # helper with a direct hit of its own passes on its callees' kinds too, so a caller of it gets them all.
    reached: dict[int, dict[str, tuple[int, str]]] = defaultdict(dict)
    calls: dict[tuple[str, str], object] = {}
    changed = True
    while changed:
        changed = False
        helpers = given + list(mine.values())
        for i, (b, lo, hi) in enumerate(funcs):
            own = b.name.split("::")[-1]
            text = code[b.head:b.end]
            got = reached[i]
            new = False
            for h in helpers:
                if h.name == own and h.type == _member_of(found, b):
                    continue   # itself
                if (h.name, h.type) not in calls:
                    calls[(h.name, h.type)] = _call(h, carriers_of(code, found, h.type), code)
                missing = h.kinds - direct.get(i, set()) - got.keys()
                if not missing:
                    continue
                at = calls[(h.name, h.type)](text)
                if at is None:
                    continue
                for kind in sorted(missing):
                    got[kind] = (lineno(b.head + at), h.name)
                new = True
            if new and (header or _is_inline(code, found, b)):
                kinds = frozenset(direct.get(i, set()) | got.keys())
                if i not in mine or mine[i].kinds != kinds:
                    mine[i] = Helper(own, _member_of(found, b), kinds)
                    changed = True
    out = [Hit(path, line, kind, funcs[i][0].name, via=name)
           for i in sorted(reached) for kind, (line, name) in sorted(reached[i].items())]
    return given + list(mine.values()), out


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


def changed_files(base: str, under: tuple[str, ...] = ("src/",)) -> list[Path]:
    """The sources under src/ (or the folders `under` names) the branch adds or changes since `base` (from the
    merge base: `base...HEAD`) that are files now. Renames off: a file moved from drafts/ into src/ is an addition,
    so the forms it carries count as the branch's. The paths come unquoted (tools/changed_paths.py): `git diff
    --name-only` printed a non-ASCII name in quotes, which no `src/` prefix matched, so such a file was never
    scanned; a name with a control character fails."""
    paths = changed_paths.refuse_control([p for p in changed_paths.changed(ROOT, f"{base}...HEAD")
                                          if p.startswith(under)], "fakematch --base")
    return [ROOT / p for p in paths if (ROOT / p).is_file()]


def sizes() -> dict[int, tuple[int, str]]:
    out = {}
    for f in sorted((ROOT / "data" / "functions").glob("*.csv")):
        with f.open(encoding="utf-8", newline="") as fh:
            for row in csv.DictReader(fh):
                out[int(row["address"], 16)] = (int(row["size"]), row["status"])
    return out


ALONE = re.compile(r'^\s*' + forms.ASM + r'\s*(?:' + forms.VOLATILE + r'\s*)?\(\s*""[^;]*\)\s*;\s*(//.*)?$')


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
        # the barriers written in the file, not the calls of a helper that carries one (a `via` hit's line is the call)
        hits = [h for h in scan_text(rel, f.read_text(encoding="utf-8", errors="replace")) if h.via is None]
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


def inlining_attributes(text: str) -> list[tuple[int, int, str]]:
    """Every inlining attribute of `text` (PATTERNS' `inlining`, outside comments and strings): [(start, end,
    which)], `which` being always_inline, noinline or flatten."""
    return [(m.start(), m.end(), re.search(r"always_inline|noinline|flatten", m.group()).group())
            for m in PATTERNS["inlining"].finditer(strip_comments(text))]


def without_attribute(text: str, start: int, end: int, hint: bool = False) -> str:
    """`text` (lines ending in `\\n`) without the attribute at [start, end): with the blanks after it, or before
    it when it ends what precedes it on its line, and with its line when nothing else is on it. hint: `inline`
    in its place instead (Clang's ordinary inline hint, not a command). Lines that continue the line's open `(`,
    aligned under it, move with it."""
    ls = text.rfind("\n", 0, start) + 1
    le = text.find("\n", end)
    le = len(text) if le < 0 else le
    before, after = text[ls:start], text[end:le]
    if hint:
        line = before + "inline" + after
    elif not before.strip() and not after.strip():
        return text[:ls] + text[le + 1:]
    elif after[:1].isspace() or not before.strip():
        line = before + after.lstrip(" \t")
    else:
        line = before.rstrip(" \t") + after
    old, opened = text[ls:le], []
    for i, c in enumerate(old):
        if c == "(":
            opened.append(i)
        elif c == ")" and opened:
            opened.pop()
    rest = text[le:].split("\n")   # rest[0] is what follows the line on it: nothing
    delta = len(line) - len(old)
    if opened and opened[-1] >= end - ls and delta:
        col = opened[-1] + 1
        for k in range(1, len(rest)):
            if len(rest[k]) - len(rest[k].lstrip(" ")) != col or not rest[k].strip():
                break
            rest[k] = " " * (col + delta) + rest[k][col:]
    return text[:ls] + line + "\n".join(rest)


def needs_hint(text: str, start: int) -> bool:
    """Whether the declaration the attribute at `start` is in (from the `;`, `{` or `}` before it to the next
    `(`) has no `inline` of its own: for an attribute that asks for inlining, `inline` is the honest form to try
    when taking the attribute out changes the code."""
    code = strip_comments(text)
    lo = max(code.rfind(c, 0, start) for c in ";{}") + 1
    hi = code.find("(", start)
    return not re.search(r"\binline\b", code[lo:hi if hi >= 0 else len(code)])


def includers(header: Path) -> list[Path]:
    """The sources under src/ (`.cpp`, `.c`) that include `header`, directly or through other headers under src/
    (an `#include "..."` resolved beside the including file, then under include/)."""
    by: dict[Path, set[Path]] = defaultdict(set)   # a file -> the files that include it
    inc = re.compile(r'^[ \t]*#[ \t]*include[ \t]+"([^"]+)"', re.M)
    for f in (ROOT / "src").rglob("*"):
        if f.suffix not in (".cpp", ".c", ".h", ".hpp", ".inc"):
            continue
        for name in inc.findall(f.read_text(encoding="utf-8", errors="replace")):
            for p in (f.parent / name, ROOT / "include" / name):
                if p.is_file():
                    by[p.resolve()].add(f.resolve())
                    break
    seen, todo = set(), [header.resolve()]
    while todo:
        for f in by.get(todo.pop(), ()):
            if f not in seen:
                seen.add(f)
                todo.append(f)
    return sorted(f for f in seen if f.suffix in (".cpp", ".c"))


def _object_code(src: Path, obj: Path) -> list[tuple[str, str]] | str:
    """Every function of `src` compiled (bytes and what each relocation names), by symbol; the first error line
    when it does not build."""
    import asmdiff
    import buildcfg
    import drafts
    obj.parent.mkdir(parents=True, exist_ok=True)
    r = subprocess.run(buildcfg.cxx_command(src, obj), capture_output=True, text=True)
    if r.returncode != 0:
        errors = [line for line in r.stderr.splitlines() if "error" in line]
        return "does not build: " + (errors or r.stderr.splitlines() or ["no output"])[0][-150:]
    return sorted((f.symbol, drafts.code_digest(f)) for f in asmdiff.read_object(obj))


def _difference(before, after) -> str:
    """What changed between two _object_code results, or "" for nothing."""
    if after == before:
        return ""
    if isinstance(after, str):
        return after
    a, b = dict(after), dict(before)
    s = next(s for s in sorted(set(a) | set(b)) if a.get(s) != b.get(s))
    return f"{s} " + ("appears" if s not in b else "goes" if s not in a else "changes")


def unneeded_inlining(files: list[Path], write: bool, jobs: int = 8,
                      out: Path = ROOT / "build" / "inline") -> list[dict]:
    """Try every inlining attribute of these sources: take it out, compile, and compare every function of the
    object (its bytes and what its relocations name) with what it was; for a header, every source that includes
    it. [{file, line, which, function, result, without}], result being `not needed` (nothing changed), `inline`
    (an always_inline on a declaration without `inline`: with `inline` in its place nothing changed; tried
    first for a function at the file's own scope, so that it stays an inline helper to scan_text), `needed`
    (`without` says what changed first) or `not tried`. All of a file's attributes are tried together first,
    then one at a time from the bottom. With write, the attributes that are not needed stay out (and `inline`
    in). Headers first, one at a time; then the other files in parallel. Needs the project compiler, no dump."""
    from concurrent.futures import ThreadPoolExecutor

    def obj(src: Path) -> Path:
        return out / "obj" / (re.sub(r"\W+", "_", src.resolve().relative_to(ROOT).as_posix()) + ".o")

    def one(path: Path, units: list[Path], pool) -> list[dict]:
        rel = path.resolve().relative_to(ROOT).as_posix()
        raw = path.read_bytes()
        newline = "\r\n" if b"\r\n" in raw else "\n"
        text = raw.decode("utf-8").replace("\r\n", "\n")
        attrs = inlining_attributes(text)
        named = {h.line: h.function for h in scan_text(rel, text) if h.kind == "inlining"}
        rows = [{"file": rel, "line": text[:s].count("\n") + 1, "which": w, "result": "not tried", "without": "",
                 "function": named.get(text[:s].count("\n") + 1) or "?"} for s, _, w in attrs]
        if not attrs:
            return []

        def build() -> dict:
            return dict(zip(units, (pool.map if pool else map)(lambda u: _object_code(u, obj(u)), units)))

        before = build() if units else {}
        broken = next((u for u in units if isinstance(before[u], str)), None)
        if not units or broken:
            for r in rows:
                r["without"] = "no source includes it" if not units else f"{broken.name} does not build"
            return rows

        def changes(trial: str) -> str:
            path.write_bytes(trial.replace("\n", newline).encode("utf-8"))
            after = build()
            for u in units:
                if d := _difference(before[u], after[u]):
                    return (f"{u.name}: " if u != path else "") + d
            return ""

        # A function of the file's own scope asked to be inlined is tried with `inline` first: what a helper
        # written to be inlined says, and what keeps it a helper to the scan above (a member defined in its type
        # and a template are helpers already).
        code = strip_comments(text)
        typed = [(b.start, b.end) for b in blocks(code) if b.kind == "type"]
        first = {s: w == "always_inline" and needs_hint(text, s) and not any(a < s < b for a, b in typed)
                 and "template" not in code[max(code.rfind(c, 0, s) for c in ";{}") + 1:s]
                 for s, _, w in attrs}
        final = raw
        try:
            every = text
            for s, e, _ in reversed(attrs):
                every = without_attribute(every, s, e, hint=first[s])
            if not changes(every):
                for (s, _, _), r in zip(attrs, rows):
                    r["result"] = "inline" if first[s] else "not needed"
                cur = every
            else:
                cur = text
                for (s, e, w), r in reversed(list(zip(attrs, rows))):   # bottom up: the offsets above stay
                    tries = [(False, "not needed")]
                    if w == "always_inline" and needs_hint(cur, s):
                        tries = [(True, "inline")] + tries if first[s] else tries + [(True, "inline")]
                    why = ""
                    for hint, result in tries:
                        trial = without_attribute(cur, s, e, hint=hint)
                        found = changes(trial)
                        if not found:
                            r["result"], cur = result, trial
                            break
                        why = why or found
                    else:
                        r["result"], r["without"] = "needed", why
            if write:
                final = cur.replace("\n", newline).encode("utf-8")
        finally:
            path.write_bytes(final)
        return rows

    rows: list[dict] = []
    headers = [f for f in files if f.suffix not in (".cpp", ".c")]
    sources = [f for f in files if f.suffix in (".cpp", ".c")]
    with ThreadPoolExecutor(jobs) as pool:
        for h in headers:
            if inlining_attributes(h.read_text(encoding="utf-8", errors="replace")):
                rows += one(h, includers(h), pool)
        for found in pool.map(lambda f: one(f, [f], None), sources):
            rows += found
    return sorted(rows, key=lambda r: (r["file"], r["line"]))


# -Wconditional-uninitialized ("may be uninitialized when used here") is the one that sees a read on a path
# the other two do not decide, such as a loop's second pass reading what its first pass set (review Q5).
UNSET_FLAGS = ["-fsyntax-only", "-Wuninitialized", "-Wsometimes-uninitialized", "-Wconditional-uninitialized"]
UNSET_LINE = re.compile(r":(\d+):\d+: warning: (variable '.*' (?:is (?:used )?|may be )uninitialized.*?) \[-W")
UNSET_ERROR = re.compile(r": (?:fatal )?error: (.*)")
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


def compile_failure(returncode: int, stderr: str) -> str | None:
    """Why a syntax-only compile failed, or None when it did not: the first error the compiler printed, else
    its exit status. A file that does not compile has no warnings to read, so it must not pass as clean."""
    if returncode == 0:
        return None
    for line in stderr.splitlines():
        if m := UNSET_ERROR.search(line):
            return m.group(1).strip()
    return f"the compiler exited with status {returncode}"


def unset_scan(files: list[Path], jobs: int = 8) -> tuple[list[tuple[str, int, str, bool]], list[tuple[str, str]]]:
    """Every read of a variable before it is set that the project compiler sees in these sources (syntax only,
    UNSET_FLAGS): [(file, line, message, unset in the original)], and the files it could not compile:
    [(file, first error)]. Such a read has no behaviour of its own, so a byte match of it proves nothing about
    what the source says: a local left unset and passed to a callee to reproduce an argument register the
    original does not load, a result left unset on one path, or a use moved above its assignment. The last
    field says the declaration is marked as one the original program itself leaves unset (unset_in_original).
    Needs the project compiler; no dump."""
    from concurrent.futures import ThreadPoolExecutor
    import buildcfg

    def one(f: Path):
        cmd = buildcfg.cxx_command(f, ROOT / "build" / "fakematch_unset.o")
        if "-o" in cmd:
            i = cmd.index("-o")
            del cmd[i:i + 2]
        cmd = [c for c in cmd if c != "-c"] + UNSET_FLAGS
        r = subprocess.run(cmd, capture_output=True, text=True)
        rel = f.relative_to(ROOT).as_posix()
        found = unset_diagnostics(r.stderr)
        lines = f.read_text(encoding="utf-8", errors="replace").splitlines() if found else []
        failed = compile_failure(r.returncode, r.stderr)
        return ([(rel, n, text, unset_in_original(lines, decl)) for n, text, decl in found],
                [(rel, failed)] if failed else [])
    reads: list[tuple[str, int, str, bool]] = []
    failures: list[tuple[str, str]] = []
    with ThreadPoolExecutor(jobs) as pool:
        for found, failed in pool.map(one, [f for f in files if f.suffix == ".cpp"]):
            reads += found
            failures += failed
    return sorted(reads), sorted(failures)


def unset_reads(files: list[Path], jobs: int = 8) -> list[tuple[str, int, str, bool]]:
    """unset_scan's reads alone."""
    return unset_scan(files, jobs)[0]


def report_unset(found: list[tuple[str, int, str, bool]], failures: list[tuple[str, str]], nfiles: int,
                 strict: bool) -> int:
    """Print --unset's report; the exit status: 1 under `strict` on an unmarked read or a file that did not
    compile (every hand-written source compiles today, so one that does not is new, and its reads unknown)."""
    for path, line, text, original in found:
        print(f"{changed_paths.shown(path)}:{line}  {text}" + ("  (unset in the original)" if original else ""))
    for path, why in failures:
        print(f"UNSET-NOT-COMPILED {changed_paths.shown(path)}: {why}")
    bad = [r for r in found if not r[3]]
    print(f"{nfiles} files: {len(found)} reads of a variable that is not set, in "
          f"{len({r[0] for r in found})} files; {len(found) - len(bad)} marked as the original's own; "
          f"{len(failures)} files not compiled")
    status = 0
    if strict and bad:
        print(f"error: {len(bad)} unmarked: give the callee's parameter the type UnkNoArg, take it out of the "
              f"declaration, or set the variable; only a read the original program itself makes stays, with "
              f"'{UNSET_MARK}' in a comment at its declaration (CLAUDE.md, \"No unset values\")",
              file=sys.stderr)
        status = 1
    if strict and failures:
        print(f"error: {len(failures)} files did not compile, so their reads were not seen (UNSET-NOT-COMPILED "
              f"lines): fix the source, or the compiler setup when every file fails", file=sys.stderr)
        status = 1
    return status


# Repeated blocks (--duplicates): the same run of statements written twice or more, in one function, in two
# functions of one file, or in two files of one directory under src/. Advisory: it ranks, it never fails.
_DUP_TOKEN = re.compile(
    r"(?P<skip>//[^\n]*|/\*.*?\*/|^[ \t]*#(?:[^\n]*\\\n)*[^\n]*|\s+)"
    r"|(?P<str>(?:u8|[uUL])?\"(?:\\.|[^\"\\\n])*\"|'(?:\\.|[^'\\\n])*')"
    r"|(?P<num>\.?\d(?:[\w.]|[eEpP][+-])*)"
    r"|(?P<id>[A-Za-z_]\w*)"
    r"|(?P<op>::|->\*?|\.\.\.|<<=|>>=|\+\+|--|&&|\|\||[-+*/%&|^!=<>]=|<<|>>|.)", re.S | re.M)
_CPP_KEYWORDS = frozenset(
    "alignas alignof asm auto bool break case catch char char16_t char32_t class const constexpr const_cast continue "
    "decltype default delete do double dynamic_cast else enum explicit extern false float for friend goto if inline int "
    "long mutable namespace new noexcept nullptr operator private protected public register reinterpret_cast return "
    "short signed sizeof static static_assert static_cast struct switch template this throw true try typedef typeid "
    "typename union unsigned using virtual void volatile wchar_t while".split())
DUP_MIN_STATEMENTS = 6
DUP_MIN_TOKENS = 50
_DUP_WINDOW = 3   # statements a candidate is indexed by; every reported block is at least this long


@dataclass
class Statement:
    tokens: tuple[str, ...]   # as written, comments and directives left out
    first: int                # its first line
    last: int                 # its last line


@dataclass
class DupFunction:
    path: str
    name: str
    statements: list[Statement]


@dataclass
class DupCopy:
    path: str
    function: str
    first: int
    last: int


@dataclass
class DupGroup:
    copies: list[DupCopy]
    statements: int
    tokens: int
    renamed: bool    # the copies differ in their names or constants (only with normalize)
    unit: str        # the directory under src/ the copies are in

    @property
    def score(self) -> int:
        return (len(self.copies) - 1) * self.tokens

    @property
    def scope(self) -> str:
        """`function` (every copy in one function), `file` (in one file) or `unit` (in several files)."""
        if len({c.path for c in self.copies}) > 1:
            return "unit"
        return "function" if len({c.function for c in self.copies}) == 1 else "file"


def statements_of(text: str) -> list[DupFunction]:
    """The statements of each outermost function body of `text`. A statement ends at a `;` outside parentheses or
    at a `{`; a `}` starts the statement after it (`} else {`), so braces never make a statement of their own."""
    code = strip_comments(text)
    bodies, inside = [], -1
    for b in blocks(code):
        if b.kind == "function" and b.start >= inside:   # not one nested in a function body already taken
            bodies.append(b)
            inside = b.end
    if not bodies:
        return []
    newlines = [i for i, c in enumerate(text) if c == "\n"]
    out = []
    for b in bodies:
        stmts, cur, first, depth = [], [], 0, 0
        for m in _DUP_TOKEN.finditer(text, b.start + 1, b.end - 1):
            if m.lastgroup == "skip":
                continue
            tok = m.group()
            line = bisect.bisect_right(newlines, m.start()) + 1
            if not cur:
                first = line
            cur.append(tok)
            if tok in "([":
                depth += 1
            elif tok in ")]":
                depth = max(0, depth - 1)
            elif (tok == ";" and depth == 0) or tok == "{":
                stmts.append(Statement(tuple(cur), first, line))
                cur, depth = [], 0
        if cur:
            stmts.append(Statement(tuple(cur), first, bisect.bisect_right(newlines, b.end - 2) + 1))
        if stmts:
            out.append(DupFunction("", b.name or "?", stmts))
    return out


def _positional(tokens, names: dict[str, str]) -> tuple[str, ...]:
    """`tokens` with each identifier and literal renamed by the order it first appears in (`names`, shared across
    calls to rename across statements): `a = b + a;` reads `$0 = $1 + $0;`. Keywords and punctuation stay."""
    out = []
    for t in tokens:
        if t[0].isalpha() or t[0] == "_":
            if t in _CPP_KEYWORDS:
                out.append(t)
                continue
            out.append(names.setdefault(t, f"${len(names)}"))
        elif t[0].isdigit() or t[-1] in "'\"" or (t[0] == "." and t[1:2].isdigit()):
            out.append(names.setdefault(t, f"#{len(names)}"))
        else:
            out.append(t)
    return tuple(out)


def _unit_of(path: str) -> str:
    parts = path.split("/")
    return "/".join(parts[:2]) if parts[0] == "src" and len(parts) > 2 else "/".join(parts[:-1])


def duplicates(texts: dict[str, str], min_statements: int = DUP_MIN_STATEMENTS, min_tokens: int = DUP_MIN_TOKENS,
               normalize: bool = False) -> list[DupGroup]:
    """The repeated blocks of `texts` ({path: source}), best first by (copies - 1) * tokens. Compared within each
    directory under src/ (`_unit_of`). A block is a run of statements of one function at least `min_statements`
    long and `min_tokens` tokens, found two or more times; copies never overlap. With `normalize`, each copy may
    rename its identifiers and literals consistently (positionally, across the whole block): near-copies count."""
    by_unit: dict[str, list[DupFunction]] = defaultdict(list)
    for path, text in sorted(texts.items()):
        for f in statements_of(text):
            f.path = path
            by_unit[_unit_of(path)].append(f)
    groups: list[DupGroup] = []
    for unit, funcs in by_unit.items():
        groups += _unit_duplicates(unit, funcs, max(min_statements, _DUP_WINDOW), min_tokens, normalize)
    groups.sort(key=lambda g: (-g.score, g.copies[0].path, g.copies[0].first))
    return groups


def _unit_duplicates(unit: str, funcs: list[DupFunction], min_statements: int, min_tokens: int,
                     normalize: bool) -> list[DupGroup]:
    intern: dict[tuple, int] = {}
    keys = [[intern.setdefault(_positional(s.tokens, {}) if normalize else s.tokens, len(intern))
             for s in f.statements] for f in funcs]
    ntok = [[len(s.tokens) for s in f.statements] for f in funcs]
    windows: dict[tuple, list[tuple[int, int]]] = defaultdict(list)
    for fi, k in enumerate(keys):
        for i in range(len(k) - _DUP_WINDOW + 1):
            windows[tuple(k[i:i + _DUP_WINDOW])].append((fi, i))
    found: dict[tuple, DupGroup] = {}
    cap = 400   # statements a block is compared over; longer runs are reported at this length
    for positions in windows.values():
        if len(positions) < 2:
            continue
        # Sorted by what follows each position, neighbours share the longest runs (a suffix array over the bucket);
        # each LCP interval is a set of copies of one block.
        positions.sort(key=lambda p: keys[p[0]][p[1]:p[1] + cap])
        lcp = []
        for a, b in zip(positions, positions[1:]):
            ka, kb = keys[a[0]][a[1]:a[1] + cap], keys[b[0]][b[1]:b[1] + cap]
            n = 0
            for x, y in zip(ka, kb):
                if x != y:
                    break
                n += 1
            lcp.append(n)
        # Every LCP interval: for each distinct value, the maximal runs of neighbours sharing at least it.
        stack: list[tuple[int, int]] = []   # (lcp, start index into positions)
        for j, value in enumerate(lcp + [0]):
            start = j
            while stack and stack[-1][0] > value:
                length, start = stack.pop()
                _dup_group(found, unit, funcs, keys, ntok, positions[start:j + 1], length, min_statements,
                           min_tokens, normalize)
            if value and (not stack or stack[-1][0] < value):
                stack.append((value, start))
    # A block whose every copy lies inside a copy of a larger block found as often or more says nothing new.
    spans: dict[int, list[tuple[int, int, int]]] = defaultdict(list)   # function: (start, end, group)
    keyed = list(found)
    for n, (members, length) in enumerate(keyed):
        for f, i in members:
            spans[f].append((i, i + length, n))

    def covered(members, length) -> bool:
        f0, i0 = members[0]
        for s, e, n in spans[f0]:
            other, olen = keyed[n]
            if s <= i0 and i0 + length <= e and (olen, len(other)) != (length, len(members)) \
                    and len(other) >= len(members) \
                    and all(any(s2 <= i and i + length <= s2 + olen for f2, s2 in other if f2 == f)
                            for f, i in members):
                return True
        return False

    return [g for key, g in found.items() if not covered(*key)]


def _dup_group(found, unit, funcs, keys, ntok, copies, length, min_statements, min_tokens, normalize) -> None:
    # Left-maximal only: when every copy follows the same statement, the block starting there covers this one.
    before = {keys[f][i - 1] if i else None for f, i in copies}
    if len(before) == 1 and None not in before:
        return
    copies = sorted(copies)
    for (fa, ia), (fb, ib) in zip(copies, copies[1:]):   # copies in one function may not overlap
        if fa == fb:
            length = min(length, ib - ia)
    if length < min_statements:
        return
    subsets: dict[tuple, list[tuple[int, int]]] = defaultdict(list)
    for f, i in copies:
        stmts = funcs[f].statements[i:i + length]
        if normalize:
            names: dict[str, str] = {}
            subsets[tuple(_positional(s.tokens, names) for s in stmts)].append((f, i))
        else:
            subsets[()].append((f, i))
    for members in subsets.values():
        if len(members) < 2:
            continue
        f0, i0 = members[0]
        tokens = sum(ntok[f0][i0:i0 + length])
        if tokens < min_tokens:
            continue
        key = (tuple(members), length)
        if key in found:
            continue
        written = {tuple(s.tokens for s in funcs[f].statements[i:i + length]) for f, i in members}
        found[key] = DupGroup(
            [DupCopy(funcs[f].path, funcs[f].name, funcs[f].statements[i].first,
                     funcs[f].statements[i + length - 1].last) for f, i in members],
            length, tokens, len(written) > 1, unit)


def report_duplicates(groups: list[DupGroup], nfiles: int, limit: int | None, min_statements: int,
                      min_tokens: int, normalize: bool) -> int:
    within = [g for g in groups if g.scope != "unit"]
    across = [g for g in groups if g.scope == "unit"]
    print(f"{nfiles} hand-written files scanned; blocks of at least {min_statements} statements and {min_tokens} "
          f"tokens{', names and literals renamed' if normalize else ', as written'}")
    print(f"{len(groups)} repeated blocks: {len(within)} within one file "
          f"({sum(1 for g in within if g.scope == 'function')} within one function), {len(across)} across files of "
          f"one directory")
    for title, part in (("Within one file", within), ("Across files of one directory", across)):
        print(f"\n## {title}  (rank, score = (copies - 1) * tokens)")
        for n, g in enumerate(part[:limit] if limit else part, 1):
            print(f"{n:4}. score {g.score:,}: {len(g.copies)} copies of {g.statements} statements, {g.tokens} tokens"
                  f" ({g.scope}{', renamed' if g.renamed else ''})")
            for c in g.copies:
                print(f"        {c.path}:{c.first}-{c.last}  {c.function}")
    return 0


NO_FORM_HERE = "(no form in this file: the mark counts it)"   # a --cleanup row of a mark with no form the scan sees


def report_cleanup(files: list[Path]) -> int:
    """--cleanup: one line per function or type with a steering form or padding statics, or a function with the
    cleanup mark (cleanup_rows), then the counts: functions and types apart (a type's entry, `Type::(member)`, is a
    form in a layout, not a function). The generated headers are skipped. A report: always 0."""
    marked = unmarked = types = only_mark = 0
    paths = set()
    for f in files:
        rel = f.resolve().relative_to(ROOT).as_posix()
        if rel.startswith(GENERATED_HEADERS):
            continue
        text = f.read_text(encoding="utf-8", errors="replace")
        for line, fn, ks, mark in cleanup_rows(rel, text, scan_text(rel, text)):
            print(f"{changed_paths.shown(rel)}:{line}  {'marked' if mark else 'UNMARKED':8}  {fn}  "
                  f"{', '.join(ks) or NO_FORM_HERE}")
            paths.add(rel)
            if fn.endswith("::(member)"):
                types += 1
                continue
            marked += mark
            unmarked += not mark
            only_mark += not ks
    print(f"{marked + unmarked} functions with a steering form, padding statics or the cleanup mark, and {types} types "
          f"with a steering form, in {len(paths)} files: of the functions {marked} marked ({only_mark} with no form in "
          f"their file), {unmarked} UNMARKED (the mark: `// {CLEANUP_MARK}: <the form>: <what it reproduces>` directly "
          "above the definition; a report, nothing fails)")
    return 0


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--unset", action="store_true",
                    help="list every read of a variable that is not set (the project compiler's own warnings)")
    ap.add_argument("--unneeded-barriers", action="store_true",
                    help="compile each file without each of its barriers and list the ones that change nothing")
    ap.add_argument("--unneeded-inlining", action="store_true",
                    help="compile each file (a header: each source including it) without each inlining attribute "
                         "and list the ones that change nothing")
    ap.add_argument("--write", action="store_true", help="with --unneeded-barriers or --unneeded-inlining: remove them")
    ap.add_argument("--version", default="2.1.0", help="with --unneeded-barriers: the dump to compare with")
    ap.add_argument("paths", nargs="*", type=Path)
    ap.add_argument("--base", help="only files added or changed since this ref")
    ap.add_argument("--list", action="store_true", help="every hit")
    ap.add_argument("--kind", choices=KINDS, help="with --list: only this kind")
    ap.add_argument("--cleanup", action="store_true",
                    help="each function with a steering form or padding statics, marked or not, and each with the "
                         "cleanup mark; src/ and include/ by default; a report, exit 0")
    ap.add_argument("--strict", action="store_true",
                    help="exit 1 on a barrier without its comment; with --unset, on an unmarked read")
    ap.add_argument("--ratchet", action="store_true",
                    help="the barriers and gotos written in the hand-written sources, with and without their comment; "
                         "with --base, exit 1 when the total without their comment grew since that ref")
    ap.add_argument("--duplicates", action="store_true",
                    help="repeated blocks of statements (within a file, or across files of one directory under src/), "
                         "ranked by (copies - 1) * tokens; advisory, exit 0")
    ap.add_argument("--normalize", action="store_true",
                    help="with --duplicates: copies may rename their identifiers and literals consistently")
    ap.add_argument("--min-statements", type=int, default=DUP_MIN_STATEMENTS,
                    help=f"with --duplicates: the shortest block reported (default {DUP_MIN_STATEMENTS})")
    ap.add_argument("--min-tokens", type=int, default=DUP_MIN_TOKENS,
                    help=f"with --duplicates: the fewest tokens a block reported has (default {DUP_MIN_TOKENS})")
    ap.add_argument("--limit", type=int, help="with --duplicates: at most this many blocks of each section")
    ap.add_argument("--json", action="store_true", help="with --duplicates: the blocks as JSON, best first")
    args = ap.parse_args()
    changed_paths.safe_console()

    if args.ratchet:
        after = ratchet_files(None)
        if args.base:
            total, changed = ratchet(ratchet_files(args.base), after)
            return report_ratchet(args.base, total, changed)
        counts = {p: written_forms(t) for p, t in after.items()}
        print(f"{len(after)} hand-written files under src/ and include/ (generated sources not counted)")
        print("| Kind | Hits | Files |")
        print("|---|---|---|")
        for k in ("barrier", "barrier-no-comment", "goto", "goto-no-comment"):
            print(f"| {k} | {sum(c[k] for c in counts.values()):,} | {sum(1 for c in counts.values() if c[k]):,} |")
        return 0

    if args.cleanup:   # the headers under include/ too: a form a function needs may sit in its class's layout there
        files = changed_files(args.base, ("src/", "include/")) if args.base else \
            [p.resolve() for p in args.paths] or [ROOT / "src", ROOT / "include"]
    else:
        files = changed_files(args.base) if args.base else [p.resolve() for p in args.paths] or [ROOT / "src"]
    files = hand_written(files)
    if args.duplicates:
        texts = {f.resolve().relative_to(ROOT).as_posix(): f.read_text(encoding="utf-8", errors="replace")
                 for f in files}
        groups = duplicates(texts, args.min_statements, args.min_tokens, args.normalize)
        if args.json:
            json.dump([{"score": g.score, "scope": g.scope, "unit": g.unit, "statements": g.statements,
                        "tokens": g.tokens, "renamed": g.renamed, "copies": [vars(c) for c in g.copies]}
                       for g in (groups[:args.limit] if args.limit else groups)], sys.stdout, indent=1)
            print()
            return 0
        return report_duplicates(groups, len(files), args.limit, args.min_statements, args.min_tokens,
                                 args.normalize)
    if args.unset:
        found, failures = unset_scan(files)
        return report_unset(found, failures, len(files), args.strict)
    if args.unneeded_inlining:
        rows = unneeded_inlining(files, args.write)
        for r in rows:
            if r["result"] != "needed" or args.list:
                print(f"{r['file']}:{r['line']}  {r['which']:13}  {r['result']:10}  {r['function']}"
                      + (f"  ({r['without']})" if r["without"] else ""))
        n = Counter(r["result"] for r in rows)
        print(f"{len(rows)} inlining attributes: {n['not needed']} not needed, {n['inline']} replaced by `inline`"
              + (" (written)" if args.write and (n["not needed"] or n["inline"]) else "")
              + f", {n['needed']} needed, {n['not tried']} not tried")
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
    if args.cleanup:
        return report_cleanup(files)
    hits = []
    for f in files:
        hits += scan_text(f.relative_to(ROOT).as_posix(), f.read_text(encoding="utf-8", errors="replace"))

    if args.list:
        for h in hits:
            if args.kind in (None, h.kind):
                print(f"{changed_paths.shown(h.path)}:{h.line}  {h.kind:18}  {h.function or '?'}"
                      + (f"  (via {h.via})" if h.via else ""))
        return 1 if args.strict and any(h.kind == "barrier-no-comment" for h in hits) else 0

    table = sizes()
    by_kind: dict[str, Counter] = defaultdict(Counter)
    funcs: dict[str, set] = defaultdict(set)
    flagged: set[int] = set()
    for h in hits:
        by_kind[h.kind]["hits"] += 1
        funcs[h.kind].add((h.path, h.function))
        m = ADDR_RE.search(h.function or "")
        if m and h.kind not in ("barrier", "goto", "untyped-store"):
            flagged.add(int(m.group(1), 16))
    print(f"{len(files)} hand-written files scanned")
    print("| Kind | Hits | Functions | Files |")
    print("|---|---|---|---|")
    for k in KINDS:
        if by_kind[k]["hits"]:
            print(f"| {k} | {by_kind[k]['hits']:,} | {len(funcs[k]):,} | {len({p for p, _ in funcs[k]}):,} |")
    matched = [a for a in flagged if table.get(a, (0, ""))[1] in ("O", "m")]
    print(f"matched functions (O, m) named fn_<addr> with a fake-match form (not counting comment-carrying "
          f"barriers and gotos, or untyped stores of a variable size): {len(matched):,}, {sum(table[a][0] for a in matched):,} bytes")
    return 1 if args.strict and by_kind["barrier-no-comment"]["hits"] else 0


if __name__ == "__main__":
    sys.exit(main())
