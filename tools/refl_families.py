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
  reflection-open        a placeholder is in reach of the function's own text: in the text itself, in what
                         it names, or in what that brings in turn, to any depth (below).
  reflection-declared    the rest: the class is declared, and nothing in reach is a placeholder.

A function's own text is its definition (`... T::refl_<Role>(...) { ... }`); for the two functions the class
macro makes (T::refl_GetClass and the descriptor constructor) it is the macro's line and the class's
`struct T::refl_Description { ... };`. A function whose definition is not found is judged on its file.

In reach, so that the rule agrees with a strict reader (the read of 2026-11-30 in data/family_reads.csv, which
failed on what the rule then did not follow): each identifier of the text is looked up in the source and the
headers it includes (under include/ and beside the source, followed through their own includes). A macro's
definition is text of the same step. What a name brings, one step on, and what that brings, to any depth:
  - a declaration: the statement that declares a function, member, variable or alias of that name (with its
    `asm(...)` label), and the types it names (a return or parameter type, a variable's type);
  - a function a header defines (in its class's block or out of it, inline or a template): its head and body,
    and the class it is a member of; what the body names goes on, but for its own parameters and locals and
    its class's data members (in reach with the class);
  - a type: a struct, class, union or enum's whole block (with the bodies of the functions defined in it),
    the constructors and destructor a header defines for it (a temporary runs them, an object of it is built
    and destroyed by them), and the same of its base classes, all the way up (a class's inherited members are
    its members: the coordinator's review of #729), at the step the type is reached. Its data members go on:
    a member held by value (or an array of them) brings its statement, so its type and that type's members in
    turn; a pointer or reference brings only its initializer, since the pointee is not part of the object
    (code that uses the pointee names it). A type alias the block declares (`using Value = T;`,
    `typedef T Value;`, in the block or a type nested in it) is a declaration of it: it brings the types it
    names, so the alias leads to the type it stands for.
Not followed: a function's body in the source itself (the generated source's other functions are read on their
own text), a member function's name in a block (only the functions code names), and the statements inside a
function's body in its declaration (a body is followed only as above). A string DREAD_REFLECTED_FIELD_OF names a
type by is looked up as the source does, in src/reflection/ReflectedTypes.h (the statement after the comparison
with that name). Lookups are by name only, with no scopes or overloads, so a name two headers declare brings
both: the rule errs towards reflection-open.

Placeholder here (OPEN): `fn_<addr>`, an `Unk...` name other than UnkNoArg, `field_...`, `unk_...`,
`g_unk_...`, `vf_<slot>` (tools/progress.py's PLACEHOLDER), and the same names in any case (`UNK_...`, an
all-capitals macro); any other name that carries an offset (`pad_0x40`, `attrs_0x70`); an `asm(...)` label; the
headline's steering forms (tools/progress.py's STEERING, by tools/fakematch.py's detectors: an offset cast,
`volatile`, an empty block, an asm barrier, an attribute that decides inlining: `always_inline`, `noinline`,
`flatten`, a union that wraps a member or aliases one storage: `union { s32 ref_count; };`). Comments and the
contents of strings do not count.

A documented unknown is not a placeholder here (owner, 2026-12-05: "yes to the documented unknown tier"): a
member or slot data/documented_unknowns.csv lists for its class, where the text plainly ties the name to that
class (tools/dread/documented_unknowns.py, run on the whole file a declaration, block or body comes from, so its
namespaces and using-declarations count; a piece found at several places keeps only what holds at all, worked out
for every file up front, so no tie depends on which function is classified first). It does not block; --why
lists it, the census counts the functions whose reach takes in one, and --sample marks them, so the reader expects the neutral name
and its comment. The same name on another class stays a placeholder.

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
from dread import documented_unknowns as du  # noqa: E402

DIR = "reflection"
SUBFAMILIES = {
    "reflection-declared": "class declared to its source, no function registration, no placeholder in reach",
    "reflection-open": "class declared, a placeholder in the function's text or in a declaration it uses",
    "reflection-functions": "class declared, registers reflected functions or properties (invokers by address)",
    "reflection-undeclared": "class not declared to its source (namespace form, fields at bare offsets)",
    "reflection-other": "not a described class's function (type getters and descriptors, names by address)",
}
DEPTH = None   # the rule follows every step (reach)

# A placeholder name in any case (`UNK_X`, `Unk_x`, `FN_<addr>`), beside progress.PLACEHOLDER's own spellings.
_ANY_CASE = (r"(?i:\b(?:g_)?unk(?:_\w*)?\b|\bfn_[0-9a-f]{6,}\b|\bfield_(?:0x)?[0-9a-f]+\b"
             r"|\bvf_(?:0x[0-9a-f]+|\d+)\b)")
# The headline's steering forms (progress.STEERING), inlining attributes among them, by tools/fakematch.py's own
# detectors.
_STEERING = [fakematch.PATTERNS[k].pattern for k in progress.STEERING if k in fakematch.PATTERNS]
OPEN = re.compile("|".join(f"(?:{p})" for p in [progress.PLACEHOLDER.pattern, _ANY_CASE,
                                                r"\b[A-Za-z_]\w*_0x[0-9a-fA-F]+\w*",
                                                r"\b(?:asm|__asm__)\s*(?:(?:volatile|__volatile__)\s*)?\("]
                                  + _STEERING))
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
_ACCESS = re.compile(r"^\s*(?:(?:public|private|protected)\s*:(?!:)\s*)+")
_TYPE_NAME = re.compile(r"^(?:typedef\s+)?(?:struct|class|union)\s+(?:\w+\s*::\s*)*(\w+)")
_OWNER = re.compile(r"(\w+)\s*(?:<[^()<>]*>)?\s*::\s*~?\s*$")
_BRACE_INIT = re.compile(r"\)\s*(?:const\s*)?:(?!:).*[\w>]\s*$", re.S)   # `: member{...}` among a constructor's initializers
_NOT_A_MEMBER = re.compile(r"^(?:static_assert|friend|using|typedef)\b")
_NOT_A_NAME = frozenset(
    "if else for while do switch case default return sizeof alignof decltype static_assert typeid throw new delete "
    "operator asm __asm__ __attribute__ defined noexcept alignas static_cast const_cast reinterpret_cast dynamic_cast "
    "void bool char short int long float double unsigned signed auto const constexpr static inline extern virtual "
    "explicit typename template struct class union enum namespace using typedef public private protected friend "
    "override final volatile mutable this nullptr true false u8 u16 u32 u64 s8 s16 s32 s64 f32 f64".split())


def strip(text: str) -> str:
    """`text` with comments and the contents of strings and character literals blanked; offsets kept."""
    return _COMMENT_OR_STRING.sub(lambda m: re.sub(r"[^\n]", " ", m.group(0)), text.replace("\r\n", "\n"))


def open_tokens(code: str, documented: list[str] | None = None, skip: dict[int, str] | None = None) -> list[str]:
    """The placeholders (OPEN) in `code` (already stripped), and a `union` for each union that steers
    (fakematch.steering_unions; a union is no pattern alone), in the order they come. A documented unknown of
    its class (tools/dread/documented_unknowns.py) is not one; `documented` receives each as `Class::member`.
    `skip` is where they are, when the caller worked it out on the whole file the text comes from (by default,
    on `code` alone)."""
    skip = du.spans(code) if skip is None else skip
    if documented is not None:
        documented.extend(skip[k] for k in sorted(skip))
    found = [(m.start(), re.sub(r"\s+", "", m.group(0))) for m in OPEN.finditer(code) if m.start() not in skip]
    if "union" in progress.STEERING and "union" in code:
        found += [(u[0], "union") for u in fakematch.steering_unions(code)]
    return [t for _, t in sorted(found, key=lambda f: f[0])]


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


def _head(chunk: str) -> str:
    return _ACCESS.sub("", chunk).strip()


def definitions(text: str) -> list[tuple[str, str, str]]:
    """The functions `text` defines with a body, in a type's block or out of it: [(name, owner, its head and
    body)], owner being the class whose member it is ("" for a free function); a constructor's name is its
    class's, a destructor's is `~` and its class's. A constructor's head carries its initializers."""
    code = _DIRECTIVE.sub(lambda m: re.sub(r"[^\n]", " ", m.group(0)), strip(text))
    out: list[tuple[str, str, str]] = []
    owners: list[str] = []   # per open scope that holds declarations: the type's name, "" for a namespace
    i = start = paren = 0
    while i < len(code):
        ch = code[i]
        if ch in "()":
            paren += 1 if ch == "(" else -1
        elif ch in ";{}" and paren <= 0:
            paren = 0
            head = _head(code[start:i])
            if ch == "{" and _SCOPE.match(head):
                t = _TYPE_NAME.match(head)
                owners.append(t.group(1) if t else "")
            elif ch == "{":
                if _BRACE_INIT.search(head):   # an initializer `member{...}`, not the body yet
                    i = _close(code, i)
                    continue
                end = _close(code, i)
                named = _LABEL.sub(" ", head)
                call = next((c for c in _BEFORE_PAREN.finditer(named) if c.group(1) not in _NOT_A_NAME), None)
                if call:
                    before = named[:call.start(1)]
                    q = _OWNER.search(before)
                    owner = q.group(1) if q else owners[-1] if owners else ""
                    name = ("~" if before.rstrip().endswith("~") else "") + call.group(1)
                    out.append((name, owner, code[start:end].strip()))
                i = start = end
                continue
            elif ch == "}" and owners:
                owners.pop()
            start = i + 1
        i += 1
    return out


def members(block: str) -> list[tuple[str, str, str]]:
    """The data members a type's block declares, the members of the unions and types nested in it included:
    [(name, statement, what it brings)]. What a member brings is its whole statement when the object holds a
    value of its type (or an array of them), and only its initializer when it holds a pointer or reference: the
    pointee is not part of the object (code that uses it brings it). Not its member functions, nor what their
    bodies hold."""
    a, b = block.find("{"), block.rfind("}")
    code = block[a + 1:b] if a != -1 and b > a else ""
    out: list[tuple[str, str, str]] = []
    i = start = paren = 0
    while i < len(code):
        ch = code[i]
        if ch in "()":
            paren += 1 if ch == "(" else -1
        elif ch in ";{}" and paren <= 0:
            paren = 0
            head = _head(code[start:i])
            if ch == "{" and not _SCOPE.match(head):
                if "(" not in head or _BRACE_INIT.search(head):   # an initializer `x{0}`: the statement goes on
                    i = _close(code, i)
                    continue
                i = start = _close(code, i)   # a member function's body: not a member
                continue
            if ch == ";" and head and not _NOT_A_MEMBER.match(head):
                named = _LABEL.sub(" ", head)
                eq = re.search(r"(?<![=!<>])=(?!=)|\{", named)
                decl, init = (named[:eq.start()], named[eq.end():]) if eq else (named, "")
                fp = re.search(r"\(\s*[*&]\s*(\w+)\s*\)", decl)
                if fp or not (re.search(r"\boperator\b", decl)
                              or any(c.group(1) not in _NOT_A_NAME for c in _BEFORE_PAREN.finditer(decl))):
                    m = fp or _LAST_NAME.search(decl)
                    pointer = bool(fp) or bool(m and re.search(r"[*&]\s*(?:const\s+)?$", decl[:m.start(1)]))
                    out.append((m.group(1) if m else "", head, init if pointer else head))
            start = i + 1
        i += 1
    return out


_ALIAS = re.compile(r"^(?:using\s+(\w+)\s*=|typedef\b.*?(\w+)\s*(?:\[[^\]]*\]\s*)*$)", re.S)


def aliases(block: str) -> list[tuple[str, str]]:
    """The type aliases a type's block declares (`using N = T;`, `typedef T N;`), those of the unions and types
    nested in it included: [(name, statement)]. An alias in a reached block is read as a declaration of it: it
    brings the types it names, as any declaration does."""
    a, b = block.find("{"), block.rfind("}")
    code = block[a + 1:b] if a != -1 and b > a else ""
    out: list[tuple[str, str]] = []
    i = start = paren = 0
    while i < len(code):
        ch = code[i]
        if ch in "()":
            paren += 1 if ch == "(" else -1
        elif ch in ";{}" and paren <= 0:
            paren = 0
            head = _head(code[start:i])
            if ch == "{" and not _SCOPE.match(head):
                i = start = _close(code, i)   # a member function's body or an initializer: no alias in it
                continue
            if ch == ";" and head:
                m = _ALIAS.match(_LABEL.sub(" ", head).rstrip())
                if m:
                    out.append((m.group(1) or m.group(2), head))
            start = i + 1
        i += 1
    return out


_LOCAL = re.compile(r"(?:^|[;{}(,])\s*(?:(?:const|static|constexpr)\s+)*([A-Za-z_][\w:]*(?:<[^;{}()]*?>)?)"
                    r"(?:\s*[*&]+\s*|\s+)(?:const\s+)?([A-Za-z_]\w*)\s*(?=[=;,)\[{]|:(?!:))")
_NOT_A_TYPE = frozenset("return delete else case goto throw new sizeof".split())


def own_names(definition: str) -> frozenset[str]:
    """The names a function's definition declares itself, its parameters and its locals (`T name` followed by
    `=`, `;`, `,`, `)`, `[`, `{` or `:`): they name nothing outside it."""
    return frozenset(m.group(2) for m in _LOCAL.finditer(_LABEL.sub(" ", definition))
                     if m.group(1) not in _NOT_A_TYPE and m.group(2) not in _NOT_A_NAME)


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
        self.defs: dict[str, list[tuple[Path, str, str]]] = {}   # name -> (file, owner, head and body)
        self._facts: dict[str, tuple[list[str], frozenset[str], list[str]]] = {}
        self._members: dict[str, list[tuple[str, str, str]]] = {}
        self._aliases: dict[str, list[tuple[str, str]]] = {}
        self._own: dict[str, frozenset[str]] = {}
        self._doc_skip: dict[str, dict[int, str]] | None = None   # a piece of a file -> its documented unknowns

    def parsed(self, path: Path) -> tuple:
        if path not in self._parsed:
            text = path.read_text(encoding="utf-8", errors="replace") if path.is_file() else ""
            self._parsed[path] = declarations(text)
            for name, found in self._parsed[path][0].items():
                self.decls.setdefault(name, []).extend((path, kind, d) for kind, d in found)
            for name, body in self._parsed[path][1].items():
                self.macros.setdefault(name, []).append((path, body))
            for name, owner, body in definitions(text):
                self.defs.setdefault(name, []).append((path, owner, body))
        return self._parsed[path]

    def documented_pieces(self) -> dict[str, dict[int, str]]:
        """Where the documented unknowns are in each piece (a declaration, a type's block, a definition) of every
        source and header under include/ and src/ that spells a listed member, worked out once, up front, before
        any function is classified, on each whole file, whose namespaces and declarations the rule needs
        (tools/dread/documented_unknowns.py; the file's path for the pinned uses). A piece that comes from several
        places keeps only what holds at every one of them, whichever file a function reaches first."""
        if self._doc_skip is not None:
            return self._doc_skip
        self._doc_skip = {}
        names = sorted({m for ms in du.default().values() for m in ms})
        if not names:
            return self._doc_skip
        for d in ("include", "src"):
            base = self.root / d
            if not base.is_dir():
                continue
            for p in sorted(base.rglob("*")):
                if p.suffix not in du.SOURCE_SUFFIXES or not p.is_file():
                    continue
                text = p.read_text(encoding="utf-8", errors="replace")
                if not any(n in text for n in names):
                    continue
                pieces = ([piece for found in declarations(text)[0].values() for _, piece in found]
                          + [body for _, _, body in definitions(text)])
                code = _DIRECTIVE.sub(lambda m: re.sub(r"[^\n]", " ", m.group(0)), strip(text))
                found = du.spans(code, path=p.relative_to(self.root).as_posix())
                for piece in set(pieces):
                    if not any(n in piece for n in names):
                        continue
                    rel: dict[int, str] | None = None
                    i = code.find(piece)
                    while i != -1:
                        here = {o - i: v for o, v in found.items() if i <= o < i + len(piece)}
                        rel = here if rel is None else {k: v for k, v in rel.items() if here.get(k) == v}
                        i = code.find(piece, i + 1)
                    rel = rel or {}
                    if piece in self._doc_skip:
                        rel = {k: v for k, v in self._doc_skip[piece].items() if rel.get(k) == v}
                    self._doc_skip[piece] = rel
        return self._doc_skip

    def members(self, block: str) -> list[tuple[str, str, str]]:
        if block not in self._members:
            self._members[block] = members(block)
        return self._members[block]

    def aliases(self, block: str) -> list[tuple[str, str]]:
        if block not in self._aliases:
            self._aliases[block] = aliases(block)
        return self._aliases[block]

    def own_names(self, definition: str) -> frozenset[str]:
        if definition not in self._own:
            self._own[definition] = own_names(definition)
        return self._own[definition]

    def facts(self, text: str) -> tuple[list[str], frozenset[str], list[str]]:
        """(its placeholders, its identifiers, its documented unknowns) of a declaration's text, worked out once."""
        if text not in self._facts:
            documented: list[str] = []
            self._facts[text] = (open_tokens(text, documented, self.documented_pieces().get(text)),
                                 frozenset(_IDENT.findall(text)) - _NOT_A_NAME, documented)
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


def reach(text: str, raw: str, src: Path, headers: Headers, depth: int | None = DEPTH,
          first: bool = False, documented: list | None = None) -> list[tuple[int, str, str]]:
    """The placeholders in reach of a function's own text (`text`, stripped; `raw`, the same span unstripped,
    for the type names DREAD_REFLECTED_FIELD_OF gives as strings): [(step, token, the name that led to it)],
    nearest first, then by token and name (a total order, so "the first" is a function of the tree), step 0 being
    the text itself. `depth` bounds the steps (None, the rule: no bound; the census also tries 0, 1 and 2). `first` stops after the first step that finds one, which is enough to decide.
    `documented` receives the documented unknowns met on the way, as (step, `Class::member`, name), in the
    steps looked at (with `first`, up to the step that decides)."""
    found: list[tuple[int, str, str]] = []

    def take(step: int, facts: tuple, via: str) -> None:
        found.extend((step, t, via) for t in facts[0])
        if documented is not None:
            documented.extend((step, d, via) for d in facts[2])

    take(0, headers.facts(text), "")
    visible = headers.visible(src)
    own = src.resolve()
    limit = float("inf") if depth is None else depth
    extra = [(n, headers.type_named(n)) for n in _FIELD_OF.findall(raw)] if limit else []
    for n, s in extra:
        take(1, headers.facts(s), n)
    seen: set[tuple[str, str]] = set()

    def types_named(name: str):
        return [d for path, is_type, d in headers.decls.get(name, ()) if is_type and path in visible]

    def fields_of(owner: str) -> set[str]:
        """The names of the data members of `owner` and its bases."""
        out, todo, done = set(), [owner], set()
        while todo:
            t = todo.pop()
            for block in types_named(t):
                if block not in done:
                    done.add(block)
                    out.update(n for n, _, _ in headers.members(block))
                    todo.extend(base_names(block))
        return out

    def bodies(name: str, owner: str | None, step: int, via: str, nxt: list) -> None:
        """The bodies a header (not the source itself) defines for `name` (of `owner` only, when given), and the
        class each is a member of; what a body names goes on to the next step, but for its own parameters and
        locals and its class's data members (in reach with the class)."""
        for path, o, body in headers.defs.get(name, ()):
            if (owner is None or o == owner) and path in visible and path != own and ("def", body) not in seen:
                seen.add(("def", body))
                take(step, headers.facts(body), via)
                nxt.append((body, "all", headers.own_names(body) | (fields_of(o) if o else set())))
                for block in types_named(o) if o else ():
                    if ("type", block) not in seen:
                        seen.add(("type", block))
                        code_of_type(step, o, block, nxt)

    def code_of_type(step: int, name: str, block: str, nxt: list) -> None:
        """A type reached at `step`: its block, its constructors and destructor (wherever a header defines them) and
        its bases' (a class's inherited members are its members), all the way up, at that step; what its data
        members bring goes on to the next."""
        todo = [(name, name, block)]
        while todo:
            via, tname, block = todo.pop()
            take(step, headers.facts(block), via)
            nxt.extend((brings, "all", {mname}) for mname, _, brings in headers.members(block) if brings.strip())
            nxt.extend((stmt, "types", {aname}) for aname, stmt in headers.aliases(block))
            for key in (tname, "~" + tname):
                bodies(key, tname, step, f"{via}::{key}", nxt)
            for base in base_names(block):
                for b in types_named(base):
                    if ("type", b) not in seen:
                        seen.add(("type", b))
                        todo.append((f"{tname} : {base}", base, b))

    layer = [(text, "all", ())] + [(t, "all", ()) for _, t in extra if t]
    step = 0
    while layer and step < limit and not (first and found):
        step += 1
        nxt: list = []
        todo = list(layer)
        while todo:
            code, mode, skip = todo.pop()
            for name in sorted(headers.facts(code)[1]):   # a set: its order is the hash seed's, so fixed here
                if name in skip:   # a declaration's own name; a body's own names
                    continue
                if name in headers.macros:   # a macro's definition is text of the same step; its uses declare nothing
                    if ("macro", name) not in seen:
                        seen.add(("macro", name))
                        for path, body in headers.macros[name]:
                            if path in visible:
                                take(step - 1, headers.facts(body), name)
                                todo.append((body, "all", ()))
                    continue
                for path, is_type, d in headers.decls.get(name, ()):
                    key = ("type" if is_type else "decl", d)
                    if path not in visible or (mode == "types" and not is_type) or key in seen:
                        continue
                    seen.add(key)
                    if is_type:
                        code_of_type(step, name, d, nxt)
                    else:
                        take(step, headers.facts(d), name)
                        nxt.append((d, "types", {name}))   # a declaration goes on to its types, not its parameters' names
                if mode == "all":   # code that names a function brings the function's body, when a header has it
                    bodies(name, None, step, name, nxt)
        layer = nxt
    found.sort()   # nearest step, then token, then the name that led to it: the first is the same on every run
    if documented is not None:
        documented.sort()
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


def classify(raw: str, name: str, src: Path, headers: Headers, depth: int | None = DEPTH,
             first: bool = False, documented: list | None = None) -> tuple[str, list]:
    """(sub-family, why) of the function `name` (as check.py's cache names it) of the source `src` whose text
    is `raw`. `why` is the placeholders in reach for reflection-open and reflection-declared (empty for the
    latter; with `first`, those of the nearest step that has any), else a one-line reason. `documented`
    receives the documented unknowns in reach (reach()'s), for the two sub-families reach decides."""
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
    found = reach(text, "\n".join(raw[a:b] for a, b in spans), src, headers, depth, first, documented)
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
    """(source, address, name, sub-family, why, documented) of each function of functions(); `documented` is the
    documented unknowns in reach (`Class::member`, each once, sorted)."""
    headers, texts = Headers(), {}
    for src, a, name in functions(version):
        if src not in texts:
            texts[src] = src.read_text(encoding="utf-8", errors="replace") if src.is_file() else ""
        documented: list = []
        fam, why = classify(texts[src], name, src, headers, depth, first=True, documented=documented)
        yield src, a, name, fam, why, sorted({d for _, d, _ in documented})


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
        documented: list = []
        fam, why = classify(src.read_text(encoding="utf-8", errors="replace"), args.why[1], src, Headers(),
                            documented=documented)
        print(fam)
        for w in why[:40]:
            print("  ", w)
        for d in sorted(set(documented))[:40]:
            print("   documented unknown (not a placeholder):", d)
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
        for src, a, name, _, _, documented in picked:
            mark = f"\tdocumented unknown in reach: {', '.join(documented)}" if documented else ""
            print(f"{src.relative_to(ROOT).as_posix()}\t{a:#x}\t{name}{mark}")
        if args.json:
            args.json.parent.mkdir(parents=True, exist_ok=True)
            args.json.write_text(json.dumps([{"file": s.relative_to(ROOT).as_posix(), "address": f"{a:#x}",
                                              "name": n, "documented_unknowns": d} for s, a, n, _, _, d in picked],
                                            indent=1), encoding="utf-8")
        return 0
    total = sum(sizes.get(r[1], 0) for r in rows)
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
              "with a placeholder (each counted once, under its first: the nearest step, then the token's name, then the "
              "name that led to it; the list sums to its total, the top ten shown):")
        labels = {0: "in their own text", 1: "or in a declaration it names (or its body, or a type it names)",
                  2: "or one step further (a type such a declaration names, a member of a type named)",
                  None: "or anywhere in reach (the rule: these are reflection-open)"}
        for depth in (0, 1, 2, None):
            n = b = 0
            tokens: dict[tuple[str, str], list[int]] = {}
            for src, a, name, *_ in mine:
                texts.setdefault(src, src.read_text(encoding="utf-8", errors="replace"))
                fam, why = classify(texts[src], name, src, headers, depth, first=True)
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
        print("\nThe first placeholder in reach (the rule), by where it is: the declaration or type it is in, all the "
              "functions it is first for:")
        where: dict[str, list] = {}
        for src, a, name, *_ in mine:
            fam, why = classify(texts[src], name, src, headers, None, first=True)
            if fam == "reflection-open":
                w = where.setdefault(why[0][2].split(" : ")[-1] or "its own text", [0, 0, set()])
                w[0] += 1
                w[1] += sizes.get(a, 0)
                w[2].add(why[0][1])
        for place, (c, cb, toks) in sorted(where.items(), key=lambda kv: (-kv[1][0], -kv[1][1]))[:10]:
            print(f"      {c:,} ({cb:,} bytes)  {place}: {', '.join(sorted(toks)[:6])}")
        print(census_documented(mine, sizes))
    return 0


def census_documented(mine: list, sizes: dict[int, int]) -> str:
    """The census's line on documented unknowns: of `mine` (classified() rows), those whose reach takes one in
    (with the rule's `first`: up to the step that decides), by sub-family, and which members."""
    hit = [r for r in mine if r[5]]
    if not hit:
        return "\nNo function reaches a documented unknown (data/documented_unknowns.csv)."
    parts = []
    for fam in ("reflection-declared", "reflection-open"):
        rs = [r for r in hit if r[3] == fam]
        parts.append(f"{len(rs):,} {fam} ({sum(sizes.get(r[1], 0) for r in rs):,} bytes)")
    members = sorted({d for r in hit for d in r[5]})
    return (f"\nDocumented unknowns in reach (data/documented_unknowns.csv; not placeholders): {len(hit):,} functions, "
            f"{' and '.join(parts)}; for reflection-open, up to the step that decides. Members: {', '.join(members)}.")


if __name__ == "__main__":
    sys.exit(main())
