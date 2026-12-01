#!/usr/bin/env python3
"""The sub-families of the generated reflection sources (src/reflection/*.cpp), for the sampled read.

A generated family counts toward the headline only after a sampled read passes (CLAUDE.md, "Purpose and
completion"). The reflection family is several shapes of very different difficulty, so it is read as
sub-families (owner, 2026-11-29; docs/reference.md, "Decisions made"). Membership is computed here from the
generated text, per function, by the first rule below that applies; every function of a src/reflection/
object is in exactly one sub-family. Per function and not per file or class, because a file holds several
classes of different shapes and a class's `refl_AddFields` can register functions by address while its
`refl_Equals` is one plain line; a function is read, and counted, on its own text.

  reflection-other       not a function of a class the file describes with a class macro: the name check.py's
                         cache gives it is neither `T::refl_<Role>` nor `CClass::CClass<T::refl_Description>`
                         for a T that a column-0 `DREAD_REFLECTED_...(T` line of the file names (type getters,
                         pointer and collection type descriptors, functions still named by address).
  reflection-undeclared  T's class macro is not DREAD_REFLECTED_DECLARED_CLASS or
                         DREAD_REFLECTED_DECLARED_ROOT_CLASS: no header declares the class to its source, so
                         its functions sit in a namespace and its fields at bare offsets.
  reflection-functions   the class is declared, and the function's own text registers a reflected function or a
                         property (DREAD_REFLECTED_FUNCTION..., DREAD_REFLECTED_...PROPERTY, AddReflectedFunction).
  reflection-open        a placeholder is in reach of the function's own text: in the text itself, in a
                         declaration it names, or in a type such a declaration names (below).
  reflection-declared    the rest: the class is declared, and nothing in reach is a placeholder.

A function's own text is its definition (`... T::refl_<Role>(...) { ... }`); for the two functions the class
macro makes (T::refl_GetClass and the descriptor constructor) it is the macro's line and the class's
`struct T::refl_Description { ... };`. A function whose definition is not found is judged on its file.

In reach: each identifier of the text is looked up in the source and the headers it includes (under include/
and beside the source, followed through their own includes). A macro's definition is text of the same step.
Step 1 is the declarations of those identifiers: a struct, class, union or enum's whole block, and the
statement that declares a function, member, variable or alias of that name (not a constructor, a destructor
or a member defined out of its class, which the type's block has, and not the statements inside a function's body). Step 2 is the blocks of the types
that the step-1 statements name (the type of a member the text names, the return and parameter types of a
function it calls). A class's inherited members are its members, so every type block reached brings the blocks
of its base classes, all the way up (the coordinator's review of #729); the types of the members inside a
block are not followed. A string DREAD_REFLECTED_FIELD_OF names a type by is looked up as the source does, in
src/reflection/ReflectedTypes.h (the statement after the comparison with that name). Lookups are by name
only, with no scopes or overloads, so a name two headers declare brings both: the rule errs towards
reflection-open.

Placeholder here (OPEN): `fn_<addr>`, an `Unk...` name other than UnkNoArg, `field_...`, `unk_...`,
`g_unk_...`, `vf_<slot>` (tools/progress.py's PLACEHOLDER); any other name that carries an offset (`pad_0x40`,
`attrs_0x70`); an `asm(...)` label; and a cast to a byte pointer plus a constant (tools/fakematch.py's
offset cast). Comments and the contents of strings do not count.

Usage: python tools/refl_families.py [--version 2.1.0]                      # the sub-families: functions, bytes
       python tools/refl_families.py --census                               # placeholders in reach, by how far
       python tools/refl_families.py --why <file.cpp> <function name>       # one function's sub-family and why
       python tools/refl_families.py --sample reflection-declared --seed N [--count 20]   # a read's sample
"""

from __future__ import annotations

import argparse
import json
import random
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

import fakematch  # noqa: E402
import progress  # noqa: E402

DIR = "reflection"
SUBFAMILIES = {
    "reflection-declared": "class declared to its source, no function registration, no placeholder in reach",
    "reflection-open": "class declared, a placeholder in the function's text or in a declaration it uses",
    "reflection-functions": "class declared, registers reflected functions or properties (invokers by address)",
    "reflection-undeclared": "class not declared to its source (namespace form, fields at bare offsets)",
    "reflection-other": "not a described class's function (type getters and descriptors, names by address)",
}
DEPTH = 2

OPEN = re.compile(progress.PLACEHOLDER.pattern + r"|\b[A-Za-z_]\w*_0x[0-9a-fA-F]+\w*|\b(?:asm|__asm__)\s*\("
                  r"|" + fakematch.PATTERNS["offset-cast"].pattern)
_REGISTERS = re.compile(r"\bDREAD_REFLECTED_FUNCTION\w*|\bDREAD_REFLECTED_\w*PROPERTY\b|\bAddReflectedFunction\b")
_CLASS_MACRO = re.compile(r"^(DREAD_REFLECTED_\w+)\(\s*([^,()]+?)\s*[,)]", re.M)
_DECLARED = ("DREAD_REFLECTED_DECLARED_CLASS", "DREAD_REFLECTED_DECLARED_ROOT_CLASS")
_COMMENT_OR_STRING = re.compile(r"//[^\n]*|/\*.*?\*/|\"(?:\\.|[^\"\\\n])*\"|'(?:\\.|[^'\\\n])*'", re.S)
_DIRECTIVE = re.compile(r"^[ \t]*#(?:[^\n\\]|\\\n|\\[^\n])*", re.M)   # with its continuation lines
_DEFINE = re.compile(r"[ \t]*#[ \t]*define[ \t]+(\w+)(\([^)]*\))?")
_INCLUDE = re.compile(r"^[ \t]*#[ \t]*include[ \t]+\"([^\"]+)\"", re.M)
_TYPE_HEAD = re.compile(r"(?<![<,])(?<![<,]\s)\b(?:struct|class|union|enum(?:\s+class|\s+struct)?)\s+"   # not a template parameter
                        r"(?:\w+\s*::\s*)*(\w+)\b[^;{}()]*\{")
_IDENT = re.compile(r"[A-Za-z_]\w*")
_BEFORE_PAREN = re.compile(r"([A-Za-z_]\w*)\s*(?:<[^()<>]*>)?\s*\(")
_LAST_NAME = re.compile(r"([A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*)*(?::\s*\d+\s*)?(?:=.*)?$", re.S)
_USING = re.compile(r"^using\s+(\w+)\s*=")
_SPECIFIERS = re.compile(r"template\s*<[^{}()]*>|\b(?:public|private|protected)\s*:(?!:)"
                         r"|\b(?:explicit|inline|constexpr|virtual|static)\b|\w+\s*(?:<[^()<>]*>)?\s*::|~")
_SCOPE = re.compile(r"(?:template\s*<[^{}]*>\s*)?(?:(?:inline\s+)?namespace\b|extern\b[^()]*$"
                    r"|(?:typedef\s+)?(?:struct|class|union|enum)\b[^()]*$)", re.S)
_LABEL = re.compile(r"\b(?:asm|__asm__|__attribute__)\s*\((?:[^()]|\((?:[^()]|\([^()]*\))*\))*\)")
_FIELD_OF = re.compile(r"\bDREAD_REFLECTED_FIELD_OF\s*\(\s*\"((?:\\.|[^\"\\\n])*)\"")
_NOT_A_NAME = frozenset(
    "if else for while do switch case default return sizeof alignof decltype static_assert typeid throw new delete "
    "operator asm __asm__ __attribute__ defined noexcept alignas static_cast const_cast reinterpret_cast dynamic_cast "
    "void bool char short int long float double unsigned signed auto const constexpr static inline extern virtual "
    "explicit typename template struct class union enum namespace using typedef public private protected friend "
    "override final volatile mutable this nullptr true false u8 u16 u32 u64 s8 s16 s32 s64 f32 f64".split())


def strip(text: str) -> str:
    """`text` with comments and the contents of strings and character literals blanked; offsets kept."""
    return _COMMENT_OR_STRING.sub(lambda m: re.sub(r"[^\n]", " ", m.group(0)), text.replace("\r\n", "\n"))


def open_tokens(code: str) -> list[str]:
    """The placeholders (OPEN) in `code` (already stripped)."""
    return [re.sub(r"\s+", "", m.group(0)) for m in OPEN.finditer(code)]


def _close(code: str, i: int) -> int:
    """The offset just past the brace that closes the one at `i` (the end of the text when none does)."""
    depth = 0
    for m in re.compile(r"[{}]").finditer(code, i):
        depth += 1 if m.group(0) == "{" else -1
        if depth == 0:
            return m.end()
    return len(code)


def declarations(text: str) -> tuple[dict[str, list[tuple[bool, str]]], dict[str, str], list[str]]:
    """What a header (or a source) declares, by name: ({name: [(is a type, declaration text)]},
    {macro: its definition}, [the files it includes]). A struct, class, union or enum is its whole block; any
    other statement (cut at `;`, `{` and `}` outside parentheses) is filed under the name before its first
    parameter list, else under the last name before `=`, `[` or its end. The statements inside a function's
    body are not declarations (its head, up to the `{`, is)."""
    code = strip(text)
    macros = {}
    for m in _DIRECTIVE.finditer(code):
        d = _DEFINE.match(m.group(0))
        if d:
            macros[d.group(1)] = m.group(0)[d.end():].replace("\\\n", " \n")
    includes = _INCLUDE.findall(_COMMENT_OR_STRING.sub(
        lambda m: m.group(0) if m.group(0).startswith('"') else " ", text.replace("\r\n", "\n")))
    code = _DIRECTIVE.sub(lambda m: re.sub(r"[^\n]", " ", m.group(0)), code)
    decls: dict[str, list[tuple[bool, str]]] = {}
    for m in _TYPE_HEAD.finditer(code):
        decls.setdefault(m.group(1), []).append((True, code[m.start():_close(code, m.end() - 1)]))
    start = depth = 0
    scopes: list[bool] = []   # per open brace: does it hold declarations (a type, a namespace) or a body?
    for i, ch in enumerate(code):
        depth += (ch == "(") - (ch == ")")
        if ch in ";{}" and depth <= 0:
            depth = 0
            chunk = code[start:i].strip()
            start = i + 1
            body = not all(scopes)
            if ch == "{":
                scopes.append(bool(_SCOPE.match(chunk)))
            elif ch == "}" and scopes:
                scopes.pop()
            if not chunk or body or (ch == "{" and scopes[-1]):
                continue   # inside a function's body nothing is declared that a text can name; a type is its block
            m = _USING.match(chunk)
            named = _LABEL.sub(" ", chunk).rstrip()   # `T object asm("label")` declares `object`
            call = None if m else next((c for c in _BEFORE_PAREN.finditer(named) if c.group(1) not in _NOT_A_NAME), None)
            if call and (not _SPECIFIERS.sub("", named[:call.start(1)]).strip()
                         or named[:call.start(1)].rstrip().endswith("::")):
                continue   # no type before the name: a constructor or destructor (its type's block has it), a macro's
                #            use; `T::name(`: a member's definition out of its class, which the class's block declares
            name = m.group(1) if m else call.group(1) if call else None
            if name is None:
                m = _LAST_NAME.search(named)
                name = m.group(1) if m and m.group(1) not in _NOT_A_NAME else None
            if name:
                decls.setdefault(name, []).append((False, chunk))
    return decls, macros, includes


class Headers:
    """The declarations visible to a source: its own file-scope text and the headers it includes, read once."""

    def __init__(self, root: Path = ROOT):
        self.root = root
        self._parsed: dict[Path, tuple] = {}
        self._closure: dict[Path, frozenset[Path]] = {}
        self._types: dict[str, str] | None = None
        self._sources: dict[Path, tuple] = {}
        self.decls: dict[str, list[tuple[Path, bool, str]]] = {}   # name -> (file, is a type, declaration)
        self.macros: dict[str, list[tuple[Path, str]]] = {}
        self._facts: dict[str, tuple[list[str], frozenset[str]]] = {}

    def parsed(self, path: Path) -> tuple:
        if path not in self._parsed:
            text = path.read_text(encoding="utf-8", errors="replace") if path.is_file() else ""
            self._parsed[path] = declarations(text)
            for name, found in self._parsed[path][0].items():
                self.decls.setdefault(name, []).extend((path, kind, d) for kind, d in found)
            for name, body in self._parsed[path][1].items():
                self.macros.setdefault(name, []).append((path, body))
        return self._parsed[path]

    def facts(self, text: str) -> tuple[list[str], frozenset[str]]:
        """(its placeholders, its identifiers) of a declaration's text, worked out once."""
        if text not in self._facts:
            self._facts[text] = (open_tokens(text), frozenset(_IDENT.findall(text)) - _NOT_A_NAME)
        return self._facts[text]

    def source(self, src: Path, raw: str) -> tuple[str, str, list]:
        """(text, stripped text, its class macros) of a source, worked out once per path."""
        if src not in self._sources or self._sources[src][0] is not raw:
            text = raw.replace("\r\n", "\n")
            code = strip(text)
            self._sources[src] = (raw, text, code, list(_CLASS_MACRO.finditer(code)))
        return self._sources[src][1:]

    def resolve(self, name: str, beside: Path) -> Path | None:
        for base in (beside.parent, self.root / "include", self.root / "src", self.root / "src" / DIR):
            if (base / name).is_file():
                return (base / name).resolve()
        return None

    def visible(self, src: Path) -> frozenset[Path]:
        """`src` and every header it reaches."""
        if src not in self._closure:
            given, src = src, src.resolve()
            seen, todo = {src}, [src]
            while todo:
                p = todo.pop()
                for inc in self.parsed(p)[2]:
                    q = self.resolve(inc, p)
                    if q is not None and q not in seen:
                        seen.add(q)
                        todo.append(q)
            self._closure[given] = self._closure[src] = frozenset(seen)
        return self._closure[src]

    def type_named(self, name: str) -> str:
        """The statement src/reflection/ReflectedTypes.h returns for a type's name ("" when it lists none)."""
        if self._types is None:
            self._types = {}
            p = self.root / "src" / DIR / "ReflectedTypes.h"
            text = p.read_text(encoding="utf-8", errors="replace") if p.is_file() else ""
            for m in re.finditer(r"name\s*==\s*\"((?:\\.|[^\"\\\n])*)\"\s*\)\s*([^;]*;)", text):
                self._types[m.group(1)] = m.group(2)
        return self._types.get(name, "")


def reach(text: str, raw: str, src: Path, headers: Headers, depth: int = DEPTH) -> list[tuple[int, str, str]]:
    """The placeholders in reach of a function's own text (`text`, stripped; `raw`, the same span unstripped,
    for the type names DREAD_REFLECTED_FIELD_OF gives as strings): [(step, token, the name that led to it)],
    step 0 being the text itself. `depth` 0 looks at the text alone, 1 at the declarations it names too, 2
    (the rule) at the types those name as well; the census tries each."""
    found = [(0, t, "") for t in open_tokens(text)]
    visible = headers.visible(src)
    extra = [(n, headers.type_named(n)) for n in _FIELD_OF.findall(raw)] if depth else []
    found += [(1, t, n) for n, s in extra for t in open_tokens(s)]
    seen: set[tuple[str, bool]] = set()
    seen_macros: set[str] = set()
    layer = [text] + [t for _, t in extra if t]
    for step in range(1, min(depth, 2) + 1):
        nxt: list[str] = []
        todo = list(layer)
        while todo:
            for name in headers.facts(todo.pop())[1]:
                if name in headers.macros:   # a macro's definition is text of the same step; its uses declare nothing
                    if name not in seen_macros:
                        seen_macros.add(name)
                        for path, body in headers.macros[name]:
                            if path in visible:
                                found += [(step - 1, t, name) for t in headers.facts(body)[0]]
                                todo.append(body)
                    continue
                for path, is_type, d in headers.decls.get(name, ()):
                    if path not in visible or (step == 2 and not is_type) or (d, is_type) in seen:
                        continue
                    seen.add((d, is_type))
                    found += [(step, t, name) for t in headers.facts(d)[0]]
                    if not is_type:
                        nxt.append(d)   # the rule goes on from what a statement names, not from a type's block
                        continue
                    bases = [(name, d)]   # but a class's inherited members are its members: its bases, all the way up
                    while bases:
                        via, block = bases.pop()
                        for base in base_names(block):
                            for path2, is_type2, b in headers.decls.get(base, ()):
                                if is_type2 and path2 in visible and (b, True) not in seen:
                                    seen.add((b, True))
                                    found += [(step, t, f"{via} : {base}") for t in headers.facts(b)[0]]
                                    bases.append((base, b))
        layer = nxt
    return found


def base_names(block: str) -> list[str]:
    """The names in the base list of a struct or class's block (`class A : public ns::B<C>, D {` gives ns, B, C, D:
    by name only, as every lookup here)."""
    head = block[:block.find("{")] if "{" in block else ""
    m = re.search(r"(?<!:):(?!:)(.*)$", head, re.S)
    return [n for n in _IDENT.findall(m.group(1)) if n not in _NOT_A_NAME] if m else []


def class_of(name: str) -> tuple[str, str] | None:
    """(class, role) of a function by the name check.py's cache gives it: `T::refl_<Role>` or the descriptor
    constructor `...CClass::CClass<T::refl_Description>`; None for any other name."""
    m = re.search(r"\bCClass::CClass<\s*(.+)::refl_Description\s*>", name)
    if m:
        return m.group(1).strip(), "refl_InitClass"
    head = name.split("(")[0].strip()
    m = re.search(r"(?:^|\s)((?:[\w<>, ]|::)+?)::(refl_\w+)$", head)
    if m and not re.search(r"\bCClass::CClass<", head):
        return m.group(1).split()[-1] if "<" not in m.group(1) else m.group(1).strip(), m.group(2)
    return None


def own_text(code: str, cls: str, role: str, macro_line: tuple[int, int]) -> list[tuple[int, int]] | None:
    """The spans of `code` that are the function's own text (module docstring); None when it has no
    definition there."""
    if role in ("refl_GetClass", "refl_InitClass"):
        spans = [macro_line]
        m = re.search(r"^struct\s+" + re.escape(cls) + r"\s*::\s*refl_Description\b[^;{]*\{", code, re.M)
        if m:
            spans.append((m.start(), _close(code, m.end() - 1)))
        return spans
    rx = re.compile(r"^(?=[^\s#])[^\n;{}]*?(?<![\w:])" + re.escape(cls) + r"\s*::\s*" + re.escape(role) + r"\s*\(",
                    re.M)
    spans = []
    for m in rx.finditer(code):
        brace = code.find("{", m.end())
        semi = code.find(";", m.end())
        if brace != -1 and (semi == -1 or brace < semi):
            spans.append((m.start(), _close(code, brace)))
    return spans or None


def classify(raw: str, name: str, src: Path, headers: Headers, depth: int = DEPTH) -> tuple[str, list]:
    """(sub-family, why) of the function `name` (as check.py's cache names it) of the source `src` whose text
    is `raw`. `why` is the placeholders in reach for reflection-open and reflection-declared (empty for the
    latter), else a one-line reason."""
    raw, code, macros = headers.source(src, raw)
    who = class_of(name)
    macro = None
    if who:
        macro = next((m for m in macros if m.group(2) == who[0]), None)
    if not who or macro is None:
        return "reflection-other", ["no class macro of the file names its class" if who else "not a class's function"]
    if macro.group(1) not in _DECLARED:
        return "reflection-undeclared", [macro.group(1)]
    line_end = code.find("\n", macro.start())
    spans = own_text(code, who[0], who[1], (macro.start(), len(code) if line_end == -1 else line_end))
    if spans is None:
        spans = [(0, len(code))]   # not found: judged on its file
    text = "\n".join(code[a:b] for a, b in spans)
    m = _REGISTERS.search(text)
    if m:
        return "reflection-functions", [m.group(0)]
    found = reach(text, "\n".join(raw[a:b] for a, b in spans), src, headers, depth)
    return ("reflection-open" if found else "reflection-declared"), found


def functions(version: str):
    """(source, address, name) of each function of a src/reflection/ object in check.py's cache, a function
    once (its first symbol), sorted by address."""
    out, seen = [], set()
    for rel, entries in progress.cache_objects(version):
        if rel.parts[0] != DIR or not isinstance(entries, list) or not progress.source_of(rel).is_file():
            continue   # (an object another checkout left in the shared cache has no source here)
        for e in entries:
            a = e.get("address")
            if isinstance(a, int) and a not in seen:
                seen.add(a)
                out.append((progress.source_of(rel), a, e.get("name", "")))
    return sorted(out, key=lambda t: t[1])


def classified(version: str, depth: int = DEPTH):
    """(source, address, name, sub-family, why) of each function of functions()."""
    headers, texts = Headers(), {}
    for src, a, name in functions(version):
        if src not in texts:
            texts[src] = src.read_text(encoding="utf-8", errors="replace") if src.is_file() else ""
        fam, why = classify(texts[src], name, src, headers, depth)
        yield src, a, name, fam, why


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--version", default="2.1.0")
    ap.add_argument("--census", action="store_true",
                    help="of a declared class's functions that register nothing: placeholders in reach, by how far "
                         "the rule looks")
    ap.add_argument("--why", nargs=2, metavar=("FILE", "NAME"))
    ap.add_argument("--sample", metavar="SUBFAMILY")
    ap.add_argument("--seed", type=int)
    ap.add_argument("--count", type=int, default=20)
    ap.add_argument("--json", type=Path, help="with --sample: also write the sample here")
    args = ap.parse_args()
    if args.why:
        src = Path(args.why[0]).resolve()
        fam, why = classify(src.read_text(encoding="utf-8", errors="replace"), args.why[1], src, Headers())
        print(fam)
        for w in why[:40]:
            print("  ", w)
        return 0
    sizes = {int(r["address"], 16): int(r["size"]) for r in progress.load()}
    rows = list(classified(args.version))
    if args.sample:
        if args.seed is None:
            ap.error("--sample needs --seed")
        pool = [r for r in rows if r[3] == args.sample]
        picked = random.Random(args.seed).sample(pool, min(args.count, len(pool)))
        print(f"{len(picked)} of the {len(pool):,} functions of {args.sample}, random.Random({args.seed}).sample over "
              "them sorted by address:")
        for src, a, name, _, _ in picked:
            print(f"{src.relative_to(ROOT).as_posix()}\t{a:#x}\t{name}")
        if args.json:
            args.json.parent.mkdir(parents=True, exist_ok=True)
            args.json.write_text(json.dumps([{"file": s.relative_to(ROOT).as_posix(), "address": f"{a:#x}",
                                              "name": n} for s, a, n, _, _ in picked], indent=1), encoding="utf-8")
        return 0
    total = sum(sizes.get(a, 0) for _, a, _, _, _ in rows)
    print(f"| Sub-family of `src/{DIR}/` | Functions | Bytes | Share of the family's bytes |")
    print("|---|---|---|---|")
    for fam, what in SUBFAMILIES.items():
        mine = [r for r in rows if r[3] == fam]
        b = sum(sizes.get(r[1], 0) for r in mine)
        print(f"| `{fam}`: {what} | {len(mine):,} | {b:,} | {100 * b / max(total, 1):.2f}% |")
    print(f"| all | {len(rows):,} | {total:,} | 100.00% |")
    if args.census:
        headers, texts = Headers(), {}
        mine = [r for r in rows if r[3] in ("reflection-declared", "reflection-open")]
        size = sum(sizes.get(r[1], 0) for r in mine)
        print(f"\nOf the {len(mine):,} functions ({size:,} bytes) of a declared class that register nothing, those "
              "with a placeholder (the first one found, and the name that led to it):")
        labels = {0: "in their own text", 1: "or in a declaration it names",
                  2: "or in a type such a declaration names (the rule: these are reflection-open)"}
        for depth in (0, 1, 2):
            n = b = 0
            tokens: dict[tuple[str, str], list[int]] = {}
            for src, a, name, _, _ in mine:
                texts.setdefault(src, src.read_text(encoding="utf-8", errors="replace"))
                fam, why = classify(texts[src], name, src, headers, depth)
                if fam == "reflection-open":
                    n += 1
                    b += sizes.get(a, 0)
                    t = tokens.setdefault((why[0][1], why[0][2]), [0, 0])
                    t[0] += 1
                    t[1] += sizes.get(a, 0)
            print(f"  {labels[depth]}: {n:,} ({100 * n / max(len(mine), 1):.2f}%; {b:,} bytes, "
                  f"{100 * b / max(size, 1):.2f}%)")
            for (tok, via), (c, cb) in sorted(tokens.items(), key=lambda kv: -kv[1][1])[:10]:
                print(f"      {c:,} ({cb:,} bytes)  {tok}  (through {via or 'its own text'})")
    return 0


if __name__ == "__main__":
    sys.exit(main())
