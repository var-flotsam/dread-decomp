#!/usr/bin/env python3
"""The sub-families of the generated reflection sources (src/reflection/*.cpp), for the sampled read.

`reflection-declared` counts toward the headline by the script checks hand-written code must pass (owner, 2026-12-28;
progress.COUNTED_BY_CHECKS); any other generated family only after a sampled read passes (CLAUDE.md, "Purpose and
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
  reflection-open        a placeholder is in reach of the function's own text: in the text itself, or one step
                         from it, in its own class's declaration (bases included) and what else the text names
                         (below).
  reflection-untyped-pointee
                         a class in the function's class reach has a member whose pointee's class is not known
                         yet and not recorded: a row of data/class_members.csv whose note starts "Pointee's class
                         not known yet" (tools/gen_classes.py's untyped_pointees(), the rows the generator writes
                         the headers from) with no `pointee` row in data/documented_unknowns.csv. The class reach
                         is the class, the class it derives from and the class it is nested in, and theirs in turn
                         (class_reach(), by data/reflection_types.csv's parent column and the class's qualified
                         name). A pointer member is a typed member only when the binary names its pointee; an
                         erasure by design ("Untyped by design") does not count.
  reflection-functions   nothing above applies, and the function's own text registers a reflected function or a
                         property (DREAD_REFLECTED_FUNCTION..., DREAD_REFLECTED_...PROPERTY..., AddReflectedFunction,
                         base::reflection::AddFunction or AddAccessors).
                         Until 2026-12-23 this rule came before the two above, so registrations with a placeholder
                         in reach were read with the others (the owner: "Review the 127").
  reflection-declared    the rest: the class is declared, nothing in reach is a placeholder but
                         `field_0x<offset>` members, and every pointer in
                         its class reach whose pointee's class is not known yet is a recorded unknown pointee.

A recorded unknown pointee (owner, 2026-12-11: "recorded unknown pointees count as readable") is a member with a
`pointee` row in data/documented_unknowns.csv: a whole-binary search for the class of the objects stored in it found
no RTTI, reflection or other name, and tools/documented_unknowns.py --check holds the row to its header (the member's
type is exactly void*, the comment line directly above it opens with "Pointee's class not known yet"). Like a
documented unknown it does not keep a function out of reflection-declared; --why, --sample and --census list it
apart from the documented unknowns.

A function's own text is its definition (`... T::refl_<Role>(...) { ... }`); for the two functions the class
macro makes (T::refl_GetClass and the descriptor constructor) it is the macro's line and the class's
`struct T::refl_Description { ... };`. A function whose definition is not found is judged on its file.

In reach, so that the rule agrees with the reader (.claude/agents/family-reader.md): each identifier of the text is
looked up in the source and the headers it includes (under include/ and beside the source, followed through their
own includes). A macro's definition is text of the same step. The rule looks one step from the function's own text
(DEPTH; the owner, 2026-12-15, the friction audit's 2.14: a generated function is judged by its own text and its own
class's declaration, one level deep, base classes included): what the text names is in reach, a type with its whole
block and its bases all the way up, but what that brings in turn (the type of a member held by value, the types a
declaration names, what a body it brings names) is not. Until 2026-12-15 the rule followed every step (DEPTH None,
which --census still shows, and --why with --depth all). What a name brings, one step on (and, for --census, what
that brings, to any depth):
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
function's body in its declaration (a body is followed only as above). A string DREAD_REFLECTED_FIELD_OF or
DREAD_REFLECTED_PROPERTY_OF names a type by is looked up as the source does, in src/reflection/ReflectedTypes.h (the statement after the comparison
with that name).

A name is looked up for what the text means by it, as far as the text shows without a compiler (reach()'s pick()):
a qualified name (`A::name`, `A<B>::name`) means a member of A or of a class A derives from, or a declaration in
namespace A, and of a class template's specialization only the one its arguments name; a member access
(`obj.name`, `obj->name`, `this->name`) means a member of the object's type, when the same text declares the object
(`T* obj`); a bare name means a member of the class the code is in (the function's own class for its own text; its
bases and the classes it is nested in too), else a declaration at namespace scope; and a name the text declares
itself (a parameter, a local, a description's own member) names nothing outside it. Where the text does not decide
(an object of unknown type, a qualifier that names no class or namespace the headers show, arguments that are a
template's parameter, a bare name only other classes declare), the name brings every declaration of it, as it did
before, and --why marks each charge it leads to "(by bare name)", so a charge by meaning and a charge by name
alone read apart. Still by name only: a type's base classes, the types a declaration names, a macro, and the
namespace of a free function a header defines; overloads are not told apart. The rule errs towards
reflection-open.

Placeholder here (OPEN): `fn_<addr>`, an `Unk...` name other than UnkNoArg, `field_...`, `unk_...`,
`g_unk_...`, `vf_<slot>` (tools/progress.py's PLACEHOLDER), and the same names in any case (`UNK_...`, an
all-capitals macro); any other name that carries an offset (`pad_0x40`, `attrs_0x70`); an `asm(...)` label; the
headline's steering forms (tools/progress.py's STEERING, by tools/fakematch.py's detectors: an offset cast,
`volatile`, an empty block, an asm barrier, an attribute that decides inlining: `always_inline`, `noinline`,
`flatten`, a union that wraps a member or aliases one storage: `union { s32 ref_count; };`). Comments and the
contents of strings do not count. `field_0x<offset>` alone does not put a function in reflection-open (KNOWN_MEMBER;
owner, 2026-12-28): the member is declared, and its name is plainly shown as unknown.

A documented unknown is not a placeholder here (owner, 2026-12-05: "yes to the documented unknown tier"): a
member or slot data/documented_unknowns.csv lists for its class, where the text plainly ties the name to that
class (tools/dread/documented_unknowns.py, run on the whole file a declaration, block or body comes from, so its
namespaces and using-declarations count; a piece found at several places keeps only what holds at all, worked out
for every file up front, so no tie depends on which function is classified first). It does not block; --why
lists it, the census counts the functions whose reach takes in one, and --sample marks them, so the reader expects the neutral name
and its comment. The same name on another class stays a placeholder.

A sub-family's sampled read (tools/family_read.py) is keyed on the sub-family's text and membership (family_keys:
each function's address, name, file and the text a reader judges, as text_hash hashes it: its own text and what
reach() brings at DEPTH, whether or not that holds a placeholder, comments included; owner, 2026-12-15, the friction
audit's 2.8, and 2026-12-11 for the headers in reach): the read stands until one of them changes. classes() gives
what the key is made of, for every function of src/reflection/; classes_memo() is the same, memoised by
tools/progress.py's memoised() on every input it reads.

Usage: python tools/refl_families.py [--version 2.1.0]                      # the sub-families: functions, bytes
       python tools/refl_families.py --census                               # placeholders in reach, by how far
       python tools/refl_families.py --why <file.cpp> <function name> [--depth all]   # a function's sub-family, why
       python tools/refl_families.py --sample reflection-declared --seed N [--count 20]   # a read's sample
"""

from __future__ import annotations

import argparse
import hashlib
import json
import random
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

import fakematch  # noqa: E402
import gen_classes  # noqa: E402
import progress  # noqa: E402
from dread import documented_unknowns as du  # noqa: E402

DIR = "reflection"
SUBFAMILIES = {
    "reflection-declared": "class declared to its source, no function registration, no placeholder in reach "
                           "but field_0x<offset> members",
    "reflection-open": "class declared, a placeholder in the function's text or in a declaration it uses",
    "reflection-untyped-pointee": "class declared, no placeholder in reach but field_0x<offset> members, "
                                  "but a class in its reach holds a pointer "
                                  "whose pointee's class is not known yet and not recorded",
    "reflection-functions": "class declared, registers reflected functions or properties, no placeholder in "
                            "reach but field_0x<offset> members",
    "reflection-undeclared": "class not declared to its source (namespace form, fields at bare offsets)",
    "reflection-other": "not a described class's function (type getters and descriptors, names by address)",
}
DEPTH = 1   # the rule looks one step from the function's own text (reach; owner, 2026-12-15, the audit's 2.14)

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
_REGISTERS = re.compile(r"\bDREAD_REFLECTED_FUNCTION\w*|\bDREAD_REFLECTED_\w*PROPERTY\w*|\bAddReflectedFunction\b"
                        r"|\bbase::reflection::Add(?:Function|Accessors)\b")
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
_FIELD_OF = re.compile(r"\bDREAD_REFLECTED_(?:FIELD|PROPERTY)_OF\s*\(\s*\"((?:\\.|[^\"\\\n])*)\"")
_ACCESS = re.compile(r"^\s*(?:(?:public|private|protected)\s*:(?!:)\s*)+")
_OWNER = re.compile(r"(\w+)\s*(?:<[^()<>]*>)?\s*::\s*~?\s*$")
_BRACE_INIT = re.compile(r"\)\s*(?:const\s*)?:(?!:).*[\w>]\s*$", re.S)   # `: member{...}` among a constructor's initializers
_NOT_A_MEMBER = re.compile(r"^(?:static_assert|friend|using|typedef)\b")
_NOT_A_NAME = frozenset(
    "if else for while do switch case default return sizeof alignof decltype static_assert typeid throw new delete "
    "operator asm __asm__ __attribute__ defined noexcept alignas static_cast const_cast reinterpret_cast dynamic_cast "
    "void bool char short int long float double unsigned signed auto const constexpr static inline extern virtual "
    "explicit typename template struct class union enum namespace using typedef public private protected friend "
    "override final volatile mutable this nullptr true false u8 u16 u32 u64 s8 s16 s32 s64 f32 f64".split())


# A member at a known offset whose name nobody has proved (owner, 2026-12-28): it says plainly that the name is unknown,
# so it keeps no function out of reflection-declared, as it keeps no hand-written one out of the headline.
KNOWN_MEMBER = re.compile(r"field_0x[0-9a-f]+")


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
    decls, macros, includes = scoped_declarations(text)
    return {n: [(t, d) for t, d, _ in found] for n, found in decls.items()}, macros, includes


Scope = tuple[tuple[str, str], ...]   # the scopes around a declaration, outermost first: (kind, name)
_ARGS = r"<(?:[^<>;{}()]|<(?:[^<>;{}()]|<[^<>;{}()]*>)*>)*>"   # template arguments, two levels of nesting
_QUALIFIED_DECLARATOR = re.compile(r"(\w+)\s*(" + _ARGS + r")?\s*::\s*$")


def _scope_of(chunk: str) -> tuple[str, str]:
    """(kind, name) of the scope a head opens: ("ns", the namespace's last name), ("class", the type's name),
    ("enum", the enum's name), ("extern", "") for `extern "C" {`."""
    head = re.sub(r"^template\s*<[^{}]*?>\s*", "", chunk)
    m = re.match(r"(?:inline\s+)?namespace\b\s*([\w:\s]*)", head)
    if m:
        return "ns", (m.group(1).replace(" ", "").split("::")[-1] if m.group(1).strip() else "")
    m = re.match(r"(?:typedef\s+)?(?:struct|class|union|enum(?:\s+class|\s+struct)?)\s+(?:(?:\w+\s*"
                 r"(?:<[^{}]*?>)?\s*::\s*)*(\w+)\s*(" + _ARGS + r")?)?", head)
    if m:   # a specialization keeps its arguments: `PointerTypeDescription<CFoo*>`
        return ("enum" if head.startswith("enum") else "class"), (m.group(1) or "") + (m.group(2) or "")
    return "extern", ""


def scoped_declarations(text: str) -> tuple[dict[str, list[tuple[bool, str, Scope]]], dict[str, str], list[str]]:
    """declarations(), with the scopes each declaration is in: ({name: [(is a type, text, its scopes)]}, ...).
    The scopes are the namespaces and types around it (a type's own block is not among its scopes), so a lookup
    can tell a member of one class from a member of another, and both from a namespace's (reach())."""
    code = strip(text)
    macros = {}
    for m in _DIRECTIVE.finditer(code):
        d = _DEFINE.match(m.group(0))
        if d:
            macros[d.group(1)] = m.group(0)[d.end():].replace("\\\n", " \n")
    includes = _INCLUDE.findall(_COMMENT_OR_STRING.sub(
        lambda m: m.group(0) if m.group(0).startswith('"') else " ", text.replace("\r\n", "\n")))
    code = _DIRECTIVE.sub(lambda m: re.sub(r"[^\n]", " ", m.group(0)), code)
    decls: dict[str, list[tuple[bool, str, Scope]]] = {}
    start = depth = 0
    scopes: list[bool] = []   # per open brace: does it hold declarations (a type, a namespace) or a body?
    chain: list[tuple[str, str, int]] = []   # per open brace: (kind, name, where it opens); "body" for a body
    spans: list[tuple[int, int, str, str]] = []   # each closed scope: (opens, closes, kind, name)
    for i, ch in enumerate(code):
        depth += (ch == "(") - (ch == ")")
        if ch in ";{}" and depth <= 0:
            depth = 0
            chunk = code[start:i].strip()
            start = i + 1
            body = not all(scopes)
            here: Scope = tuple((k, n) for k, n, _ in chain)
            if ch == "{":
                scoped = bool(_SCOPE.match(chunk))
                scopes.append(scoped)
                chain.append((*(_scope_of(_head(chunk)) if scoped and not body else ("body", "")), i))
            elif ch == "}" and scopes:
                scopes.pop()
                k, n, at = chain.pop()
                spans.append((at, i, k, n))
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
            at = m.start(1) if m else call.start(1) if call else 0
            if name is None:
                m = _LAST_NAME.search(named)
                name = m.group(1) if m and m.group(1) not in _NOT_A_NAME else None
                at = m.start(1) if name else 0
            if name:
                q = _QUALIFIED_DECLARATOR.search(named[:at]) if at > 0 else None
                if q:   # `T Outer<Arg>::name asm(...)`: a member of Outer (of its specialization for Arg)
                    here = here + (("class", q.group(1) + (q.group(2) or "")),)
                decls.setdefault(name, []).append((False, chunk, here))
    spans.extend((at, len(code), k, n) for k, n, at in chain)
    spans.sort()
    for m in _TYPE_HEAD.finditer(code):
        around = tuple((k, n) for a, b, k, n in spans if a < m.start() < b)
        decls.setdefault(m.group(1), []).append((True, code[m.start():_close(code, m.end() - 1)], around))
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
                kind, t = _scope_of(head)   # a class template's too (`template <class T> struct X {`)
                owners.append(t if kind == "class" else "")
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


_QUALIFIER = re.compile(r"(?:(\w+)\s*(" + _ARGS + r")?\s*)?::\s*$")
_OBJECT = re.compile(r"(?:(\w+)|[)\]])\s*(?:\.|->)\s*$")
BARE = " (by bare name)"   # --why's mark on a charge the text does not decide (reach())


def uses(code: str) -> dict[str, frozenset[tuple[str, str]]]:
    """How a text (stripped) names each identifier, from what stands before each use: {name: {(how, what)}},
    `how` being "qualified" (`what`: the last name of the qualifier with its template arguments, `A<B>` for
    `A<B>::name`, "" for `::name`, "?" when it is no name),
    "member" (after `.` or `->`; `what`: the object's type when the text declares the object (`T* obj`, `T obj`),
    "this" for `this`, else "") or "bare" (`what` ""). reach() looks the name up accordingly."""
    types: dict[str, str] = {}
    for m in _LOCAL.finditer(_LABEL.sub(" ", code)):
        if m.group(1) not in _NOT_A_TYPE and m.group(2) not in _NOT_A_NAME:
            t = re.sub(r"<.*", "", m.group(1), flags=re.S).split("::")[-1]
            types[m.group(2)] = t if types.get(m.group(2), t) == t else ""   # two types: the text does not decide
    out: dict[str, set[tuple[str, str]]] = {}
    for m in _IDENT.finditer(code):
        name = m.group(0)
        if name in _NOT_A_NAME:
            continue
        before = code[max(0, m.start() - 200):m.start()]
        tail = before.rstrip()
        if tail.endswith("::"):
            q = _QUALIFIER.search(before)
            how = ("qualified", ((q.group(1) or "") + (q.group(2) or "")) if q else "?")
        elif tail.endswith(".") or tail.endswith("->"):
            o = _OBJECT.search(before)
            obj = o.group(1) if o else None
            how = ("member", "this" if obj == "this" else types.get(obj, "") if obj else "")
        else:
            how = ("bare", "")
        out.setdefault(name, set()).add(how)
    return {k: frozenset(v) for k, v in out.items()}


def member_of(scope: Scope) -> str | None:
    """The class a declaration with these scopes is a member of (an unscoped enum's enumerator is its enclosing
    class's), None for one at namespace or file scope."""
    for kind, name in reversed(scope):
        if kind == "class":
            return name.split("<")[0].strip()
        if kind in ("ns", "body"):
            return None
    return None


class Headers:
    """The declarations visible to a source: its own file-scope text and the headers it includes, read once."""

    def __init__(self, root: Path = ROOT):
        self.root = root
        self._parsed: dict[Path, tuple] = {}
        self._closure: dict[Path, frozenset[Path]] = {}
        self._types: dict[str, str] | None = None
        self._sources: dict[Path, tuple] = {}
        self.decls: dict[str, list[tuple[Path, bool, str]]] = {}   # name -> (file, is a type, declaration)
        self.scopes: dict[tuple[Path, str], list[Scope]] = {}   # (file, declaration) -> the scopes it is in
        self.macros: dict[str, list[tuple[Path, str]]] = {}
        self.defs: dict[str, list[tuple[Path, str, str]]] = {}   # name -> (file, owner, head and body)
        self._facts: dict[str, tuple[list[str], frozenset[str], list[str]]] = {}
        self._members: dict[str, list[tuple[str, str, str]]] = {}
        self._aliases: dict[str, list[tuple[str, str]]] = {}
        self._own: dict[str, frozenset[str]] = {}
        self._uses: dict[str, dict[str, frozenset[tuple[str, str]]]] = {}
        self._doc_skip: dict[str, dict[int, str]] | None = None   # a piece of a file -> its documented unknowns
        self._texts: dict[Path, tuple[str, str, str]] = {}   # a file -> (its text, stripped, directives blanked too)
        self._raw: dict[tuple[Path, str, str], str] = {}
        self._reached: dict[tuple, list[tuple[str, str]]] = {}   # in_reach's: (source, own text, class) -> its pieces
        self._rels: dict[Path, str] = {}
        self._owners: dict[tuple[Path, str], list] = {}   # reach()'s decl_owners, per declaration

    def parsed(self, path: Path) -> tuple:
        if path not in self._parsed:
            text = path.read_text(encoding="utf-8", errors="replace") if path.is_file() else ""
            decls, macros, includes = scoped_declarations(text)
            self._parsed[path] = ({n: [(t, d) for t, d, _ in found] for n, found in decls.items()}, macros, includes)
            for name, found in decls.items():
                self.decls.setdefault(name, []).extend((path, kind, d) for kind, d, _ in found)
                for _, d, around in found:
                    self.scopes.setdefault((path, d), []).append(around)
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

    def uses(self, text: str) -> dict[str, frozenset[tuple[str, str]]]:
        if text not in self._uses:
            self._uses[text] = uses(text)
        return self._uses[text]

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

    def relative(self, path: Path) -> str:
        """`path` relative to the repository (`/`-separated), worked out once per path."""
        if path not in self._rels:
            self._rels[path] = path.as_posix()
            for base in (self.root.resolve(), self.root):
                try:
                    self._rels[path] = path.relative_to(base).as_posix()
                    break
                except ValueError:
                    pass
        return self._rels[path]

    def raw_piece(self, path: Path, kind: str, piece: str) -> str:
        """A piece reach() brings from `path`, as a reader reads it: for kind "piece" (a declaration, a type's block,
        a function a header defines, as parsed() files it, stripped) each place the file has it, unstripped, from the
        comment lines directly above it to the end of its last line (a `//` note after it); for kind "macro" (a
        macro's name) each `#define` of it, the same way; kind "raw" is the text itself. Places are joined by NUL;
        line ends are `\\n`. A piece not found is itself (it is still hashed)."""
        key = (path, kind, piece)
        if key not in self._raw:
            spans: list[tuple[int, int]] = []
            text = piece
            if kind != "raw":
                if path not in self._texts:
                    text = path.read_text(encoding="utf-8", errors="replace").replace("\r\n", "\n") \
                        if path.is_file() else ""
                    plain = strip(text)
                    self._texts[path] = (text, plain, _DIRECTIVE.sub(lambda m: re.sub(r"[^\n]", " ", m.group(0)),
                                                                     plain))
                text, plain, code = self._texts[path]
                if kind == "macro":
                    spans = [(m.start(), m.end()) for m in _DIRECTIVE.finditer(plain)
                             if (d := _DEFINE.match(m.group(0))) and d.group(1) == piece]
                else:
                    i = code.find(piece) if piece else -1
                    while i != -1:
                        spans.append((i, i + len(piece)))
                        i = code.find(piece, i + 1)
            self._raw[key] = ("\0".join(text[_with_comments(text, a):_line_end(text, b)] for a, b in spans)
                              if spans else piece)
        return self._raw[key]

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
          first: bool = False, documented: list | None = None, cls: str = "",
          pieces: list | None = None) -> list[tuple[int, str, str]]:
    """The placeholders in reach of a function's own text (`text`, stripped; `raw`, the same span unstripped,
    for the type names DREAD_REFLECTED_FIELD_OF gives as strings): [(step, token, the name that led to it)],
    nearest first, then by token and name (a total order, so "the first" is a function of the tree), step 0 being
    the text itself. `depth` bounds the steps (DEPTH, the rule: 1; None: no bound; the census tries 0, 1, 2 and
    None). `first` stops after the first step that finds one, which is enough to decide.
    `documented` receives the documented unknowns met on the way, as (step, `Class::member`, name), in the
    steps looked at (with `first`, up to the step that decides). `cls` is the class whose function the text is
    (its last name), where a bare name of the text is looked up first. A name reached by a lookup the text does
    not decide (pick()), and all it brings, is marked BARE after the name that led to it. `pieces` receives each
    piece of the headers the steps looked at bring (as Headers.raw_piece takes it: (file, kind, piece)), every
    place it is found, whether or not an earlier place already brought the same text: what text_hash hashes
    (in_reach)."""
    found: list[tuple[int, str, str]] = []

    def take(step: int, facts: tuple, via: str, bare: bool = False) -> None:
        via = via + BARE if bare else via
        found.extend((step, t, via) for t in facts[0])
        if documented is not None:
            documented.extend((step, d, via) for d in facts[2])

    def held(path: Path, kind: str, piece: str) -> None:   # (not `keep`: pick() has a local of that name)
        if pieces is not None:
            pieces.append((path, kind, piece))

    take(0, headers.facts(text), "")
    visible = headers.visible(src)
    own = src.resolve()
    limit = float("inf") if depth is None else depth
    extra = [(n, headers.type_named(n)) for n in _FIELD_OF.findall(raw)] if limit else []
    for n, s in extra:
        take(1, headers.facts(s), n)
        held(headers.root / "src" / DIR / "ReflectedTypes.h", "raw", s)
    seen: set[tuple[str, str]] = set()

    def typed(name: str) -> list[tuple[Path, str]]:
        return [(path, d) for path, is_type, d in headers.decls.get(name, ()) if is_type and path in visible]

    def types_named(name: str):
        return [d for _, d in typed(name)]

    lineages: dict[str, set[str]] = {}

    def lineage(name: str) -> set[str]:
        """`name`, the classes it derives from and the classes it is nested in (and theirs), by name: the classes
        whose members a bare name in its code, or a qualified name or member access through it, can mean."""
        if name not in lineages:
            out, todo = set(), [name]
            while todo:
                t = todo.pop()
                if t and t not in out:
                    out.add(t)
                    for path, is_type, d in headers.decls.get(t, ()):
                        if is_type and path in visible:
                            todo.extend(base_names(d))
                            todo.extend(n for sc in headers.scopes.get((path, d), ()) for k, n in sc if k == "class")
            lineages[name] = out
        return lineages[name]

    def pick(hows, ctx: str, cands: list, owners) -> list[tuple[object, bool]]:
        """Which of `cands` (the declarations or definitions of a name) the name means, as the text names it
        (`hows`, uses()'s) in the code of the class `ctx` ("" outside a class): [(candidate, by bare name)].
        `owners(c)` gives, for each place c is declared, (the name of the scope it is in, the class it is a member
        of or None, the arguments of the specialization it is a member of or None). A qualified name means a
        member of its qualifier (its bases' included; of the specialization its arguments name, fit()); a member
        access, a member of the object's type when the text shows it; a bare name, a member of `ctx` (its bases'
        and enclosing classes' included), else a declaration at namespace scope. When none of `cands` fits, or the
        text does not show the qualifier or the object's type, the name means any of them, by bare name: the
        cautious answer, marked; so is a specialization fit() is unsure of."""
        keep: dict[int, bool] = {}
        for how, what in hows:
            sel: list[int] = []
            unsure: set[int] = set()
            if how == "bare":
                lin = lineage(ctx) if ctx else set()
                sel = [i for i, c in enumerate(cands) if any(m in lin for _, m, _ in owners(c) if m)]
                if not sel:
                    sel = [i for i, c in enumerate(cands) if any(m is None for _, m, _ in owners(c))]
            elif how == "qualified" and what not in ("", "?"):
                q, _, args = what.partition("<")
                lin, ns = lineage(q), not types_named(q)
                for i, c in enumerate(cands):
                    fits = [fit(args, spec) for inner, m, spec in owners(c)
                            if inner == q or (m and m in lin) or (inner == "*" and ns)]
                    if any(f != "no" for f in fits):
                        sel.append(i)
                        if "unsure" in fits and "yes" not in fits:
                            unsure.add(i)
            elif how == "qualified" and what == "":   # `::name`
                sel = [i for i, c in enumerate(cands) if any(m is None for _, m, _ in owners(c))]
            elif how == "member" and what:
                t = ctx if what == "this" else what
                lin = lineage(t) if t else set()
                sel = [i for i, c in enumerate(cands) if any(m in lin for _, m, _ in owners(c) if m)]
            fallback = not sel
            for i in range(len(cands)) if fallback else sel:
                keep[i] = keep.get(i, True) and (fallback or i in unsure)
        return [(cands[i], keep[i]) for i in sorted(keep)]

    def decl_owners(c) -> list[tuple[str, str | None, str | None]]:
        key = (c[0], c[2])   # a parsed file's scopes are final: worked out once per declaration
        if key not in headers._owners:
            out = []
            for sc in headers.scopes.get(key, [()]):
                inner, _, args = (sc[-1][1] if sc else "").partition("<")
                out.append((inner.strip(), member_of(sc), args or None))
            headers._owners[key] = out
        return headers._owners[key]

    def def_owners(c) -> list[tuple[str, str | None, str | None]]:
        return [(c[1], c[1], None)] if c[1] else [("*", None, None)]   # a free function's namespace is not recorded

    def fit(used: str, spec: str | None) -> str:
        """Whether the specialization of a class template for `spec` ("<"-less arguments; None for the template
        itself) is the one a qualifier with arguments `used` means: "yes", "no", or "unsure" when the arguments
        differ in spelling and name something the text does not show to be a type (a template parameter)."""
        if spec is None or not used:
            return "yes"
        norm = [re.sub(r"\s+|\b\w+\s*::\s*", "", a) for a in (used, spec)]
        if norm[0] == norm[1]:
            return "yes"
        known = all(n in _NOT_A_NAME or types_named(n) for n in _IDENT.findall(norm[0]))
        return "no" if known else "unsure"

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

    def bodies(name: str, owner: str | None, step: int, via: str, nxt: list, bare: bool = False,
               hows=frozenset(), ctx: str = "") -> None:
        """The bodies a header (not the source itself) defines for `name` (of `owner` only, when given; else those
        the name means as `hows` names it in code of `ctx`, pick()), and the class each is a member of; what a body
        names goes on to the next step, but for its own parameters and locals and its class's data members (in
        reach with the class)."""
        cands = [c for c in headers.defs.get(name, ()) if c[0] in visible and c[0] != own
                 and (owner is None or c[1] == owner)]
        for (path, o, body), b in ([(c, False) for c in cands] if owner is not None
                                   else pick(hows, ctx, cands, def_owners) if cands else []):
            held(path, "piece", body)
            if ("def", body) not in seen:
                seen.add(("def", body))
                take(step, headers.facts(body), via, bare or b)
                nxt.append((body, "all", headers.own_names(body) | (fields_of(o) if o else set()), o, bare or b))
                for where, block in typed(o) if o else ():
                    held(where, "piece", block)
                    if ("type", block) not in seen:
                        seen.add(("type", block))
                        code_of_type(step, o, block, nxt, bare or b)

    def code_of_type(step: int, name: str, block: str, nxt: list, bare: bool = False) -> None:
        """A type reached at `step`: its block, its constructors and destructor (wherever a header defines them) and
        its bases' (a class's inherited members are its members), all the way up, at that step; what its data
        members bring goes on to the next."""
        todo = [(name, name, block)]
        while todo:
            via, tname, block = todo.pop()
            take(step, headers.facts(block), via, bare)
            nxt.extend((brings, "all", {mname}, tname, bare) for mname, _, brings in headers.members(block)
                       if brings.strip())
            nxt.extend((stmt, "types", {aname}, tname, bare) for aname, stmt in headers.aliases(block))
            for key in (tname, "~" + tname):
                bodies(key, tname, step, f"{via}::{key}", nxt, bare)
            for base in base_names(block):
                for where, b in typed(base):
                    held(where, "piece", b)
                    if ("type", b) not in seen:
                        seen.add(("type", b))
                        todo.append((f"{tname} : {base}", base, b))

    layer = [(text, "all", headers.own_names(text), cls, False)] + [(t, "all", (), "", False) for _, t in extra if t]
    step = 0
    while layer and step < limit and not (first and found):
        step += 1
        nxt: list = []
        todo = list(layer)
        while todo:
            code, mode, skip, ctx, bare = todo.pop()
            named = headers.uses(code)
            for name in sorted(headers.facts(code)[1]):   # a set: its order is the hash seed's, so fixed here
                if name in skip:   # a declaration's own name; a body's own names
                    continue
                if name in headers.macros:   # a macro's definition is text of the same step; its uses declare nothing
                    if ("macro", name) not in seen:
                        seen.add(("macro", name))
                        for path, body in headers.macros[name]:
                            if path in visible:
                                held(path, "macro", name)
                                take(step - 1, headers.facts(body), name, bare)
                                todo.append((body, "all", (), ctx, bare))
                    continue
                hows = named.get(name, frozenset({("bare", "")}))
                cands = [c for c in headers.decls.get(name, ()) if c[0] in visible and (mode == "all" or c[1])]
                for (path, is_type, d), b in pick(hows, ctx, cands, decl_owners) if cands else ():
                    held(path, "piece", d)
                    key = ("type" if is_type else "decl", d)
                    if key in seen:
                        continue
                    seen.add(key)
                    if is_type:
                        code_of_type(step, name, d, nxt, bare or b)
                    else:
                        take(step, headers.facts(d), name, bare or b)
                        inner = next((member_of(sc) for sc in headers.scopes.get((path, d), ())), None) or ""
                        # a declaration goes on to its types, not its parameters' names
                        nxt.append((d, "types", {name}, inner, bare or b))
                if mode == "all":   # code that names a function brings the function's body, when a header has it
                    bodies(name, None, step, name, nxt, bare, hows, ctx)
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
             first: bool = False, documented: list | None = None, pieces: list | None = None) -> tuple[str, list]:
    """(sub-family, why) of the function `name` (as check.py's cache names it) of the source `src` whose text
    is `raw`. `why` is the placeholders in reach for reflection-open and reflection-declared (empty for the
    latter; with `first`, those of the nearest step that has any), for reflection-untyped-pointee the members
    whose pointee's class is not known yet and not recorded in its class reach, else a one-line reason.
    `documented` receives the documented unknowns in reach (reach()'s), for the sub-families reach decides, and for
    reflection-functions and reflection-declared also the recorded unknown pointees of its class reach, as
    `Class::member (pointee)`.
    `pieces` receives reach()'s pieces for the sub-families reach decides (REACH_DECIDES); reach then follows every
    step to `depth`, `first` or not (the sub-family is the same, and `why` lists every step's)."""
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
    found = reach(text, "\n".join(raw[a:b] for a, b in spans), src, headers, depth, False,
                  documented, _IDENT.findall(re.sub(r"<.*?>", "", who[0]))[-1], pieces)
    found = [f for f in found if not KNOWN_MEMBER.fullmatch(f[1])]
    if first:   # those of the nearest step that has any
        found = [f for f in found if f[0] == found[0][0]]
    if found:
        return "reflection-open", found
    held = untyped_in_reach(who[0])
    if held:
        return "reflection-untyped-pointee", [f"{m}: the pointee's class is not known yet" for m in held]
    if documented is not None:   # recorded unknown pointees in its class reach: not placeholders, reported apart
        documented.extend((0, f"{m}{POINTEE}", "its class reach") for m in untyped_in_reach(who[0], recorded=True))
    m = _REGISTERS.search(text)
    if m:
        return "reflection-functions", [m.group(0)]
    return "reflection-declared", found


_CLASS_DATA: list = []   # [(parents, untyped pointees)], loaded once by class_data()


def class_data() -> tuple[dict[str, str], dict[str, list[str]]]:
    """({class: its parent} from data/reflection_types.csv, {class: its members whose pointee's class is not known
    yet} from data/class_members.csv), as tools/gen_classes.py reads them."""
    if not _CLASS_DATA:
        types, _ = gen_classes.tables()
        _CLASS_DATA.append(({t: r["parent"] for t, r in types.items()}, gen_classes.untyped_pointees()))
    return _CLASS_DATA[0]


def class_reach(cls: str, parents: dict[str, str], known: set[str] | frozenset[str] = frozenset()) -> list[str]:
    """`cls`, the class it derives from and the class it is nested in (the nearest enclosing name that is a class
    of `parents` or `known`), and theirs in turn, `cls` first."""
    classes = set(parents) | set(known)
    out: list[str] = []
    todo = [cls]
    while todo:
        t = todo.pop(0)
        if not t or t in out:
            continue
        out.append(t)
        todo.append(parents.get(t, ""))
        host = t
        while "::" in host:
            host = host.rpartition("::")[0]
            if host in classes:
                todo.append(host)
                break
    return out


POINTEE = " (pointee)"   # how classify's `documented` marks a recorded unknown pointee, apart from a documented unknown


def recorded_pointees() -> dict[str, frozenset[str]]:
    """{class: its members whose pointee's class is a recorded unknown}: the `pointee` rows of
    data/documented_unknowns.csv (tools/dread/documented_unknowns.py; its --check holds each to its header)."""
    return du.default_pointees()


def untyped_in_reach(cls: str, recorded: bool = False) -> list[str]:
    """`Class::member` for each member whose pointee's class is not known yet of a class in `cls`'s class reach that
    has no `pointee` row in data/documented_unknowns.csv; with `recorded`, those that have one instead."""
    parents, untyped = class_data()
    rows = recorded_pointees()
    return [f"{c}::{m}" for c in class_reach(cls, parents, set(untyped)) for m in untyped.get(c, [])
            if (m in rows.get(c, frozenset())) == recorded]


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


_COMMENT_LINE = re.compile(r"\s*(//|/\*|\*)")
_ENDS_BLOCK = re.compile(r"\*/\s*(//.*)?$")   # a line that closes a block comment, a `//` comment after it or not
TEXT_FORMAT = "read-text 2"   # hashed first: a change of what text_hash covers is a new format, not a silent one
KEY_FORMAT = "family-key 1"   # the same for family_keys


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


def _line_end(text: str, end: int) -> int:
    """The end of the line `end` is on (the offset of its `\\n`, or of the text's end)."""
    i = text.find("\n", end)
    return len(text) if i == -1 else i


def _own(raw: str, name: str, src: Path, headers: Headers) -> tuple[str, str, tuple[str, str] | None, list | None]:
    """(text with `\\n` line ends, the same stripped, class_of(name), the spans of its own text or None when its class
    macro or definition is not found) of the function `name` of the source `src` whose text is `raw`."""
    text, code, macros = headers.source(src, raw)
    who = class_of(name)
    macro = next((m for m in macros if who and m.group(2) == who[0]), None)
    spans = None
    if macro is not None:
        line_end = code.find("\n", macro.start())
        spans = own_text(code, who[0], who[1], (macro.start(), len(code) if line_end == -1 else line_end))
    return text, code, who, spans


REACH_DECIDES = ("reflection-open", "reflection-untyped-pointee", "reflection-functions",
                 "reflection-declared")   # classify runs reach()


def in_reach(raw: str, name: str, src: Path, headers: Headers, pieces: list | None = None) -> list[tuple[str, str]]:
    """What a reader judges beyond the function's own text (.claude/agents/family-reader.md; the friction audit's 2.14):
    each piece reach() brings at DEPTH from its own text (its definition, as classify takes it; its whole file when
    that is not found), whether or not it holds a placeholder: its class's block and its bases', the declarations,
    types, inline bodies and macros the text names. [(file relative to the repository, the piece as
    Headers.raw_piece gives it: comments in it and directly above it included)], each once, sorted. `pieces` is
    reach()'s at DEPTH when the caller has them (classify's, for REACH_DECIDES), so reach need not run again."""
    text, code, who, spans = _own(raw, name, src, headers)
    spans = spans or [(0, len(code))]
    names = _IDENT.findall(re.sub(r"<.*?>", "", who[0])) if who else []
    key = (src, tuple(spans), names[-1] if names else "")
    if key not in headers._reached:
        if pieces is None:
            pieces = []
            reach("\n".join(code[a:b] for a, b in spans), "\n".join(text[a:b] for a, b in spans), src, headers,
                  DEPTH, cls=key[2], pieces=pieces)
        headers._reached[key] = sorted({(headers.relative(p), headers.raw_piece(p, kind, s))
                                        for p, kind, s in set(pieces)})
    return headers._reached[key]


def text_hash(raw: str, name: str, src: Path, headers: Headers, pieces: list | None = None) -> str:
    """The SHA-256 (hex) of the text a reader judges for the function `name` of the generated source `src` (whose
    text is `raw`; the owner, 2026-12-11: the definition plus the class headers in its reach, comments included; the
    reach is DEPTH's since 2026-12-15): its own text, each piece own_text finds (its definition; for refl_GetClass
    and the descriptor constructor the class macro's line and the `refl_Description` block), unstripped, with the
    comment lines right above it, the whole file when its class macro or definition is not found; then what is in
    its reach (in_reach: its class's block and its bases', the declarations, bodies and macros its text names, each
    with its comments). Line ends are `\\n`. So a comment, a member's name or type, or a note on a member in reach
    changes it, as a change of the function's own text does. `pieces`: in_reach's."""
    text, _, _, spans = _own(raw, name, src, headers)
    h = hashlib.sha256()
    for piece in [TEXT_FORMAT, *([text[_with_comments(text, a):b] for a, b in spans] if spans else [text])]:
        h.update(piece.encode("utf-8") + b"\0")
    h.update(b"in reach\0")
    for rel, piece in in_reach(raw, name, src, headers, pieces):
        h.update(rel.encode("utf-8") + b"\0" + piece.encode("utf-8") + b"\0")
    return h.hexdigest()


def classes(version: str, depth: int | None = DEPTH) -> list[tuple[str, int, str, str, str]]:
    """(source relative to the repository, address, name, sub-family, text_hash) of each function of functions(),
    sorted by address: what a sub-family's key (family_keys) and its sample (tools/family_read.py) are made of."""
    headers, texts, out = Headers(progress.ROOT), {}, []
    for src, a, name in functions(version):
        if src not in texts:
            texts[src] = src.read_text(encoding="utf-8", errors="replace") if src.is_file() else ""
        pieces: list | None = [] if depth == DEPTH else None   # classify's reach serves the hash's when it runs one
        fam = classify(texts[src], name, src, headers, depth, first=True, pieces=pieces)[0]
        out.append((src.relative_to(progress.ROOT).as_posix(), a, name, fam,
                    text_hash(texts[src], name, src, headers, pieces if fam in REACH_DECIDES else None)))
    return out


def classes_memo(version: str) -> list[tuple[str, int, str, str, str]]:
    """classes(version), memoised on every input it reads (tools/progress.py's memoised: the tree's files and
    check.py's cache), so a second run on an unchanged tree reads it back."""
    got = progress.memoised(version, "refl-classes", lambda: [list(c) for c in classes(version)])
    return [tuple(c) for c in got]


def family_keys(rows: list[tuple[str, int, str, str, str]]) -> dict[str, str]:
    """{sub-family: its key}: the SHA-256 (hex) of the sub-family's functions (classes()' rows), each its address,
    name, source and text hash, in address order. A sampled read of a sub-family stands while its key is the
    same (owner, 2026-12-15, the friction audit's 2.8: until the family's generated text or its membership changes):
    a function's own text or the text in its reach changing (text_hash: a header the reader judges, comments
    included, the generated headers of include/reflected/ among them), a function joining or leaving (by a
    generator, or by a header or data change that moves it to another sub-family), renamed or moved to another file
    each change it; nothing else does."""
    members: dict[str, list[tuple[int, str, str, str]]] = {}
    for rel, a, name, fam, digest in rows:
        members.setdefault(fam, []).append((a, name, rel, digest))
    out = {}
    for fam, found in sorted(members.items()):
        h = hashlib.sha256(f"{KEY_FORMAT}\0{fam}\0".encode("utf-8"))
        for a, name, rel, digest in sorted(found):
            h.update(f"{a:#x}\t{name}\t{rel}\t{digest}\n".encode("utf-8"))
        out[fam] = h.hexdigest()
    return out


# Printed by --sample: a seed given by hand reproduces a sample, it does not make one that counts (owner,
# 2026-12-09: each read's seed is drawn once, by tools/family_read.py draw).
HAND_SEED_WARNING = ("warning: --seed {seed} is a seed given by hand; this sample is not a recorded read. A read of "
                     "{family} that counts is drawn by `python tools/family_read.py draw {family}`, which derives its "
                     "seed from the sub-family's key (its text and membership) and records it with the read in "
                     "data/family_reads.csv")


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--version", default="2.1.0")
    ap.add_argument("--census", action="store_true",
                    help="of a declared class's functions: placeholders in reach, by how far the rule looks")
    ap.add_argument("--why", nargs=2, metavar=("FILE", "NAME"))
    ap.add_argument("--depth", type=lambda s: None if s == "all" else int(s), default=DEPTH, metavar="N|all",
                    help=f"with --why: how many steps the reach follows (default {DEPTH}, the rule; `all`, every step, "
                         "the rule until 2026-12-15)")
    ap.add_argument("--sample", metavar="SUBFAMILY")
    ap.add_argument("--seed", type=int)
    ap.add_argument("--count", type=int, default=20)
    ap.add_argument("--json", type=Path, help="with --sample: also write the sample here")
    args = ap.parse_args()
    if args.why:
        src = Path(args.why[0]).resolve()
        documented: list = []
        fam, why = classify(src.read_text(encoding="utf-8", errors="replace"), args.why[1], src, Headers(),
                            args.depth, documented=documented)
        print(fam)
        for w in why[:40]:
            print("  ", w)
        for d in sorted(set(documented))[:40]:
            if is_pointee(d[1]):
                print("   recorded unknown pointee (not an untyped member):", d[1].removesuffix(POINTEE))
            else:
                print("   documented unknown (not a placeholder):", d)
        return 0
    sizes = {int(r["address"], 16): int(r["size"]) for r in progress.load()}
    rows = list(classified(args.version))
    if args.sample:
        if args.seed is None:
            ap.error("--sample needs --seed")
        print(HAND_SEED_WARNING.format(seed=args.seed, family=args.sample), file=sys.stderr)
        pool = [r for r in rows if r[3] == args.sample]
        picked = random.Random(args.seed).sample(pool, min(args.count, len(pool)))
        print(f"{len(picked)} of the {len(pool):,} functions of {args.sample}, random.Random({args.seed}).sample over "
              "them sorted by address:")
        for src, a, name, _, _, documented in picked:
            names = [d for d in documented if not is_pointee(d)]
            pointees = [d.removesuffix(POINTEE) for d in documented if is_pointee(d)]
            mark = (f"\tdocumented unknown in reach: {', '.join(names)}" if names else "") + (
                f"\trecorded unknown pointee in reach: {', '.join(pointees)}" if pointees else "")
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
        mine = [r for r in rows if r[3] in REACH_DECIDES]
        size = sum(sizes.get(r[1], 0) for r in mine)
        print(f"\nOf the {len(mine):,} functions ({size:,} bytes) of a declared class, those "
              "with a placeholder (each counted once, under its first: the nearest step, then the token's name, then the "
              "name that led to it; the list sums to its total, the top ten shown):")
        labels = {0: "in their own text", 1: "or in a declaration it names (or its body, or a type it names, its bases "
                                                 "included; the rule: these are reflection-open)",
                  2: "or one step further (a type such a declaration names, a member of a type named)",
                  None: "or anywhere in reach (the rule until 2026-12-15)"}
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
            fam, why = classify(texts[src], name, src, headers, DEPTH, first=True)
            if fam == "reflection-open":
                w = where.setdefault(why[0][2].split(" : ")[-1] or "its own text", [0, 0, set()])
                w[0] += 1
                w[1] += sizes.get(a, 0)
                w[2].add(why[0][1])
        for place, (c, cb, toks) in sorted(where.items(), key=lambda kv: (-kv[1][0], -kv[1][1]))[:10]:
            print(f"      {c:,} ({cb:,} bytes)  {place}: {', '.join(sorted(toks)[:6])}")
        print(census_documented(mine, sizes))
    return 0


def is_pointee(d: str) -> bool:
    """Whether an entry of `documented` (classify's) is a recorded unknown pointee, not a documented unknown."""
    return d.endswith(POINTEE)


def census_documented(mine: list, sizes: dict[int, int]) -> str:
    """The census's lines on documented unknowns and, apart, on recorded unknown pointees: of `mine` (classified()
    rows), those whose reach takes one in, by sub-family, and
    which members."""
    out = []
    for what, kind, test in (("Documented unknowns", "a documented unknown", lambda d: not is_pointee(d)),
                             ("Recorded unknown pointees", "a recorded unknown pointee", is_pointee)):
        hit = [r for r in mine if any(test(d) for d in r[5])]
        if not hit:
            out.append(f"\nNo function reaches {kind} (data/documented_unknowns.csv).")
            continue
        parts = []
        for fam in ("reflection-declared", "reflection-functions", "reflection-open"):
            rs = [r for r in hit if r[3] == fam]
            if rs:
                parts.append(f"{len(rs):,} {fam} ({sum(sizes.get(r[1], 0) for r in rs):,} bytes)")
        members = sorted({d.removesuffix(POINTEE) for r in hit for d in r[5] if test(d)})
        out.append(f"\n{what} in reach (data/documented_unknowns.csv; not placeholders): {len(hit):,} functions, "
                   f"{' and '.join(parts)}. Members: "
                   f"{', '.join(members)}.")
    return "".join(out)


if __name__ == "__main__":
    sys.exit(main())
