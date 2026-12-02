"""The offset forms: one definition for the batch screen (tools/match_batch.py, through tools/dread/first_draft.py)
and the form metric (tools/fakematch.py, whose kinds tools/progress.py's headline counts).

An offset form is a struct member written as an address worked out from a constant: through a byte array, through
arithmetic on a cast, from another member's address cast and indexed (`((Item*)&self->head)[1]`), through a
byte-pointer local or parameter, or through a helper that adds a variable offset to a byte pointer
(`At<T>(self, 0x40)`). Code no developer would write: the member's declaration is what is missing.

The screen counts the forms in a candidate and in the text it replaces and refuses a candidate with more
(offset_forms): a look-alike counts on both sides, so it costs nothing there. The metric reports a form wherever it
is, so it needs the look-alikes out (offset_spans, byte_local_spans, offset_helper_spans):
  - a constant offset counts when it is written in hex or is 2 or more: `p + 1` is the element after `p` (the data
    after a header, the character after a colon), `name[0]` a string's first character. From a member's address any
    constant but 0 counts: `(Item*)&self->head + 1` is not the next element of anything the text declares
  - an index applied to the operand of a cast written without its own parentheses, `(u8*)p[4]`, indexes `p`, not
    the cast; nor does an operand that is itself an element (`reinterpret_cast<T*>(self->items[1])`)
  - a byte-pointer name counts only in the function that declares it (a parameter or a local), and not where it is
    declared (`char name[0x80]`)
  - a helper is an inline function of the file that adds one of its parameters to a cast of another to a byte
    pointer (fakematch decides inline; a function of the game that takes an offset is not a helper)
TABLE_CALL, TYPED_TABLE and RETYPED_CALL (a virtual call through an indexed table, a call through a cast to another
signature) stay the screen's alone: METRIC_KINDS says so, and tools/tests/test_forms.py fails when a form of
offset_forms is in neither list.

Each function takes code with comments and strings masked out (tools/fakematch.py strip_comments,
tools/name_batch.py mask).
"""

from __future__ import annotations

import re

BYTE_TYPE = r"(?:const\s+)?(?:u8|s8|char|signed\s+char|unsigned\s+char|uint8_t|int8_t|std::byte|byte)"
NUMBER = r"(?:0[xX][0-9a-fA-F]+|\d+)[uUlL]*"
OPERAND = r"\(?\s*[A-Za-z_][\w.\->\[\]]*\s*\)?"
# a cast to a pointer to anything but bytes ((char*)p + 0x10 is tools/fakematch.py's offset cast, counted there)
NOT_BYTE = rf"(?!{BYTE_TYPE}\s*\*)"
CAST_TO_PTR = (rf"(?:\(\s*{NOT_BYTE}(?:const\s+)?[A-Za-z_][\w:]*(?:\s*const)?\s*\*+\s*(?:const\s*)?\)"
               rf"|(?:reinterpret|static)_cast\s*<\s*{NOT_BYTE}[^<>;]*\*\s*>)")
BYTE_CAST = rf"(?:\(\s*{BYTE_TYPE}\s*\*\s*\)|(?:reinterpret|static)_cast\s*<\s*{BYTE_TYPE}\s*\*\s*>)"
# ((u8*)p)[0x10], reinterpret_cast<u8*>(p)[0x10]: a byte array standing in for a member
BYTE_INDEX = re.compile(rf"{BYTE_CAST}\s*{OPERAND}\s*\)?\s*\[\s*{NUMBER}\s*\]")
# ((u32*)p)[4], (u32*)p + 4, reinterpret_cast<f32*>(p)[2]: indexing or arithmetic on a cast to a typed pointer,
# standing in for a member
TYPED_OFFSET = re.compile(rf"{CAST_TO_PTR}\s*{OPERAND}\s*\)?\s*(?:\[\s*{NUMBER}\s*\]|[+-]\s*{NUMBER}\b)")
BYTE_LOCAL = re.compile(rf"\b{BYTE_TYPE}\s*\*\s*(?:const\s+)?([A-Za-z_]\w*)\s*=")


def byte_local_offsets(code: str) -> int:
    """Uses of a byte-pointer local with a constant offset: `u8* b = (u8*)p; *(u32*)(b + 0x10)` or `b[0x10]`,
    an offset cast in two steps."""
    n = 0
    for name in set(BYTE_LOCAL.findall(code)):
        n += len(re.findall(rf"(?<![\w.>]){re.escape(name)}\s*(?:[+-]\s*{NUMBER}\b|\[\s*{NUMBER}\s*\])", code))
    return n


# reinterpret_cast<void (*)(T*, f32)>(vtable[0x168 / 8])(this, v), ((void (*)(T*))self->vtable[45])(self): a
# virtual call written as a call through an entry of a pointer table, the slot's offset standing in for a
# virtual function's declaration
TABLE_CALL = re.compile(r"(?:_cast\s*<[^;{}]*\(\s*\*\s*\)[^;{}]*>\s*\(|\(\s*[\w:\s*&]+\(\s*\*\s*\)\s*\([^;{}]*?\)\s*\))"
                        r"\s*\(?\s*[A-Za-z_][\w.\->]*\s*\[")


# `void (**vtable)(T*);` and `ref->vtable[2](ref)`: the same with the table typed, so that no cast is needed
TYPED_TABLE = re.compile(r"\(\s*\*\s*\*\s*(?:const\s+)?[A-Za-z_]\w*\s*\)\s*\(")
# reinterpret_cast<u8*>(p) + 0x1b00, (char*)p + 0x10 not dereferenced on the spot (tools/fakematch.py's offset
# cast is the dereferenced form): the address of a member worked out from a byte pointer. A global plus 0x10
# is not counted: `(char*)g_unk_<vtable> + 0x10` is how the tree writes a vtable's address point.
BYTE_ARITH = re.compile(rf"{BYTE_CAST}"
                        rf"\s*(?!\(?\s*&?\s*g_unk_\w+\s*\)?\s*\+\s*(?:0x10|16)\b){OPERAND}\s*\)?\s*[+-]\s*{NUMBER}\b")
# reinterpret_cast<CVector4D* (*)(CVector4D*)>(&fn_710007b518)(&v): a function called as if it were declared
# with another signature
RETYPED_CALL = re.compile(r"_cast\s*<[^;{}]*\(\s*\*\s*\)[^;{}]*>\s*\(\s*&?\s*fn_[0-9a-f]+\s*\)")

# ((Item*)&self->head)[1], reinterpret_cast<u32*>(&obj.base) + 2, *(static_cast<T*>(static_cast<void*>(&p->m)) - 1):
# a member's address cast to a pointer to another type and then indexed or offset: memory reached by its distance
# from a member, an offset cast in disguise. Any constant but 0 counts (the distance is the cast type's size times
# it, `+ 1` included). Not counted: the cast address passed on as it is (to memcpy, say), `(T*)&p->items[1]` (the
# address of an element: the index is the member's own), a variable index. MEMBER is `&` and a name reached through
# `.` or `->` (no index, no call); the cast is C-style, a reinterpret_cast or a static_cast through `void*`.
_MEMBER = r"&\s*[A-Za-z_]\w*(?:\s*(?:\.|->)\s*[A-Za-z_]\w*)+"
_NOT_VOID = r"(?!void\s*\*)"
_PTR_TYPE = r"(?:const\s+)?" + _NOT_VOID + r"[A-Za-z_][\w:]*(?:\s*<[^<>;()]*>)?(?:\s*const)?\s*\*+\s*(?:const\s*)?"
_VOID_STEP = r"(?:\(\s*(?:const\s+)?void\s*\*\s*\)\s*|(?:static|reinterpret)_cast\s*<\s*(?:const\s+)?void\s*\*\s*>\s*)"
def _step(n: str) -> str:
    return rf"(?:\s*\[\s*(?P<index{n}>{NUMBER})\s*\]|\s*[+-]\s*(?P<add{n}>{NUMBER})(?![.\w]))"


MEMBER_OFFSET = re.compile(
    # C-style: (T*)&p->m + 1, (T*)(&p->m) - 1, (T*)(void*)&p->m + 1; ((T*)&p->m)[1] and ((T*)&p->m) + 1 grouped
    rf"(?P<open>\(\s*)?\(\s*{_PTR_TYPE}\)\s*(?:\(\s*void\s*\*\s*\)\s*)?(?P<member>{_MEMBER}|\(\s*{_MEMBER}\s*\))"
    rf"(?P<close>\s*\))?{_step('')}"
    # reinterpret_cast<T*>(&p->m)[1], static_cast<T*>(static_cast<void*>(&p->m)) + 1, also grouped
    rf"|(?P<open2>\(\s*)?(?:reinterpret_cast\s*<\s*{_PTR_TYPE}>\s*\(\s*(?:{_VOID_STEP}\(\s*)?"
    rf"|static_cast\s*<\s*{_PTR_TYPE}>\s*\(\s*{_VOID_STEP}\(?\s*)"
    rf"(?P<member2>{_MEMBER}|\(\s*{_MEMBER}\s*\))\s*\)?\s*\)(?P<close2>\s*\))?{_step('2')}")


def member_offset_spans(code: str) -> list[int]:
    """The offsets in `code` (masked) of each member's address cast to another pointer type and then indexed or
    offset by a constant other than 0 (MEMBER_OFFSET)."""
    found = []
    for m in MEMBER_OFFSET.finditer(code):
        c_style = m.group("member") is not None
        index = m.group("index") if c_style else m.group("index2")
        digits = (index or m.group("add") or m.group("add2")).rstrip("uUlL")
        if int(digits, 16 if digits[:2].lower() == "0x" else 10) == 0:
            continue
        open_, close = (m.group("open"), m.group("close")) if c_style else (m.group("open2"), m.group("close2"))
        start = m.start() + len(open_ or "")   # the cast's own start
        if close and not (open_ and _grouped(code, start)):
            continue   # `f((T*)&p->m) + 1`, `f(a, (T*)&p->m)[1]`: the step applies to a call's result
        if c_style and index and not close:
            continue   # `(T*)&p->m[1]`, `(T*)(&p->m)[1]`: the index binds to the member before the cast
        found.append(start)
    return found


def offset_forms(code: str) -> dict[str, int]:
    """How many of each hidden offset form a (masked) text has (the screen's count)."""
    return {"an offset through a byte array": len(BYTE_INDEX.findall(code)),
            "an offset through pointer arithmetic": len(TYPED_OFFSET.findall(code)),
            "an offset from a member's address": len(member_offset_spans(code)),
            "an offset through a byte-pointer local": byte_local_offsets(code),
            "an offset through byte-pointer arithmetic": len(BYTE_ARITH.findall(code)),
            "a virtual call through an indexed table": len(TABLE_CALL.findall(code)) + len(TYPED_TABLE.findall(code)),
            "a function called through a cast to another signature": len(RETYPED_CALL.findall(code))}


# ---------------------------------------------------------------------------------------------------- the metric
# Each form of offset_forms, by the fakematch kind that reports it (None: the screen's alone, with why).
METRIC_KINDS = {
    "an offset through a byte array": "offset-form",
    "an offset through pointer arithmetic": "offset-form",
    "an offset from a member's address": "offset-form",
    "an offset through a byte-pointer local": "offset-form",
    "an offset through byte-pointer arithmetic": "offset-form",
    "a virtual call through an indexed table": None,   # a placeholder for an undeclared virtual, not an offset
    "a function called through a cast to another signature": None,   # a declaration mismatch, not an offset
}

_CAST_HEAD = re.compile(rf"(?:reinterpret|static)_cast\s*<[^<>;]*>|\([^()]*\)")
_LAST_NUMBER = re.compile(rf"({NUMBER})\s*\]?\s*$")


def is_offset_constant(number: str) -> bool:
    """Whether a constant offset reads as a member's: written in hex, or 2 or more (module docstring)."""
    digits = number.rstrip("uUlL")
    return digits[:2].lower() == "0x" or int(digits) >= 2


_VTABLE_POINT = re.compile(r"^\(?\s*&?\s*g_\w+\s*\)?\s*\+\s*(?:0x10|16)\b")


def _grouped(code: str, start: int) -> bool:
    """Whether the cast at `start` is the first thing inside grouping parentheses, `(reinterpret_cast<T*>(p))[2]`,
    rather than an argument of a call, `f(reinterpret_cast<T*>(p)) - 3`."""
    before = code[:start].rstrip()
    return before.endswith("(") and not re.search(r"[\w\])>]\s*\($", before)


def _cast_form_counts(code: str, start: int, end: int) -> bool:
    """Whether a match of BYTE_INDEX, TYPED_OFFSET or BYTE_ARITH (code[start:end]) is an offset form to the
    metric (module docstring)."""
    text = code[start:end]
    m = _LAST_NUMBER.search(text)
    if not m or not is_offset_constant(m.group(1)):
        return False
    head = _CAST_HEAD.match(text)
    rest = text[head.end():].lstrip() if head else text
    if _VTABLE_POINT.match(rest):
        return False   # a global plus 0x10: a vtable's address point, as offset-cast has it
    index = text.rstrip().endswith("]")
    tail = rest[:m.start() - (len(text) - len(rest))]   # the operand and what follows it, up to the constant
    if not rest.startswith("("):
        if ")" in tail:   # `((u32*)p)[4]`, `((u32*)p) + 4`: the parenthesis closes one opened before the cast
            return _grouped(code, start)
        return not index   # `(T*)p[4]` indexes p
    depth = 0
    for j, ch in enumerate(rest):
        depth += {"(": 1, ")": -1}.get(ch, 0)
        if depth == 0:
            if "[" in rest[1:j]:
                return False   # the operand is an element of an array
            if ")" in rest[j + 1:len(tail)]:
                return _grouped(code, start)
            return True
    return "[" not in rest   # `(T*)(p + 0x10)`: the arithmetic is inside the operand's parentheses


def offset_spans(code: str) -> list[int]:
    """The offsets in `code` (masked) of each offset form through a cast (a byte array, arithmetic on a cast to a
    typed or a byte pointer, a member's address cast and then indexed or offset) that the metric counts."""
    found = set(member_offset_spans(code))
    for rx in (BYTE_INDEX, TYPED_OFFSET, BYTE_ARITH):
        for m in rx.finditer(code):
            if _cast_form_counts(code, m.start(), m.end()):
                found.add(m.start())
    return sorted(found)


BYTE_NAME = re.compile(rf"\b{BYTE_TYPE}\s*\*\s*(?:const\s+)?([A-Za-z_]\w*)\s*[=,);]")
_DECLARED_BEFORE = re.compile(rf"{BYTE_TYPE}\s*\**\s*$")


def byte_local_spans(text: str) -> list[int]:
    """The offsets in `text` (one function: its head and body, masked) of each use of a byte-pointer parameter or
    local with a constant offset that the metric counts: `u8* self` and `*(u32*)(self + 0x10)` or `self[0x10]`."""
    found = []
    for name in sorted(set(BYTE_NAME.findall(text))):
        rx = re.compile(rf"(?<![\w.>]){re.escape(name)}\s*(?:[+-]\s*({NUMBER})(?![.\w])|\[\s*({NUMBER})\s*\])")
        for m in rx.finditer(text):
            if not is_offset_constant(m.group(1) or m.group(2)):
                continue
            if _DECLARED_BEFORE.search(text[max(0, m.start() - 40):m.start()]):
                continue   # `char name[0x80];`
            found.append(m.start())
    return found


_PARAMS = re.compile(r"([A-Za-z_]\w*)\s*(?:=[^,()]*)?(?=\s*[,)])")
_HELPER_ADD = re.compile(rf"{BYTE_CAST}\s*\(?\s*([A-Za-z_]\w*)\s*\)?\s*[+-]\s*([A-Za-z_]\w*)\b(?!\s*(?:[(\[.]|->))")


def offset_helper_spans(head: str, body: str) -> list[int]:
    """The offsets in `body` where a function (its head, its body; masked) adds one of its parameters to a cast of
    another to a byte pointer: `*reinterpret_cast<T*>(reinterpret_cast<char*>(base) + offset)`. Whether the function
    is a helper (inline, of the file) is the caller's to decide."""
    open_ = head.find("(")
    params = set(_PARAMS.findall(head[open_:])) if open_ >= 0 else set()
    return [m.start() for m in _HELPER_ADD.finditer(body)
            if m.group(1) in params and m.group(2) in params and m.group(1) != m.group(2)]


# ---------------------------------------------------------------------------------------------------- spellings
# Every spelling of a steering keyword or directive, one definition for the batch screen (tools/match_batch.py
# FORBIDDEN, which a model's candidate may not add) and tools/fakematch.py (its barrier and volatile kinds). Each
# reads code with comments and strings masked; DIRECTIVE needs line continuations joined first (joined()).
#   asm, __asm, __asm__: Clang takes all three as the inline-asm keyword
ASM = r"\b(?:__)?asm(?:__)?\b"
#   volatile, __volatile, __volatile__
VOLATILE = r"\b(?:__)?volatile(?:__)?\b"
#   __attribute__((...)) and __attribute((...)), [[...]], __declspec(...)
ATTRIBUTE = r"\b__attribute(?:__)?\b|\[\[|\b__declspec\b"
#   #pragma, the _Pragma("...") operator, Microsoft's __pragma(...)
PRAGMA = r"#\s*pragma\b|\b_Pragma\b|\b__pragma\b"
#   a directive, by `#` or its digraph `%:` or trigraph `??=` at the start of a line, other than a project include
#   (`#include "..."`): a #define can rename a keyword (`#define U union`) or paste one together (`a##sm`), a #if
#   hide text from the screen, a #line move what fakematch attributes
DIRECTIVE = r'^[ \t]*(?:#|%:|\?\?=)(?![ \t]*include[ \t]*")'
#   the alternative tokens a text needs only to spell `#`, `{`, `}`, `[`, `]` past a screen: <% %> %: <: :> and the
#   trigraphs (`<::` is `<` and `::`, not a digraph)
DIGRAPH = r"<%|%>|%:|<:(?!:[^:>])|:>|\?\?[=/'()!<>\-]"
#   the two lexical forms the masking (tools/fakematch.py strip_comments) reads as other than the compiler does, so
#   that code after them on the line is masked: a raw string literal R"x(...)x" (it may hold a quote) and a digit
#   separator, 1'000 (read as the start of a character literal)
RAW_STRING = r'\b(?:u8|u|U|L)?R"'
DIGIT_SEPARATOR = r"\b\d\w*'"


def joined(code: str) -> str:
    """`code` with its line continuations (a backslash ending a line) joined, as the compiler joins them before it
    reads a directive."""
    return re.sub(r"\\[ \t]*\r?\n", "", code)


# ---------------------------------------------------------------------------------------------------- stores
_SIZEOF = re.compile(r"\bsizeof\s*\((?:[^()]|\((?:[^()]|\([^()]*\))*\))*\)")
_SIZE_WORDS = re.compile(r"\b(?:u8|u16|u32|u64|s8|s16|s32|s64|size_t|int|unsigned|long|uptr|uintptr_t)\b")


def call_arguments(code: str, open_paren: int) -> list[str]:
    """The arguments of the call whose `(` is at `open_paren`, split at the top-level commas."""
    out, depth, cur = [], 0, ""
    for ch in code[open_paren + 1:]:
        if ch in "([{":
            depth += 1
        elif ch in ")]}":
            if depth == 0:
                break
            depth -= 1
        if ch == "," and depth == 0:
            out.append(cur.strip())
            cur = ""
        else:
            cur += ch
    out.append(cur.strip())
    return out


def constant_size(size: str) -> bool:
    """Whether a __builtin_memcpy or __builtin_memset size is a constant: integer literals and `sizeof` only (a
    fixed-size store, which the compiler turns into plain loads and stores). A size that reads a variable, a
    template parameter among them, is a block copy: a call of memcpy or memset in the original too."""
    rest = _SIZE_WORDS.sub(" ", _SIZEOF.sub(" ", size))
    rest = re.sub(NUMBER, " ", rest)
    return bool(size.strip()) and not re.search(r"[A-Za-z_]", rest)
