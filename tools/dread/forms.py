# PARTLY FROZEN (owner, 2026-12-15, friction audit B55): the screen-only parts (offset_forms' TABLE_CALL, TYPED_TABLE
# and RETYPED_CALL, TOKEN_KINDS and token_forms, and their helpers) serve tools/match_batch.py, which does not run
# (owner, 2026-12-04): no further screen spellings or reviews until API runs resume. The metric parts that
# tools/fakematch.py uses (METRIC_KINDS, offset_spans, byte_local_spans, offset_helper_spans) stay maintained.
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

The token forms (TOKEN_KINDS, token_forms; review finding R2-9, 2026-12-10) are the screen's alone, not the metric's:
steering spellings read on tokens after preprocessed() (trigraphs, continuations, comments, digraphs), so that
spacing, a named constant, the constant first, a lambda, an integer type in place of a byte pointer, a builtin, a
library type or a macro of the project's headers does not hide them. Since the review of #1177: universal character
names in identifiers, a typed local or alias made from a pointer cast and then indexed or stepped by a constant, a
pointer or array alias, an array view (`T(*)[N]`, `T(&)[N]`), `std::next` on a cast, and a cast type written with
decltype, typeof or a pointer trait. Since the second review of #1177: the typed-local tracking counts a local made
from a cast of an object (`this`, `self`, a pointer to a class), not of a `void*`, an allocator's result or a
pointer member (VIEWED_MEMORY: memory the function was handed, viewed as its element type), and counts `p[k]` and
`p++` on it besides a constant step; a cast chosen by a conditional initialiser; `(&r)[4]` and a local made from a
member's address and stepped; a pointer to member made from a cast; `std::array` and `std::span` over a cast; a cast
passed to a function of the text that steps its parameter, or a call of one that returns a cast, then stepped; and
an object read as another class through a C-style cast or a reinterpret_cast followed by `->` or `.`
(MEMBER_THROUGH_CAST; a static_cast is a checked downcast and is not counted). What text cannot show (an address worked out in
a narrow integer, a cast inside a function the candidate calls) needs the compiler (the plan's step 2, not built).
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


def byte_local_offsets(code: str, handed: frozenset[str] | set[str] = frozenset()) -> int:
    """Uses of a byte-pointer local with a constant offset: `u8* b = (u8*)p; *(u32*)(b + 0x10)` or `b[0x10]`,
    an offset cast in two steps. A local made only from casts of a `void*`, an allocator's result or a pointer
    member is a view of memory the function was handed (`const u8* b = static_cast<const u8*>(data); b[1]`), not
    counted."""
    n = 0
    viewed = _viewing_locals(code, handed)
    for name in set(BYTE_LOCAL.findall(code)) - viewed:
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


def offset_forms(code: str, handed: frozenset[str] | set[str] = frozenset()) -> dict[str, int]:
    """How many of each hidden offset form a (masked) text has (the screen's count). `handed`: the `void*`
    parameters that hold handed memory (_declarations)."""
    return {"an offset through a byte array": len(BYTE_INDEX.findall(code)),
            "an offset through pointer arithmetic": len(TYPED_OFFSET.findall(code)),
            "an offset from a member's address": len(member_offset_spans(code)),
            # not narrowed by `handed`: a byte pointer of a void* indexed by a constant is refused as on main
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


TRIGRAPHS = {"??=": "#", "??/": "\\", "??'": "^", "??(": "[", "??)": "]", "??!": "|", "??<": "{", "??>": "}",
             "??-": "~"}


def _ucn(m: re.Match) -> str:
    code = int(m.group(1) or m.group(2), 16)
    ch = chr(code) if code < 0x110000 else "_"
    return ch if re.fullmatch(r"\w", ch, re.A) else "_"


def preprocessed(text: str, strip_comments) -> str:
    """The text as the compiler's first phases leave it, for the token forms below: trigraphs replaced, line
    continuations joined, comments and string contents blanked (`strip_comments`, tools/fakematch.py's), and the
    digraphs spelled as the tokens they are (`<:` is `[`, `%>` is `}`; `<::` not followed by `:` or `>` is `<` and
    `::`). The counts of DIGRAPH and the like are taken on the text as written; this is for the rest."""
    for tri, rep in TRIGRAPHS.items():
        text = text.replace(tri, rep)
    code = strip_comments(joined(text))
    # a universal character name in an identifier is the character it names: `volatile`
    code = re.sub(r"\\u([0-9a-fA-F]{4})|\\U([0-9a-fA-F]{8})", _ucn, code)
    code = re.sub(r"%:%:", "##", code)
    code = re.sub(r"<:(?!:[^:>])", "[", code)
    return code.replace(":>", "]").replace("<%", "{").replace("%>", "}").replace("%:", "#")


# `>>` is two tokens, as C++11 reads it closing two template argument lists (`<std::add_pointer_t<u32>>`).
TOKEN = re.compile(r"[A-Za-z_]\w*|0[xX][0-9a-fA-F]+[uUlL]*|\d[\w.]*|::|->|&&|\|\||<<|\S")

# Builtins that are plain library functions under another name (the tree's own uses: math, strings, operator
# new and delete, the floating-point comparisons). Every other __builtin_ is a hint or an effect no source line
# of the game would write by hand (expect, assume, unreachable, prefetch, launder, bit_cast, offsetof, the
# target intrinsics): one of TOKEN_KINDS. __builtin_memcpy/memset/memmove are "an untyped store".
_MATH = r"(?:fabs|sqrt|floor|ceil|fmax|fmin|round|trunc|sin|cos|tan|asin|acos|atan2?|exp2?|log(?:2|10)?|pow|fmod|" \
        r"copysign|nan|huge_val|inf|lround|lrint|rint|nearbyint|hypot|cbrt|remainder)[fl]?"
HONEST_BUILTIN = re.compile(rf"__builtin_(?:{_MATH}|strlen|strcmp|strncmp|strcpy|strncpy|strchr|strstr|memcmp|"
                            r"operator_new|operator_delete|isnan|isinf|isfinite|isnormal|isunordered|isless|"
                            r"islessequal|isgreater|isgreaterequal|islessgreater|signbit[fl]?|abs|labs|llabs|"
                            r"va_start|va_end|va_arg|va_copy|va_list|mem(?:cpy|set|move))$")
# Words that reach `volatile` or an atomic access through the library or another keyword.
LIBRARY_ATOMIC = {"_Atomic", "atomic_thread_fence", "atomic_signal_fence", "atomic_ref", "atomic_flag",
                  "atomic_load", "atomic_store", "atomic_exchange", "atomic_load_explicit", "atomic_store_explicit",
                  "atomic_fetch_add", "atomic_fetch_sub", "atomic_fetch_and", "atomic_fetch_or",
                  "atomic_compare_exchange_weak", "atomic_compare_exchange_strong", "kill_dependency",
                  "memory_order", "memory_order_relaxed", "memory_order_consume", "memory_order_acquire",
                  "memory_order_release", "memory_order_acq_rel", "memory_order_seq_cst", "add_volatile",
                  "add_volatile_t", "add_cv", "add_cv_t", "launder"}
# Spellings of an attribute, an alignment, a no-alias mark or an inlining hint that are not `__attribute__`.
MARK_WORDS = {"alignas", "_Alignas", "__restrict", "__restrict__", "__unaligned", "__forceinline", "__noinline__",
              "__always_inline__", "_Noreturn", "__extension__", "__label__", "register"}
INTEGER_TYPES = {"uintptr_t", "intptr_t", "uptr", "sptr", "iptr", "ptrdiff_t", "u64", "s64", "uint64_t", "int64_t",
                 "size_t", "ssize_t", "long", "unsigned", "usize", "isize", "u32", "s32", "uint32_t", "int32_t", "int",
                 "uintmax_t", "intmax_t", "ulong"}
# An integer type a pointer is converted to only to do arithmetic on its address.
ADDRESS_TYPES = {"uintptr_t", "intptr_t", "uptr", "sptr", "iptr", "ptrdiff_t"}
# Integer types wide enough to hold an address (a variable of one cast to a pointer is an address worked out).
WIDE_TYPES = ADDRESS_TYPES | {"u64", "s64", "uint64_t", "int64_t", "size_t", "ssize_t", "long", "usize", "isize",
                              "uintmax_t", "intmax_t", "ulong"}
BYTE_WORDS = {"u8", "s8", "char", "uint8_t", "int8_t", "byte"}
# Hints the standard library spells for a builtin (std::assume_aligned is __builtin_assume_aligned).
LIBRARY_HINTS = {"assume_aligned", "unreachable", "is_constant_evaluated"}
# A type written through another expression or a trait, in a cast: what it names is not on the page.
TYPEOF_WORDS = {"decltype", "__typeof__", "__typeof", "typeof", "__decltype"}
POINTER_TRAITS = {"add_pointer_t", "add_pointer", "add_lvalue_reference_t", "add_lvalue_reference",
                  "add_rvalue_reference_t", "add_rvalue_reference"}
# Iterator steps that are pointer arithmetic on a pointer argument.
STEP_CALLS = {"next", "prev", "advance"}

# Calls whose result is fresh memory: a cast of it views that memory, not an object.
ALLOCATORS = {"malloc", "calloc", "realloc", "alloca", "__builtin_alloca", "aligned_alloc", "new"}
# Type words that are not a class: a cast to a pointer to one of them is not a cast to another class.
BUILTIN_TYPES = {"void", "bool", "char", "short", "int", "long", "float", "double", "signed", "unsigned", "auto",
                 "wchar_t", "char16_t", "char32_t", "u16", "u32", "s16", "s32", "f32", "f64", "f16", "uint16_t",
                 "int16_t", "uint32_t", "int32_t", "const", "volatile", "std"} | BYTE_WORDS | INTEGER_TYPES
MEMBER_THROUGH_CAST = "a member reached through a cast of the object to another class"
ADDRESS_OFFSET = "an offset from an object's address, in any spelling"

TOKEN_KINDS = ("a compiler builtin", "an attribute, alignment or no-alias mark", "an atomic or volatile access "
               "through the library", "a conversion between a pointer and an integer", "an address written as a "
               "number", "an offset through a byte pointer, in any spelling", "arithmetic on a cast pointer",
               "an offset of a named member", "a call of an offset helper", "a macro that expands to a steering form",
               "a cast to a type written with decltype, typeof or a type trait", MEMBER_THROUGH_CAST, ADDRESS_OFFSET)
NAME = re.compile(r"[A-Za-z_]\w*")


def tokens(code: str) -> list[str]:
    return TOKEN.findall(code)


def _close(toks: list[str], i: int, open_: str = "(", close: str = ")") -> int:
    """The index of the token closing the bracket at toks[i] (len(toks) when it is not closed)."""
    depth = 0
    for j in range(i, len(toks)):
        if toks[j] == open_:
            depth += 1
        elif toks[j] == close:
            depth -= 1
            if depth == 0:
                return j
    return len(toks)


def _open(toks: list[str], i: int) -> int:
    """The index of the `(` matching the `)` at toks[i] (-1 when there is none)."""
    depth = 0
    for j in range(i, -1, -1):
        if toks[j] == ")":
            depth += 1
        elif toks[j] == "(":
            depth -= 1
            if depth == 0:
                return j
    return -1


def _type_end(toks: list[str], i: int) -> int:
    """From toks[i], a type written in a cast: its words, `::`, template arguments, `*` and `&`. The index after
    it, or i when there is none."""
    j = i
    while j < len(toks):
        t = toks[j]
        if re.fullmatch(r"[A-Za-z_]\w*", t) or t in ("::", "*", "&", "&&"):
            j += 1
        elif t == "<":
            depth = 0
            while j < len(toks):
                depth += {"<": 1, ">": -1}.get(toks[j], 0)
                j += 1
                if depth == 0:
                    break
        else:
            break
    return j


def _array_view(ty: list[str]) -> bool:
    """Whether a cast's type is a pointer or reference to an array: `u32(*)[8]`, `u32(&)[8]`."""
    return any(ty[k] == "(" and ty[k + 1] in ("*", "&") and ty[k + 2] == ")" and ty[k + 3] == "["
               for k in range(len(ty) - 3))


def _casts(toks: list[str], pointer_names: set[str] | frozenset = frozenset()) \
        -> list[tuple[int, int, list[str], int]]:
    """Each cast: (first token, last token of the cast's head, the type's tokens, where its operand starts).
    C-style `(T*)x` (a type with a `*` or `&`, one of INTEGER_TYPES, or one of `pointer_names`, the pointer
    aliases the text defines), `(T(*)[N])x`, `reinterpret_cast<T>(x)` and `static_cast<T>(x)`; `T(x)` for the
    ADDRESS_TYPES."""
    out = []
    for i, t in enumerate(toks):
        if t in ("reinterpret_cast", "static_cast") and i + 1 < len(toks) and toks[i + 1] == "<":
            end = _type_end(toks, i + 1) - 1          # the closing `>`
            if end < len(toks) and toks[end] == ">" and end + 1 < len(toks) and toks[end + 1] == "(":
                out.append((i, end, toks[i + 2:end], end + 1))
        elif t == "(":
            end = _type_end(toks, i + 1)
            ty = toks[i + 1:end]
            if ty and toks[end:end + 3] in (["(", "*", ")"], ["(", "&", ")"]) and toks[end + 3:end + 4] == ["["]:
                close = _close(toks, end + 3, "[", "]") + 1
                if toks[close:close + 1] == [")"] and close + 1 < len(toks):
                    out.append((i, close, toks[i + 1:close], close + 1))     # (T(*)[N])x
                continue
            # a type with `*` or `&`, or an integer type, followed by an operand; not a parameter list (a name
            # or `)` before the parenthesis, other than a keyword that starts an expression)
            if end < len(toks) and toks[end] == ")" and ty and ty[0] not in ("return", "sizeof", "case") \
                    and (ty[-1] in ("*", "&") or (len(ty) <= 3 and ty[-1] in INTEGER_TYPES)
                         or (len(ty) == 1 and ty[0] in pointer_names)) \
                    and end + 1 < len(toks) and re.fullmatch(r"[A-Za-z_]\w*|[(&*~!-]|0[xX]\w+|\d\w*|::",
                                                             toks[end + 1]) \
                    and not (i > 0 and re.fullmatch(r"[A-Za-z_]\w*|\)|\]|>", toks[i - 1])
                             and toks[i - 1] not in ("return", "case", "else", "do", "co_return", "throw")):
                out.append((i, end, ty, end + 1))
        elif t in ADDRESS_TYPES and i + 1 < len(toks) and toks[i + 1] == "(":
            out.append((i, i, [t], i + 1))   # uintptr_t(p): a functional cast
        elif t in pointer_names and i + 1 < len(toks) and toks[i + 1] == "(" and toks[i - 1:i] not in (["."], ["->"]):
            out.append((i, i, [t], i + 1))   # P(self) with `using P = u32*`: a functional cast (fourth review)
    return out


def _cast_end(toks: list[str], start: int, op: int) -> int:
    """The index after a cast's operand: the parentheses of `reinterpret_cast<T>(x)` (an index after them applies
    to the cast's value), the unary expression after `(T)` (an index there applies to the operand)."""
    if toks[start] in ("reinterpret_cast", "static_cast") or toks[start] in ADDRESS_TYPES \
            or (op == start + 1 and NAME.fullmatch(toks[start])):          # a functional cast, `P(x)`
        return _close(toks, op) + 1
    return _operand_end(toks, op)


def _operand_end(toks: list[str], i: int) -> int:
    """The index after the unary expression starting at toks[i]: prefix operators, a cast, a parenthesized group or
    a name, then its postfix operators (calls, indexes, members)."""
    while i < len(toks) and toks[i] in ("*", "&", "-", "+", "!", "~"):
        i += 1
    if i >= len(toks):
        return i
    if toks[i] == "(":
        j = _close(toks, i) + 1
        inner = [c for c in _casts(toks[i:j]) if c[0] == 0]
        if inner:                                   # (T*)x: the cast's own operand follows
            return _operand_end(toks, j)
    elif toks[i] in ("reinterpret_cast", "static_cast", "const_cast") and i + 1 < len(toks) and toks[i + 1] == "<":
        j = _type_end(toks, i + 1)
        j = _close(toks, j) + 1 if j < len(toks) and toks[j] == "(" else j
    else:
        j = i + 1
        while j < len(toks) and toks[j] == "::" and j + 1 < len(toks):
            j += 2
    while j < len(toks):
        if toks[j] == "(":
            j = _close(toks, j) + 1
        elif toks[j] == "[":
            j = _close(toks, j, "[", "]") + 1
        elif toks[j] in (".", "->") and j + 1 < len(toks):
            j += 2
        else:
            break
    return j


EXPRESSION_WORDS = {"return", "case", "else", "do", "co_return", "throw", "sizeof", "and", "or", "not"}


def _stepped(toks: list[str], start: int, end: int) -> bool:
    """Whether the expression toks[start:end] (a cast and its operand) is indexed, or has a number or a name added
    to or taken from it, on either side, through any grouping parentheses around it."""
    while True:
        nxt = toks[end] if end < len(toks) else ""
        prev = toks[start - 1] if start > 0 else ""
        if nxt in ("[", "+", "-", "+=", "-="):
            return True
        if prev in ("+", "-") and start > 1 and re.fullmatch(r"[\w)\]]+", toks[start - 2]):
            return True
        if nxt == ")" and prev == "(" and not (start > 1 and re.fullmatch(r"[A-Za-z_]\w*|\)|\]|>", toks[start - 2])
                                               and toks[start - 2] not in EXPRESSION_WORDS):
            start, end = start - 1, end + 1           # grouping parentheses: look outside them
            continue
        return False


def _is_byte(ty: list[str]) -> bool:
    words = [t for t in ty if t not in ("const", "volatile", "std", "::", "signed", "unsigned", "*", "&")]
    return len(words) == 1 and words[0] in BYTE_WORDS and ty[-1] in ("*", "&")


def _without_static_asserts(toks: list[str]) -> list[str]:
    """The tokens with each `static_assert(...)` left out: a layout check (`__builtin_offsetof(T, m) == 0x18`)
    states a member's offset, it does not reach memory by one."""
    out, i = [], 0
    while i < len(toks):
        if toks[i] == "static_assert" and i + 1 < len(toks) and toks[i + 1] == "(":
            i = _close(toks, i + 1) + 1
            continue
        out.append(toks[i])
        i += 1
    return out


def _in_call(toks: list[str], k: int) -> bool:
    """Whether toks[k] is inside the arguments of a call (or a subscript) opened before it in `toks`."""
    stack = []
    for j in range(k):
        if toks[j] in ("(", "["):
            stack.append(toks[j] == "[" or (j > 0 and bool(re.fullmatch(r"[A-Za-z_]\w*|>", toks[j - 1]))
                                             and toks[j - 1] not in EXPRESSION_WORDS))
        elif toks[j] in (")", "]") and stack:
            stack.pop()
    return any(stack)


def _top_level_casts(operand: list[str]) -> list[tuple[int, int, list[str], int]]:
    """The casts of an operand that are not inside a call's arguments (`f((u64)n * 4)` converts no address)."""
    return [c for c in _casts(operand) if not _in_call(operand, c[0])]


def _aliases(toks: list[str]) -> tuple[set[str], set[str]]:
    """The pointer aliases (`using P = u32*;`, `typedef u32* P;`, a pointer trait) and the array aliases
    (`using A = u32[8];`, `typedef u32 A[8];`) a text defines."""
    pointers, arrays = set(), set()
    for i, t in enumerate(toks):
        if t not in ("using", "typedef"):
            continue
        end = i + 1
        while end < len(toks) and toks[end] not in (";", "{", "}"):
            end += 1
        body = toks[i + 1:end]
        if t == "using":
            if len(body) < 3 or not NAME.fullmatch(body[0]) or body[1] != "=":
                continue
            name, ty = body[0], body[2:]
        else:
            if body and body[-1] == "]" and "[" in body:
                k = body.index("[")
                if k > 0 and NAME.fullmatch(body[k - 1]):
                    arrays.add(body[k - 1])
                continue
            if len(body) < 2 or not NAME.fullmatch(body[-1]):
                continue
            name, ty = body[-1], body[:-1]
        if ty[-1] in ("*", "&") or set(ty) & POINTER_TRAITS:
            pointers.add(name)
        elif ty[-1] == "]":
            arrays.add(name)
    return pointers, arrays


def _constant(tok: str) -> bool:
    """A non-zero number, or a name spelled as a constant (`kOffset`, `OFFSET_A`)."""
    return bool(re.fullmatch(r"0[xX][0-9a-fA-F]*[1-9a-fA-F][0-9a-fA-F]*[uUlL]*|[1-9]\d*[uUlL]*|k[A-Z]\w*|"
                             r"[A-Z][A-Z0-9_]+", tok))


def _declarations(toks: list[str], handed: frozenset[str] | set[str] = frozenset()) \
        -> tuple[set[str], dict[str, str]]:
    """The names a text declares as `void*` that hold memory the function was handed, and the names it declares
    as a pointer to a class with that class's name (`UnkFoo* self` -> {"self": "UnkFoo"}).

    A `void*` parameter is handed memory only when it is in `handed`: a parameter of the function being screened
    that the text it replaces or a declaration shown gives that type (match_batch.handed_parameters; fourth
    review of #1177). Any other `void*` parameter (of a helper or a lambda the text defines, or of a first draft
    with no declaration shown) may receive the object, and is counted as the object. A `void*` local is handed
    memory unless it is set from the object (below)."""
    voids, classes, params = set(), {}, []
    for i, t in enumerate(toks):
        if not NAME.fullmatch(t) or toks[i + 1:i + 2] not in ([","], [")"], ["="], [";"]) or toks[i - 1:i] != ["*"]:
            continue
        j = i - 1
        while j >= 0 and (toks[j] in ("*", "&", "const", "volatile", "::") or NAME.fullmatch(toks[j])):
            j -= 1
        words = [w for w in toks[j + 1:i] if w not in ("*", "&", "const", "volatile", "::", "std")]
        if words == ["void"]:
            if toks[i + 1] in (",", ")"):
                params.append(t)
            else:
                voids.add(t)
        elif len(words) == 1 and words[0] not in BUILTIN_TYPES and words[0] not in EXPRESSION_WORDS:
            classes[t] = words[0]
    for name in params:
        if name in handed and params.count(name) == 1 and name not in voids:
            voids.add(name)
        else:
            voids.discard(name)
            classes.setdefault(name, "")           # a parameter that may receive the object
    # A pointer set from the object carries the object (third review of #1177, S1): `void* v = self;` (or
    # `v = (void*)this;`, `void* v = &self->a;`) makes `(u32*)v` a cast of the object, not of handed memory. A
    # `void*` stays handed memory only as a parameter (the signature is the original's: match_batch refuses a
    # changed one) or when set from a call, a member or another such pointer.
    changed = True
    while changed:
        changed = False
        for name, source in _pointer_settings(toks):
            if name in classes or name not in voids and not _is_pointer_name(toks, name):
                continue
            core = _core(source)
            if core[:1] == ["&"]:
                core = core[1:]
                k = _member_chain_end(core, 0)
                core = core[:1] if k == len(core) and k > 1 else core
            if _operand_kind(core, voids - {name}, classes) == "object":
                classes[name] = classes.get(core[0], "") if core else ""
                voids.discard(name)
                changed = True
    return voids, classes


def _pointer_settings(toks: list[str]) -> list[tuple[str, list[str]]]:
    """(name, the tokens it is set from) for each `name = value` (a declaration's initialiser or an assignment)
    whose value ends at the `;` or `,` of its statement."""
    out = []
    for i, t in enumerate(toks):
        if t != "=" or i == 0 or not NAME.fullmatch(toks[i - 1]) or toks[i - 2:i - 1] in (["."], ["->"]):
            continue
        depth, j = 0, i + 1
        while j < len(toks):
            if toks[j] in ("(", "[", "{"):
                depth += 1
            elif toks[j] in (")", "]", "}"):
                if depth == 0:
                    break
                depth -= 1
            elif toks[j] in (";", ",") and depth == 0:
                break
            j += 1
        if j > i + 1:
            out.append((toks[i - 1], toks[i + 1:j]))
    return out


def _is_pointer_name(toks: list[str], name: str) -> bool:
    """Whether the text declares `name` as a pointer (`T* name`, `auto* name`, `auto name = ...` of a pointer is
    not told apart and does not count)."""
    return any(t == name and toks[i - 1:i] == ["*"] for i, t in enumerate(toks) if i > 0)


def _core(operand: list[str]) -> list[str]:
    """An operand without the parentheses around it and a leading `*`."""
    while len(operand) >= 2 and operand[0] == "(" and _close(operand, 0) == len(operand) - 1:
        operand = operand[1:-1]
    while operand[:1] == ["*"]:
        operand = operand[1:]
    while len(operand) >= 2 and operand[0] == "(" and _close(operand, 0) == len(operand) - 1:
        operand = operand[1:-1]
    return operand


def _operand_kind(operand: list[str], voids: set[str], classes: dict[str, str]) -> str:
    """What a cast converts: "object" (`this`, `self`, a pointer to a class), "void" (a name declared `void*`),
    "alloc" (an allocator's result), "member" (a member's value, which is itself a pointer), or "other". A cast to
    `void*` on the way is looked through: `(T*)(void*)self` converts the object."""
    core = _core(operand)
    if not core:
        return "other"
    first = [c for c in _casts(core) if c[0] == 0]
    if first and [w for w in first[0][2] if w not in ("const", "volatile")] == ["void", "*"]:
        _, _, _, op = first[0]
        return _operand_kind(core[op:_cast_end(core, 0, op)], voids, classes)
    if len(core) == 1 and core[0] in voids:
        return "void"                              # before `self`: a `void* self` is handed memory
    if core in (["this"], ["self"]) or (len(core) == 1 and core[0] in classes):
        return "object"
    if core[0] in ALLOCATORS or core[:2] == ["operator", "new"] or (
            NAME.fullmatch(core[0]) and re.search("alloc", core[0], re.I) and core[1:2] == ["("]):
        return "alloc"
    if len(core) >= 3 and len(core) % 2 == 1 and NAME.fullmatch(core[0]) and \
            all(core[k] in (".", "->") and NAME.fullmatch(core[k + 1]) for k in range(1, len(core), 2)):
        return "member"
    return "other"


def _after_groups(toks: list[str], start: int, end: int) -> str:
    """The token after the expression toks[start:end], looking outside any grouping parentheses around it."""
    while True:
        nxt = toks[end] if end < len(toks) else ""
        prev = toks[start - 1] if start > 0 else ""
        if nxt == ")" and prev == "(" and not (start > 1 and re.fullmatch(r"[A-Za-z_]\w*|\)|\]|>", toks[start - 2])
                                               and toks[start - 2] not in EXPRESSION_WORDS):
            start, end = start - 1, end + 1
            continue
        return nxt


def _initialiser_start(toks: list[str], start: int) -> int:
    """For a cast inside a conditional initialiser (`T* p = c ? (T*)x : nullptr`), the index of the token after
    the `=`; else start."""
    depth, j, ternary = 0, start - 1, False
    while j >= 0:
        t = toks[j]
        if t in (")", "]"):
            depth += 1
        elif t in ("(", "["):
            if depth == 0:
                return start
            depth -= 1
        elif depth == 0:
            if t in (";", "{", "}", ","):
                return start
            if t == "?":
                ternary = True
            elif t == "=" and ternary:
                return j + 1
        j -= 1
    return start


def _assigned_name(toks: list[str], start: int) -> str | None:
    """The variable a cast at toks[start] initialises or is assigned to (`T* p = (T*)x`, `auto p = ...`,
    `T (&a)[8] = *reinterpret_cast<...>(x)`, `T* p = c ? (T*)x : y`), or None (a member, a comparison, anything
    else)."""
    start = _initialiser_start(toks, start)
    k = start - 1
    if toks[k:k + 1] == ["*"]:
        k -= 1                                     # `= *cast`: a reference bound to the object
    if k < 1 or toks[k] != "=" or toks[k - 1] in ("=", "!", "<", ">", "+", "-", "*", "/", "%", "&", "|", "^"):
        return None
    j = k - 1
    while j >= 0 and toks[j] == "]":
        j = _open_bracket(toks, j) - 1
    if j >= 0 and toks[j] == ")":
        j -= 1
    if j >= 0 and NAME.fullmatch(toks[j]) and not (j > 0 and toks[j - 1] in (".", "->")):
        return toks[j]
    return None


def _open_bracket(toks: list[str], i: int) -> int:
    depth = 0
    for j in range(i, -1, -1):
        if toks[j] == "]":
            depth += 1
        elif toks[j] == "[":
            depth -= 1
            if depth == 0:
                return j
    return -1


def token_forms(code: str, macros: dict[str, str] | None = None, helpers: set[str] | frozenset = frozenset(),
                handed: frozenset[str] | set[str] = frozenset()) -> dict[str, int]:
    """How many of each TOKEN_KINDS form a preprocessed text (preprocessed()) has: spellings found on tokens, not on
    the text, so that spacing, a named constant, the constant first, a helper, a lambda or an alias of `std::` does
    not hide them. `macros` maps a macro name of the project's headers to the steering kind its expansion has
    (steering_macros); `helpers` names the offset helpers the file or its headers define (offset_helpers);
    `handed` the `void*` parameters that hold handed memory (_declarations)."""
    toks = _without_static_asserts(tokens(code))
    n = dict.fromkeys(TOKEN_KINDS, 0)
    wide_names = set()   # names declared with a pointer-sized integer type: `u64 a = ...`, `uintptr_t base`
    byte_names = set()
    pointer_aliases, array_aliases = _aliases(toks)
    casts = _casts(toks, pointer_aliases)
    voids, classes = _declarations(toks, handed)
    kinds = {start: _operand_kind(toks[op:_cast_end(toks, start, op)], voids, classes) for start, _, _, op in casts}
    steppers, returners = _own_functions(toks)
    own_types = {toks[k + 1] for k, w in enumerate(toks[:-2]) if w in ("struct", "class", "union")
                 and NAME.fullmatch(toks[k + 1]) and toks[k + 2] in ("{", ":", "final")}
    for i, t in enumerate(toks):
        nxt = toks[i + 1] if i + 1 < len(toks) else ""
        prev = toks[i - 1] if i > 0 else ""
        if (t.startswith("__builtin_") and not HONEST_BUILTIN.match(t)) or t.startswith(("__c11_", "__arm_")) \
                or (t in LIBRARY_HINTS and (prev == "::" or nxt in ("(", "<"))):
            n["a compiler builtin"] += 1
        # `(decltype(x)*)p`: a C-style cast whose type is spelled through an expression
        if t in TYPEOF_WORDS and prev == "(" and nxt == "(" \
                and not (i > 1 and re.fullmatch(r"[A-Za-z_]\w*|\)|\]|>", toks[i - 2])
                         and toks[i - 2] not in EXPRESSION_WORDS):
            j = _close(toks, i + 1) + 1
            while j < len(toks) and toks[j] in ("*", "&", "const", "volatile"):
                j += 1
            if j < len(toks) and toks[j] == ")" and j > _close(toks, i + 1) + 1:
                n["a cast to a type written with decltype, typeof or a type trait"] += 1
        # std::next(cast, n), std::advance(cast, n): pointer arithmetic on a cast
        if t in STEP_CALLS and prev == "::" and nxt == "(":
            args = toks[i + 2:_close(toks, i + 1)]
            if any(c[2] and (c[2][-1] == "*" or c[2][-1] in pointer_aliases) for c in _casts(args, pointer_aliases)):
                n["arithmetic on a cast pointer"] += 1
        if (t == "[" and nxt == "[") or t in MARK_WORDS:
            n["an attribute, alignment or no-alias mark"] += 1
        if t in LIBRARY_ATOMIC or (t == "atomic" and (nxt == "<" or prev == "::")):
            n["an atomic or volatile access through the library"] += 1
        if t == "bit_cast":
            n["a conversion between a pointer and an integer"] += 1
        if t in ("offsetof", "__builtin_offsetof"):
            n["an offset of a named member"] += 1
        if t in helpers and nxt in ("(", "<"):
            n["a call of an offset helper"] += 1
        if macros and t in macros:
            n["a macro that expands to a steering form"] += 1
        if t in WIDE_TYPES and re.fullmatch(r"[A-Za-z_]\w*", nxt) and nxt not in INTEGER_TYPES:
            wide_names.add(nxt)
        # a byte pointer made from a cast: `u8* b = (u8*)self;`, `auto* b = reinterpret_cast<char*>(p);`
        if t == "*" and re.fullmatch(r"[A-Za-z_]\w*", nxt) and toks[i + 2:i + 3] == ["="] \
                and (prev in BYTE_WORDS or prev == "auto") and toks[i + 3:i + 4] in (["("], ["reinterpret_cast"],
                                                                                   ["static_cast"]) \
                and kinds.get(i + 3) not in VIEWED_MEMORY:
            byte_names.add(nxt)
        # a cast passed to a function the text defines that steps its parameter (`Get((u32*)self)` where `Get`
        # returns `p[4]`), or a call of one that returns a pointer cast, then stepped (`As<u32>(self)[4]`)
        if (t in steppers or t in returners) and nxt in ("(", "<") and not _defines(toks, i) \
                and toks[i - 1:i] not in (["."], ["->"]):
            k = _type_end(toks, i + 1) if nxt == "<" else i + 1
            if toks[k:k + 1] == ["("]:
                close = _close(toks, k)
                args = toks[k + 1:close]
                if (t in returners and _after_groups(toks, i, close + 1) in ("[", "+", "-")) or (
                        t in steppers and any(c[2] and c[2][-1] in ("*", "&") and c[2][0] != "void"
                                              and _operand_kind(args[c[3]:_cast_end(args, c[0], c[3])], voids,
                                                                classes) not in VIEWED_MEMORY
                                              for c in _casts(args, pointer_aliases) if not _in_call(args, c[0]))):
                    n["a call of an offset helper"] += 1
        # `(&r)[4]`, `(&self->a) + 2`: an address stepped by a constant
        if t == "(" and nxt == "&" and not (prev and re.fullmatch(r"[A-Za-z_]\w*|\)|\]|>", prev)
                                            and prev not in EXPRESSION_WORDS):
            k = _member_chain_end(toks, i + 2)
            if k > i + 2 and toks[k:k + 1] == [")"] and _constant_step(toks, k) in ("index", "step"):
                n[ADDRESS_OFFSET] += 1
        # std::span over a cast: `std::span<u32>((u32*)self, 6)[4]`
        if t == "span" and nxt in ("<", "(", "{"):
            k = _type_end(toks, i + 1) if nxt == "<" else i + 1
            if toks[k:k + 1] in (["("], ["{"]):
                args = toks[k + 1:_close(toks, k, toks[k], ")" if toks[k] == "(" else "}")]
                if any(c[2] and c[2][-1] == "*" and c[2][0] != "void"
                       and _operand_kind(args[c[3]:_cast_end(args, c[0], c[3])], voids, classes)
                       not in VIEWED_MEMORY for c in _casts(args, pointer_aliases)):
                    n["arithmetic on a cast pointer"] += 1
    for i, t in enumerate(toks):
        if t in byte_names and toks[i + 1:i + 2] in (["+"], ["-"], ["["]) and toks[i - 1:i] != ["*"]:
            n["an offset through a byte pointer, in any spelling"] += 1
    typed_names = set()   # locals and aliases made from a pointer cast: `auto p = reinterpret_cast<u32*>(self)`
    address_names = set()   # locals made from a member's address: `u32* p = &self->a`
    for i, t in enumerate(toks):
        if t == "=" and toks[i + 1:i + 2] == ["&"] and i > 0 and NAME.fullmatch(toks[i - 1]) \
                and toks[i - 2:i - 1] in (["*"], ["&"]):
            k = _member_chain_end(toks, i + 2)
            if k > i + 2 and toks[k:k + 1] in ([";"], [","]):
                address_names.add(toks[i - 1])
    for start, _, ty, op in casts:
        end = _cast_end(toks, start, op)
        operand = toks[op:end]
        kind = kinds[start]
        if set(ty) & TYPEOF_WORDS or set(ty) & POINTER_TRAITS:
            n["a cast to a type written with decltype, typeof or a type trait"] += 1
            continue
        if any(ty[k] == "::" and ty[k + 1] == "*" for k in range(len(ty) - 1)):
            n[ADDRESS_OFFSET] += 1   # a pointer to member made from a cast: `reinterpret_cast<u32 T::*>(8)`
            continue
        view = _array_view(ty) or (len(ty) == 2 and ty[0] in array_aliases and ty[1] in ("*", "&")) \
            or ("array" in ty and ty[-1] in ("*", "&"))
        if view:
            n["arithmetic on a cast pointer"] += 1   # an array laid over an object: its index is an offset
            continue
        if "(" in ty:
            continue   # a function pointer type: RETYPED_CALL and TABLE_CALL read those
        pointer = ty[-1] == "*" or ty[-1] in pointer_aliases
        reference = ty[-1] == "&"
        if pointer and ty[0] != "void" and kind not in VIEWED_MEMORY:
            name = _assigned_name(toks, start)
            if name:
                typed_names.add(name)
        # ((UnkBar*)self)->x, reinterpret_cast<UnkBar*>(this)->x: the object read as another class (a static_cast
        # is the language's checked conversion, a downcast, and is not counted; nor is a view struct the text itself
        # defines, which the first-draft screen's view rules govern: placeholder names, no second view of a class)
        words = [w for w in ty if w not in ("const", "volatile", "::", "std", "*", "&")]
        if (pointer or reference) and toks[start] != "static_cast" and kind == "object" and len(words) == 1 \
                and words[0] not in BUILTIN_TYPES and words[0] not in pointer_aliases and words[0] not in own_types \
                and words[0] != classes.get(_core(operand)[0] if _core(operand) else "", "") \
                and _after_groups(toks, start, end) == ("->" if pointer else "."):
            n[MEMBER_THROUGH_CAST] += 1
        if not pointer and not reference and (toks[start] == "reinterpret_cast" or set(ty) & ADDRESS_TYPES):
            n["a conversion between a pointer and an integer"] += 1   # only a pointer converts so
        if pointer and 1 <= len(operand) <= 3 and re.fullmatch(r"0[xX][0-9a-fA-F]+[uUlL]*|[1-9]\d*[uUlL]*",
                                                                 operand[-1]):
            n["an address written as a number"] += 1
        if pointer and ({w for k, w in enumerate(operand) if w in wide_names and not _in_call(operand, k)}
                        or any(c[2][-1] not in ("*", "&") and "(" not in c[2] for c in _top_level_casts(operand))):
            n["a conversion between a pointer and an integer"] += 1   # an address worked out as an integer
        if _is_byte(ty):
            if _stepped(toks, start, end) or (reference and toks[start - 1:start] == ["&"]):
                n["an offset through a byte pointer, in any spelling"] += 1
        elif pointer and ty[0] != "void" and _stepped(toks, start, end):
            n["arithmetic on a cast pointer"] += 1
    # a typed local made from a cast of an object (not of a `void*`, an allocator's result or a pointer member),
    # then indexed or stepped: `p[4]`, `p[k]`, `*(p + 4)`, `p += 4`, `p++`, `std::next(p, 4)`; a local made from a
    # member's address, then indexed or stepped by a constant: `u32* p = &self->a; p[2]`
    for i, t in enumerate(toks):
        if t not in typed_names and t not in address_names or toks[i - 1:i] in (["."], ["->"]):
            continue
        if i > 0 and NAME.fullmatch(toks[i - 1]) and toks[i - 1] not in EXPRESSION_WORDS:
            continue                                   # a declaration of another variable of the name
        step = _constant_step(toks, i)
        if t in typed_names:
            if not step and (toks[i + 1:i + 3] in (["+", "+"], ["-", "-"])     # TOKEN reads `++` as two `+`
                             or toks[max(0, i - 2):i] in (["+", "+"], ["-", "-"])
                             or (toks[i + 1:i + 2] == ["["] and toks[i + 2:i + 4] != ["0", "]"])):
                step = "variable"
            if step and (t not in byte_names or step == "call"):   # a byte pointer's index is counted above
                n["arithmetic on a cast pointer"] += 1
        elif step:
            n[ADDRESS_OFFSET] += 1
    return n


VIEWED_MEMORY = ("void", "alloc", "member")   # a cast of these views memory the text was handed (narrow tracking)


def _viewing_locals(code: str, handed: frozenset[str] | set[str] = frozenset()) -> set[str]:
    """The names a text sets only from casts of a handed `void*`, an allocator's result or a pointer member."""
    toks = tokens(code)
    voids, classes = _declarations(toks, handed)
    seen: dict[str, set[str]] = {}
    for i, t in enumerate(toks):
        if t == "=" and i > 0 and NAME.fullmatch(toks[i - 1]) and toks[i - 2:i - 1] not in (["."], ["->"]):
            rest = toks[i + 1:]
            first = [c for c in _casts(rest) if c[0] == 0]
            kind = _operand_kind(rest[first[0][3]:_cast_end(rest, 0, first[0][3])], voids, classes) if first \
                else "other"
            seen.setdefault(toks[i - 1], set()).add(kind)
    return {name for name, ks in seen.items() if ks <= set(VIEWED_MEMORY)}


def _member_chain_end(toks: list[str], i: int) -> int:
    """From toks[i], a name reached through `.` and `->` (`r`, `self->a`, `obj.base.x`): the index after it, or i
    when there is none or it ends in a call or an index (an element's address is the element's own)."""
    if i >= len(toks) or not NAME.fullmatch(toks[i]) or toks[i] in EXPRESSION_WORDS:
        return i
    j = i + 1
    while j + 1 < len(toks) and toks[j] in (".", "->") and NAME.fullmatch(toks[j + 1]):
        j += 2
    return i if toks[j:j + 1] in (["("], ["["]) else j


def _defines(toks: list[str], i: int) -> bool:
    """Whether the name at toks[i] is a function's definition or declaration, not a call: its parameter list is
    followed by `{`, `;` after `const`/`noexcept`, or the name follows a type."""
    k = _type_end(toks, i + 1) if toks[i + 1:i + 2] == ["<"] else i + 1
    if toks[k:k + 1] != ["("]:
        return False
    j = _close(toks, k) + 1
    while j < len(toks) and toks[j] in ("const", "noexcept", "override"):
        j += 1
    return toks[j:j + 1] == ["{"]


def _own_functions(toks: list[str]) -> tuple[set[str], set[str]]:
    """The functions a text defines that step a pointer parameter by a constant (`u32 Get(u32* p) { return p[4];
    }`: a cast passed to one is an offset taken in another place), and those that return a pointer cast (`T*
    As(void* p) { return (T*)p; }`: a call of one is a cast in another place)."""
    steppers, returners = set(), set()
    for i, t in enumerate(toks):
        if not NAME.fullmatch(t) or t in EXPRESSION_WORDS or t in ("if", "while", "for", "switch", "catch") \
                or not _defines(toks, i) or toks[i - 1:i] in (["."], ["->"]):
            continue
        k = _type_end(toks, i + 1) if toks[i + 1:i + 2] == ["<"] else i + 1
        close = _close(toks, k)
        params = toks[k + 1:close]
        pointers = {params[m] for m in range(1, len(params)) if NAME.fullmatch(params[m])
                    and params[m - 1] == "*" and params[m + 1:m + 2] in ([","], [")"], [])}
        j = close + 1
        while toks[j] != "{":
            j += 1
        body = toks[j:_close(toks, j, "{", "}") + 1]
        for c in _casts(body):
            if c[0] > 0 and body[c[0] - 1] == "return" and c[2] and c[2][-1] in ("*", "&") and c[2][0] != "void":
                returners.add(t)
        if any(w in pointers and body[m - 1] not in (".", "->") and _constant_step(body, m) in ("index", "step")
               for m, w in enumerate(body)):
            steppers.add(t)
    return steppers, returners


def _constant_step(toks: list[str], i: int) -> str:
    """How the name at toks[i] is indexed or stepped by a constant: "index" (`p[4]`), "step" (`p + 4`, `p += 4`,
    `4 + p`), "call" (`std::next(p, 4)`), or ""."""
    after = toks[i + 1:i + 5] + [""] * 4
    if after[0] == "[" and _constant(after[1]) and after[2] == "]":
        return "index"
    if after[0] in ("+", "-") and (_constant(after[1]) or (after[1] == "=" and _constant(after[2]))):
        return "step"
    if i > 1 and toks[i - 1] == "+" and _constant(toks[i - 2]):
        return "step"
    if i > 2 and toks[i - 1] == "(" and toks[i - 2] in STEP_CALLS and after[0] == "," and _constant(after[1]):
        return "call"
    return ""


DEFINE = re.compile(r"^[ \t]*#[ \t]*define[ \t]+([A-Za-z_]\w*)(\([^)]*\))?[ \t]*(.*)$", re.M)


def steering_macros(texts, strip_comments, steering: re.Pattern) -> dict[str, str]:
    """name -> why, for every macro the texts (#define lines; continuations joined) define whose expansion has a
    steering form: a match of `steering` (the screen's keyword patterns), a TOKEN_KINDS form, or another such
    macro. A candidate that writes the macro's name writes the form."""
    bodies = {}
    for text in texts:
        for m in DEFINE.finditer(strip_comments(joined(text))):
            bodies[m.group(1)] = m.group(3)
    found: dict[str, str] = {}
    for name, body in bodies.items():
        if steering.search(body):
            found[name] = "a steering keyword"
        elif any(token_forms(body).values()):
            found[name] = next(k for k, v in token_forms(body).items() if v)
    changed = True
    while changed:
        changed = False
        for name, body in bodies.items():
            if name not in found and any(t in found for t in tokens(body)):
                found[name] = "another such macro"
                changed = True
    return found


_FUNCTION_HEAD = re.compile(r"\b([A-Za-z_]\w*)\s*(?:<[^<>;{}]*>)?\s*\(([^;{}()]*)\)\s*(?:const\s*)?\{")


def offset_helpers(code: str) -> set[str]:
    """Names of the functions (and lambdas assigned to a name) a preprocessed text defines whose body adds a
    parameter to, or indexes by a parameter, a pointer cast to bytes or to another type: `At<T>(self, 0x40)`."""
    out = set()
    for m in _FUNCTION_HEAD.finditer(code):
        params = set(re.findall(r"([A-Za-z_]\w*)\s*(?:=[^,]*)?(?=,|$)", m.group(2)))
        if not params or m.group(1) in ("if", "while", "for", "switch", "catch", "return", "sizeof", "decltype"):
            continue
        depth = 0
        start = j = m.end() - 1
        while j < len(code):
            depth += {"{": 1, "}": -1}.get(code[j], 0)
            j += 1
            if depth == 0:
                break
        bt = tokens(code[start:j])
        for s, _, ty, op in _casts(bt):
            end = _cast_end(bt, s, op)
            if ty[-1] in ("*", "&") and _stepped(bt, s, end) and set(bt[max(0, s - 3):end + 4]) & params:
                out.add(m.group(1))
    return out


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
