"""Documented unknowns, data/documented_unknowns.csv: members the binary gives no meaning for.

The owner's decision (2026-12-05, "yes to the documented unknown tier"): a member keeps a neutral name with a
comment recording the exhaustive search, counts as clean for the read, and is reported as its own figure, the
way inferred names are. The mechanics below are the coordinator's design (docs/reference.md, "Decisions made").

A row names one data member or virtual slot of one class. A row of kind `name` is a member whose placeholder name
stays in the source because a whole-binary search for its readers and writers found nothing that says what it
means. A row of kind `pointee` (owner, 2026-12-11: "recorded unknown pointees count as readable") is a pointer
member, its own name known or not, whose pointee's class nothing names: a whole-binary search for the objects stored
in it found no RTTI, reflection or other source for their class. Columns:

  class     the class, qualified as the header declares it (base::reflection::CVariable)
  member    kind `name`: the member's or slot's neutral placeholder name as the source spells it: `field_0x..`,
            `unk_0x..`, `vf_0x..` or `vf_<n>`. Never a function's own name in the function list (`fn_<addr>`), a
            class or type name (`Unk...`), a global (`g_unk_...`) or a `pad_` array: padding nothing describes
            stays a placeholder. Kind `pointee`: the data member's name as the source spells it.
  kind      `name` or `pointee` (KINDS)
  header    the header under include/ that declares the class
  date      the day the row was added (YYYY-MM-DD)
  decided_by  the pull request that added the row and records its whole-binary search, as `#<number>`
            (issue #1173: the rows before the column were filled from git history, each the pull request whose
            merge first added it); a new row's pull request is opened first and its number written in
  evidence  one sentence in words: who writes it, who reads it, what search was done (for a pointee: what is
            stored in it, and what was searched for the class of those objects)
  uses      the files (repository-relative, separated by spaces) where a use through a variable is tied to the
            member, each checked by a person (the variable rule below); empty for none, and always empty for a
            `pointee` row, which ties no name

The member's declaration carries a comment directly above it that says "Documented unknown" (kind `name`), or
whose line directly above opens with "Pointee's class not known yet" (kind `pointee`: a non-static data member
declared exactly `void*`; tools/gen_classes.py writes that note above the member). A `pointee` row does not make a name readable: only the rule that counts reflection
functions reads it (tools/refl_families.py, reflection-untyped-pointee), and the name ties below are of `name` rows
alone. A row is deleted when a source for a name, or for the pointee's class, turns up, or when the pointee's use
shows what it is and it gets an inferred name (CLAUDE.md, "Names"): a pointee typed in data/class_members.csv is no
longer `void*`, and --check then fails its row.
tools/documented_unknowns.py --check holds the table to
the source, holds the tree to one type of each listed class's name (tree_problems) and holds each tied override
to its comment (override_problems). The uses through a variable in files the rows do not list, and listed files
without one, are a report (unlisted_uses; `documented_unknowns.py --uses`), never a failure (the 2026-12-15
friction audit, package 14: an unlisted use is simply not tied, and the name stays a placeholder there).

Every tool that tests names asks here, so the rule is written once: spans() finds the places in a text where a
listed name is a member of its listed class, and those are not placeholders. A missed tie costs nothing (the
name stays a placeholder) and a false one corrupts the figure, so the rule refuses whenever the text does not
show the class plainly. A name is tied only:
  - where the class's own block declares it, directly (not in a nested or local type, not a use in a body);
    the block's full name, from its enclosing namespaces, must be the listed one;
  - qualified by the class (`CFunction::vf_0x20`), the qualifier resolving to the listed class from where it
    stands (its enclosing namespaces, a `using namespace` or `using` declaration of the text);
  - bare, or after `this->`, in the body of a member function of the class defined out of its block at
    namespace scope, outside any type the body defines, when neither the body nor the parameters declare that
    name themselves;
  - after `->` or `.` on a plain variable (not itself the right-hand side of `->`, `.` or `::`) whose nearest
    declaration before the use, in a region of the same function that holds the use (its parameters count as
    its body's), has the listed class as its type, when the function spells the name in no declarator the
    pattern cannot read (after `,` in a declarator list, in a structured binding's `[ ]`, after a `>` or
    `decltype(...)` type, as a lambda's parameter), and only in a file the row's `uses` column acknowledges,
    because no pattern parses C++: a person has looked at each variable's type there. A use in a file the row
    does not list is not tied (the name stays a placeholder there) and fails nothing; `documented_unknowns.py
    --uses` lists those files, and acknowledged files that no longer have one, for a person to add or remove.
  - where a class D that derives from the listed class C declares, directly in its own block, a function of a
    listed slot's name (`vf_0x..`, `vf_<n>`) marked `override`: the override of that slot is the same
    documented unknown (the coordinator's reading of the owner's 2026-12-05 decision: a derived class declares
    what it really overrides instead of describing it in a comment). D derives from C when D's block names one
    base that resolves to C from where it stands, or to one class of the tree whose every definition does the
    same, step by step (at most eight); every class on the way, D included, has exactly one base, so the
    override cannot belong to a second base's slot of the same name. A base the pattern cannot read (a template
    argument list, a macro) or a base name the tree defines more than once under different full names refuses;
    so does a chain through a class whose short name the text at that step gives to anything else (a nested
    type, an alias, a typedef), whose name has a head the pattern does not read anywhere in the tree
    (`struct alignas(16) B`, `__attribute__`), or that declares the slot's name itself other than as an
    `override` (its own virtual, which D's override would override instead).
    The override's comment directly above it must say "Documented unknown" and name the row as `C::member`
    (`// Documented unknown (base::IAllocator::vf_0x60): empty here, 0x7100075758.`), so a reader of the derived
    class is told; tools/documented_unknowns.py --check fails a tied override without it (override_problems).
    A same-named function without `override`, a data member, a non-virtual function, one in a class not derived
    from C, or a use through a variable of D's type stays a placeholder.
A text that defines another type of the class's short name, aliases it (`using C = ...`, `typedef`) or uses it
as a template parameter, or brings a class of the name in with a using-declaration that does not name the listed
class as written, ties nothing to that class. The one exception is a class strictly inside the listed class's
own scope, held by a class or namespace there through no anonymous or inline namespace (`CCutSceneDef::CActorDef`
beside a listed `CActorDef`): it is another class, not a clash. The rule does not decide scopes by parsing
declarators; it fails closed by file instead (the review rounds of 2026-12-08). The listed class's *family*
(family) is computed over the tree: the holders of every such nested class (each part of the name that holds it),
every class that names one of them in its base clause, every typedef, `using` alias and namespace alias of any of
them, every namespace whose `using namespace` leads to one of them, and every macro whose body names one of them
or the class's short name, to a fixed point. A text that spells a family name anywhere in its code (in `#if 0` as
anywhere else) is *undecided* for the class (undecided): there nothing ties but the class's own block, not even a
name written from the global scope, and tools/documented_unknowns.py --check fails on every other spelling of a
listed member name in it and on a `using namespace` of a family name (undecided_problems). In any other text the
nested class cannot be named by the short name, so the rules above hold as they did, with one more refusal in
every text: a qualified name of the short name ties only when the pattern reads its whole qualifier, so nothing
ties through `Outer<int>::C`, `decltype(h)::C` or `M(x)::C` (a `::` after `)`, `>`, `]` or a name), nor where a
macro the tree or the text defines, or a call of one, stands directly before the name (`decltype(h) SEP C`), and
a listed member reached through such a name, or through a qualified name of another class, is a --check problem
(qualified_problems), as is any `#define` whose name is a listed class's short name (continued lines joined,
under port/ as well) and any `-D` of one in tools/buildcfg.py (define_problems). A class with no nested namesake has an empty family and is untouched. An anonymous namespace
is a level of the name of what it holds. The same name on any other class, or on an object whose type the text
does not show, stays a placeholder.

Known limits:
  - the preprocessor is not modelled: `#if 0` blocks and `#define` lines inside a class block are read as code;
  - spans() ties an override without reading its comment; it relies on --check scanning the same directories.

Standard library only (CI's policy job reads it).
"""

from __future__ import annotations

import csv
import re
from pathlib import Path

from dread.paths import DATA, ROOT

PATH = DATA / "documented_unknowns.csv"
COLUMNS = ["class", "member", "kind", "header", "date", "decided_by", "evidence", "uses"]
DECIDED_BY = re.compile(r"#[1-9][0-9]*")   # the pull request that added the row
KINDS = ("name", "pointee")   # a member whose name is unknown; a pointer member whose pointee's class is unknown
POINTEE_MARK = "pointee's class not known yet"   # the comment directly above a `pointee` row's member says this
IDENTIFIER = re.compile(r"[A-Za-z_]\w*")
# What may stand between a `pointee` row's member's statement start and its name: an access label, `mutable`, then
# exactly `void*` (cv-qualifiers and spacing aside). Not `static`, not a template or any other type around void*.
EXACT_VOID_POINTER = re.compile(r"\s*(?:(?:public|protected|private)\s*:\s*)*(?:\bmutable\s+)?"
                                r"(?:\b(?:const|volatile)\s+)*void\s*(?:\b(?:const|volatile)\b\s*)*\*"
                                r"\s*(?:\b(?:const|volatile)\b\s*)*")
DATA_MEMBER_END = re.compile(r"\s*[;={]")   # what follows a data member's name (not `(`: that is a method)
ANONYMOUS = "(anonymous)"   # an anonymous namespace's level in a qualified name
# The neutral placeholder forms a data member or a virtual slot may keep (tools/progress.py's PLACEHOLDER, member
# forms only): field_0x.., unk_0x.., vf_0x.., vf_<n>.
MEMBER = re.compile(r"(?:field|unk)_0x[0-9a-f]+|vf_0x[0-9a-f]+|vf_\d+")
CLASS = re.compile(r"(?:[A-Za-z_]\w*::)*[A-Za-z_]\w*")
DATE = re.compile(r"\d{4}-\d{2}-\d{2}")
MARK = "documented unknown"   # the comment directly above the member says this (any case)
SOURCE_DIRS = ("src", "include", "drafts", "lib")   # a submodule not checked out is an empty directory
USE_PATH = re.compile(r"(?:src|include|drafts|lib)/[\w.+/-]+\.(?:h|hpp|inc|inl|cpp|cc|c)")
SOURCE_SUFFIXES = (".h", ".hpp", ".inc", ".inl", ".cpp", ".cc", ".c")

_COMMENT_OR_STRING = re.compile(r"//[^\n]*|/\*.*?\*/|\"(?:\\.|[^\"\\\n])*\"|'(?:\\.|[^'\\\n])*'", re.S)
_TYPE_HEAD = re.compile(r"\b(?:struct|class|union|enum)(?:\s+(?:class|struct))?\s+((?:\w+\s*::\s*)*\w+)\s*"
                        r"(?:final\b\s*)?(?::(?!:)[^;{}]*)?$")
_ANON_TYPE = re.compile(r"\b(?:struct|class|union|enum)\s*$")
_NAMESPACE = re.compile(r"\bnamespace\s*((?:\w+\s*(?:::\s*)?)*)$")
_EXTERN = re.compile(r"\bextern\s*$")
_INLINE_NAMESPACE = re.compile(r"\binline\s+namespace\b[^;{}]*$")
# A name a type, an enumeration or a namespace is given (its last part), for the tree's index of where each is.
_DECLARED = re.compile(r"\b(?:struct|class|union|enum|namespace)\s+(?:\w+\s*::\s*)*(\w+)")
# The relations that carry a family name to another name (family): a class head with a base clause (group 1 the
# head's names, group 2 its bases), a `using` alias, a typedef, a namespace alias, a macro.
_REL_BASES = re.compile(r"\b(?:struct|class)\b([^;{}]*?)(?<!:):(?!:)([^;{}]*)\{")
_REL_USING = re.compile(r"\busing\s+(\w+)\s*=([^;]*);")
_REL_TYPEDEF = re.compile(r"\btypedef\b([^;{}]*?)\b(\w+)\s*(?:\[[^\]]*\]\s*)*;")
_REL_NSALIAS = re.compile(r"\bnamespace\s+(\w+)\s*=([^;{}]*);")
_REL_MACRO = re.compile(r"^[ \t]*#[ \t]*define[ \t]+(\w+)((?:[^\n]*\\\n)*[^\n]*)", re.M)
_FN_MACRO = re.compile(r"^[ \t]*#[ \t]*define[ \t]+(\w+)\(", re.M)   # a function-like macro's name
_CALL = re.compile(r"\b(\w+)\s*\(([^()]*)\)")
_UPPER_CALL = re.compile(r"\b([A-Z_][A-Z0-9_]+)\s*\(([^()]*)\)")   # the tree's index of macro-like calls
_DIRECTIVE = re.compile(r"\busing\s+namespace\s+((?:::\s*)?(?:\w+\s*::\s*)*\w+)\s*;")
_WORD = re.compile(r"[A-Za-z_]\w*")
_KEYWORDS = frozenset("struct class union enum namespace public private protected virtual final typename template "
                      "using typedef const volatile static inline constexpr unsigned signed int char bool short long "
                      "float double void auto return sizeof decltype alignas define if else for while do".split())
# What may stand between a definition's parameter list and its body: qualifiers and a constructor's initializers.
_DEF_TAIL = re.compile(r"(?:\s|\bconst\b|\bnoexcept\b|\boverride\b|\bfinal\b)*(?::(?!:)[^;{}]*)?\s*")
# What may come before an out-of-line definition's qualified name: its return type and template head.
_DEF_HEAD = re.compile(r"[\s\w:<>,*&]*")
_NOT_A_TYPE = frozenset("return else case delete goto throw new sizeof co_return co_yield do typename using "
                        "namespace operator public private protected friend".split())


def read(path: Path = PATH) -> list[dict]:
    """The table's rows in file order (an absent file is an empty table)."""
    if not path.is_file():
        return []
    with path.open(newline="", encoding="utf-8") as fh:
        return list(csv.DictReader(fh))


def short(cls: str) -> str:
    """The class's own name, without its namespaces."""
    return cls.rsplit("::", 1)[-1].strip()


def kind(row: dict) -> str:
    """A row's kind (KINDS), `name` when the column is empty or absent."""
    return (row.get("kind") or "").strip() or "name"


def name_rows(rows: list[dict]) -> list[dict]:
    """The rows of kind `name`: the ones whose member's placeholder name the rules below tie to its class."""
    return [r for r in rows if kind(r) == "name"]


def index(rows: list[dict]) -> dict[str, frozenset[str]]:
    """{qualified class: its listed members}, of the rows of kind `name` (a `pointee` row ties no name)."""
    out: dict[str, set[str]] = {}
    for r in name_rows(rows):
        c, m = (r.get("class") or "").strip().lstrip(":"), (r.get("member") or "").strip()
        if c and m:
            out.setdefault(c, set()).add(m)
    return {c: frozenset(ms) for c, ms in out.items()}


def pointee_index(rows: list[dict]) -> dict[str, frozenset[str]]:
    """{qualified class: its members whose pointee's class is a recorded unknown}, of the rows of kind `pointee`."""
    out: dict[str, set[str]] = {}
    for r in rows:
        c, m = (r.get("class") or "").strip().lstrip(":"), (r.get("member") or "").strip()
        if kind(r) == "pointee" and c and m:
            out.setdefault(c, set()).add(m)
    return {c: frozenset(ms) for c, ms in out.items()}


def uses_index(rows: list[dict]) -> dict[tuple[str, str], frozenset[str]]:
    """{(qualified class, member): the files its `uses` column acknowledges}, of the rows of kind `name`."""
    out: dict[tuple[str, str], set[str]] = {}
    for r in name_rows(rows):
        c, m = (r.get("class") or "").strip().lstrip(":"), (r.get("member") or "").strip()
        if c and m:
            out.setdefault((c, m), set()).update((r.get("uses") or "").split())
    return {k: frozenset(v) for k, v in out.items()}


_DEFAULT: dict[str, frozenset[str]] | None = None
_DEFAULT_USES: dict[tuple[str, str], frozenset[str]] | None = None
_DEFAULT_POINTEES: dict[str, frozenset[str]] | None = None


def default() -> dict[str, frozenset[str]]:
    """The index of data/documented_unknowns.csv, read once."""
    global _DEFAULT
    if _DEFAULT is None:
        _DEFAULT = index(read())
    return _DEFAULT


def default_pointees() -> dict[str, frozenset[str]]:
    """The pointee index of data/documented_unknowns.csv, read once."""
    global _DEFAULT_POINTEES
    if _DEFAULT_POINTEES is None:
        _DEFAULT_POINTEES = pointee_index(read())
    return _DEFAULT_POINTEES


def default_uses() -> dict[tuple[str, str], frozenset[str]]:
    """The uses index of data/documented_unknowns.csv, read once."""
    global _DEFAULT_USES
    if _DEFAULT_USES is None:
        _DEFAULT_USES = uses_index(read())
    return _DEFAULT_USES


def strip(text: str) -> str:
    """`text` with comments and the contents of strings blanked (quotes too); offsets kept."""
    return _COMMENT_OR_STRING.sub(lambda m: re.sub(r"[^\n]", " ", m.group(0)), text)


def _parts(chain: str) -> list[str]:
    return [p for p in re.sub(r"\s+", "", chain).split("::") if p]


class Scopes:
    """The brace regions of a text (comments and strings blanked): per region its start (the `{`), its end (past
    the `}`), its kind (`namespace`, `type` or `other`: a body, an initializer, a block), its name (a namespace's
    or a type's, as written: `a::b`; ANONYMOUS for an anonymous namespace, "" for an anonymous type, `extern`
    block or other), its parent and where its head starts."""

    def __init__(self, code: str):
        self.code = code
        self.regions: list[list] = []   # [start, end, kind, name, parent, head_start]
        self.inline: set[int] = set()   # the regions that are inline namespaces (transparent to lookup)
        stack: list[int] = []
        last = paren = 0
        for i, ch in enumerate(code):
            if ch == "(":
                paren += 1
            elif ch == ")":
                paren = max(paren - 1, 0)
            elif ch == "{":
                kind, name = ("other", "") if paren else self._kind(code[last:i])
                if kind == "namespace" and _INLINE_NAMESPACE.search(code[last:i]):
                    self.inline.add(len(self.regions))
                self.regions.append([i, len(code), kind, name, stack[-1] if stack else -1, last])
                stack.append(len(self.regions) - 1)
                last, paren = i + 1, 0
            elif ch == "}":
                if stack:
                    self.regions[stack.pop()][1] = i + 1
                last, paren = i + 1, 0
            elif ch == ";" and not paren:
                last = i + 1

    @staticmethod
    def _kind(head: str) -> tuple[str, str]:
        head = head.rstrip()
        m = _NAMESPACE.search(head)
        if m:
            return "namespace", re.sub(r"\s+", "", m.group(1)) or ANONYMOUS
        if _EXTERN.search(head):
            return "namespace", ""
        m = _TYPE_HEAD.search(head)
        if m:
            return "type", re.sub(r"\s+", "", m.group(1))
        if _ANON_TYPE.search(head):
            return "type", ""
        return "other", ""

    def chain(self, pos: int) -> list[int]:
        """The regions that hold `pos`, outermost first."""
        return [i for i, r in enumerate(self.regions) if r[0] < pos < r[1]]

    def innermost(self, pos: int) -> int:
        c = self.chain(pos)
        return c[-1] if c else -1

    def namespaces(self, pos: int) -> list[str] | None:
        """The namespace path at `pos`; None inside a type or a body."""
        out: list[str] = []
        for i in self.chain(pos):
            kind, name = self.regions[i][2], self.regions[i][3]
            if kind != "namespace":
                return None
            out += _parts(name)
        return out

    def full_name(self, i: int) -> str | None:
        """A type region's qualified name from its enclosing namespaces and types; None for one in a body."""
        r = self.regions[i]
        out: list[str] = []
        for j in self.chain_of(i):
            kind, name = self.regions[j][2], self.regions[j][3]
            if kind == "other":
                return None
            out += _parts(name)
        return "::".join(out + _parts(r[3]))

    def chain_of(self, i: int) -> list[int]:
        """The ancestors of region `i`, outermost first."""
        out, p = [], self.regions[i][4]
        while p != -1:
            out.append(p)
            p = self.regions[p][4]
        return out[::-1]


def _usings(code: str) -> tuple[list[list[str]], list[list[str]]]:
    """(`using namespace X;` paths, `using X::Y;` names) of the text."""
    spaces = [_parts(m.group(1)) for m in re.finditer(r"\busing\s+namespace\s+((?:\w+\s*::\s*)*\w+)\s*;", code)]
    names = [_parts(m.group(1)) for m in re.finditer(r"\busing\s+((?:\w+\s*::\s*)+\w+)\s*;", code)]
    return spaces, names


def resolves(chain: str, pos: int, scopes: Scopes, qualified: str, usings) -> bool:
    """Whether the name `chain` (`C`, `ns::C`, `::ns::C`), written at `pos`, names the class `qualified`: from
    its enclosing namespaces, or through a using-directive or using-declaration of the text."""
    want = _parts(qualified)
    parts = _parts(chain)
    if not parts:
        return False
    if re.sub(r"\s+", "", chain).startswith("::"):
        return parts == want
    where = [p for i in scopes.chain(pos) if scopes.regions[i][2] == "namespace" for p in _parts(scopes.regions[i][3])]
    for k in range(len(where), -1, -1):
        if where[:k] + parts == want:
            return True
    spaces, names = usings
    if any(s + parts == want for s in spaces):
        return True
    return any(n[-1] == parts[0] and n[:-1] + parts == want for n in names)


def _conflicts(code: str, scopes: Scopes, qualified: str) -> bool:
    """Whether the text gives the class's short name to something else: another type of that name, an alias, a
    typedef or a template parameter."""
    s = re.escape(short(qualified))
    if re.search(r"\busing\s+" + s + r"\s*=|\btypedef\b[^;{}]*\b" + s + r"\s*;|\b(?:class|typename)\s+" + s
                 + r"\s*(?=[,>=])", code):
        return True
    return any(r[2] == "type" and _parts(r[3])[-1:] == [short(qualified)] and scopes.full_name(i) != qualified
               for i, r in enumerate(scopes.regions))


def _transparent(scopes: Scopes, k: int) -> bool:
    """Whether region `k` or one around it is an anonymous or inline namespace: lookup sees through it, so what
    it holds is also found by the name without that level."""
    return any(scopes.regions[j][2] == "namespace" and (scopes.regions[j][3] == ANONYMOUS or j in scopes.inline)
               for j in scopes.chain_of(k) + [k])


def _path(scopes: Scopes, k: int, transparent: bool = True) -> list[str] | None:
    """The parts of region `k`'s full name (`[]` for none, -1); without its anonymous and inline namespace levels
    when `transparent` is false; None for a region in a body or a body itself."""
    out: list[str] = []
    for j in (scopes.chain_of(k) + [k]) if k != -1 else []:
        kind, name = scopes.regions[j][2], scopes.regions[j][3]
        if kind == "other":
            return None
        if not transparent and kind == "namespace" and (name == ANONYMOUS or j in scopes.inline):
            continue
        out += _parts(name)
    return out


def _named(code: str, scopes: Scopes, s: str):
    """(full name or None, offset, transparent, name without its transparent levels) of each type, namespace and
    forward declaration of the text whose own name is `s`. None is a type or declaration in a body."""
    for k, r in enumerate(scopes.regions):
        if r[2] in ("type", "namespace") and _parts(r[3])[-1:] == [s]:
            full, plain = _path(scopes, k), _path(scopes, k, False)
            if full is None:
                yield None, r[0], False, None
            else:
                yield "::".join(full), r[0], _transparent(scopes, k), "::".join(plain)
    for m in re.finditer(r"\b(?:struct|class|union)\s+((?:\w+\s*::\s*)*)" + re.escape(s) + r"\s*;", code):
        if re.search(r"\bfriend\s*$", code[:m.start()]):
            continue   # a friend declaration names, it does not declare
        k = scopes.innermost(m.start())
        full, plain = _path(scopes, k), _path(scopes, k, False)
        if full is None:
            yield None, m.start(), False, None
            continue
        tail = _parts(m.group(1)) + [s]
        yield "::".join(full + tail), m.start(), k != -1 and _transparent(scopes, k), "::".join(plain + tail)


def _inside(full: str, qualified: str) -> bool:
    """Whether `full` names a class of `qualified`'s short name strictly inside `qualified`'s own scope: a class
    or namespace there holds it (`CCutSceneDef::CActorDef` for `CActorDef`, `ns::X::CVar` for `ns::CVar`).
    Lookup from `qualified`'s scope and above never finds it by the short name; only from inside that deeper
    scope, which a text can reach only by spelling a family name (undecided)."""
    f, q = _parts(full), _parts(qualified)
    return len(f) > len(q) and f[-1] == q[-1] and f[:len(q) - 1] == q[:-1]


def _clashes(code: str, scopes: Scopes, qualified: str) -> bool:
    """_conflicts, except that a class strictly inside the listed class's own scope (_inside, through no
    anonymous or inline namespace) is another class, not a clash (the text is then undecided for it); and a
    using-declaration of the short name that does not name the listed class as written is one."""
    s = re.escape(short(qualified))
    if re.search(r"\busing\s+" + s + r"\s*=|\btypedef\b[^;{}]*\b" + s + r"\s*;|\b(?:class|typename)\s+" + s
                 + r"\s*(?=[,>=])", code):
        return True
    for m in _USING_DECL(short(qualified)).finditer(code):
        if not resolves(m.group(1), m.start(), scopes, qualified, ([], [])):
            return True   # a using-declaration that brings in some other class of the name (or through an alias)
    for i, r in enumerate(scopes.regions):
        if r[2] == "type" and _parts(r[3])[-1:] == [short(qualified)]:
            full = scopes.full_name(i)
            if full != qualified and not (full is not None and not _transparent(scopes, i)
                                          and _inside(full, qualified)):
                return True
    return False


def _USING_DECL(s: str) -> re.Pattern:
    """A using-declaration of the short name `s` (`using a::b::s;`); group 1 is the name as written."""
    return re.compile(r"\busing\s+((?:::\s*)?(?:\w+\s*::\s*)+" + re.escape(s) + r")\s*;")


def _words(text: str) -> frozenset[str]:
    return frozenset(_WORD.findall(text)) - _KEYWORDS


def _relations(code: str) -> list[tuple[frozenset[str], frozenset[str], bool]]:
    """(names, words, is a macro) of each relation of the text that carries a family name to other names: a class
    head with a base clause (every name of the head, from its bases), a `using` alias, a typedef, a namespace
    alias, a macro (its name, from its body)."""
    out = [(_words(m.group(1)), _words(m.group(2)), False) for m in _REL_BASES.finditer(code)]
    out += [(frozenset({m.group(1)}), _words(m.group(2)), False) for m in _REL_USING.finditer(code)]
    out += [(frozenset({m.group(2)}), _words(m.group(1)), False) for m in _REL_TYPEDEF.finditer(code)]
    out += [(frozenset({m.group(1)}), _words(m.group(2)), False) for m in _REL_NSALIAS.finditer(code)]
    out += [(frozenset({m.group(1)}), _words(m.group(2)), True) for m in _REL_MACRO.finditer(code)]
    return [r for r in out if r[0] and r[1]]


def _directive_relations(code: str, scopes: Scopes) -> list[tuple[frozenset[str], frozenset[str], bool]]:
    """A relation of each `using namespace T` inside a namespace S: lookup in S finds what T holds, so S joins
    the family when T's name does."""
    out = []
    for m in _DIRECTIVE.finditer(code):
        spaces = frozenset(p for i in scopes.chain(m.start()) if scopes.regions[i][2] == "namespace"
                           for p in _parts(scopes.regions[i][3]) if p != ANONYMOUS)
        if spaces:
            out.append((spaces, frozenset(_parts(m.group(1))), False))
    return out


def _macro_named(code: str, scopes: Scopes, s: str, macros, calls=None):
    """The full names a function-like macro (one of `macros`) may give a class of the short name `s`: each call
    of one with `s` among its arguments directly in a type's block or a namespace (not in a body) is read as a
    class of that name there (`struct CCutSceneDef { NEST(CActorDef) };`)."""
    for m in (calls if calls is not None else _CALL.finditer(code)):
        if m.group(1) not in macros or s not in _WORD.findall(m.group(2)):
            continue
        k = scopes.innermost(m.start())
        path = _path(scopes, k)
        if path is not None:
            yield "::".join(path + [s])


def _holders(names, qualified: str) -> set[str]:
    """The parts of the names (each a class of `qualified`'s short name) that hold one strictly inside
    `qualified`'s scope: `CCutSceneDef` of `CCutSceneDef::CActorDef` beside `CActorDef`."""
    q = _parts(qualified)
    return {p for f in names if f and f != qualified and _inside(f, qualified) for p in _parts(f)[len(q) - 1:-1]}


def _closure(seeds: set[str], relations, s: str) -> frozenset[str]:
    """`seeds` and every name a relation carries one of them to (a macro also from the short name `s`), to a
    fixed point."""
    fam = set(seeds)
    changed = True
    while changed:
        changed = False
        for names, words, macro in relations:
            if not names <= fam and (words & fam or (macro and s in words)):
                fam |= names
                changed = True
    fam.discard(s)
    return frozenset(fam)


def family(code: str, scopes: Scopes, qualified: str, tree) -> frozenset[str]:
    """The listed class's family (module docstring), over the tree and this text: empty when no class of its short
    name sits inside its scope and no macro names it."""
    s = short(qualified)
    base = tree.family(qualified) if tree is not None else frozenset()
    seeds = _holders((f for full, _, _, plain in _named(code, scopes, s) for f in (full, plain)), qualified)
    if "(" in code and s in code:
        macros = set(_FN_MACRO.findall(code)) | (tree.macros() if tree is not None else set())
        seeds |= _holders(_macro_named(code, scopes, s, macros), qualified)
    if not base and not seeds:
        return base   # no nested namesake anywhere: no family
    rel = _relations(code) + (_directive_relations(code, scopes) if "using" in code else [])
    if seeds <= base and not any(not n <= base and (w & base or (m and s in w)) for n, w, m in rel):
        return base
    return _closure(base | seeds, (tree.relations() if tree is not None else []) + rel, s)


def undecided(code: str, scopes: Scopes, qualified: str, tree) -> bool:
    """Whether the text is undecided for the listed class (module docstring): its family is not empty, and the
    text spells a family name, or has a `using namespace` of one (a namespace alias of a holder, or a namespace
    whose own `using namespace` leads to one, is in the family through its relation)."""
    fam = family(code, scopes, qualified, tree)
    if not fam:
        return False
    if set(_WORD.findall(code)) & fam:
        return True
    return bool(_open_directives(code, scopes, fam, tree))


def _open_directives(code: str, scopes: Scopes, fam: frozenset[str], tree) -> list[re.Match]:
    """The text's `using namespace` directives that name a family name (`fam`: this text's family, which takes in
    namespace aliases of a holder and namespaces whose own directive leads to one, from the tree and the text)."""
    if not fam:
        return []
    return [m for m in _DIRECTIVE.finditer(code) if set(_parts(m.group(1))) & fam]


# Keywords that may stand directly before a leading `::` without continuing a qualifier through it.
_BEFORE_ROOT = frozenset("return new delete typename struct class union enum const volatile static virtual public "
                         "private protected inline constexpr friend throw case else do extern mutable explicit "
                         "sizeof typedef using".split())


_DEFINE_NAME = re.compile(r"^[ \t]*#[ \t]*define[ \t]+(\w+)", re.M)
_SPLICE = re.compile(r"\\[ \t]*\r?\n")


def _logical_lines(text: str):
    """(first physical line number, logical line) of `text`, with backslash-continued lines joined."""
    first, parts = None, []
    for n, line in enumerate(text.replace("\r\n", "\n").split("\n"), 1):
        first = n if first is None else first
        if line.rstrip(" \t").endswith("\\"):
            parts.append(line.rstrip(" \t")[:-1])
            continue
        yield first, "".join(parts) + line
        first, parts = None, []
    if parts:
        yield first, "".join(parts)


def _defines(code: str) -> list[str]:
    """The macro names `code` defines, continued lines joined (`#define \\` then the name)."""
    return _DEFINE_NAME.findall(_SPLICE.sub("", code))


def _after_macro(before: str, macros) -> bool:
    """Whether `before` (stripped at its end) ends in a macro the tree or the text defines: its name, or a call
    of it ending in `)`. What a macro expands to is not read, so it may end in `::` (`#define SEP ::`)."""
    if not macros:
        return False
    if before.endswith(")"):
        depth, i = 0, len(before) - 1
        for i in range(len(before) - 1, -1, -1):
            depth += (before[i] == ")") - (before[i] == "(")
            if depth == 0:
                break
        before = before[:i].rstrip()
    w = re.search(r"\w+$", before)
    return bool(w) and w.group(0) in macros


def _macro_names(code: str, tree) -> frozenset[str]:
    """The macro names the tree (`tree`, a Hierarchy) and the text `code` define."""
    return frozenset(tree.defined()) | frozenset(_defines(code))


def _continued(code: str, start: int, chain: str, macros=frozenset()) -> bool:
    """Whether the name `chain` written at `start` continues a qualifier the pattern did not take in: `::` stands
    before it (`A<int> :: C`), a macro of `macros` (or a call of one) does (`decltype(h) SEP C`, `Q(x) C`), or it
    starts with `::` after a name, `)`, `>` or `]` (`decltype(h)::C`, `Outer<int>::C`, `M(x)::C`). Comments are
    already blanked, so whitespace is all that is skipped."""
    before = code[:start].rstrip()
    if before.endswith(":") or _after_macro(before, macros):
        return True
    if not re.sub(r"\s+", "", chain).startswith("::"):
        return False
    if before.endswith((")", ">", "]")):
        return True
    w = re.search(r"\w+$", before)
    return bool(w) and w.group(0) not in _BEFORE_ROOT


SLOT = re.compile(r"vf_0x[0-9a-f]+|vf_\d+")   # the slot forms of MEMBER: an override can carry only these
MAX_DEPTH = 8   # the most steps from a derived class to the listed class the rule follows
_TYPE_BASES = re.compile(r"\b(?:struct|class)\s+(?:\w+\s*::\s*)*\w+\s*(?:\bfinal\b\s*)?:(?!:)([^;{}]*)$")
_BASE_SPEC = re.compile(r"\s*(?:\b(?:public|protected|private|virtual)\b\s*)*((?:::\s*)?(?:\w+\s*::\s*)*\w+)\s*$")
_TYPE_DEF = re.compile(r"\b(?:struct|class)\s+(?:\w+\s*::\s*)*(\w+)\b[^;{}()]*\{")
# Any class head with a body, whatever stands between the keyword and the name (`alignas(16)`, `__attribute__`,
# `[[...]]`): group 1 is what stands there, group 2 the name.
_ANY_TYPE_DEF = re.compile(r"\b(?:struct|class)\s+((?:[^;{}:<>]|::)*?)\b(\w+)\s*(?:\bfinal\b\s*)?(?::(?!:)[^;{}]*)?\{")
_PLAIN_PREFIX = re.compile(r"\s*(?:\w+\s*::\s*)*")
# What may follow an override's parameter list before `override`: qualifiers.
_OVERRIDE_TAIL = re.compile(r"\s*(?:\bconst\b\s*)?(?:\bvolatile\b\s*)?(?:&{1,2}\s*)?(?:\bnoexcept\b\s*)?\boverride\b")


def _unparsed(text: str) -> set[str]:
    """The names of the class heads of `text` the pattern does not read (`struct alignas(16) B {`): Scopes sees no
    type there, so a chain through such a name cannot know every definition of it."""
    return {m.group(2) for m in _ANY_TYPE_DEF.finditer(text) if not _PLAIN_PREFIX.fullmatch(m.group(1))}


def _slot_decls(code: str, scopes: Scopes, i: int, word: re.Pattern):
    """(match, whether it is an `override`) of each member declaration directly in type region `i` of a name
    `word` matches. A data member, a static, friend, typedef or using declaration is not an override."""
    r = scopes.regions[i]
    for m in word.finditer(code, r[0], r[1]):
        if scopes.innermost(m.start()) != i or not _member_decl(code, m):
            continue
        stmt = code[_statement_start(code, m.start()):m.start()]
        call = re.compile(r"\s*\(").match(code, m.end())
        if not call or re.search(r"\b(?:static|friend|typedef|using)\b|[:.]\s*$", stmt):
            yield m, False
            continue
        depth, j = 0, call.end() - 1
        for j in range(j, r[1]):
            depth += (code[j] == "(") - (code[j] == ")")
            if depth == 0:
                break
        yield m, bool(_OVERRIDE_TAIL.match(code, j + 1))


def _declares_slot(code: str, scopes: Scopes, i: int, name: str) -> bool:
    """Whether type region `i` declares the slot `name` directly other than as an `override`: its own virtual or
    member of that name, which an override in a derived class would override instead of the listed slot."""
    return any(not over for _, over in _slot_decls(code, scopes, i, re.compile(r"\b" + re.escape(name) + r"\b")))


def _bases(code: str, scopes: Scopes, i: int) -> list[tuple[str, int]] | None:
    """(name as written, offset) of each base of type region `i`, from its head; [] for none; None when a base is
    one the pattern cannot read (a template argument list, a call, a macro)."""
    r = scopes.regions[i]
    head = code[r[5]:r[0]].rstrip()
    m = _TYPE_BASES.search(head)
    if not m:
        return []
    text, at = m.group(1), r[5] + m.start(1)
    if re.search(r"[<>()]", text):
        return None
    out, pos = [], 0
    for piece in text.split(","):
        b = _BASE_SPEC.fullmatch(piece)
        if not b:
            return None
        out.append((b.group(1), at + pos + b.start(1)))
        pos += len(piece) + 1
    return out


class Hierarchy:
    """The tree's own class declarations, for the override rule: where each type is defined and what it derives
    from. Built on first need from every source under SOURCE_DIRS of `root` (None: no tree, only the text at
    hand)."""

    def __init__(self, root: Path | None = ROOT):
        self.root = root
        self._where: dict[str, list[str]] | None = None   # {short name: files that define a type of it}
        self._unparsed: set[str] = set()   # names of class heads the pattern does not read (_unparsed)
        self._files: dict[str, tuple] = {}
        self._derives: dict[tuple[str, str, str, int], bool] = {}
        self._declared: dict[str, list[str]] = {}   # {name: files that may give a type or namespace that name}
        self._scoped: dict[str, frozenset[str]] = {}
        self._relations: list | None = None   # what carries a family name to another name (_relations)
        self._keyed: list[str] = []   # the files that may hold a relation
        self._family: dict[str, frozenset[str]] = {}
        self._macros: set[str] = set()   # the tree's function-like macros
        self._defined: set[str] = set()   # every macro name the tree defines, object-like or function-like
        self._calls: dict[str, set[str]] = {}   # {an upper-case name called like a macro: the files that do}

    def _index(self) -> dict[str, list[str]]:
        if self._where is None:
            self._where = {}
            for d in SOURCE_DIRS if self.root is not None else ():
                base = self.root / d
                if not base.is_dir():
                    continue
                for p in sorted(base.rglob("*")):
                    if p.suffix not in SOURCE_SUFFIXES or not p.is_file():
                        continue
                    rel = p.relative_to(self.root).as_posix()
                    text = p.read_text(encoding="utf-8", errors="replace")
                    for name in set(_TYPE_DEF.findall(text)):
                        self._where.setdefault(name, []).append(rel)
                    for name in set(_DECLARED.findall(text)):
                        self._declared.setdefault(name, []).append(rel)
                    if not any(k in text for k in ("struct", "class", "using", "typedef", "define", "namespace")):
                        continue
                    code = strip(text.replace("\r\n", "\n"))
                    if "struct" in text or "class" in text:
                        self._unparsed |= _unparsed(code)
                    self._keyed.append(rel)
                    if "define" in code:
                        self._macros.update(_FN_MACRO.findall(code))
                        self._defined.update(_defines(code))
                    for c in _UPPER_CALL.finditer(code):
                        self._calls.setdefault(c.group(1), set()).add(rel)
        return self._where

    def _scan(self):
        """The relations (_relations, _directive_relations), read on first need: only a class with a nested
        namesake needs them."""
        if self._relations is None:
            self._index()
            self._relations = []
            for rel in self._keyed:
                code = strip((self.root / rel).read_text(encoding="utf-8", errors="replace").replace("\r\n", "\n"))
                self._relations += _relations(code)
                if "using" in code and "namespace" in code and _DIRECTIVE.search(code):
                    self._relations += _directive_relations(code, Scopes(code))

    def relations(self) -> list:
        """The tree's relations that carry a family name to other names (_relations)."""
        self._scan()
        return self._relations

    def macros(self) -> set[str]:
        """The tree's function-like macros."""
        self._index()
        return self._macros

    def defined(self) -> set[str]:
        """Every macro name the tree defines."""
        self._index()
        return self._defined

    def family(self, qualified: str) -> frozenset[str]:
        """The listed class's family over the tree (module docstring)."""
        if qualified not in self._family:
            s = short(qualified)
            seeds = _holders(self.scoped(s), qualified)
            for rel in sorted({f for name in self.macros() for f in self._calls.get(name, ())}):
                code, scopes, _ = self._file(rel)
                if s in code:
                    calls = [c for c in _UPPER_CALL.finditer(code) if c.group(1) in self._macros]
                    seeds |= _holders(_macro_named(code, scopes, s, self._macros, calls), qualified)
            self._family[qualified] = _closure(seeds, self.relations(), s) if seeds else frozenset()
        return self._family[qualified]

    def scoped(self, name: str) -> frozenset[str]:
        """The full names the tree gives a type, a forward declaration or a namespace whose own name is `name`
        (each also without its anonymous and inline levels); types and declarations in a body left out."""
        if name not in self._scoped:
            self._index()
            out: set[str] = set()
            for rel in self._declared.get(name, ()):
                code, scopes, _ = self._file(rel)
                for full, _, _, plain in _named(code, scopes, name):
                    out.update(n for n in (full, plain) if n)
            self._scoped[name] = frozenset(out)
        return self._scoped[name]

    def unparsed(self, name: str) -> bool:
        """Whether the tree has a class head of `name` the pattern does not read."""
        self._index()
        return name in self._unparsed

    def _file(self, rel: str) -> tuple:
        if rel not in self._files:
            text = (self.root / rel).read_text(encoding="utf-8", errors="replace").replace("\r\n", "\n")
            code = strip(text)
            self._files[rel] = (code, Scopes(code), _usings(code))
        return self._files[rel]

    def _blocks(self, name: str):
        """(file, region) of each type block in the tree whose own name is `name`."""
        for rel in self._index().get(name, ()):
            code, scopes, usings = self._file(rel)
            for k, r in enumerate(scopes.regions):
                if r[2] == "type" and _parts(r[3])[-1:] == [name]:
                    yield rel, k

    def full_names(self, name: str) -> set[str]:
        """The full names of the tree's types whose own name is `name` (types in a body left out)."""
        out = set()
        for rel, k in self._blocks(name):
            full = self._file(rel)[1].full_name(k)
            if full is not None:
                out.add(full)
        return out

    def derives(self, full: str, q: str, slot: str, depth: int = MAX_DEPTH) -> bool:
        """Whether every definition of class `full` in the tree derives from `q` by the rule (module docstring)
        without declaring `slot` itself other than as an `override`."""
        key = (full, q, slot, depth)
        if key not in self._derives:
            self._derives[key] = False   # a cycle refuses
            defs = [(rel, k) for rel, k in self._blocks(short(full)) if self._file(rel)[1].full_name(k) == full]
            self._derives[key] = bool(defs) and all(
                not _declares_slot(self._file(rel)[0], self._file(rel)[1], k, slot)
                and block_derives(*self._file(rel), k, q, self, slot, depth) for rel, k in defs)
        return self._derives[key]


def block_derives(code: str, scopes: Scopes, usings, i: int, q: str, tree: Hierarchy, slot: str,
                  depth: int = MAX_DEPTH) -> bool:
    """Whether type region `i` of `code` derives from the listed class `q` by the rule: one base, resolving to `q`
    here, or to the one class of the tree of that name that resolves here, whose short name this text gives to
    nothing else, whose every head the pattern reads, that declares `slot` only as an `override` and derives from
    `q` itself."""
    bases = _bases(code, scopes, i)
    if not bases or len(bases) != 1:
        return False
    chain, pos = bases[0]
    if resolves(chain, pos, scopes, q, usings):
        # never in a text undecided for q (a nested class of its short name may be what the base names)
        return not _conflicts(code, scopes, q) and not undecided(code, scopes, q, tree)
    if depth <= 1:
        return False
    name = _parts(chain)[-1]
    if tree.unparsed(name) or name in _unparsed(code):
        return False
    found = {f for f in tree.full_names(name) if resolves(chain, pos, scopes, f, usings)}
    if len(found) != 1:
        return False
    (cand,) = found
    return (cand != q and cand != scopes.full_name(i) and not _conflicts(code, scopes, cand)
            and tree.derives(cand, q, slot, depth - 1))


def _override_ties(code: str, scopes: Scopes, usings, table: dict[str, frozenset[str]], tree: Hierarchy) -> dict[int, str]:
    """{offset: "qualified::member"} of each override of a listed slot in a class derived from its listed class."""
    slots: dict[str, list[str]] = {}
    for q, ms in table.items():
        for m in ms:
            if SLOT.fullmatch(m):
                slots.setdefault(m, []).append(q)
    if not slots or "override" not in code or not any(m in code for m in slots):
        return {}
    word = re.compile(r"\b(" + "|".join(map(re.escape, sorted(slots))) + r")\b")
    out: dict[int, str] = {}
    for i, r in enumerate(scopes.regions):
        if r[2] != "type":
            continue
        full = scopes.full_name(i)
        for m, over in _slot_decls(code, scopes, i, word):
            if not over:
                continue
            name = m.group(1)
            owners = [q for q in slots[name] if q != full and block_derives(code, scopes, usings, i, q, tree, name)]
            if len(owners) == 1:
                out[m.start()] = f"{owners[0]}::{m.group(1)}"
    return out


_HIERARCHY: Hierarchy | None = None


def default_hierarchy() -> Hierarchy:
    """The repository's own Hierarchy, built once."""
    global _HIERARCHY
    if _HIERARCHY is None:
        _HIERARCHY = Hierarchy(ROOT)
    return _HIERARCHY


def _member_decl(code: str, m: re.Match) -> bool:
    """Whether the name at `m` is declared there (not used): not after `.`, `->`, `::` or `~`, and followed by
    an array bound, `;`, `=`, `,`, `{`, `(` or a bit-field's `:`."""
    before = code[:m.start()].rstrip()
    if before.endswith((".", "->", "::", "~")):
        return False
    return bool(re.compile(r"\s*(?:\[[^\]]*\]\s*)*(?:[;=,{(]|:(?!:))").match(code, m.end()))


def _declares(text: str, name: str) -> list[tuple[int, int, str]]:
    """(offset, offset of the name, type) of each declaration of `name` in `text`: a type written directly before
    it (with `*`, `&` and `const`), followed by `=`, `;`, `,`, `)`, `[`, `{`, `(` or `:`."""
    rx = re.compile(r"(?<![\w:.>])((?:::\s*)?(?:\w+\s*::\s*)*\w+)\s*(?:<[^<>;{}()]*>)?"
                    r"(?:\s*\bconst\b)?(?:\s*[*&]+(?:\s*\bconst\b)?)*\s*\b(" + re.escape(name)
                    + r")\b(?=\s*(?:[=;,)\[{(]|:(?!:)))")
    return [(m.start(), m.start(2), m.group(1)) for m in rx.finditer(text)
            if _parts(m.group(1))[-1] not in _NOT_A_TYPE and m.group(1).strip() != name]


# What may stand before a variable's name where it is read, not declared (after `(`, an operator or a keyword
# that takes an expression); `,` counts only inside parentheses (an argument), never at statement level.
_EXPR_BEFORE = re.compile(r"(?:[;{}(=!?+\-/%^|<]|&&|\b(?:return|delete|sizeof|throw|case|else|do)\b)\s*$")


def _paren_depth(code: str, start: int, pos: int) -> int:
    d = 0
    for ch in code[start:pos]:
        d += (ch == "(") - (ch == ")")
    return d


def _statement_start(code: str, o: int) -> int:
    """Where the statement holding `o` starts: past the last `;`, `{` or `}` before it."""
    return max(code.rfind(c, 0, o) for c in ";{}") + 1


def _unreadable(code: str, f0: int, f1: int, var: str, parsed: set[int]) -> bool:
    """Whether the function in code[f0:f1] (its head and body) spells `var` where the declaration pattern cannot
    read it and it is not plainly read: as a declarator after `,` or `*` in a list, in a structured binding,
    after a `>` or `decltype(...)` type, as a lambda's parameter. Each spelling must be a declaration `_declares`
    read (`parsed`), the right-hand side of `->`, `.` or `::`, a read for a member (`var->`, `var.`: no
    declarator is followed by those), after something that takes an expression, or after `,` inside parentheses
    (an argument); anything else refuses, at the cost of a tie at most."""
    for m in re.finditer(r"\b" + re.escape(var) + r"\b", code[f0:f1]):
        o = f0 + m.start()
        if o in parsed:
            continue
        before = code[f0:o].rstrip()
        if before.endswith(("->", ".", "::")) or re.match(r"\s*(?:->|\.(?!\.))", code[o + len(var):]):
            continue
        if _EXPR_BEFORE.search(before):
            continue
        s = _statement_start(code, o)
        if before.endswith(",") and _paren_depth(code, s, o) > 0 and not re.search(r"\[[^\[\]]*$", code[s:o]):
            continue
        return True
    return False


def _scope_of(code: str, scopes: Scopes, fn: int, o: int) -> int | None:
    """The region a declaration at `o` (in function `fn`, its head or body) is visible in: the region whose head
    holds it (a parameter list, a condition), else the innermost region that holds it; None when it sits inside
    parentheses that belong to no braced region (`for (T p : v) stmt;`), whose scope the text does not show."""
    for k in range(len(scopes.regions) - 1, -1, -1):
        r = scopes.regions[k]
        if r[5] <= o < r[0] and (k == fn or fn in scopes.chain_of(k)):
            return k
    inner = scopes.innermost(o)
    if inner == -1 or _paren_depth(code, _statement_start(code, o), o) > 0:
        return None
    return inner


def _variable_ties(code: str, scopes: Scopes, usings, q: str, members: frozenset[str],
                   undecided_text: bool = False, macros=frozenset()) -> dict[int, str]:
    """{offset: "qualified::member"} of the uses the variable rule would tie, wherever the text is; none in a
    text undecided for q, and none through a type whose qualifier continues one the pattern did not read (or a
    macro of `macros` stands before it)."""
    out: dict[int, str] = {}
    if undecided_text:
        return out
    for a in re.finditer(r"\b(\w+)\s*(?:->|\.)\s*(\w+)\b", code):
        var, mem = a.group(1), a.group(2)
        if mem not in members or var == "this":
            continue
        if code[:a.start()].rstrip().endswith(("->", ".", "::")):
            continue   # a member of something else, not a plain variable
        ch = scopes.chain(a.start())
        fn = next((k for k in ch if scopes.regions[k][2] == "other"), None)
        if fn is None or any(scopes.regions[k][2] == "type" for k in ch if k > fn):
            continue
        f0, f1 = scopes.regions[fn][5], scopes.regions[fn][1]
        decls = [(f0 + o, f0 + n, t) for o, n, t in _declares(code[f0:f1], var)]
        if _unreadable(code, f0, f1, var, {n for _, n, _ in decls}):
            continue
        seen = []
        for o, n, t in decls:
            if n >= a.start():
                break
            k = _scope_of(code, scopes, fn, n)
            if k is None:
                seen = None
                break
            if k in ch:
                seen.append((o, t))
        if (seen and resolves(seen[-1][1], seen[-1][0], scopes, q, usings)
                and not _continued(code, seen[-1][0], seen[-1][1], macros)):
            out[a.start(2)] = f"{q}::{mem}"
    return out


def variable_ties(code: str, table: dict[str, frozenset[str]] | None = None,
                  tree: Hierarchy | None = None) -> dict[int, str]:
    """{offset: "qualified::member"} of the uses in `code` (comments and strings already blanked) the variable
    rule would tie in any file, acknowledged or not: what tools/documented_unknowns.py --uses lists. `tree` gives
    a listed class's family (by default the repository's with the default table, else the text's own only)."""
    if tree is None:
        tree = default_hierarchy() if table is None else Hierarchy(None)
    table = default() if table is None else table
    todo = {q: ms for q, ms in table.items() if short(q) in code and any(m in code for m in ms)}
    if not todo:
        return {}
    scopes, usings, out = Scopes(code), _usings(code), {}
    for q, members in todo.items():
        if not _clashes(code, scopes, q):
            out.update(_variable_ties(code, scopes, usings, q, members, undecided(code, scopes, q, tree),
                                      _macro_names(code, tree)))
    return out


def spans(code: str, table: dict[str, frozenset[str]] | None = None, path: str | None = None,
          uses: dict[tuple[str, str], frozenset[str]] | None = None, tree: Hierarchy | None = None) -> dict[int, str]:
    """{offset: "qualified::member"} of each place in `code` (comments and strings already blanked) where a
    listed name is a member of its listed class, by the rules of the module docstring. `path` is the text's
    repository-relative file; a use through a variable is tied only when `uses` (by default the table's, else
    none) acknowledges that file for that member. `tree` is the Hierarchy the override rule follows bases through
    (by default the repository's with the default table, else none: only bases the text itself resolves)."""
    if tree is None:
        tree = default_hierarchy() if table is None else Hierarchy(None)
    if uses is None:
        uses = default_uses() if table is None else {}
    table = default() if table is None else table
    todo = {q: ms for q, ms in table.items() if short(q) in code and any(m in code for m in ms)}
    slot_names = {m for ms in table.values() for m in ms if SLOT.fullmatch(m)}
    overrides = "override" in code and any(m in code for m in slot_names)
    if not todo and not overrides:
        return {}
    scopes = Scopes(code)
    usings = _usings(code)
    out: dict[int, str] = _override_ties(code, scopes, usings, table, tree) if overrides else {}
    for q, members in todo.items():
        if _clashes(code, scopes, q):
            continue
        # a text undecided for q (a nested class of its short name may be named here): only the class's own block
        # ties
        undecided_text = undecided(code, scopes, q, tree)
        macros = _macro_names(code, tree)
        word =re.compile(r"\b(" + "|".join(map(re.escape, sorted(members))) + r")\b")
        s = re.escape(short(q))
        # the class's own block, its direct declarations only
        for i, r in enumerate(scopes.regions):
            if r[2] == "type" and scopes.full_name(i) == q:
                for m in word.finditer(code, r[0], r[1]):
                    if scopes.innermost(m.start()) == i and _member_decl(code, m):
                        out[m.start()] = f"{q}::{m.group(1)}"
        # qualified by the class, through a qualifier the pattern reads whole
        for m in re.finditer(r"(?<![\w:])((?:::\s*)?(?:\w+\s*::\s*)*" + s + r")\s*::\s*(\w+)\b", code):
            if (m.group(2) in members and not undecided_text
                    and not _continued(code, m.start(), m.group(1), macros) and resolves(m.group(1), m.start(), scopes, q, usings)):
                out[m.start(2)] = f"{q}::{m.group(2)}"
        # bare in the body of the class's own function defined out of its block, at namespace scope
        for m in re.finditer(r"(?<![\w:])((?:::\s*)?(?:\w+\s*::\s*)*" + s + r")\s*::\s*~?\w+\s*\(", code):
            if (undecided_text or scopes.namespaces(m.start()) is None
                    or _continued(code, m.start(), m.group(1), macros) or not resolves(m.group(1), m.start(), scopes, q, usings)):
                continue
            depth, j = 0, m.end() - 1
            for j in range(m.end() - 1, len(code)):
                depth += (code[j] == "(") - (code[j] == ")")
                if depth == 0:
                    break
            tail = _DEF_TAIL.match(code, j + 1)
            body = next((k for k, r in enumerate(scopes.regions) if r[0] == tail.end()), None)
            if body is None or scopes.regions[body][2] != "other" or scopes.regions[body][5] > m.start():
                continue
            head = code[scopes.regions[body][5]:m.start()]
            if not _DEF_HEAD.fullmatch(head):
                continue
            b0, b1 = scopes.regions[body][0], scopes.regions[body][1]
            whole = code[m.start():b1]
            for u in word.finditer(code, b0, b1):
                if _declares(whole, u.group(1)):
                    continue   # the function names something else so
                if any(scopes.regions[k][2] == "type" for k in scopes.chain(u.start()) if k > body):
                    continue   # a local type's member
                before = code[b0:u.start()].rstrip()
                if before.endswith("::") or (before.endswith(("->", ".")) and not re.search(r"\bthis\s*(?:->|\.)$",
                                                                                           before)):
                    continue
                out[u.start()] = f"{q}::{u.group(1)}"
        # on a plain variable of the class's type, in a file the row acknowledges
        if path is not None:
            for o, name in _variable_ties(code, scopes, usings, q, members, undecided_text, macros).items():
                if path in uses.get((q, name.rsplit("::", 1)[1]), ()):
                    out.setdefault(o, name)
    return out


def row_problems(rows: list[dict]) -> list[str]:
    """What is wrong with the table on its own: columns, the forms of its values, duplicates."""
    out, seen = [], set()
    for i, r in enumerate(rows, 2):
        where = f"data/documented_unknowns.csv:{i}"
        if set(r) != set(COLUMNS) or any(r[k] is None for k in COLUMNS):
            out.append(f"{where}: columns must be {','.join(COLUMNS)}")
            continue
        c, m, k, h, d, b, e, u = (r[col].strip() for col in COLUMNS)
        for f in u.split():
            if not USE_PATH.fullmatch(f):
                out.append(f"{where}: use {f!r} is not a source file under src/, include/, drafts/ or lib/")
        if not CLASS.fullmatch(c):
            out.append(f"{where}: class {c!r} is not a (qualified) class name")
        if k not in KINDS:
            out.append(f"{where}: kind {k!r} is not one of {', '.join(KINDS)}")
        elif k == "name" and not MEMBER.fullmatch(m):
            out.append(f"{where}: member {m!r} is not a neutral member or slot placeholder (field_0x.., unk_0x.., "
                       "vf_0x.., vf_<n>); a function's own name, a type, a global or a pad_ array is never listed")
        elif k == "pointee":
            if not IDENTIFIER.fullmatch(m) or SLOT.fullmatch(m):
                out.append(f"{where}: member {m!r} is not a data member's name (a `pointee` row is a pointer member)")
            if u:
                out.append(f"{where}: a `pointee` row ties no name, so it lists no uses")
        if not (h.startswith("include/") and h.endswith(".h")):
            out.append(f"{where}: header {h!r} is not a header under include/")
        if not DATE.fullmatch(d):
            out.append(f"{where}: date {d!r} is not YYYY-MM-DD")
        if not DECIDED_BY.fullmatch(b):
            out.append(f"{where}: decided_by {b!r} is not the pull request that added the row (#<number>), "
                       "whose description records the whole-binary search")
        if len(e.split()) < 5:
            out.append(f"{where}: the evidence is empty or not a sentence (who writes, who reads, what search)")
        if (c, m, k) in seen:
            out.append(f"{where}: {c}::{m} is listed twice")
        seen.add((c, m, k))
    return out


def source_problems(rows: list[dict], root: Path = ROOT) -> list[str]:
    """What the source contradicts: the header is missing; it does not define the class's block inside the
    listed namespaces; the block does not declare the member directly under that name; or the comment directly
    above the declaration does not say "Documented unknown" (kind `name`). A `pointee` row's member must be a
    non-static data member declared exactly `void*` (EXACT_VOID_POINTER, DATA_MEMBER_END), and the comment line
    directly above it must open with "Pointee's class not known yet"."""
    out = []
    for i, r in enumerate(rows, 2):
        where = f"data/documented_unknowns.csv:{i}"
        c, m, h = ((r.get(k) or "").strip() for k in ("class", "member", "header"))
        if not (c and m and h) or kind(r) not in KINDS:
            continue
        path = root / h
        if not path.is_file():
            out.append(f"{where}: {h} does not exist")
            continue
        text = path.read_text(encoding="utf-8", errors="replace").replace("\r\n", "\n")
        code = strip(text)
        scopes = Scopes(code)
        blocks = [k for k, reg in enumerate(scopes.regions) if reg[2] == "type" and scopes.full_name(k) == c]
        if not blocks:
            out.append(f"{where}: {h} does not define class {c} (its block inside the namespaces it names)")
            continue
        decl = None
        for k in blocks:
            reg = scopes.regions[k]
            decl = next((d for d in re.finditer(r"\b" + re.escape(m) + r"\b", code[:reg[1]])
                         if d.start() > reg[0] and scopes.innermost(d.start()) == k and _member_decl(code, d)), None)
            if decl:
                break
        if not decl:
            out.append(f"{where}: class {c} in {h} declares no member {m} directly (renamed or removed: delete the "
                       "row when a source names it)")
            continue
        line = code.count("\n", 0, decl.start())
        lines, raw = code.split("\n"), text.split("\n")
        above = []
        j = line - 1
        while j >= 0 and raw[j].strip().startswith("//") and not lines[j].strip():
            above.append(raw[j])
            j -= 1
        if kind(r) == "pointee":
            head = code[_statement_start(code, decl.start()):decl.start()]
            if not (EXACT_VOID_POINTER.fullmatch(head) and DATA_MEMBER_END.match(code, decl.end())):
                out.append(f"{where}: {c}::{m} in {h} is not a non-static data member declared exactly void* (a "
                           "method, a static, or a type that only contains void* is not one; a typed pointee has a "
                           "class now, so delete the row)")
            opener = raw[line - 1].strip() if line >= 1 and above else ""
            if not opener.startswith("//") or not opener[2:].strip().lower().startswith(POINTEE_MARK):
                out.append(f"{where}: the comment line directly above {c}::{m} in {h} does not open with \"Pointee's "
                           "class not known yet\"")
        elif MARK not in " ".join(above).lower():
            out.append(f"{where}: the comment directly above {c}::{m} in {h} does not say \"Documented unknown\"")
    return out


def _comment_above(text: str, code: str, offset: int) -> str:
    """The comment lines directly above the line holding `offset` (no blank line between), joined."""
    line = code.count("\n", 0, offset)
    lines, raw = code.split("\n"), text.split("\n")
    above, j = [], line - 1
    while j >= 0 and raw[j].strip().startswith("//") and not lines[j].strip():
        above.append(raw[j])
        j -= 1
    return " ".join(reversed(above))


def override_problems(rows: list[dict], root: Path = ROOT, tree: Hierarchy | None = None) -> list[str]:
    """Each override the rule ties (module docstring) whose comment directly above does not say "Documented
    unknown" and name its row as `Class::member`: every source under SOURCE_DIRS that spells `override` and a
    listed slot's name."""
    table = index(rows)
    names = sorted({m for ms in table.values() for m in ms if SLOT.fullmatch(m)})
    if not names:
        return []
    probe = re.compile(r"\b(?:" + "|".join(map(re.escape, names)) + r")\b")
    tree, out = tree or Hierarchy(root), []
    for d in SOURCE_DIRS:
        base = root / d
        if not base.is_dir():
            continue
        for p in sorted(base.rglob("*")):
            if p.suffix not in SOURCE_SUFFIXES or not p.is_file():
                continue
            text = p.read_text(encoding="utf-8", errors="replace").replace("\r\n", "\n")
            if "override" not in text or not probe.search(text):
                continue
            code = strip(text)
            scopes = Scopes(code)
            rel = p.relative_to(root).as_posix()
            for o, name in sorted(_override_ties(code, scopes, _usings(code), table, tree).items()):
                note = _comment_above(text, code, o)
                if MARK not in note.lower() or not re.search(r"(?<![\w:])" + re.escape(name) + r"(?!\w)", note):
                    out.append(f"{rel}:{code.count(chr(10), 0, o) + 1}: the override of {name} needs a comment "
                               f"directly above it that says \"Documented unknown ({name})\" and what it does here")
    return out


def _definitions(root: Path | None, h: str, c: str) -> list[int]:
    """The lines of `h` (under `root`) where class `c`'s block opens; [] when there is no root or no file."""
    path = root / h if root is not None else None
    if path is None or not path.is_file():
        return []
    code = strip(path.read_text(encoding="utf-8", errors="replace").replace("\r\n", "\n"))
    scopes = Scopes(code)
    return [code.count("\n", 0, r[0]) + 1 for k, r in enumerate(scopes.regions)
            if r[2] == "type" and scopes.full_name(k) == c]


def file_problems(rel: str, text: str, rows: list[dict], root: Path | None = None,
                  tree: Hierarchy | None = None) -> list[str]:
    """What a source file `rel` (relative to the repository) does with a listed class's short name: define
    another type of it, define the class outside its listed header or twice in it, alias it, use it as a
    template parameter, declare it ahead in another namespace, or bring another class of the name into scope
    with a `using`. Another class of the name strictly inside the listed class's own scope (a class or namespace
    there holds it, through no anonymous or inline namespace: `CCutSceneDef::CActorDef` beside `CActorDef`) is a
    different class, not one of these. `root` names the listed header's own lines in a message; `tree` (by
    default the text's only) holds the other classes of the name a `using` may bring in."""
    out = []
    code = strip(text.replace("\r\n", "\n"))
    scopes = None
    for c, h in sorted({((r.get("class") or "").strip().lstrip(":"), (r.get("header") or "").strip())
                        for r in rows}):
        s = short(c)
        if not c or not re.search(r"\b" + re.escape(s) + r"\b", code):
            continue
        scopes = scopes or Scopes(code)
        e = re.escape(s)
        line = lambda p: code.count("\n", 0, p) + 1  # noqa: E731
        own = []
        for k, reg in enumerate(scopes.regions):
            if reg[2] == "type" and _parts(reg[3])[-1:] == [s]:
                full = scopes.full_name(k)
                if full != c:
                    if full is not None and not _transparent(scopes, k) and _inside(full, c):
                        continue   # another class, inside the listed one's scope
                    out.append(f"{rel}:{line(reg[0])}: defines a type named {s} ({full or 'in a body'}) besides {c}")
                elif rel != h:
                    lines = _definitions(root, h, c)
                    where = f" (its definition there: {', '.join(f'{h}:{n}' for n in lines)})" if lines else ""
                    out.append(f"{rel}:{line(reg[0])}: defines {c} outside {h}{where}")
                else:
                    own.append(line(reg[0]))
        if len(own) > 1:
            out.append(f"{rel}:{own[1]}: defines {c} more than once in {h} (lines {', '.join(map(str, own))}), so "
                       "the row cannot tell which definition it means")
        for m in re.finditer(r"\busing\s+" + e + r"\s*=|\btypedef\b[^;{}]*\b" + e + r"\s*;", code):
            out.append(f"{rel}:{line(m.start())}: aliases the name {s}")
        for m in re.finditer(r"\b(?:class|typename)\s+" + e + r"\s*(?=[,>=])", code):
            out.append(f"{rel}:{line(m.start())}: uses {s} as a template parameter")
        for full, o, transparent, _ in _named(code, scopes, s):
            if code[o] == "{":
                continue   # a block: the types are judged above, a namespace of the name is not a declaration
            if full == c or (full is not None and not transparent and _inside(full, c)):
                continue
            scope = c.rsplit("::", 1)[0] if "::" in c else "the global"
            out.append(f"{rel}:{line(o)}: declares a {s} outside {scope} namespace")
        # a `using` that brings another class of the name into a scope, where the short name stands for it too
        # (a using-declaration of the name is one only when it names the listed class, as written from where it
        # stands: through a namespace alias or into another namespace, it may name another class)
        for m in _USING_DECL(s).finditer(code):
            if not resolves(m.group(1), m.start(), scopes, c, ([], [])):
                out.append(f"{rel}:{line(m.start())}: brings {re.sub(r'[ \t\n]+', '', m.group(1))} into scope "
                           f"(using), which is not plainly {c}: {s} may name it")
    return out


def undecided_files(rows: list[dict], root: Path = ROOT, tree: Hierarchy | None = None) -> dict[str, list[str]]:
    """{listed class: the sources under SOURCE_DIRS undecided for it} for each class whose family is not empty."""
    tree = tree or Hierarchy(root)
    fams = {q: tree.family(q) for q in index(rows)}
    fams = {q: f for q, f in fams.items() if f}
    out: dict[str, list[str]] = {q: [] for q in fams}
    if not fams:
        return out
    for d in SOURCE_DIRS:
        base = root / d
        if not base.is_dir():
            continue
        for p in sorted(base.rglob("*")):
            if p.suffix not in SOURCE_SUFFIXES or not p.is_file():
                continue
            code = strip(p.read_text(encoding="utf-8", errors="replace").replace("\r\n", "\n"))
            words = set(_WORD.findall(code))
            for q in fams:
                if (words & fams[q] or "namespace" in words) and undecided(code, Scopes(code), q, tree):
                    out[q].append(p.relative_to(root).as_posix())
    return out


def undecided_problems(rows: list[dict], root: Path = ROOT, tree: Hierarchy | None = None) -> list[str]:
    """Each spelling of a listed member's name in a source undecided for its class (module docstring) that the
    class's own block does not tie: what the old rule refused as a clash, which a person resolves by moving the
    use out of the holder's reach."""
    tree = tree or Hierarchy(root)
    table, acknowledged, out = index(rows), uses_index(rows), []
    for q, files in sorted(undecided_files(rows, root, tree).items()):
        members = table[q]
        word = re.compile(r"\b(" + "|".join(map(re.escape, sorted(members))) + r")\b")
        for rel in files:
            code = strip((root / rel).read_text(encoding="utf-8", errors="replace").replace("\r\n", "\n"))
            scopes = Scopes(code)
            # a directive reaches every text that includes this one, which may not spell a family name itself
            for m in _open_directives(code, scopes, family(code, scopes, q, tree), tree):
                out.append(f"{rel}:{code.count(chr(10), 0, m.start()) + 1}: `using namespace` of a name that may "
                           f"hold or lead to another class of the name {short(q)}, for every file that includes "
                           f"this one: name the namespace's classes explicitly instead")
            if not word.search(code):
                continue
            tied = spans(code, {q: members}, rel, {k: v for k, v in acknowledged.items() if k[0] == q}, tree)
            for m in word.finditer(code):
                k = scopes.innermost(m.start())
                if (k != -1 and scopes.regions[k][2] == "type" and scopes.full_name(k) not in (None, q)
                        and _member_decl(code, m)):
                    continue   # another class's own member, declared in its block: not a use of q's
                if m.start() not in tied:
                    out.append(f"{rel}:{code.count(chr(10), 0, m.start()) + 1}: {m.group(1)} here may belong to "
                               f"another class of the name {short(q)} (the file names {q}'s nested namesake's "
                               f"holder or a `using namespace`): move the use out of the holder's reach")
    return out


def qualified_problems(rows: list[dict], root: Path = ROOT, tree: Hierarchy | None = None) -> list[str]:
    """Each listed member reached, in a source not undecided for its class, through a qualified name of the
    class's short name that is not plainly the class: a qualifier the pattern does not read whole (`Outer<int>::`,
    `decltype(h)::`, `M(x)::`) or one that names another class, written before `::member` or as the type of the
    variable the member is read on, or one a macro stands before (`decltype(h) SEP C`). Such a name ties nothing,
    so the old rule's refusal stands."""
    tree = tree or Hierarchy(root)
    table, out = index(rows), []
    for rel, text in _sources(rows, root):
        code = strip(text.replace("\r\n", "\n"))
        scopes, usings, macros = None, None, None
        for q, members in sorted(table.items()):
            s = short(q)
            if s not in code or not any(m in code for m in members):
                continue
            if scopes is None:
                scopes, usings, macros = Scopes(code), _usings(code), _macro_names(code, tree)
            if undecided(code, scopes, q, tree):
                continue   # every spelling there is reported by undecided_problems

            def foreign(chain: str, at: int) -> bool:
                return (_continued(code, at, chain, macros)
                        or ("::" in chain and not resolves(chain, at, scopes, q, usings)))

            def foreign_end(end: int) -> bool:
                """Whether the qualified name ending at `end` (in q's short name) is foreign, taking in the whole
                chain the pattern can read before it."""
                c = re.search(r"((?:::\s*)?(?:\w+\s*::\s*)*" + re.escape(s) + r")$", code[:end])
                return bool(c) and foreign(c.group(1), c.start(1))

            word = "|".join(map(re.escape, sorted(members)))
            found = [m.start(2) for m in re.finditer(r"(?<![\w:])((?:::\s*)?(?:\w+\s*::\s*)*" + re.escape(s)
                                                     + r")\s*::\s*(" + word + r")\b", code)
                     if foreign(m.group(1), m.start())]
            for a in re.finditer(r"\b(\w+)\s*(?:->|\.)\s*(" + word + r")\b", code):
                # the variable's type spelled `...Short` before it, whatever the declaration pattern reads
                typed = re.finditer(r"(?<!\w)" + re.escape(s) + r"\b(?=\s*(?:\bconst\b\s*)?[*&]*\s*(?:\bconst\b\s*)?"
                                    + re.escape(a.group(1)) + r"\b)", code)
                if any(foreign_end(t.end()) for t in typed):
                    found.append(a.start(2))
            for o in sorted(set(found)):
                out.append(f"{rel}:{code.count(chr(10), 0, o) + 1}: {_WORD.match(code, o).group(0)} is reached "
                           f"through a qualified {s} that is not plainly {q} (a qualifier the pattern does not "
                           f"read whole, or another class): write {q} by its own name or move the use")
    return out


DEFINE_DIRS = SOURCE_DIRS + ("port",)   # where a #define of a listed class's short name is looked for
BUILD_FLAGS = "tools/buildcfg.py"   # the compiler flags, whose -D names are macros of every source


def define_problems(rows: list[dict], root: Path = ROOT) -> list[str]:
    """Each `#define` (continued lines joined) under DEFINE_DIRS, and each `-D` in BUILD_FLAGS, whose macro name
    is a listed class's short name: every spelling of the name would then be something else, so no file may."""
    names = {short((r.get("class") or "").strip()) for r in rows} - {""}
    if not names:
        return []
    probe = re.compile(r"\b(?:" + "|".join(map(re.escape, sorted(names))) + r")\b")
    out = []
    for d in DEFINE_DIRS:
        base = root / d
        if not base.is_dir():
            continue
        for p in sorted(base.rglob("*")):
            if p.suffix not in SOURCE_SUFFIXES or not p.is_file():
                continue
            text = p.read_text(encoding="utf-8", errors="replace")
            if not probe.search(_SPLICE.sub("", text)):
                continue
            for n, line in _logical_lines(strip(text.replace("\r\n", "\n"))):
                m = _DEFINE_NAME.match(line)
                if m and m.group(1) in names:
                    out.append(f"{p.relative_to(root).as_posix()}:{n}: defines a macro named {m.group(1)}, the short "
                               f"name of a listed class: no file may redefine it")
    flags = root / BUILD_FLAGS
    if flags.is_file():
        for n, line in enumerate(flags.read_text(encoding="utf-8", errors="replace").splitlines(), 1):
            for m in re.finditer(r"-D\s*(\w+)", line):
                if m.group(1) in names:
                    out.append(f"{BUILD_FLAGS}:{n}: defines a macro named {m.group(1)} for every source (-D), the "
                               f"short name of a listed class: no flag may redefine it")
    return out


def _sources(rows: list[dict], root: Path):
    """(relative path, text) of every source under SOURCE_DIRS that spells a listed class's short name. lib/'s
    submodules (lib/nnsdk, lib/musl) are scanned when checked out; one that is not is an empty directory."""
    names = sorted({short((r.get("class") or "").strip()) for r in rows} - {""})
    if not names:
        return
    probe = re.compile(r"\b(?:" + "|".join(map(re.escape, names)) + r")\b")
    for d in SOURCE_DIRS:
        base = root / d
        if not base.is_dir():
            continue
        for p in sorted(base.rglob("*")):
            if p.suffix not in SOURCE_SUFFIXES or not p.is_file():
                continue
            text = p.read_text(encoding="utf-8", errors="replace")
            if probe.search(text):
                yield p.relative_to(root).as_posix(), text


def tree_problems(rows: list[dict], root: Path = ROOT, tree: Hierarchy | None = None) -> list[str]:
    """file_problems over every source under src/, include/, drafts/ and lib/."""
    out, tree = [], tree or Hierarchy(root)
    for rel, text in _sources(rows, root):
        out += file_problems(rel, text, rows, root, tree)
    return out


def unlisted_uses(rows: list[dict], root: Path = ROOT, tree: Hierarchy | None = None) -> list[str]:
    """A report, never a failure (the module docstring): each place the variable rule would tie a use in a file its
    row does not acknowledge (not tied there), and each acknowledged file that has no such use (stale)."""
    table, acknowledged = index(rows), uses_index(rows)
    found: dict[tuple[str, str], set[str]] = {}
    out, tree = [], tree or Hierarchy(root)
    for rel, text in _sources(rows, root):
        code = strip(text.replace("\r\n", "\n"))
        for o, name in sorted(variable_ties(code, table, tree).items()):
            q, m = name.rsplit("::", 1)
            found.setdefault((q, m), set()).add(rel)
            if rel not in acknowledged.get((q, m), ()):
                out.append(f"{rel}:{code.count(chr(10), 0, o) + 1}: a use of {name} through a variable, in a file "
                           "its row's `uses` does not list (not tied): to tie it, check the variable's type, then "
                           "add the file")
    for (q, m), files in sorted(acknowledged.items()):
        for f in sorted(files - found.get((q, m), set())):
            out.append(f"data/documented_unknowns.csv: {q}::{m} lists {f} in `uses`, which has no use of it "
                       "through a variable (stale: remove it)")
    return out


def problems(rows: list[dict] | None = None, root: Path = ROOT) -> list[str]:
    """Every problem of the table: on its own, against its header and against the tree (the uses through a variable
    are a report, unlisted_uses). The passes about the tree hold the name ties, so they read the rows of kind `name`
    only."""
    rows = read() if rows is None else rows
    tree = Hierarchy(root)   # one index of the tree for the passes that read it
    tied = name_rows(rows)
    return (row_problems(rows) + source_problems(rows, root) + tree_problems(tied, root, tree)
            + override_problems(tied, root, tree)
            + undecided_problems(tied, root, tree) + qualified_problems(tied, root, tree)
            + define_problems(tied, root))
