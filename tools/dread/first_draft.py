"""The first-draft pool of tools/match_batch.py: which never-attempted functions to ask about, what a request
shows of each, and the rules that decide whether to send another batch of a size band.

Pure logic over plain data, so tools/tests/ can drive it with made-up rows and a fake listing source. The one
piece that reads the user's dump is BinaryListing; everything else takes its data as arguments.

A function is *never attempted* when data/functions has it at status U, it is not an import stub, and
drafts/INDEX.csv has no row for it. It is *ready* (tools/hubs.py --ready) when every direct callee is matched,
library or an import. It *uses a local static* when the original calls __cxa_guard_acquire: the guard of an
inline function's local static, which tools/equiv_test.py cannot settle, so a draft of it could never be
verified (--no-local-static leaves those out).

A listing source has three methods, keyed by the function's address:
  code(a) -> bytes                the original's code
  listing(a) -> str               the original's instructions, one per line, callees and globals named beside
                                  them (game-derived: it goes into the request under build/, never a tracked file)
  refs(a) -> {"calls": set[int], "imports": set[str], "globals": set[int]}
                                  what the original calls, which imports, which data it forms the address of
"""

from __future__ import annotations

import hashlib
import json
import re
from pathlib import Path

GUARD_IMPORTS = ("__cxa_guard_acquire", "__cxa_guard_release")
BAND = re.compile(r"^(\d+)-(\d+)$")
DEFAULT_PER_UNIT = 3          # functions of one unit taken together, so they share a cached prefix
DEFAULT_BAND_RATE = 0.03      # submit refuses a band whose last harvest matched less than this share


# ---------------------------------------------------------------------------------------------------- selection


def parse_band(text: str) -> tuple[int, int]:
    """'256-511' -> (256, 511): sizes in bytes of code, both ends included."""
    m = BAND.match(text.strip())
    if not m or int(m.group(1)) > int(m.group(2)):
        raise SystemExit(f"match_batch: --band {text!r}: give it as LOW-HIGH in bytes, for example 256-511")
    return int(m.group(1)), int(m.group(2))


def band_label(band: tuple[int, int] | None) -> str:
    return f"{band[0]}-{band[1]}" if band else ""


def is_import(row: dict) -> bool:
    return row["name"].startswith("<EXTERNAL>::")


def never_attempted(rows: list[dict], drafted: set[int]) -> list[dict]:
    """Rows of data/functions at status U that are no import stub and have no draft, as
    {address (int), size (int), name, subsystem}."""
    out = []
    for r in rows:
        a = int(r["address"], 16)
        size = int(r["size"])
        if r["status"] != "U" or is_import(r) or size <= 0 or a in drafted:
            continue
        out.append({"address": a, "size": size, "name": r["name"], "subsystem": r["subsystem"]})
    return out


def select(pool: list[dict], *, band: tuple[int, int] | None = None, subsystem: str | None = None,
           unit: str | None = None, unit_of=lambda a: None, ready: set[int] | None = None,
           local_static=None, skip: set[int] = frozenset(), limit: int = 30,
           per_unit: int = DEFAULT_PER_UNIT, whole_units: bool = False) -> list[dict]:
    """The functions of `pool` that pass every filter, smallest first, at most `limit` (0: all).

    `unit_of(address)` gives a function's unit as a row of data/tu_map.csv (tools/tu_map.py), or None; `unit`
    keeps one unit by its index or by a class its class_hint names. `ready`, when given, is the set to keep (--ready);
    `local_static`, when given, is a test `local_static(address) -> bool` for the functions to leave out
    (--no-local-static); it is asked only about functions every other filter keeps, since it reads the dump.

    With per_unit > 1 the functions are taken a unit at a time: the units in the order of their smallest
    function, up to per_unit of each (smallest first), so a batch holds runs of functions that share their
    unit's cached block (a request that shares nothing with its neighbours is mostly unique text, and an
    earlier tool got about 20% of its input from the cache that way).

    With whole_units the batch is cut on unit boundaries instead: the units with the most functions first (a
    unit's block is written to the cache once and read by each of its other requests, so the share a cache can
    serve grows with the functions a unit has in the batch), each whole, and a unit that would pass `limit`
    left for a later batch while a smaller one still fits. A unit larger than `limit` goes alone, whole."""
    kept = []
    for f in sorted(pool, key=lambda f: (f["size"], f["address"])):
        a = f["address"]
        if a in skip:
            continue
        if band and not band[0] <= f["size"] <= band[1]:
            continue
        if subsystem and f["subsystem"] != subsystem and not f["subsystem"].startswith(subsystem + "/"):
            continue
        u = unit_of(a)
        if unit is not None:
            hint = u.get("class_hint", "") if u else ""
            if u is None or (str(u["index"]) != unit and unit not in hint.split(";")
                             and not any(h.split("::")[-1] == unit for h in hint.split(";"))):
                continue
        if ready is not None and a not in ready:
            continue
        if local_static is not None and local_static(a):
            continue
        kept.append({**f, "unit": u["index"] if u else None})
    if whole_units:
        units: dict[object, list[dict]] = {}
        for f in kept:
            units.setdefault(f["unit"] if f["unit"] is not None else ("none", f["address"]), []).append(f)
        ordered: list[dict] = []
        for g in sorted(units.values(), key=lambda g: (-len(g), g[0]["address"])):
            if limit > 0 and ordered and len(ordered) + len(g) > limit:
                continue
            ordered += g
            if limit > 0 and len(ordered) >= limit:
                break
        return ordered
    if per_unit > 1:
        groups: dict[object, list[dict]] = {}
        for f in kept:
            groups.setdefault(f["unit"] if f["unit"] is not None else ("none", f["address"]), []).append(f)
        ordered = []
        for g in groups.values():          # dicts keep insertion order: units by their smallest function
            ordered += g[:per_unit]
        kept = ordered
    return kept if limit <= 0 else kept[:limit]


# ---------------------------------------------------------------------------------------------------- names


QUALIFIER = re.compile(r"^((?:[A-Za-z_]\w*::)*)([A-Za-z_]\w*)::~?[A-Za-z_]\w*$")


def class_of(name: str) -> str:
    """The class a function list name puts the function in (`base::CFoo::Bar` -> CFoo), else ''."""
    m = QUALIFIER.match(name.split("(")[0])
    return m.group(2) if m else ""


def placeholder(address: int) -> str:
    return f"fn_{address:x}"


def classes_named(name: str, classes: set[str]) -> list[str]:
    """The known classes a function or type name names: `CFoo::Bar`, `CFoo_Bar`, `UnkCFooView` all name CFoo.
    The longest class first, so `CFooBar` is not read as `CFoo`."""
    out = []
    for cls in sorted(classes, key=len, reverse=True):
        if re.search(rf"(?<![A-Z0-9]){re.escape(cls)}(?![a-z0-9])", name) and \
                not any(cls in o for o in out):
            out.append(cls)
    return out


def prefix_ok(cls: str, first_param_type: str, vtable_classes: set[str]) -> bool:
    """The prefix test: a name may carry class `cls` only when the function's first parameter is a pointer or
    reference to it (its `this`), or the function sits in that class's virtual table."""
    base = re.sub(r"\b(?:const|volatile|struct|class)\b|[*&\s]", "", first_param_type).split("::")[-1]
    return base == cls or cls in vtable_classes


def first_param_type(code: str, name: str) -> str:
    """The type of the first parameter of the definition of `name` in `code` ('' when it has none)."""
    m = re.search(rf"\b{re.escape(name)}\s*\(([^()]*)\)", code)
    if not m or not m.group(1).strip() or m.group(1).strip() == "void":
        return ""
    first = m.group(1).split(",")[0].strip()
    first = re.sub(r"\s*=.*$", "", first)
    t = re.sub(r"[A-Za-z_]\w*\s*$", "", first).strip()     # drop the parameter's own name
    return t or first


KEYWORDS = {"if", "for", "while", "switch", "return", "else", "do", "sizeof", "catch", "case"}
DEFINITION = re.compile(r"^[ \t]*(?:[\w:<>,*&~]+[ \t*&]+)+([A-Za-z_~][\w:~]*)[ \t]*\([^;{}]*\)[\w \t]*\{", re.M)


def top_definitions(masked: str) -> list[str]:
    """The names of the functions a (masked) text defines at namespace scope, in order."""
    out = []
    for m in DEFINITION.finditer(masked):
        depth = masked.count("{", 0, m.start()) - masked.count("}", 0, m.start())
        ns = len(re.findall(r"\bnamespace\b[^{;]*\{", masked[:m.start()]))
        if depth <= ns and m.group(1) not in KEYWORDS:
            out.append(m.group(1))
    return out


def rename_word(code: str, old: str, new: str) -> str:
    return re.sub(rf"(?<![\w:]){re.escape(old)}(?!\w)", new, code)


# ---------------------------------------------------------------------------------------------------- output cap


def max_tokens_for_size(size: int, k: int, refs: int = 0) -> int:
    """An output cap sized from the function's length: room to think (thinking counts toward max_tokens; it
    took over 12,000 tokens in half of an earlier pilot's requests, and 38 of 145 requests at the old caps were
    cut off) that grows with the instructions to account for, plus K full texts with a view struct each.
    `refs` is how many callees, globals and imports the function names: beyond four, each adds room (the
    first-draft pilot's one cut-off and its four longest answers were constructors and callers with many
    references, whose types the model has to work out one by one)."""
    insns = max(1, size // 4)
    thinking = 20_000 + 80 * insns + 1_500 * max(0, refs - 4)
    texts = k * (600 + 8 * insns)
    return int(min(64_000, max(32_000, 1.25 * (thinking + texts))))


# ---------------------------------------------------------------------------------------------------- grades


GRADE_ORDER = {"match": 0, "wrong reference": 1, "registers or order": 2, "operations": 3, "conditions": 4,
               "control flow": 5, "calls": 6}


def grade_key(row: dict) -> tuple:
    """Sort key for a compiled candidate's grade, best first: by kind of difference, then similarity, then
    fewest differing instructions."""
    try:
        sim = float(row.get("similarity") or 0)
    except ValueError:
        sim = 0.0
    try:
        differing = int(row.get("differing") or 1 << 30)
    except ValueError:
        differing = 1 << 30
    return (GRADE_ORDER.get(row.get("difference", ""), 9), -sim, differing)


def readability(masked: str) -> tuple:
    """Sort key among candidates of the same grade, most readable first: fewest pointer casts (each is a place
    where the text steps around a type), fewest types of its own, then the shortest text."""
    casts = len(re.findall(r"\b(?:reinterpret|const)_cast\b|\(\s*(?:const\s+)?[A-Za-z_][\w:<>]*\s*\*+\s*\)\s*[\w(&]",
                           masked))
    return (casts, len(NEW_STRUCT.findall(masked)), len(masked.strip()))


# The shape of a reflected function's invoker in the original's listing: the result goes through x8 (it is a
# base::reflection::UnkReflValue, 0x18 bytes), and the empty value {0, 0, kind 2, 1} is built from a
# two-word constant.
INVOKER_RESULT = re.compile(r"\bmov x\d+, x8\b")
INVOKER_KIND = re.compile(r"\bmovk x\d+, #1, lsl #32\b")
INVOKER_TWO = re.compile(r"\bmov [xw]\d+, #2\b")


def is_reflected_invoker(listing: str) -> bool:
    """Whether a listing looks like a reflected function's invoker (a setter or a call wrapper that answers the
    empty value): x8 kept as the result pointer near the start, and the constant 2 | 1 << 32 built for it."""
    head = "\n".join(listing.split("\n")[:12])
    return bool(INVOKER_RESULT.search(head) and INVOKER_KIND.search(listing) and INVOKER_TWO.search(listing))


def best_grade(rows: list[dict]) -> dict | None:
    graded = [r for r in rows if r.get("difference")]
    return min(graded, key=grade_key) if graded else None


def grade_text(row: dict | None) -> str:
    if row is None:
        return ""
    if row["difference"] == "match":
        return "match"
    return f"{row['difference']} {row['similarity']}% ({row['differing']})"


# ---------------------------------------------------------------------------------------------------- stop rules


def harvests(state: Path) -> list[dict]:
    """Every first-draft harvest summary under build/name_batch/ (harvest.json), oldest first."""
    out = []
    if state.is_dir():
        for p in state.glob("*/harvest.json"):
            try:
                h = json.loads(p.read_text(encoding="utf-8"))
            except (OSError, json.JSONDecodeError):
                continue
            if h.get("pool") == "first-draft":
                out.append({**h, "run": p.parent.name})
    return sorted(out, key=lambda h: (h.get("harvested", ""), h["run"]))


def band_gate(state: Path, band: str, threshold: float, exclude: str = "") -> tuple[bool, str]:
    """(may submit, why): a band whose last harvest kept fewer matches than `threshold` of its functions is
    closed until --force-band. A band with no harvest yet is open."""
    if not band:
        return True, "no band recorded"
    # a dry-run harvest wrote nothing and may have graded a made-up or partial result: it closes no band
    last = [h for h in harvests(state) if h.get("band") == band and h["run"] != exclude and not h.get("dry_run")]
    if not last:
        return True, f"band {band} has no harvest yet"
    h = last[-1]
    n, matched = int(h.get("functions") or 0), int(h.get("matched") or 0)
    rate = matched / n if n else 0.0
    why = (f"band {band}: the last harvest ({h['run']}) matched {matched} of {n} functions ({rate:.1%}), "
           f"threshold {threshold:.1%}")
    return rate >= threshold, why


def per_dollar(matched: int, dollars: float) -> str:
    return f"{matched / dollars:.2f} matches per dollar" if dollars > 0 else "no spend recorded"


# ---------------------------------------------------------------------------------------------------- the dump


class BinaryListing:
    """The listing source for real runs: the original's code through tools/asmdiff.py's Original (what
    tools/trymatch.py and tools/gen_lift.py read), its annotated listing through the lean kit's Binary
    (tools/batch/lean/context.py, the listing agent workers get) and what it refers to through
    tools/ref_check.py's original_refs. Needs the dump (orig/<version>/), capstone and pyelftools."""

    def __init__(self, version: str, root: Path):
        import importlib.util
        import sys
        sys.path.insert(0, str(root / "tools"))
        import asmdiff
        import ref_check
        self.ref_check = ref_check
        self.orig = asmdiff.Original(version)
        spec = importlib.util.spec_from_file_location("lean_context", root / "tools" / "batch" / "lean" / "context.py")
        ctx = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(ctx)
        if ctx.VERSION != version:
            raise SystemExit(f"match_batch: the lean kit's listing reads version {ctx.VERSION}, not {version}")
        self.binary = ctx.Binary()
        self.funcs = ctx.load_functions()
        self._refs: dict[int, dict] = {}

    def code(self, address: int) -> bytes:
        return self.orig.function(address)

    def listing(self, address: int) -> str:
        text, _ = self.binary.disasm(address, len(self.code(address)), self.funcs)
        imports = sorted(self.refs(address)["imports"])
        return text + (f"\nimports it calls or names: {', '.join(imports)}" if imports else "")

    def refs(self, address: int) -> dict:
        if address not in self._refs:
            r = self.ref_check.original_refs(self.orig, address)
            data = set(r.direct) | {t for t in r.cells.values() if t is not None}
            # a function whose address is taken (a callback, a table entry) is data here: the request has to
            # name and declare it like any global, or a text that uses it names something nothing shown declares
            self._refs[address] = {"calls": set(r.calls), "imports": set(r.imports),
                                   "globals": data - set(r.calls)}
        return self._refs[address]


# ---------------------------------------------------------------------------------------------------- reading screen
# Forms a compile-kept candidate used to hide an offset cast that tools/fakematch.py's pattern does not see
# (an earlier pilot kept all four): the screen of tools/match_batch.py refuses a candidate with more of them
# than the text it replaces. Each takes code with comments and strings masked out.

BYTE_TYPE = r"(?:const\s+)?(?:u8|s8|char|signed\s+char|unsigned\s+char|uint8_t|int8_t|std::byte|byte)"
NUMBER = r"(?:0[xX][0-9a-fA-F]+|\d+)[uUlL]*"
OPERAND = r"\(?\s*[A-Za-z_][\w.\->\[\]]*\s*\)?"
# a cast to a pointer to anything but bytes ((char*)p + 0x10 is tools/fakematch.py's offset cast, counted there)
NOT_BYTE = rf"(?!{BYTE_TYPE}\s*\*)"
CAST_TO_PTR = (rf"(?:\(\s*{NOT_BYTE}(?:const\s+)?[A-Za-z_][\w:]*(?:\s*const)?\s*\*+\s*(?:const\s*)?\)"
               rf"|(?:reinterpret|static)_cast\s*<\s*{NOT_BYTE}[^<>;]*\*\s*>)")
# ((u8*)p)[0x10], reinterpret_cast<u8*>(p)[0x10]: a byte array standing in for a member
BYTE_INDEX = re.compile(rf"(?:\(\s*{BYTE_TYPE}\s*\*\s*\)|(?:reinterpret|static)_cast\s*<\s*{BYTE_TYPE}\s*\*\s*>)"
                        rf"\s*{OPERAND}\s*\)?\s*\[\s*{NUMBER}\s*\]")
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
BYTE_ARITH = re.compile(rf"(?:\(\s*{BYTE_TYPE}\s*\*\s*\)|(?:reinterpret|static)_cast\s*<\s*{BYTE_TYPE}\s*\*\s*>)"
                        rf"\s*(?!\(?\s*&?\s*g_unk_\w+\s*\)?\s*\+\s*(?:0x10|16)\b){OPERAND}\s*\)?\s*[+-]\s*{NUMBER}\b")
# reinterpret_cast<CVector4D* (*)(CVector4D*)>(&fn_710007b518)(&v): a function called as if it were declared
# with another signature
RETYPED_CALL = re.compile(r"_cast\s*<[^;{}]*\(\s*\*\s*\)[^;{}]*>\s*\(\s*&?\s*fn_[0-9a-f]+\s*\)")


def offset_forms(code: str) -> dict[str, int]:
    """How many of each hidden offset form a (masked) text has."""
    return {"an offset through a byte array": len(BYTE_INDEX.findall(code)),
            "an offset through pointer arithmetic": len(TYPED_OFFSET.findall(code)),
            "an offset through a byte-pointer local": byte_local_offsets(code),
            "an offset through byte-pointer arithmetic": len(BYTE_ARITH.findall(code)),
            "a virtual call through an indexed table": len(TABLE_CALL.findall(code)) + len(TYPED_TABLE.findall(code)),
            "a function called through a cast to another signature": len(RETYPED_CALL.findall(code))}


NEW_STRUCT = re.compile(r"\b(struct|class|union)\s+([A-Za-z_]\w*)\s*(?::[^;{()]*)?\{")


def body_at(code: str, brace: int) -> str:
    """The text between the brace at `brace` and its match."""
    depth = 0
    for i in range(brace, len(code)):
        if code[i] == "{":
            depth += 1
        elif code[i] == "}":
            depth -= 1
            if depth == 0:
                return code[brace + 1:i]
    return code[brace + 1:]


def new_structs(code: str) -> dict[str, str]:
    """Name -> body of each struct, class or union a (masked) text defines."""
    return {m.group(2): body_at(code, m.end() - 1) for m in NEW_STRUCT.finditer(code)}


def defined_types(text: str) -> set[str]:
    """Types a (masked) text defines completely (not only declares)."""
    return {m.group(2) for m in NEW_STRUCT.finditer(text)}


def pointer_type_of(code: str, name: str) -> str:
    """The pointee type a (masked) text declares `name` with (`CFoo* self`, `const UnkBar *p`), or ''."""
    m = re.search(rf"\b([A-Za-z_][\w:]*)\s*(?:const\s*)?[*&]+\s*(?:const\s+)?{re.escape(name)}\b\s*[,)=;]", code)
    return m.group(1).split("::")[-1] if m else ""


TYPE_WORDS = {"const", "struct", "class", "unsigned", "signed", "volatile", "typename"}


def declared_types(code: str, name: str) -> set[str]:
    """Every type name a (masked) text declares a pointer or reference `name` with, anywhere in it: the pointee
    and, for a template, its arguments (`CRntVector<UnkElem>* array` gives both). All declarations count, so a
    parameter of the same name in a helper does not hide the one a cast is applied to."""
    out: set[str] = set()
    for m in re.finditer(rf"\b([A-Za-z_][\w:]*(?:\s*<[^;(){{}}]*?>)?)\s*(?:const\s*)?[*&]+\s*(?:const\s+)?"
                         rf"{re.escape(name)}\b\s*[,)=;]", code):
        out |= {w.split("::")[-1] for w in re.findall(r"[A-Za-z_][\w:]*", m.group(1))}
    return out - TYPE_WORDS


def second_views(code: str, known: str) -> list[str]:
    """`View (of Real)` for each cast to a struct the candidate defines (or to a template of it) of a pointer
    whose own type is, or is a template of, a struct the file or the headers define whole: a second view of an
    object whose layout is already written down (one earlier pilot's kept candidates did this with other member
    types). The same for a cast of the address of a member of such a struct (`View (of a member of Real)`). A
    pointer of an opaque type, or void*, may be viewed, and so may the value of a member (a pointer the struct
    holds, whose type this does not resolve) and a struct the candidate itself defines (a value's inline
    storage is read that way; a second view of its own object to reach what the first left in padding is for
    the reader to refuse)."""
    mine = set(new_structs(code))
    whole = defined_types(known) | (defined_types(code) - mine)
    out = []
    for view in mine:
        target = (rf"(?:const\s+)?(?:[A-Za-z_][\w:]*\s*<[^;(){{}}]*?\b{view}\b[^;(){{}}]*?>|{view})"
                  rf"\s*(?:const\s*)?[*&]+")
        rx = re.compile(rf"(?:\(\s*{target}\s*\)\s*\(?\s*|(?:reinterpret|static)_cast\s*<\s*{target}\s*>\s*\(\s*)"
                        rf"(&?)\s*([A-Za-z_]\w*)((?:\s*(?:->|\.)\s*\w+)*)")
        for m in rx.finditer(code):
            types = declared_types(code, m.group(2)) - {view}
            if m.group(3):
                if m.group(1):
                    out += [f"{view} (of a member of {real})" for real in types & whole]
                continue
            out += [f"{view} (of {real})" for real in types & whole]
    return sorted(set(out))


def _pointee_of_member(bodies: dict[str, str], owner: str, member: str) -> str:
    """The type a struct `owner` (among `bodies`) declares its member `member` with, without namespace, or ''."""
    body = bodies.get(owner)
    if body is None:
        return ""
    m = re.search(rf"\b([A-Za-z_][\w:]*)\s*(?:const\s*)?[*&]*\s*(?:const\s+)?{re.escape(member)}\s*(?:\[[^\]]*\]\s*)*;",
                  re.sub(r"\{[^{}]*\}", ";", body))
    return m.group(1).split("::")[-1] if m else ""


def _type_of_value(code: str, known: str, bodies: dict[str, str], expr: str) -> tuple[str, str]:
    """(the type, what it is) of the operand of a cast: a global (`&g_unk_x`, `g_unk_x`), a call's result
    (`fn_x(...)`, `Get(...)`) or a member (`self->a->b`). ('', '') when it is none of these or the type is not
    found."""
    both = code + "\n" + known
    m = re.match(r"&?\s*(g_\w+)\b", expr)
    if m:
        d = re.search(rf"\b([A-Za-z_][\w:]*)\s*(?:const\s*)?\**\s*(?:const\s+)?{re.escape(m.group(1))}\s*(?:\[[^\]]*\]\s*)?"
                      r"(?:__attribute__\s*\(\(.*?\)\)\s*)?[;=]", both)
        return (d.group(1).split("::")[-1], "a global") if d else ("", "")
    m = re.match(r"([A-Za-z_][\w:]*)\s*\(", expr)
    if m and not m.group(1).endswith("_cast"):
        name = m.group(1).split("::")[-1]
        d = re.search(rf"\b([A-Za-z_][\w:]*)\s*(?:const\s*)?[*&]+\s*(?:[A-Za-z_][\w:]*::)?{re.escape(name)}\s*\(", both)
        return (d.group(1).split("::")[-1], "a call's result") if d else ("", "")
    m = re.match(r"([A-Za-z_]\w*)((?:\s*(?:->|\.)\s*\w+)+)\s*$", expr)
    if m:
        owners = declared_types(code, m.group(1))
        for member in re.findall(r"(?:->|\.)\s*(\w+)", m.group(2)):
            owners = {t for t in (_pointee_of_member(bodies, o, member) for o in owners) if t}
        owner = sorted(owners)[0] if owners else ""
        return (owner, "a member") if owner else ("", "")
    return "", ""


def _operand_at(code: str, i: int) -> str:
    """The operand of a cast that starts at `i` (after its `(` for a named cast): up to the parenthesis that
    closes it, or to the first `->`/`)`/`;` of a C-style cast's operand."""
    depth, j = 0, i
    while j < len(code):
        c = code[j]
        if c == "(":
            depth += 1
        elif c == ")":
            if depth == 0:
                break
            depth -= 1
        elif c in ";{}" and depth == 0:
            break
        j += 1
    return code[i:j].strip()


def views_of_values(code: str, known: str) -> list[str]:
    """`View (of Real, a member)` for each cast to a struct the candidate defines of a value whose type is a
    struct the file or the headers define whole: the value of a member, the result of a call, or a global (or
    its address). second_views() sees a cast of a variable; this is the same second view reached through an
    expression. A void* or an opaque type may still be viewed."""
    mine = set(new_structs(code))
    whole = defined_types(known) | (defined_types(code) - mine)
    bodies = {**new_structs(known), **new_structs(code)}
    out = []
    for view in mine:
        target = rf"(?:const\s+)?{view}\s*(?:const\s*)?[*&]+"
        for m in re.finditer(rf"(?:reinterpret|static)_cast\s*<\s*{target}\s*>\s*\(", code):
            real, what = _type_of_value(code, known, bodies, _operand_at(code, m.end()))
            if real in whole and real != view:
                out.append(f"{view} (of {real}, {what})")
    return sorted(set(out))


DERIVED = re.compile(r"\b(?:struct|class)\s+([A-Za-z_]\w*)\s*:\s*(?:public\s+|protected\s+|private\s+)?([A-Za-z_][\w:]*)\s*\{")
PAD_FIRST = re.compile(rf"\s*{BYTE_TYPE}\s+(?:pad|unk)_\w*\s*\[")


def padded_derivations(code: str, known: str) -> list[str]:
    """`View (pads past Real)` for each struct a (masked) text derives from a struct the file or the headers
    define whole whose own members start with padding: a second view that reaches a member of the object by
    padding past the base instead of naming it in the base's layout."""
    whole = defined_types(known)
    out = []
    for m in DERIVED.finditer(code):
        base = m.group(2).split("::")[-1]
        if base in whole and PAD_FIRST.match(body_at(code, m.end() - 1)):
            out.append(f"{m.group(1)} (pads past {base})")
    return sorted(set(out))


ADDRESS_OF = re.compile(r"&\s*(?:\(\s*(?:\([^()]*\)|\w+_cast\s*<[^<>]*>\s*\([^()]*\))\s*\w+\s*\)|\w+_cast\s*<[^<>]*>\s*\([^()]*\)"
                        r"|\(\s*\w+(?:\s*(?:->|\.)\s*\w+)*\s*\)|[A-Za-z_]\w*)((?:\s*(?:->|\.)\s*\w+)+)(?!\s*(?:->|\.|\[|\())")


def address_only_members(code: str) -> list[str]:
    """`Struct::member` for each member of a struct a (masked) text defines that is a void*, a byte or a struct of
    padding only, and that the text only ever takes the address of, casting that address to another type or
    comparing it with another pointer: a member made up to give an offset a name. An embedded object of unknown
    layout whose address goes to a function as it is (its constructor, say) is not one."""
    structs = new_structs(code)
    outside = code
    for body in structs.values():
        if body:
            outside = outside.replace(body, " " * len(body), 1)
    addressed: dict[str, int] = {}
    reused: set[str] = set()   # members whose address is cast to another type or compared with another pointer
    for m in ADDRESS_OF.finditer(outside):
        last = re.findall(r"(?:->|\.)\s*(\w+)", m.group(1))[-1]
        addressed[last] = addressed.get(last, 0) + 1
        before, after = outside[:m.start()].rstrip(), outside[m.end():].lstrip()
        if (re.search(r"(?:_cast\s*<[^<>;]*>\s*\(|\(\s*(?:const\s+)?[A-Za-z_][\w:]*\s*\*+\s*\)|[!=]=)$", before)
                or re.match(r"[!=]=", after)):
            reused.add(last)
    padding_only = {n for n, b in structs.items()
                    if not re.sub(rf"\s*{BYTE_TYPE}\s+(?:pad|unk)_\w*\s*(?:\[[^\]]*\])?\s*;", "", b).strip()}
    out = []
    for name, body in structs.items():
        flat = re.sub(r"\{[^{}]*\}", ";", body)
        for m in re.finditer(r"(?:^|(?<=[;{}]))\s*((?:const\s+)?[A-Za-z_][\w:]*\s*\**)\s*([A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*)*;",
                             flat):
            kind, member = m.group(1).replace(" ", ""), m.group(2)
            if re.match(r"(?:pad|unk)_", member) or member not in reused:
                continue
            if not (kind in ("void*", "constvoid*") or re.fullmatch(BYTE_TYPE.replace(r"\s+", ""), kind)
                    or kind in padding_only):
                continue
            uses = len(re.findall(rf"(?:->|\.)\s*{re.escape(member)}\b", outside))
            if uses == addressed[member]:
                out.append(f"{name}::{member}")
    return sorted(set(out))


def member_types(body: str) -> list[str]:
    """The types of a struct body's data members in order, written so two layouts compare: a pointer is `ptr`
    whatever it points at, a name loses its namespace, an array keeps its size."""
    flat = re.sub(r"\{[^{}]*\}", ";", body)
    flat = re.sub(r"\([^()]*\)\s*(?:const\s*)?;", "();", flat)
    out = []
    for m in MEMBER.finditer(flat):
        if "(" in m.group(0):
            continue
        kind = m.group(0)[:m.start(1) - m.start(0)]
        kind = "ptr" if "*" in kind else " ".join(w.split("::")[-1] for w in kind.split() if w not in TYPE_WORDS)
        out.append(kind + "".join(re.findall(r"\[[^\]]*\]", m.group(0)[m.start(1) - m.start(0):])).replace(" ", ""))
    return out


def duplicate_structs(code: str, usable: str) -> list[str]:
    """`New (the members of Real)` for each struct a (masked) text defines with the member types, in order, of a
    struct the headers shown define (four members or more): the existing type is the one to use."""
    theirs = {name: member_types(body) for name, body in new_structs(usable).items()}
    out = []
    for name, body in new_structs(code).items():
        layout = member_types(body)
        if len(layout) < 4:
            continue
        out += [f"{name} (the members of {real})" for real, other in theirs.items() if other == layout and real != name]
    return sorted(set(out))


def empty_member_types(code: str) -> list[str]:
    """Structs a (masked) text defines with nothing in them and then uses as the type of a member or local
    (an invented member type that only gives an offset a name)."""
    out = []
    for name, body in new_structs(code).items():
        if body.strip():
            continue
        if re.search(rf"(?<![\w:]){re.escape(name)}\s+[A-Za-z_]\w*\s*(?:\[[^\]]*\]\s*)?;", code):
            out.append(name)
    return sorted(out)


MEMBER = re.compile(r"(?:^|(?<=[;{}]))\s*(?!return\b|using\b|typedef\b|static_assert\b|friend\b|public\b|private\b|"
                    r"protected\b)[A-Za-z_][\w:<>,\s*&]*?[\s*&]([A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*)*(?::\s*\d+\s*)?;")
PLACEHOLDER_MEMBER = re.compile(r"^(?:field_0x[0-9a-fA-F]+|pad_0x[0-9a-fA-F]+|unk_\w+|vf_0x[0-9a-fA-F]+)$")


def invented_names(code: str, known: str) -> list[str]:
    """Names a candidate's new types bring that nothing shown has: a type not named Unk..., or a member that is
    not a placeholder (field_0x.., pad_0x.., unk_..) and not a name the file or the headers already use. A new
    view's names are guesses unless the project already knows them."""
    words = set(re.findall(r"[A-Za-z_]\w*", known))
    out = []
    for name, body in new_structs(code).items():
        if not name.startswith("Unk") and name not in words:
            out.append(f"type {name}")
        flat = re.sub(r"\{[^{}]*\}", ";", body)          # member function bodies out
        flat = re.sub(r"\([^()]*\)\s*(?:const\s*)?;", "();", flat)
        for m in MEMBER.finditer(flat):
            member = m.group(1)
            if "(" in m.group(0) or PLACEHOLDER_MEMBER.match(member) or member in words:
                continue
            out.append(f"member {name}::{member}")
    return out


# ---------------------------------------------------------------------------------------------------- caching


def cache_share(requests: list[dict]) -> dict:
    """What share of a batch's input a cache could serve, by characters: the text up to each breakpoint is
    written the first time a request has that exact prefix and read by every later one (requests of one batch
    are not served in order, so the real share comes out lower; `cost` reports it from the API's usage).
    Returns {"input_chars", "cached_chars", "share"}."""
    seen: set[str] = set()
    total = cached = 0
    for r in requests:
        p = r["params"]
        pieces = [(b["text"], bool(b.get("cache_control"))) for b in p.get("system", [])]
        for msg in p["messages"]:
            content = msg["content"] if isinstance(msg["content"], list) else [{"text": msg["content"]}]
            pieces += [(b.get("text", ""), bool(b.get("cache_control"))) for b in content]
        prefix, read_upto = "", 0
        for text, breakpoint in pieces:
            prefix += text
            if breakpoint:
                key = hashlib.sha256(prefix.encode("utf-8")).hexdigest()
                if key in seen:
                    read_upto = len(prefix)
                seen.add(key)
        total += len(prefix)
        cached += read_upto
    return {"input_chars": total, "cached_chars": cached, "share": cached / total if total else 0.0}


def shared_units(items: list[dict]) -> dict:
    """How a batch's requests group by unit: {"requests", "shared" (requests whose unit has another request in
    the batch), "units" (units with two or more), "largest"}."""
    count: dict[object, int] = {}
    for m in items:
        if m.get("unit") is not None:
            count[m["unit"]] = count.get(m["unit"], 0) + 1
    several = [n for n in count.values() if n > 1]
    return {"requests": len(items), "shared": sum(several), "units": len(several), "largest": max(several, default=0)}


def invented_unions(code: str, usable: str) -> int:
    """How many times a (masked) text writes `union` other than to name a union type that `usable` (the
    headers a request showed, masked) defines: a definition, named or anonymous, counts; so does the name of
    a union nothing shown defines."""
    defined = set(re.findall(r"\bunion\s+([A-Za-z_]\w*)\s*\{", usable))
    n = 0
    for m in re.finditer(r"\bunion\b\s*([A-Za-z_]\w*)?\s*(.?)", code):
        if not (m.group(1) in defined and m.group(2) not in ("{", ":")):
            n += 1
    return n


STORAGE_WORDS = re.compile(r'\b(?:extern|static|inline|virtual)\b|"C"')
SPECIFIER_WORDS = ("const", "unsigned", "signed", "struct", "class", "long", "short")


def signature_key(declaration: str, name: str) -> str:
    """A declaration of a function reduced to what a definition must agree with: the return type and each
    parameter's type, without parameter names, storage words or spacing."""
    text = STORAGE_WORDS.sub(" ", " ".join(declaration.replace(";", " ").split()))
    m = re.search(rf"^(.*?)\b{re.escape(name)}\s*\((.*)\)", text)
    if not m:
        return re.sub(r"\s+", "", text)
    params = []
    for p in (m.group(2).split(",") if m.group(2).strip() not in ("", "void") else []):
        p = p.split("=")[0].strip()
        named = re.match(r"^(.*[\s*&])([A-Za-z_]\w*)$", p)
        if named and named.group(1).strip() and named.group(1).strip().split()[-1] not in SPECIFIER_WORDS:
            p = named.group(1)
        params.append(re.sub(r"\s+", "", p))
    return re.sub(r"\s+", "", m.group(1)) + "(" + ",".join(params) + ")"


def usage_share(input_tokens: int, cache_write: int, cache_read: int) -> float:
    """The share of a batch's input tokens the cache served."""
    whole = input_tokens + cache_write + cache_read
    return cache_read / whole if whole else 0.0
