#!/usr/bin/env python3
"""Class declarations for reflected classes, from the reflection tables and two hand-kept tables: include/reflected/.

A reflected class registers its name, its parent, its size and each member's name, type and offset
(data/reflection_types.csv, data/reflection_fields.csv). This writes one header per selected class (and
per class of their base chains): the class with its real name, its base, its members by name and type at
their offsets, `pad_0x<offset>` arrays for the gaps nothing describes, and static_asserts on its size and
every member's offset. tools/gen_reflection.py then writes those classes' reflection functions as the
class's own static members (base/reflection/ReflectedClass.h), with sizeof(T) for the size and
offsetof(T, member) for each field. The class declares the refl_ functions it has (named in data/functions/
or by a source) and its descriptor, `struct refl_Description`.

The header is the class's one declaration, so what the reflection does not record is kept in two tracked
tables that this merges in (a header is never edited by hand), and a third file names the member types a
`type` can spell:

  data/class_member_types.csv  spelling,size,align,declaration,note
      A member type beyond the built-in ones (the reflected primitives and the integer spellings, in code):
      `spelling` as `type` writes it, `size` and `align` in hex, `declaration` empty (no header needed), a
      header under include/ (ends in .h, included) or a forward declaration (written ahead of the class: a
      pointer to a type the class only names), `note` which class's member uses it and why. A new type a layout
      needs is a row here, not an edit of this file.

  data/class_members.csv  class,offset,type,name,init,source,note
      A member the reflection does not describe, at its offset: `type` is a spelling (f32, bool,
      base::math::CVector3D, ...) or a reflected type name, `name` its real name or a placeholder
      (`field_0x50`) when none is known (the rules for names are CLAUDE.md's), `source` what they rest on, ending
      in `(checked #N)` once a second reader has read name and note against the code, `note` a comment written
      after it (above it when it starts "Documented unknown": data/documented_unknowns.csv). A snake_case name
      is taken as a guess (INFERRED_NAMES): the note says so only of a name of another form, and says where a
      snake_case name that is not inferred comes from. A member whose
      type spells void* starts its note "Untyped by design" (an erasure a developer would write) or "Pointee's
      class not known yet" (tools/refl_families.py reads these; UNTYPED_BY_DESIGN), and the second kind's note goes
      above it too, where a `pointee` row of data/documented_unknowns.csv is checked against it. A row at a
      reflected member's offset, with its name, adds only `init`: the member's
      default initializer, as the class's constructor sets it. A member that only subclasses register is the
      base's row (its bytes are the base's): a subclass that registers it, by that name, offset and type, does
      not declare it again. `source` says where the knowledge comes
      from (the matched function that uses it, RTTI, a string).
  data/class_methods.csv  class,kind,declaration,address,definition,source
      kind `vtable`: the class's virtual table is the original's object at `address` (written as
      `// vtable g_unk_<address>` on the class, which tools/dread/asm_labels.py reads).
      kind `ctor`, `dtor`, `static` or `plain`: `declaration` is written into the class body. A
      constructor's or destructor's `address` names the original's function (`// fn_<address>` after
      it, which tools/dread/asm_labels.py reads). Any other method takes no address: name the function
      through tools/rename.py and declare the method plainly (an asm label would hide the name). `definition` `default` defines it after the class as
      `inline T::T() = default;`: a constructor the original inlines, user-provided, so `T()` does not
      zero the object before running it. A destructor row replaces a root's generated destructor.
      kind `virtual <slot>`: a virtual function the class adds, in that slot of the table (a root's first
      is 3, after the getter and the two destructor slots; the rows of a class and its bases count up).

Reflected enums: an enum nested in a declared class is declared in its body, and an enum at namespace scope (not
nested in a reflected class) whose values are recorded has a header of its own, include/reflected/<its path>.h,
which a member of its type includes. Each has the underlying type its descriptor gives (src/reflection_types/,
named in data/functions/) and the names and values its value registration gives it, in that order
(data/reflection_enum_values.csv, which tools/gen_types.py writes). A nested enum with none recorded, or with a
registered name that cannot be an enumerator as written (ENUMERATOR_RULE), is declared opaque; such an enum at
namespace scope has no header (a data/class_member_types.csv row may declare it opaque).

An overlap or a misaligned member, a member past the class's data, a type the generator cannot spell,
a malformed row (a missing column, an offset or address that is not hex), a second row for one member
or a second virtual table is an error, reported with the file and line.

Padding: a gap that the next member's alignment explains (and a leaf class's tail padding) is left to
the compiler, so the implicit copy of a class copies its members, not its padding. A base class's trailing
gap ends where the first member of a derived class starts when that is before the end of the base (the
derived class reuses the base's tail padding, as the Itanium C++ ABI lays out a derived class whose base is
not a POD), unless every derived class's first member starts where its alignment puts it anyway (a derived
class with no members passes the question to its own): that gap is left to the compiler too. A derived class
whose own bytes start with a padding array declares it `alignas` the base's size, so it does not move into that
gap either; a derived class with a member the generator cannot spell is not declared, so it does not count.

A root class's virtual table is declared as the reflection sources call it: the class getter in slot 0
and the destructor after it (base/reflection/ReflectedClass.h, ClassOf and Destroy). The getter has no
known name and is called by what it returns, refl_GetDynamicClass (base/reflection/CClass.h, ReflectedObject). A
root that registers a member where the table's pointer would be has no virtual table, and is declared with none.
A class data/functions/ names a T::refl_GetDynamicClass for (tools/gen_reflection.py, dynamic_class_names)
declares its override; its reflection source defines it beside the getter.
Every other class declares its destructor out of line
(`~T() override;`, or a `dtor` row's declaration), defined nowhere here: it is the class's key function, so
no unit that constructs the class emits a weak copy of its virtual table or of the implicit destructors.

Which classes: the rule is every reflected class the generator can express (its whole base chain lays out
to its reflected size, every member type is spelled, a class it is nested in passes the rule too, and
src/reflection/ names no type nested in it other than a reflected enum or class) and whose reflection source
converts (src/reflection/ writes its block in the declared form, or tools/gen_reflection.py's pass would), and
then every unit compiles: a source of src/reflection/ that would both see a declared class (through a class it
converts, its bases or the classes it is nested in) and open a namespace of that class's name (a block it keeps
in the namespace form, the getter of a parent that is not declared, the guard and the registration of a tunable
class that keeps the namespace form, `fields_added` and `refl_RegisterTunable`) leaves that class, its
subclasses and the classes nested in it out. A namespace-form block under a declared parent opens no namespace
of the parent's name: it takes the getter from the class (DREAD_REFLECTED_CLASS_WITH_DECLARED_PARENT). A
declared tunable class has its guard, which data/global_names.csv names, and its registration as members
(tools/gen_reflection.py, class_statics_by_name). A reflected class nested in another (a CTunable* class in its
host, say) is declared in its host's body and defined in a header of its own, `class X::Y`, which includes the
host's.
data/class_scope.csv (`class,reason`) limits the output: `*` for every class, or the classes by name (the
classes the two tables name are in scope too); a row with a reason leaves that class (and its subclasses)
out, for a reason the rule cannot see. A class in scope that fails the rule is an error.

Usage:
  python tools/gen_classes.py            # write include/reflected/ (and drop headers no longer selected)
  python tools/gen_classes.py --check    # exit 1 if include/reflected/ is not what this would write
  python tools/gen_classes.py --rule     # how many classes the rule selects with no scope, and why not the rest
  python tools/gen_classes.py --views    # declared classes whose hand-written unit still defines Unk... types
The output is generated: regenerate, never hand-edit.
"""

from __future__ import annotations

import argparse
import csv
import re
import sys
from dataclasses import dataclass, field
from pathlib import Path

# Tracked files and the standard library only: CI's policy job runs --check without game data or capstone.
sys.path.insert(0, str(Path(__file__).resolve().parent))
from dread import global_names  # noqa: E402
from dread.declared_class import CLASS_BLOCK, declared_class_block  # noqa: E402
from dread.names import GUESSES  # noqa: E402

ROOT =Path(__file__).resolve().parent.parent
OUT = ROOT / "include" / "reflected"
TYPES = ROOT / "data" / "reflection_types.csv"
FIELDS = ROOT / "data" / "reflection_fields.csv"
MEMBERS = ROOT / "data" / "class_members.csv"
METHODS = ROOT / "data" / "class_methods.csv"
SCOPE = ROOT / "data" / "class_scope.csv"
MEMBER_TYPES_CSV = ROOT / "data" / "class_member_types.csv"
FUNCTIONS = ROOT / "data" / "functions"
REFLECTION = ROOT / "src" / "reflection"

# Reflected member types a declaration can spell: (spelling, size, alignment, header).
MEMBER_TYPES = {
    "float": ("f32", 4, 4, None),
    "bool": ("bool", 1, 1, None),
    "int": ("s32", 4, 4, None),
    "unsigned": ("u32", 4, 4, None),
    "base::global::CStrId": ("base::global::CStrId", 8, 8, "base/global/CStrId.h"),
    "base::global::CRntString": ("base::global::CRntString", 0x30, 8, "base/global/CRntString.h"),
    # 8 bytes, as its descriptor says (PrimitiveTypeDescription<base::global::CFilePathStrId>::size in
    # src/reflection_types/, from the matching constructor) and as its members lie: every two adjacent ones
    # in data/reflection_fields.csv are 8 apart.
    "base::global::CFilePathStrId": ("base::global::CFilePathStrId", 8, 8, "base/global/CFilePathStrId.h"),
    "base::math::CVector2D": ("base::math::CVector2D", 8, 4, "base/math/CVector.h"),
    "base::math::CVector3D": ("base::math::CVector3D", 0xC, 4, "base/math/CVector.h"),
    "base::math::CVector4D": ("base::math::CVector4D", 0x10, 4, "base/math/CVector4D.h"),
}
# The same types by their spelling (the extra members' `type`), and the other integer spellings: the built-in part.
BUILTIN_SPELLINGS = {v[0]: v for v in MEMBER_TYPES.values()} | {
    "u8": ("u8", 1, 1, None), "s8": ("s8", 1, 1, None), "u16": ("u16", 2, 2, None), "s16": ("s16", 2, 2, None),
    "u64": ("u64", 8, 8, None), "s64": ("s64", 8, 8, None), "f64": ("f64", 8, 8, None),
}
MEMBER_TYPE_COLUMNS = ("spelling", "size", "align", "declaration", "note")


def spellings_from_rows(rows: list[dict], where: str = "data/class_member_types.csv") -> dict[str, tuple]:
    """The hand-added spellings of data/class_member_types.csv, checked: {spelling: (spelling, size, alignment,
    header)}, in file order. `declaration` is empty (a type that needs no header), a header under include/
    (ends in .h) or a forward declaration written ahead of the class. A bad row is a LayoutError naming its line."""
    out: dict[str, tuple] = {}
    seen: dict[str, str] = {}
    for line, r in enumerate(rows, start=2):  # line 1 is the header
        at = f"{where}:{line}"
        missing = [c for c in MEMBER_TYPE_COLUMNS if r.get(c) is None]
        if missing or None in r or set(r) - set(MEMBER_TYPE_COLUMNS):
            what = f"missing {', '.join(missing)}" if missing else "extra or unknown columns"
            raise LayoutError(f"{at}: {what} (columns: {','.join(MEMBER_TYPE_COLUMNS)})")
        spelling = r["spelling"].strip()
        if not spelling:
            raise LayoutError(f"{at}: no spelling")
        nums = {}
        for col in ("size", "align"):
            if not re.fullmatch(r"0x[0-9a-f]+", r[col]):
                raise LayoutError(f"{at}: {spelling}: {col} {r[col]!r} is not lowercase hex (0x..)")
            nums[col] = int(r[col], 16)
        if nums["size"] <= 0:
            raise LayoutError(f"{at}: {spelling}: size must be positive")
        if nums["align"] <= 0 or nums["align"] & (nums["align"] - 1):
            raise LayoutError(f"{at}: {spelling}: align {r['align']} is not a power of two")
        if spelling in BUILTIN_SPELLINGS:
            raise LayoutError(f"{at}: {spelling} is a built-in spelling (MEMBER_TYPES or an integer type)")
        if spelling in seen:
            raise LayoutError(f"{at}: {spelling} already has a row ({seen[spelling]})")
        seen[spelling] = at
        out[spelling] = (spelling, nums["size"], nums["align"], r["declaration"].strip() or None)
    return out


KINDS = ("vtable", "ctor", "dtor", "static", "plain")
# A member row whose note starts with this (any case) is a documented unknown: the note is written as a comment
# directly above the member (CLAUDE.md, "Names"; tools/dread/documented_unknowns.py's MARK).
DOCUMENTED_UNKNOWN = "documented unknown"
# A member whose type spells `void*` (alone or inside a template's arguments) says in its note which of two kinds
# of untyped pointer it is, by starting the note with one of these (any case): an erasure by design, where a
# developer would write void* (a callback's context, one of several unrelated kinds chosen by another member), or
# a pointer whose pointee's class the binary does not name yet. tools/refl_families.py reads the second kind
# (untyped_pointees()) to keep the functions whose classes hold one out of reflection-declared, unless the member has
# a `pointee` row in data/documented_unknowns.csv (a recorded unknown pointee; owner, 2026-12-11).
UNTYPED_BY_DESIGN = "untyped by design"
POINTEE_UNKNOWN = "pointee's class not known yet"
VOID_POINTER = re.compile(r"\bvoid\s*\*")


class LayoutError(Exception):
    pass


@dataclass
class Extra:
    """The hand-kept knowledge of data/class_members.csv and data/class_methods.csv, by class."""
    members: dict[str, list[dict]] = field(default_factory=dict)
    methods: dict[str, list[dict]] = field(default_factory=dict)
    # The reflected members a class registers although a base holds them (base_members).
    inherited: dict[str, dict[int, str]] = field(default_factory=dict)

    def classes(self) -> set[str]:
        return set(self.members) | set(self.methods)


NO_EXTRA = Extra()


def tables() -> tuple[dict[str, dict], dict[str, list[tuple[int, str, str]]]]:
    with TYPES.open(newline="", encoding="utf-8") as f:
        types = {r["type"]: r for r in csv.DictReader(f) if r["kind"] == "class"}
    fields: dict[str, list[tuple[int, str, str]]] = {}
    with FIELDS.open(newline="", encoding="utf-8") as f:
        for r in csv.DictReader(f):
            if r["offset"] != "0xffffffff":  # a property: read and written through functions, no storage
                fields.setdefault(r["class"], []).append((int(r["offset"], 16), r["name"], r["type"]))
    for v in fields.values():
        v.sort()
    return types, fields


def read_rows(path: Path) -> list[dict]:
    if not path.exists():
        return []
    with path.open(newline="", encoding="utf-8") as f:
        return list(csv.DictReader(f))


# The built-in spellings and the hand-added ones (data/class_member_types.csv: a new member type is a row there).
SPELLINGS = BUILTIN_SPELLINGS | spellings_from_rows(read_rows(MEMBER_TYPES_CSV))

MEMBER_COLUMNS = ("class", "offset", "type", "name", "init", "source", "note")
METHOD_COLUMNS = ("class", "kind", "declaration", "address", "definition", "source")


def table_rows(rows: list[dict], columns: tuple[str, ...], where: str) -> list[dict]:
    """`rows` checked for shape: every column present (a short row has None), none extra. A bad row is a
    LayoutError naming `where` (the file) and its line."""
    out = []
    for line, r in enumerate(rows, start=2):  # line 1 is the header
        missing = [c for c in columns if r.get(c) is None]
        if missing or None in r or set(r) - set(columns):
            what = f"missing {', '.join(missing)}" if missing else "extra or unknown columns"
            raise LayoutError(f"{where}:{line}: {what} (columns: {','.join(columns)})")
        if not r["class"]:
            raise LayoutError(f"{where}:{line}: no class")
        out.append({**r, "_where": f"{where}:{line}"})
    return out


def extra_from_rows(member_rows: list[dict], method_rows: list[dict],
                    members_at: str = "data/class_members.csv", methods_at: str = "data/class_methods.csv") -> Extra:
    """The two tables, checked: offsets and addresses are hex, a member or a virtual table appears once."""
    out = Extra()
    seen: dict[tuple[str, int], str] = {}
    for r in table_rows(member_rows, MEMBER_COLUMNS, members_at):
        if not re.fullmatch(r"0x[0-9a-f]+", r["offset"]):
            raise LayoutError(f"{r['_where']}: offset {r['offset']!r} is not lowercase hex (0x..)")
        if not r["name"] or not r["type"]:
            raise LayoutError(f"{r['_where']}: a member needs a type and a name")
        key = (r["class"], int(r["offset"], 16))
        if key in seen:
            raise LayoutError(f"{r['_where']}: {r['class']} at {r['offset']} already has a row ({seen[key]})")
        seen[key] = r["_where"]
        kind = untyped_kind(r["note"])
        if VOID_POINTER.search(r["type"]) and kind is None:
            raise LayoutError(f"{r['_where']}: {r['class']}::{r['name']} is untyped ({r['type']}): start its note "
                              f"with {UNTYPED_BY_DESIGN.capitalize()!r} or {POINTEE_UNKNOWN.capitalize()!r}")
        if kind is not None and not VOID_POINTER.search(r["type"]):
            raise LayoutError(f"{r['_where']}: {r['class']}::{r['name']}: its note marks an untyped pointer, but its "
                              f"type {r['type']} is not void*")
        out.members.setdefault(r["class"], []).append(r)
    vtables: dict[str, str] = {}
    for r in table_rows(method_rows, METHOD_COLUMNS, methods_at):
        if r["address"] and not re.fullmatch(r"0x71[0-9a-f]{8}", r["address"]):
            raise LayoutError(f"{r['_where']}: address {r['address']!r} is not 0x71xxxxxxxx")
        if r["kind"] == "vtable":
            if r["class"] in vtables:
                raise LayoutError(f"{r['_where']}: {r['class']} already has a vtable row ({vtables[r['class']]})")
            if not r["address"]:
                raise LayoutError(f"{r['_where']}: a vtable row needs its address")
            vtables[r["class"]] = r["_where"]
        out.methods.setdefault(r["class"], []).append(r)
    return out


def extra_tables() -> Extra:
    extra = extra_from_rows(read_rows(MEMBERS), read_rows(METHODS))
    extra.inherited = base_members(*tables(), extra)
    return extra


def base_members(types: dict[str, dict], fields: dict, extra: Extra) -> dict[str, dict[int, str]]:
    """{class: {offset: name}} of the reflected members a class registers that a data/class_members.csv row of one of
    its bases declares, by the same name at the same offset: the base's member, which the class does not declare
    again. Another type there is an error."""
    out: dict[str, dict[int, str]] = {}
    for cls, own in fields.items():
        if cls not in types:
            continue
        rows = {(int(r["offset"], 16), r["name"]): r for b in chain(cls, types)[1:] for r in extra.members.get(b, [])}
        for off, name, typ in own:
            row = rows.get((off, name))
            if row is None:
                continue
            spelled = member_type(typ, cls)
            if spelled is None or spelled[0] != row["type"]:
                raise LayoutError(f"{row['_where']}: {row['class']}::{name} is registered by {cls} as {typ}, "
                                  f"not {row['type']}")
            out.setdefault(cls, {})[off] = name
    return out


def untyped_kind(note: str) -> str | None:
    """UNTYPED_BY_DESIGN or POINTEE_UNKNOWN when a member's note starts with it (any case), else None."""
    low = note.strip().lower()
    return next((k for k in (UNTYPED_BY_DESIGN, POINTEE_UNKNOWN) if low.startswith(k)), None)


def untyped_pointees(extra: Extra | None = None) -> dict[str, list[str]]:
    """{class: the names of its members whose pointee's class is not known yet (POINTEE_UNKNOWN)}, from
    data/class_members.csv (or `extra`)."""
    extra = extra_tables() if extra is None else extra
    out: dict[str, list[str]] = {}
    for cls, rows in extra.members.items():
        names = [r["name"] for r in rows if untyped_kind(r["note"]) == POINTEE_UNKNOWN]
        if names:
            out[cls] = names
    return out


def member_type(typ: str, owner: str | None = None) -> tuple[str, int, int, str | None] | None:
    """(spelling, size, alignment, header) of a member type; `owner` is the class whose member it is: an enum nested
    in it (reflected_enums) is spelled by its own name, which its class declares (nested_enums); an enum at namespace
    scope with its values recorded (top_level_enums) by its name, from its own header (enum_header)."""
    if owner and typ.rpartition("::")[0] == owner and typ in reflected_enums():
        return typ.rpartition("::")[2], 4, 4, None  # s32 or u32 underneath
    t = MEMBER_TYPES.get(typ) or SPELLINGS.get(typ)
    if t is None and typ in top_level_enums():
        t = (typ, 4, 4, include_of(typ))
    return t


@dataclass
class Member:
    offset: int
    name: str
    type: str
    reflected: bool
    init: str = ""
    note: str = ""


def members(name: str, fields: dict, extra: Extra) -> list[Member]:
    """The reflected members of `name` and its extra ones (data/class_members.csv), by offset; not those a base
    holds (base_members)."""
    base = extra.inherited.get(name, {})
    out = [Member(off, n, t, True) for off, n, t in fields.get(name, []) if base.get(off) != n]
    for row in extra.members.get(name, []):
        off = int(row["offset"], 16)
        same = [m for m in out if m.reflected and m.offset == off]
        if same:
            if same[0].name != row["name"]:
                raise LayoutError(f"{name}::{row['name']} at {off:#x}: overlaps the reflected {same[0].name}")
            if not row["init"]:
                raise LayoutError(f"{name}::{row['name']}: a reflected member's row gives only its init")
            if same[0].init:
                raise LayoutError(f"{name}::{row['name']}: a second init row")
            same[0].init, same[0].note = row["init"], row["note"]
            continue
        out.append(Member(off, row["name"], row["type"], False, row["init"], row["note"]))
    return sorted(out, key=lambda m: m.offset)


def chain(name: str, types: dict[str, dict]) -> list[str]:
    """`name` and its bases, the class first."""
    out = []
    while name:
        out.append(name)
        name = types[name]["parent"]
    return out


def host(name: str, types: dict[str, dict]) -> str | None:
    """The reflected class `name` is nested in (`X` of `X::Y`, when X is a reflected class), or None."""
    outer = name.rpartition("::")[0]
    return outer if outer in types else None


def deps(name: str, types: dict[str, dict]) -> list[str]:
    """`name`, its bases and the classes any of them is nested in (with their own bases and hosts), the class
    first: every class its header needs declared before it."""
    out: list[str] = []
    todo = [name]
    while todo:
        for b in chain(todo.pop(0), types):
            if b not in out:
                out.append(b)
                h = host(b, types)
                if h:
                    todo.append(h)
    return out


def nested_classes(name: str, types: dict[str, dict], classes=None) -> list[str]:
    """The short names of the reflected classes nested in class `name` (among `classes`; None: all of them)."""
    return sorted(t.rpartition("::")[2] for t in (types if classes is None else classes)
                  if t.rpartition("::")[0] == name and t in types)


def include_of(name: str) -> str:
    """The header of class `name`, as an include path (base::core::CBaseObject -> reflected/base/core/CBaseObject.h)."""
    return "reflected/" + "/".join(name.split("::")) + ".h"


_CHILDREN: list = [None, {}]  # [the types table it was built from (kept alive, so its id is not reused), {class: children}]


def children(types: dict[str, dict]) -> dict[str, list[str]]:
    """{class: the classes whose parent it is}, indexed once per types table rather than once per class."""
    if _CHILDREN[0] is not types:
        kids: dict[str, list[str]] = {}
        for k, r in types.items():
            kids.setdefault(r["parent"], []).append(k)
        _CHILDREN[:] = [types, kids]
    return _CHILDREN[1]


def is_plain(name: str, types: dict[str, dict], fields: dict) -> bool:
    """Whether class `name` is a root with no virtual table: it registers a member where the table's pointer would
    be."""
    return not types[name]["parent"] and any(off < 8 for off, _, _ in fields.get(name, []))


def data_size(name: str, types: dict[str, dict], fields: dict, extra: Extra = NO_EXTRA) -> int:
    """Where a derived class may place its first member: the class's size, or earlier when a subclass's
    first member starts inside the base's tail padding (a subclass with no members of its own passes the question
    to its own subclasses)."""
    size = int(types[name]["size"], 16)
    starts = [ms[0].offset if ms else data_size(k, types, fields, extra)
              for k in children(types).get(name, []) for ms in [members(k, fields, extra)]
              if ms or int(types[k]["size"], 16) >= size]
    return min([size, *[s for s in starts if s < size]])


def children_aligned_after(name: str, at: int, types: dict[str, dict], fields: dict, extra: Extra = NO_EXTRA) -> bool:
    """Whether every class derived from `name` starts its own members where the compiler puts them anyway when
    `name`'s members end at `at` (the first one's alignment explains the gap): then the base's trailing gap
    needs no padding member. A derived class with no members of its own and the base's size passes the
    question on to its own derived classes (it ends where its base does). A derived class whose own bytes
    start with a padding array (one larger than its base with no members, or one whose first member starts
    past where its alignment would put it) is no obstacle: that array is declared aligned to start at the
    base's size (lead_alignment). One whose first member's type is not spelled here has no declaration (the
    rule selects no class with a member it cannot spell), so it lays out nothing against the base: the question
    is asked again once the type is spelled. One whose first member would move into the gap keeps the padding."""
    kids = children(types).get(name, [])
    if not kids:
        return False
    start = data_size(name, types, fields, extra)  # where a derived class's own layout starts
    for k in kids:
        own = members(k, fields, extra)
        if not own:
            if int(types[k]["size"] or "0", 16) != int(types[name]["size"], 16):
                continue  # its padding array leads, aligned
            if children(types).get(k) and not children_aligned_after(k, at, types, fields, extra):
                return False
            continue
        t = member_type(own[0].type, k)
        if t is None:
            continue
        if own[0].offset != align_up(at, t[2]) and own[0].offset <= align_up(start, t[2]):
            return False
    return True


def declared_end(name: str, types: dict[str, dict], fields: dict, extra: Extra = NO_EXTRA) -> int:
    """Where the bytes class `name` declares end (its members and padding arrays, its bases' included): the
    data size the compiler gives it, before its tail padding, which a derived class may reuse."""
    return layout(name, types, fields, extra)[3]


def lead_alignment(parent: str, start: int, types: dict[str, dict], fields: dict, extra: Extra = NO_EXTRA) -> int:
    """The alignment a derived class's leading padding array needs to start at `start` (its base's size) when the
    base's declared bytes end before it (the base's tail padding is the compiler's): 0 when they do not."""
    end = declared_end(parent, types, fields, extra)
    if end >= start:
        return 0
    a = 1
    while align_up(end, a) != start:
        a *= 2
        if a > 16:
            raise LayoutError(f"{parent}: its declared bytes end at {end:#x}, which no alignment takes to {start:#x}")
    return a


def virtual_slots(name: str, types: dict[str, dict], extra: Extra) -> int:
    """How many virtual table slots class `name` has: its root's three and every `virtual` row on the way."""
    rows = [r for b in chain(name, types) for r in extra.methods.get(b, []) if r["kind"].startswith("virtual")]
    return 3 + len(rows)


def align_up(x: int, a: int) -> int:
    return (x + a - 1) // a * a


# The static reflection functions a declared class may have, as its header declares them (the namespace form's
# names and types: a class and a namespace mangle the same way).
REFL_MEMBERS = [
    ("refl_GetClass", "static const base::reflection::CClass* refl_GetClass()"),
    ("refl_AddAttributes", "static void refl_AddAttributes(base::reflection::CClass* cls)"),
    ("refl_AddFields", "static void refl_AddFields(base::reflection::CClass* cls)"),
    ("refl_Equals", "static bool refl_Equals(const void* a, const void* b)"),
    ("refl_Hash", "static s32 refl_Hash()"),
    ("refl_TypeOf", "static const base::reflection::CType& refl_TypeOf(const void* obj)"),
    ("refl_Construct", "static void refl_Construct(void* obj)"),
    ("refl_CopyConstruct", "static void refl_CopyConstruct(void* dst, const void* src)"),
    ("refl_MoveConstruct", "static void refl_MoveConstruct(void* dst, const void* src)"),
    ("refl_Destroy", "static void refl_Destroy(void* obj)"),
    ("refl_CopyAssign", "static void* refl_CopyAssign(void* dst, const void* src)"),
    ("refl_MoveAssign", "static void* refl_MoveAssign(void* dst, const void* src)"),
]
# A tunable class's other two statics: the function that registers its tunable with the manager, which data/functions/
# names its refl_RegisterTunable, and the run-once guard of its refl_AddFields, which data/global_names.csv names.
REGISTER_MEMBER = [
    "    // Files the class's tunable with the manager, under \"<category>|<short class name>\" (the short name alone when",
    "    // the category is empty), and returns it. Each class has a function of its own, all alike.",
    "    static base::tunable::CTunable* refl_RegisterTunable(base::tunable::CTunableManager* manager,",
    "                                                         base::tunable::CTunable* tunable, const char* category);"]
REGISTER_FORWARD = "namespace base::tunable { struct CTunableManager; }"
GUARD_MEMBER = "    static bool fields_added;  // set by refl_AddFields' first call; a later call returns at once"


def guarded_classes() -> set[str]:
    """The classes data/global_names.csv names a guard of refl_AddFields for (`T::fields_added`)."""
    return {n.removesuffix("::fields_added") for n in global_names.mapped().by_name if n.endswith("::fields_added")}


REFL_NAME = re.compile(r"\brefl_(?!Description\b)\w+")


def layout(name: str, types: dict[str, dict], fields: dict,
           extra: Extra = NO_EXTRA) -> tuple[list[str], set[str], list[Member], int]:
    """The member lines of `name` (its members and padding arrays), the headers they need, its own members, and
    where its declared bytes end (declared_end)."""
    row = types[name]
    parent = row["parent"]
    size = int(row["size"], 16)
    end = data_size(name, types, fields, extra)
    plain = is_plain(name, types, fields)
    if parent and is_plain(chain(name, types)[-1], types, fields):
        raise LayoutError(f"{name}: based on {chain(name, types)[-1]}, which has no virtual table")
    # a root starts after its virtual table pointer, when it has one
    at = data_size(parent, types, fields, extra) if parent else 0 if plain else 8
    start = at
    # A padding array at `start` when the base leaves its tail to the compiler: aligned, so that it does not
    # move into that tail.
    lead = lead_alignment(parent, start, types, fields, extra) if parent else 0
    leaf = not children(types).get(name)
    align = 1 if plain else 8  # the virtual table pointer's
    includes: set[str] = set()
    body: list[str] = []

    def pad(offset: int, n: int) -> str:
        aligned = f"alignas({lead}) " if lead and offset == start else ""
        return f"    {aligned}u8 pad_{offset:#x}[{n:#x}];"

    own = members(name, fields, extra)
    for m in own:
        t = member_type(m.type, name)
        if t is None:
            raise LayoutError(f"{name}::{m.name}: type {m.type} is not declared")
        spelled, msize, malign, header = t
        if m.offset < at or m.offset % malign:
            raise LayoutError(f"{name}::{m.name} at {m.offset:#x}: overlaps or misaligned (next free {at:#x})")
        if m.offset > align_up(at, malign):
            body.append(pad(at, m.offset - at))
        init = f" = {m.init}" if m.init else ""
        if m.note.lower().startswith(DOCUMENTED_UNKNOWN) or untyped_kind(m.note) == POINTEE_UNKNOWN:
            # A documented unknown, or a pointer whose pointee's class is not known yet (data/documented_unknowns.csv,
            # kinds `name` and `pointee`): its note goes directly above it, where tools/documented_unknowns.py
            # --check looks for the mark.
            body.append(f"    // {m.note}")
            note = ""
        else:
            note = f": {m.note}" if m.note else ""
        body.append(f"    {spelled} {m.name}{init};  // {m.offset:#x}{note}")
        if header:
            includes.add(header)
        at = m.offset + msize
        align = max(align, malign)
    if at > end:
        raise LayoutError(f"{name}: members end at {at:#x}, past {end:#x}")
    if end > at and not (leaf and end == size == align_up(at, align)) \
            and not (align_up(at, align) == size and children_aligned_after(name, at, types, fields, extra)):
        body.append(pad(at, end - at))
        at = end
    if align_up(at, align) != size:
        # e.g. a base whose subclasses start inside its reflected size, but with nothing to pad it out to it
        raise LayoutError(f"{name}: lays out to {align_up(at, align):#x} bytes, not its reflected {size:#x}")
    if not body and parent:
        at = declared_end(parent, types, fields, extra)  # nothing of its own: it ends where its base does
    return body, includes, own, at


def class_lines(name: str, types: dict[str, dict], fields: dict, extra: Extra = NO_EXTRA,
                refl: dict[str, set[str]] | None = None,
                enums: dict[str, str] | None = None, nested: list[str] | None = None,
                values: dict | None = None) -> tuple[list[str], set[str]]:
    """The declaration of `name` and the headers its members need; `refl` ({class: its refl_ functions}) limits
    the reflection functions declared to those the class has (None: all of them); `enums` ({enum: its underlying
    type's spelling}, nested_enums) are the enums nested in it, each with its enumerators where `values` (None:
    enum_values()) records them, else opaque; `nested` the reflected classes
    nested in it that have a header (nested_classes), declared in it and defined in their own headers. A class
    nested in a reflected class is defined out of its host, `class X::Y`, in the namespace around X."""
    row = types[name]
    parent = row["parent"]
    *outer, short = name.split("::")
    head = short
    while outer and "::".join(outer) in types:
        head = f"{outer.pop()}::{head}"
    size = int(row["size"], 16)
    body, includes, own, _ = layout(name, types, fields, extra)

    vtable = ""
    methods: list[str] = []
    after: list[str] = []
    has_dtor = False
    slot = virtual_slots(parent, types, extra) if parent else 3  # a root: the getter, then two destructor slots
    for r in extra.methods.get(name, []):
        kind, decl, addr = r["kind"], r["declaration"], r["address"]
        if kind.split()[0] == "virtual":
            if kind != f"virtual {slot}" or not decl.startswith("virtual "):
                raise LayoutError(f"{name}: {decl!r} is a new virtual function in slot {slot}, not {kind!r}")
            slot += 1
            kind = "plain"
        elif kind not in KINDS:
            raise LayoutError(f"{name}: method kind {kind!r} is not one of {', '.join(KINDS)} or `virtual <slot>`")
        if addr and not re.fullmatch(r"0x71[0-9a-f]{8}", addr):
            raise LayoutError(f"{name}: address {addr!r} is not 0x71xxxxxxxx")
        if kind == "vtable":
            if vtable:
                raise LayoutError(f"{r.get('_where', name)}: {name} already has a vtable row")
            vtable = f"  // vtable g_unk_{addr[2:]}"
            continue
        if kind == "ctor" and not decl.startswith(f"{short}("):
            raise LayoutError(f"{name}: constructor {decl!r} does not start with {short}(")
        if kind == "dtor":
            if not re.match(rf"(virtual )?~{short}\(\)", decl):
                raise LayoutError(f"{name}: destructor {decl!r} is not ~{short}()")
            has_dtor = True
        if addr and kind not in ("ctor", "dtor"):
            # an asm label would keep the symbol fn_<addr>: the function list would never learn the name
            raise LayoutError(f"{r.get('_where', name)}: {decl!r} has an address; name the function through "
                              f"tools/rename.py and declare the method plainly, with no address")
        methods.append(f"    {decl};  // fn_{addr[2:]}" if addr else f"    {decl};")
        if r["definition"] == "default":
            if kind not in ("ctor", "dtor"):
                raise LayoutError(f"{name}: only a constructor or destructor is defined as default")
            after.append(f"inline {head}::{decl.removeprefix('virtual ')} = default;")
        elif r["definition"]:
            raise LayoutError(f"{name}: definition {r['definition']!r} is not `default` or empty")

    base = f" : public {parent}" if parent else ""
    lines = [f"// {outer[-1]} {CLASS_NAMESPACE_NOTE}"] if outer and CLASS_NAME.fullmatch(outer[-1]) else []
    lines += [f"namespace {'::'.join(outer)} {{"] if outer else []
    lines += [f"class {head}{base} {{{vtable}", "public:"]
    if nested:
        lines += ["    // The reflected classes nested in it, each defined in a header of its own.",
                  *[f"    class {n};" for n in nested]]
    if enums:
        items = {e: enumerators(f"{name}::{e}", u, values) for e, u in enums.items()}
        known = [e for e, i in items.items() if i is not None]
        if not known:
            lines += ["    // The enums nested in it, with the underlying types their descriptors give (src/reflection_types/);",
                      "    // their values are not recorded."]
        else:
            text = ("The enums nested in it, with the underlying types their descriptors give (src/reflection_types/) and "
                    "the names and values their value registrations give them, in that order "
                    f"(data/reflection_enum_values.csv): {ENUMERATOR_RULE}.")
            recorded = enum_values() if values is None else values
            for e in items:
                if e not in known:
                    text += (f" {e} has a registered name that cannot be an enumerator." if f"{name}::{e}" in recorded
                             else f" {e} has no values recorded there.")
            lines += [f"    {line}" for line in wrap_comment(["// " + text], 116)]
        for e, u in enums.items():
            lines += enum_lines(e, u, items[e], "    ")
    lines += ["    // The reflection functions it has (src/reflection/) and its descriptor, whose traits are defined there.",
              *[f"    {decl};" for fn, decl in REFL_MEMBERS if refl is None or fn in refl.get(name, ())],
              "    struct refl_Description;"]
    if refl is not None and "refl_RegisterTunable" in refl.get(name, ()):
        lines += REGISTER_MEMBER
        includes.add(REGISTER_FORWARD)
    if name in guarded_classes():
        lines.append(GUARD_MEMBER)
    if is_plain(name, types, fields):
        lines.append("    // It has no virtual table: its first registered member is at its start.")
    elif not parent:
        lines += ["    // The object's class (the getter's own name is not known) and the destructor, as the reflection",
                  "    // functions call them.",
                  "    virtual const base::reflection::CClass* refl_GetDynamicClass() const;"]
        if not has_dtor:
            lines.append(f"    virtual ~{short}();")
    else:
        if refl is not None and "refl_GetDynamicClass" in refl.get(name, ()):
            # its own (src/reflection/, beside its getter; tools/gen_reflection.py, dynamic_class_names)
            lines.append("    const base::reflection::CClass* refl_GetDynamicClass() const override;")
        if not has_dtor:
            # Declared out of line (defined with the original's virtual table, not in a source here): the class's
            # key function, so no unit that constructs it emits a weak copy of its virtual table or destructor.
            lines.append(f"    ~{short}() override;")
    lines += [*methods, *body, "};", *after]
    if outer:
        lines.append(f"}}  // namespace {'::'.join(outer)}")
    lines.append(f'static_assert(sizeof({name}) == {size:#x}, "{name} size");')
    held = extra.inherited.get(name, {})  # its registrations of a base's members: their offsets are asserted here too
    if own or held:
        lines += OFFSETOF_ALLOWED
        for off, n in held.items():
            lines.append(f'static_assert(offsetof({name}, {n}) == {off:#x}, "{name}::{n}");')
        for m in own:
            if m.note.lower().startswith(DOCUMENTED_UNKNOWN):
                # Its neighbours' asserts hold its place; outside the class's block, its name would read as a
                # placeholder to tools/refl_families.py (tools/dread/documented_unknowns.py ties it only there).
                continue
            lines.append(f'static_assert(offsetof({name}, {m.name}) == {m.offset:#x}, "{name}::{m.name}");')
        lines.append("#pragma GCC diagnostic pop")
    return lines, includes


# offsetof on a class with a virtual table (no standard layout) is conditionally supported: Clang and GCC give
# the Itanium layout's offset, as the reflection records it. Allowed only around the lines that use it.
OFFSETOF_ALLOWED = ["#pragma GCC diagnostic push", '#pragma GCC diagnostic ignored "-Winvalid-offsetof"']


# A padding array as class_lines writes one (pad, in class_lines): the gaps nothing describes.
PADDING_MEMBER = re.compile(r"^\s+(?:alignas\(\d+\) )?u8 pad_0x[0-9a-f]+\[0x[0-9a-f]+\];$")


def has_padding(lines: list[str]) -> bool:
    """Whether a class's lines (class_lines) hold a padding array, so its header's opening comment names them."""
    return any(PADDING_MEMBER.match(line) for line in lines)


# A class's name, by the engine's convention: C or S and a capital (CGameManager, SLoadScenarioRequest). A namespace's
# is lower case, or GUI. A reflected class nested in one that has no declaration is declared in a namespace of the
# outer class's name (class_lines), as is an enum whose enclosing class is not reflected (enum_header), and the line
# CLASS_NAMESPACE_NOTE above the namespace says so.
CLASS_NAME = re.compile(r"[CS][A-Z]\w*")
CLASS_NAMESPACE_NOTE = "is a class with no declaration yet; the namespace stands for it (both mangle alike)."


# Said once per header, not in each member's note: the names chosen here are in snake_case (the game's own are not).
# A snake_case name with a source has it in its note; an inferred name of another form says so there.
INFERRED_NAMES = ("// A member's snake_case name is a guess unless its comment says whose it is or data/class_members.csv marks "
                  "it checked.")


def inferred_form(m: Member) -> bool:
    """Whether a member the reflection lacks has a name INFERRED_NAMES speaks of (a placeholder is no name)."""
    return not m.reflected and re.fullmatch(r"(?!(?:field|unk)_0x)[a-z][a-z0-9]*(?:_[a-z0-9]+)*", m.name) is not None


def header(name: str, types: dict[str, dict], fields: dict, extra: Extra = NO_EXTRA,
           refl: dict[str, set[str]] | None = None, enums: dict[str, str] | None = None,
           nested: list[str] | None = None) -> str:
    lines, includes = class_lines(name, types, fields, extra, refl, enums, nested)
    body = layout(name, types, fields, extra)[0]  # its members and padding arrays (none: nothing of its own)
    parent = types[name]["parent"]
    incs = ["#include <cstddef>", ""]
    h = host(name, types)
    if h:
        incs.append(f'#include "{include_of(h)}"')
    if parent and parent != h:
        incs.append(f'#include "{include_of(parent)}"')
    forward = sorted(h for h in includes if not h.endswith(".h"))  # forward declarations (SPELLINGS)
    incs += [f'#include "{h}"' for h in sorted((includes - set(forward)) | {"base/reflection/ReflectedClass.h"})]
    incs.append('#include "types.h"')
    if forward:
        incs += ["", *forward]
    head = ["#pragma once", "",
            "// Generated by tools/gen_classes.py from data/reflection_types.csv, data/reflection_fields.csv,"]
    if not body:
        head.append("// data/class_members.csv and data/class_methods.csv; regenerate rather than edit.")
    else:
        head += ["// data/class_members.csv and data/class_methods.csv; regenerate rather than edit. The class's members",
                 "// at their offsets; the pad_ arrays are members nothing describes yet." if has_padding(lines)
                 else "// at their offsets."]
        if any(inferred_form(m) for m in members(name, fields, extra)):
            head.append(INFERRED_NAMES)
    head.append(GUESSES)
    return "\n".join([*head, *incs, "", *lines]) + "\n"


# --- Which classes ---------------------------------------------------------------------------------------

DECLARED_FORM = re.compile(r"^DREAD_REFLECTED_DECLARED_(?:ROOT_)?CLASS\(([\w:]+)[,)]", re.M)


QUALIFIED_NAME = re.compile(r"\b\w+(?:::\w+)+")
NESTED_PART = re.compile(r"(?!refl_)[A-Z]")  # a type's name, not a member function (refl_...) or a namespace


NAMESPACE_OPEN = re.compile(r"^namespace ([\w:]+) \{", re.M)
# A forward declaration of an enum in a namespace of its scope's name, as the generators write one (gen_types.py,
# enum_declaration): `namespace CFoo { enum class EBar : u32; }`.
ENUM_FORWARD = re.compile(r"^namespace ([\w:]+) \{ enum class (\w+) : \w+; \}$", re.M)

# --- Enums nested in a class ---------------------------------------------------------------------------------

REFLECTION_TYPES = ROOT / "src" / "reflection_types"
# An enum's descriptor (src/reflection_types/, tools/gen_types.py): its underlying type is the type its first
# function returns, a refl_GetType<T> getter named in data/functions/.
ENUM_DESCRIPTION = re.compile(r"^struct base::reflection::EnumTypeDescription<([\w:]+)> : .*\{\n"
                              r"    static const CType\* underlying\(\) \{ return fn_([0-9a-f]+)\(\); \}$", re.M)
UNDERLYING_GETTER = re.compile(r"base::reflection::refl_GetType<(int|unsigned int)>")
UNDERLYING_SPELLINGS = {"int": "s32", "unsigned int": "u32"}
_ENUMS: list = []


def reflected_enums() -> dict[str, str]:
    """{enum: the spelling of its underlying type} of the enums src/reflection_types/ describes, whose descriptor's
    underlying type is a getter data/functions/ names (refl_GetType<int> or <unsigned int>). Read once per run."""
    if not _ENUMS:
        getters: dict[str, set[str]] = {}
        for f in sorted(REFLECTION_TYPES.glob("*.cpp")):
            for m in ENUM_DESCRIPTION.finditer(f.read_text(encoding="utf-8")):
                getters.setdefault(m.group(2), set()).add(m.group(1))
        out: dict[str, str] = {}
        for path in sorted(FUNCTIONS.glob("*.csv")):
            for r in read_rows(path):
                addr = r["address"].removeprefix("0x").lower()
                if addr in getters:
                    m = UNDERLYING_GETTER.fullmatch(r["name"])
                    if m:
                        out.update((e, UNDERLYING_SPELLINGS[m.group(1)]) for e in getters[addr])
        _ENUMS.append(out)
    return _ENUMS[0]


ENUM_VALUES = ROOT / "data" / "reflection_enum_values.csv"
_VALUES: list = []
# C++17's keywords and alternative tokens: a registered name that is one cannot be an enumerator.
CPP_KEYWORDS = frozenset(
    "alignas alignof and and_eq asm auto bitand bitor bool break case catch char char16_t char32_t class compl const "
    "constexpr const_cast continue decltype default delete do double dynamic_cast else enum explicit export extern "
    "false float for friend goto if inline int long mutable namespace new noexcept not not_eq nullptr operator or "
    "or_eq private protected public register reinterpret_cast return short signed sizeof static static_assert "
    "static_cast struct switch template this thread_local throw true try typedef typeid typename union unsigned using "
    "virtual void volatile wchar_t while xor xor_eq".split())
IDENTIFIER = re.compile(r"[A-Za-z_]\w*")
# The rule for a registered name, as the generated declarations state it.
ENUMERATOR_RULE = ("each enumerator is the name registered for it, as written; an enum with a name that cannot be "
                   "one (not an identifier, a keyword, a reserved name, a repeat) is not given its values")


def enum_values() -> dict[str, list[tuple[str, int]]]:
    """{enum: [(name, value)] in registration order} from data/reflection_enum_values.csv (tools/gen_types.py writes
    it from each enum's value registration). Read once per run."""
    if not _VALUES:
        out: dict[str, list[tuple[str, int]]] = {}
        for r in read_rows(ENUM_VALUES):
            out.setdefault(r["enum"], []).append((r["name"], int(r["value"], 16)))
        _VALUES.append(out)
    return _VALUES[0]


def usable_name(name: str) -> bool:
    """Whether a registered name can be an enumerator as written (ENUMERATOR_RULE): an identifier, not a keyword
    and not reserved (two underscores anywhere, or an underscore and a capital first)."""
    return bool(IDENTIFIER.fullmatch(name)) and name not in CPP_KEYWORDS and "__" not in name \
        and not re.match(r"_[A-Z]", name)


def value_text(value: int, underlying: str) -> str:
    """A registered value (its 32 bits) as the underlying type reads it: decimal up to 0xffff either way, hex past."""
    if underlying == "s32" and value & 0x80000000:
        value -= 1 << 32
    return str(value) if abs(value) <= 0xFFFF else ("-" if value < 0 else "") + f"{abs(value):#x}"


def enumerators(enum: str, underlying: str, values: dict | None = None) -> list[str] | None:
    """The enumerator lines (`A = 0,`) of `enum` from its registered names and values (enum_values), in registration
    order; None when none are recorded or a name breaks ENUMERATOR_RULE."""
    found = (enum_values() if values is None else values).get(enum)
    if not found:
        return None
    names = [n for n, _ in found]
    if any(not usable_name(n) for n in names) or len(set(names)) != len(names):
        return None
    return [f"{n} = {value_text(v, underlying)}," for n, v in found]


def enum_lines(leaf: str, underlying: str, items: list[str] | None, indent: str = "") -> list[str]:
    """`enum class E : u32 { ... };` with `items` (enumerators), or the opaque `enum class E : u32;` without."""
    if items is None:
        return [f"{indent}enum class {leaf} : {underlying};"]
    return [f"{indent}enum class {leaf} : {underlying} {{", *[f"{indent}    {i}" for i in items], f"{indent}}};"]


_TOP_ENUMS: list = []


def top_level_enums() -> dict[str, str]:
    """{enum: its underlying type's spelling} of the reflected enums (reflected_enums) not nested in a reflected class
    (data/reflection_types.csv) whose names and values are recorded (enumerators), but for one a hand-written source
    declares with another underlying type where generated code meets it (hand_enum_bases): each is declared in a
    header of its own (enum_header), which a member of its type includes. Read once per run."""
    if not _TOP_ENUMS:
        types, _ = tables()
        out = {}
        hand = hand_enum_bases()
        for e, u in reflected_enums().items():
            if not prefixes(e.rpartition("::")[0]) & set(types) and enumerators(e, u) is not None \
                    and hand.get(e, u) == u:
                out[e] = u
        _TOP_ENUMS.append(out)
    return _TOP_ENUMS[0]


def enum_header(enum: str, underlying: str, values: dict | None = None) -> str:
    """The header of a reflected enum at namespace scope (top_level_enums): an enclosing name is a namespace, as the
    generated sources declare it (tools/gen_types.py, enum_declaration); one named as a class (CLASS_NAME) gets
    CLASS_NAMESPACE_NOTE above it."""
    scope, _, leaf = enum.rpartition("::")
    body = enum_lines(leaf, underlying, enumerators(enum, underlying, values))
    lines = [f"namespace {scope} {{", *body, f"}}  // namespace {scope}"] if scope else body
    last = scope.rpartition("::")[2]
    if CLASS_NAME.fullmatch(last):  # no enclosing name is a reflected class (top_level_enums)
        lines.insert(0, f"// {last} {CLASS_NAMESPACE_NOTE}")
    text = ("Generated by tools/gen_classes.py from data/reflection_enum_values.csv and src/reflection_types/; "
            f'regenerate rather than edit. The reflected enum "{enum}", with the underlying type its descriptor gives '
            f"and the names and values its value registration gives it, in that order: {ENUMERATOR_RULE}.")
    return "\n".join(["#pragma once", "", *wrap_comment(["// " + text]), '#include "types.h"', "", *lines]) + "\n"


def wrap_comment(lines: list[str], width: int = 120) -> list[str]:
    """`lines` with each `// ` line longer than `width` broken at spaces into `// ` lines that fit."""
    out = []
    for line in lines:
        if not line.startswith("// ") or len(line) <= width:
            out.append(line)
            continue
        words, cur = line[3:].split(" "), "//"
        for w in words:
            if len(cur) + 1 + len(w) > width and cur != "//":
                out.append(cur)
                cur = "//"
            cur += " " + w
        out.append(cur)
    return out


def nested_enums(name: str, outer: dict[str, set[str]], fields: dict,
                 enums: dict[str, str] | None = None) -> dict[str, str]:
    """{enum: its underlying type's spelling} of the enums nested in class `name` that its header declares: every
    reflected enum (reflected_enums) of its scope, whether or not src/reflection/ (`outer`, reflection_blocks()) or
    its own reflected fields name it."""
    enums = reflected_enums() if enums is None else enums
    names = set(outer.get(name, ())) | {t.rpartition("::")[2] for _, _, t in fields.get(name, [])
                                        if t.rpartition("::")[0] == name}
    names |= {e.rpartition("::")[2] for e in enums if e.rpartition("::")[0] == name}
    return {n: enums[f"{name}::{n}"] for n in sorted(names) if f"{name}::{n}" in enums}


@dataclass
class Unit:
    """One src/reflection/ source, as the clash check needs it."""
    path: str
    done: set[str]                 # classes it writes in the declared form
    blocks: dict[str, str | None]  # {class: parent} of its namespace-form blocks (None: a root)
    opened: set[str]               # namespaces it opens outside those blocks (`namespace X { extern ... }`)
    slots: dict[str, set[str]] = field(default_factory=dict)  # {class: SLOT_FORMS its declared-form lines show}
    # (scope, enum) of its forward declarations of enums (ENUM_FORWARD): where the unit sees a class of the scope's
    # name that declares the enum, tools/gen_reflection.py drops the line (without_nested_declarations)
    enums: set[tuple[str, str]] = field(default_factory=set)
    # classes whose statics (STATICS_LINE) it declares in a namespace of the class's name: they are the class's
    # members once it is declared (tools/gen_reflection.py, class_statics_by_name)
    statics: set[str] = field(default_factory=set)
    # the classes its reflected fields have as their type (CLASS_FIELD): tools/gen_reflection.py declares such a
    # class's getter in a namespace of its name (FIELD_GETTER) while the class is not declared, and includes the
    # class's header instead once it is (with_declared_field_classes)
    fields: set[str] = field(default_factory=set)


# A reflected field of a class type (base/reflection/ReflectedFields.h), and that class's getter as
# tools/gen_reflection.py declares it while the class is not declared (readable_class_lines):
# `namespace X { const base::reflection::CClass* refl_GetClass(); }`.
CLASS_FIELD = re.compile(r"\bDREAD_REFLECTED_CLASS_FIELD\(([\w:]+),")
FIELD_GETTER = re.compile(r"^namespace ([\w:]+) \{ const base::reflection::CClass\* refl_GetClass\(\); \}$", re.M)


# A tunable class's statics as tools/gen_reflection.py declares them while the class keeps the namespace form
# (class_statics_by_name): `namespace X { extern bool fields_added; }`.
STATICS_LINE = re.compile(r"^namespace ([\w:]+) \{ [^{}\n]*\b(?:fields_added|refl_RegisterTunable\([^{}\n]*\)); \}$", re.M)


def prefixes(name: str) -> set[str]:
    """`a::b::c` -> {a, a::b, a::b::c}: every namespace a `namespace a::b::c {` opens."""
    parts = name.split("::")
    return {"::".join(parts[:i]) for i in range(1, len(parts) + 1)}


def hand_written_getters() -> frozenset[str]:
    """The declared classes whose getter a hand-written source defines (DECLARED_FORM), as gen_statics.hand_written():
    src/reflection/ leaves their description and getters out (tools/gen_reflection.py, without_hand_written)."""
    import decl_check  # standard library only

    return frozenset(c for f in (ROOT / "src").rglob("*.cpp") if decl_check.hand_written(f.relative_to(ROOT).as_posix())
                     for c in DECLARED_FORM.findall(f.read_text(encoding="utf-8")))


def reflection_blocks() -> tuple[set[str], dict[str, str], dict[str, set[str]], list[Unit]]:
    """(classes src/reflection/ already writes in the declared form, {class: body} of the namespace-form blocks,
    the names src/reflection/ qualifies another type with: {`X`: every `Y`} of each `X::Y` that is not one of X's
    own refl_ members, and each source as a Unit). Read once per run."""
    done: set[str] = set()
    blocks: dict[str, str] = {}
    outer: dict[str, set[str]] = {}
    units: list[Unit] = []
    by_hand = hand_written_getters()
    for f in sorted(REFLECTION.glob("*.cpp")):
        text = f.read_text(encoding="utf-8")
        unit = Unit(f.name, set(DECLARED_FORM.findall(text)), {}, set())
        unit.done |= {c for c in by_hand if f"\nbool {c}::refl_Equals(" in text}   # (its other functions stay here)
        done |= unit.done
        starts = set()
        for m in CLASS_BLOCK.finditer(text):
            blocks[m.group(1)] = m.group(2)
            unit.blocks[m.group(1)] = m.group(4)
            starts.add(m.start())
        for m in ENUM_FORWARD.finditer(text):
            unit.enums.add((m.group(1), m.group(2)))
            unit.opened |= prefixes(m.group(1)) - {m.group(1)}  # the namespaces around the scope (clashes: the scope)
            starts.add(m.start())
        for m in STATICS_LINE.finditer(text):
            unit.statics.add(m.group(1))
            starts.add(m.start())
        unit.fields = set(CLASS_FIELD.findall(text))
        for m in FIELD_GETTER.finditer(text):
            unit.fields.add(m.group(1))
            starts.add(m.start())
        for m in NAMESPACE_OPEN.finditer(text):
            if m.start() not in starts:
                unit.opened |= prefixes(m.group(1))
        for m in QUALIFIED_NAME.finditer(text):
            parts = m.group(0).split("::")
            for i in range(1, len(parts)):
                if NESTED_PART.match(parts[i]):
                    outer.setdefault("::".join(parts[:i]), set()).add(parts[i])
        for m in DECLARED_LINE.finditer(text):
            tags = slot_forms(m.group(0))
            if tags:
                unit.slots.setdefault(m.group(1), set()).update(tags)
        units.append(unit)
    return done, blocks, outer, units


TYPE_HEAD = re.compile(r"\b(?:struct|class|union)\s+(\w+)\b[^;{}()]*\{")


def hand_written_types(short_names: set[str]) -> set[str]:
    """The qualified names among reflected classes' (`short_names`: their last parts) that a hand-written
    source under src/ or include/ defines as a type (tools/struct_check.py's reading): a declared class of the
    same name would be its second, different definition."""
    import struct_check  # standard library only (with tools/decl_check.py)

    out: set[str] = set()
    for top, glob in (("src", "*.cpp"), ("include", "*.h")):
        for f in (ROOT / top).rglob(glob):
            rel = f.relative_to(ROOT).as_posix()
            if f.is_relative_to(OUT) or not struct_check.decl_check.hand_written(rel):
                continue
            text = f.read_text(encoding="utf-8", errors="replace")
            if any(m.group(1) in short_names for m in TYPE_HEAD.finditer(text)):
                out.update(d.name for d in struct_check.definitions(text, rel))
    return out


# An enum a hand-written source declares at namespace scope, with its underlying type: `enum class E : u32;` or
# `namespace A::B { enum class E : u32; }` at the start of a line (one nested in a class's body is indented).
HAND_ENUM = re.compile(r"^(?:namespace ([\w:]+) \{ )?enum class (\w+) : (\w+)\s*[;{]", re.M)
INCLUDE_LINE = re.compile(r'^\s*#\s*include\s+"([^"]+)"', re.M)
_HAND_ENUMS: list = []


def hand_enum_bases() -> dict[str, str]:
    """{enum: the underlying type a hand-written source gives it} for the enums at namespace scope that hand-written
    sources declare where generated code meets them: in a unit that includes a header of include/reflected/ or is
    generated (src/reflection/, src/reflection_types/), or in a header such a unit includes, directly or not. A
    generated declaration of such an enum must keep that type (two would not compile together): tools/gen_types.py's
    enum_declaration takes it, and top_level_enums leaves the enum out when it is not the descriptor's. Read once."""
    if _HAND_ENUMS:
        return _HAND_ENUMS[0]
    import struct_check  # standard library only (with tools/decl_check.py)

    texts: dict[Path, str] = {}
    for top, glob in (("src", "*.cpp"), ("include", "*.h")):
        for f in (ROOT / top).rglob(glob):
            texts[f] = f.read_text(encoding="utf-8", errors="replace")
    generated = (REFLECTION, REFLECTION_TYPES, OUT)
    todo = [f for f, t in texts.items()
            if any(f.is_relative_to(g) for g in generated) or '#include "reflected/' in t]
    seen = set(todo)
    while todo:
        f = todo.pop()
        for inc in INCLUDE_LINE.findall(texts[f]):
            for cand in (ROOT / "include" / inc, f.parent / inc):
                cand = cand.resolve()
                if cand in texts and cand not in seen:
                    seen.add(cand)
                    todo.append(cand)
                    break
    classes = set(tables()[0])
    out: dict[str, str] = {}
    for f in sorted(seen):
        rel = f.relative_to(ROOT).as_posix()
        if any(f.is_relative_to(g) for g in generated) or not struct_check.decl_check.hand_written(rel):
            continue
        for scope, leaf, base in HAND_ENUM.findall(texts[f]):
            if not prefixes(scope) & classes:  # an enum nested in a reflected class is its class's to declare
                out.setdefault(f"{scope}::{leaf}" if scope else leaf, base)
    _HAND_ENUMS.append(out)
    return out


QUALIFIED_REFL = re.compile(r"\b((?:\w+::)*\w+)::(refl_(?!Description\b)\w+)\b")


def refl_functions() -> dict[str, set[str]]:
    """{class: the refl_ functions it has}: named so in data/functions/, or named by a source (a block of
    src/reflection/ in either form, or a hand-written `T::refl_...`)."""
    out: dict[str, set[str]] = {}
    for path in sorted(FUNCTIONS.glob("*.csv")):
        for r in read_rows(path):
            m = QUALIFIED_REFL.fullmatch(r["name"])
            if m:
                out.setdefault(m.group(1), set()).add(m.group(2))
    for top, glob in (("src", "*.cpp"), ("include", "*.h")):
        for f in (ROOT / top).rglob(glob):
            if f.is_relative_to(OUT):
                continue
            text = f.read_text(encoding="utf-8", errors="replace")
            if "refl_" not in text:
                continue
            for m in QUALIFIED_REFL.finditer(text):
                out.setdefault(m.group(1), set()).add(m.group(2))
            for regex in (CLASS_BLOCK, DECLARED_DESCRIPTION):  # unqualified in a block or a descriptor
                if f.parent == REFLECTION or regex is DECLARED_DESCRIPTION:   # (a hand-written getter's is with it)
                    for m in regex.finditer(text):
                        out.setdefault(m.group(1), set()).update(REFL_NAME.findall(m.group(2)))
    return out


DECLARED_DESCRIPTION = re.compile(r"^struct ([\w:]+)::refl_Description : (?:base::reflection::)?ClassDescription "
                                  r"\{\n(.*?)^\};$", re.M | re.S)


def clashes(classes: set[str], types: dict[str, dict], units: list[Unit],
            nested: dict[str, dict[str, str]] | None = None) -> dict[str, str]:
    """{declared class: the source that would also open a namespace of its name}. A unit includes the header of
    every class it writes in the declared form (and so its bases'); a block it keeps in the namespace form opens
    its class's namespace and declares its parent's getter in the parent's (DREAD_REFLECTED_CLASS), and the
    lines outside the blocks open theirs (the CTunable* statics, `fields_added` and `refl_RegisterTunable`). A
    namespace-form block whose parent is declared opens the namespaces around the parent, not the parent's:
    where its unit sees the parent's class, tools/gen_reflection.py has it take the getter from the class
    (DREAD_REFLECTED_CLASS_WITH_DECLARED_PARENT). A forward declaration of an enum nested in a class (`namespace X {
    enum class E : u32; }`) opens X's namespace unless X's header declares E (`nested`: class -> its nested enums):
    a unit that sees the class drops that line (tools/gen_reflection.py, without_nested_declarations). A class's
    statics open its namespace only while it keeps the namespace form: a declared class's are its members
    (tools/gen_reflection.py, class_statics_by_name). The getter of a field's class opens the class's
    namespace while the class is not declared; a declared one's header is included instead (tools/gen_reflection.py,
    with_declared_field_classes). A unit that includes a class's header sees the classes it is nested in too (deps)."""
    out: dict[str, str] = {}
    for u in units:
        converted = (u.done | set(u.blocks) | u.fields) & classes
        included = {b for c in converted for b in deps(c, types)}
        opened = set(u.opened)
        for t in u.fields - classes:
            opened |= prefixes(t)
        opened |= {scope for scope, e in u.enums if e not in (nested or {}).get(scope, {})}
        for s in u.statics - classes:
            opened |= prefixes(s)
        for c, parent in u.blocks.items():
            if c not in classes and parent in classes:
                opened |= prefixes(c) | (prefixes(parent) - {parent})
            elif c not in classes:
                opened |= prefixes(c) | (prefixes(parent) if parent else set())
            else:  # the declared form names a class it is nested in as the class (`X::Y::refl_...`)
                opened |= {p for p in prefixes(c) - {c} if p not in types}
        for x in sorted(included & opened):
            out.setdefault(x, u.path)
    return out


# How a reflection function shows its class's virtual table (base/reflection/ReflectedClass.h): the getter in slot 0
# and the destructor after it (ClassOf, Destroy, or the declared form), or the destructor first.
SLOT_FORMS = [
    (re.compile(r"refl_TypeOf\(const void\* obj\) \{ return (?:ClassOf\(obj\)|\*static_cast<const [\w:]+\*>\(obj\)->refl_GetDynamicClass\(\)); \}"),
     "getter"),
    (re.compile(r"refl_Destroy\(void\* obj\) \{ (?:Destroy\(obj\);|static_cast<[\w:]+\*>\(obj\)->~\w+\(\);) \}"), "destructor"),
    (re.compile(r"\b(?:ClassOfDestructorFirst|DestroyDestructorFirst)\(obj\)"), "destructor first"),
]
DECLARED_LINE = re.compile(r"^.*?\b((?:\w+::)*\w+)::refl_(?:TypeOf|Destroy)\(.*$", re.M)


def slot_forms(text: str) -> set[str]:
    """The SLOT_FORMS tags `text` (a namespace-form block's body or a declared-form line) shows."""
    return {tag for regex, tag in SLOT_FORMS if regex.search(text)}


def slot_evidence(blocks: dict[str, str], units: list[Unit]) -> dict[str, set[str]]:
    """{class: what its src/reflection/ functions show of its virtual table} (SLOT_FORMS), from the
    reflection_blocks() it is given: its namespace-form block, or its declared-form lines. A function that is not
    in src/reflection/ (say, a lifted one) shows nothing, whatever it does."""
    out: dict[str, set[str]] = {}
    for cls, body in blocks.items():
        tags = slot_forms(body)
        if tags:
            out.setdefault(cls, set()).update(tags)
    for unit in units:
        for cls, tags in unit.slots.items():
            out.setdefault(cls, set()).update(tags)
    return out


def reflected_destroys() -> set[str]:
    """The classes data/functions/ gives a refl_Destroy."""
    out = set()
    for path in sorted(FUNCTIONS.glob("*.csv")):
        for r in read_rows(path):
            m = QUALIFIED_REFL.fullmatch(r["name"])
            if m and m.group(2) == "refl_Destroy":
                out.add(m.group(1))
    return out


def unpinned_roots(roots: set[str], types: dict[str, dict], evidence: dict[str, set[str]],
                   destroys: set[str]) -> dict[str, str]:
    """{root: why} for each root whose virtual table src/reflection/ does not pin to the one a header declares (the
    getter in slot 0, the destructor after it). The evidence of every reflected class under the root counts, as
    they share its table: some class must call the getter in slot 0; if any has a refl_Destroy, some class must
    call the destructor after it; none may put the destructor first."""
    out: dict[str, str] = {}
    for r in sorted(roots):
        tree, todo = [], [r]
        while todo:
            c = todo.pop()
            tree.append(c)
            todo += children(types).get(c, [])
        seen = set().union(*(evidence.get(c, set()) for c in tree))
        if "destructor first" in seen:
            out[r] = "a class under it puts the destructor first in the virtual table"
        elif "getter" not in seen:
            out[r] = "no source of src/reflection/ shows the class getter in slot 0 of its virtual table"
        elif "destructor" not in seen and any(c in destroys for c in tree):
            out[r] = "no source of src/reflection/ shows where its virtual table holds the destructor"
    return out


def problems(name: str, types: dict[str, dict], fields: dict, extra: Extra,
             refl: tuple[set[str], dict[str, str]], memo: dict[str, list[str]] | None = None) -> list[str]:
    """Why the rule does not select `name` (empty: it does). `memo` keeps each base's own answer across calls
    (one run asks about every class, and a base is in many chains)."""
    done, blocks, *rest = refl
    outer = rest[0] if rest else set()
    memo = {} if memo is None else memo
    if "" not in memo:  # the tables' sizes and offsets, once per memo
        memo[""] = [({t: int(r["size"], 16) for t, r in types.items() if r["size"]},
                     {(c, n): off for c, fs in fields.items() for off, n, _ in fs})]
    sizes, offsets = memo[""][0]
    out = []
    for b in deps(name, types):
        if b not in memo:
            memo[b] = own_problems(b, types, fields, extra, done, blocks, sizes, offsets, outer)
        out += memo[b]
    return out


def own_problems(b: str, types: dict[str, dict], fields: dict, extra: Extra, done: set[str], blocks: dict[str, str],
                 sizes: dict[str, int], offsets: dict[tuple[str, str], int], outer: set[str] = frozenset()) -> list[str]:
    """Why class `b` itself (not its bases) cannot be declared."""
    parts = b.split("::")
    hosts = [i for i in range(1, len(parts)) if "::".join(parts[:i]) in types]
    if hosts and hosts != list(range(hosts[0], len(parts))):
        # a namespace inside a reflected class: a class there could not be declared
        return [f"{b}: nested in a namespace of a reflected class's name"]
    if b in outer:
        # src/reflection/ declares that type in a namespace of b's name, which a class b would clash with; an enum
        # src/reflection_types/ describes is declared in the class instead (nested_enums), and so is a reflected
        # class (nested_classes: the clash check then needs it declared too, or its block opens b's namespace)
        others = sorted(outer[b] - set(nested_enums(b, outer, fields)) - set(nested_classes(b, types))) \
            if isinstance(outer, dict) else ["..."]
        if others:
            return [f"{b}: src/reflection/ names a type nested in it ({b}::{others[0]})"]
    if b in EXCLUDED:
        return [f"{b}: excluded by data/class_scope.csv: {EXCLUDED[b]}"]
    try:
        class_lines(b, types, fields, extra)
    except LayoutError as e:
        return [str(e)]
    if b not in done and (b not in blocks or declared_class_block(b, blocks[b], sizes, offsets) is None):
        return [f"{b}: its reflection source does not convert to the declared form"]
    return []


def scope() -> set[str] | None:
    """data/class_scope.csv's classes (the rows without a reason); None for every class (`*`)."""
    names = {r["class"] for r in read_rows(SCOPE) if not r.get("reason")}
    return None if "*" in names else names


def exclusions() -> dict[str, str]:
    """{class: reason} of data/class_scope.csv's rows with a reason: a class the rule would select that is not
    declared, and why (it and its subclasses keep the namespace form)."""
    return {r["class"]: r["reason"] for r in read_rows(SCOPE) if r.get("reason")}


EXCLUDED = exclusions()


def selected(types: dict[str, dict], fields: dict, extra: Extra, limit: set[str] | None,
             refl: tuple, why: dict[str, str] | None = None,
             hand_defined: set[str] | None = None, destroys: set[str] | None = None) -> tuple[list[str], list[str]]:
    """(the classes the rule selects within `limit` (None: every class), the errors of those `limit` names);
    `why` gets the first reason of each class left out; `hand_defined` is hand_written_types(); `destroys` is
    reflected_destroys() (None: read it). The virtual-table evidence is read from `refl` (reflection_blocks())."""
    want = sorted(types) if limit is None else sorted(limit | extra.classes())
    out, errors = [], []
    memo: dict[str, list[str]] = {}
    for c in want:
        if c not in types:
            errors.append(f"{c}: not a reflected class")
            continue
        problem = problems(c, types, fields, extra, refl, memo)
        if not problem:
            out.append(c)
        else:
            if why is not None:
                why[c] = problem[0]
            if limit is not None:
                errors += problem
    # A class a hand-written source also defines (by its own name) would have two definitions: left out, with
    # its subclasses.
    if hand_defined:
        kept = []
        for c in out:
            hit = [b for b in deps(c, types) if b in hand_defined]
            if not hit:
                kept.append(c)
                continue
            message = f"{hit[0]}: a hand-written source defines a type of its name"
            if why is not None:
                why[c] = message
            if limit is not None:
                errors.append(f"{c}: {message}")
        out = kept
    # A root's virtual table is declared as the getter in slot 0 and the destructor after it: a root whose
    # src/reflection/ functions do not show that (or show otherwise) is left out, with every class under it.
    units = refl[3] if len(refl) > 3 else []
    unpinned = unpinned_roots({c for c in declared(types, out)
                               if not types[c]["parent"] and not is_plain(c, types, fields)}, types,
                              slot_evidence(refl[1], units), reflected_destroys() if destroys is None else destroys)
    if unpinned:
        kept = []
        for c in out:
            root = next((chain(b, types)[-1] for b in deps(c, types) if chain(b, types)[-1] in unpinned), None)
            if root is None:
                kept.append(c)
                continue
            message = f"{root}: {unpinned[root]}"
            if why is not None:
                why[c] = message
            if limit is not None:
                errors.append(f"{c}: {message}")
        out = kept
    # A unit that would both see a declared class and open a namespace of its name does not compile: that class
    # (and so every class based on it) is left out, until no unit clashes.
    outer = refl[2] if len(refl) > 2 and isinstance(refl[2], dict) else {}
    while True:
        everyone = declared(types, out)
        clash = clashes(set(everyone), types, units, {c: nested_enums(c, outer, fields) for c in everyone if c in outer})
        if not clash:
            break
        kept = []
        for c in out:
            hit = [b for b in deps(c, types) if b in clash]
            if not hit:
                kept.append(c)
                continue
            message = f"{hit[0]}: src/reflection/{clash[hit[0]]} opens a namespace of its name"
            if why is not None:
                why[c] = message
            if limit is not None:
                errors.append(f"{c}: {message}")
        out = kept
    return out, errors


def declared(types: dict[str, dict], classes: list[str]) -> list[str]:
    """Every class with a header: `classes`, their bases and the classes they are nested in (deps), those first."""
    out: list[str] = []

    def add(b: str) -> None:
        if b not in out:
            for d in deps(b, types)[1:]:
                add(d)
            if b not in out:
                out.append(b)

    for c in classes:
        add(c)
    return out


def declared_classes() -> list[str]:
    """The classes this writes a header for (tools/gen_class_getters.py leaves their getters to the class)."""
    types, fields = tables()
    try:
        extra = extra_tables()
    except LayoutError as e:
        raise SystemExit(f"gen_classes: {e}")
    classes, errors = selected(types, fields, extra, scope(), reflection_blocks(), hand_defined=hand_written_types(
        {t.split("::")[-1] for t in types}))
    if errors:
        raise SystemExit("gen_classes: " + "; ".join(errors))
    return declared(types, classes)


def offsets() -> dict[tuple[str, str], int]:
    """{(class, member): offset} from the headers' static_asserts."""
    out = {}
    pat = re.compile(r'^static_assert\(offsetof\(([\w:]+), (\w+)\) == (0x[0-9a-f]+)', re.M)
    for f in OUT.rglob("*.h"):
        for cls, member, off in pat.findall(f.read_text(encoding="utf-8")):
            out[(cls, member)] = int(off, 16)
    return out


NESTED_ENUM = re.compile(r"^    enum class (\w+) : \w+(?:;| \{)$", re.M)  # opaque, or with its enumerators
NESTED_ENUM_WITH_VALUES = re.compile(r"^    enum class (\w+) : \w+ \{$", re.M)


def declared_nested(with_values: bool = False) -> dict[str, set[str]]:
    """{class: the enums its header declares nested in it} for the headers on disk (class_lines); with
    `with_values`, only those it declares with their enumerators."""
    out = {}
    pat = re.compile(r"^static_assert\(sizeof\(([\w:]+)\) ==", re.M)
    for f in OUT.rglob("*.h"):
        text = f.read_text(encoding="utf-8")
        m, enums = pat.search(text), set((NESTED_ENUM_WITH_VALUES if with_values else NESTED_ENUM).findall(text))
        if m and enums:
            out[m.group(1)] = enums
    return out


def declared_includes() -> dict[str, str]:
    """{class: its header's include path} for the headers on disk."""
    out = {}
    pat = re.compile(r"^static_assert\(sizeof\(([\w:]+)\) ==", re.M)
    for f in OUT.rglob("*.h"):
        m = pat.search(f.read_text(encoding="utf-8"))
        if m:
            out[m.group(1)] = include_of(m.group(1))
    return out


# --rule's tally: the first reason a class is left out, by kind.
REASONS = [
    ("a member type has no declaration here", ("is not declared",)),
    ("its layout does not fit (overlap, misalignment, past the end, or the wrong size)",
     ("overlaps or misaligned", "past", "lays out to")),
    ("nested in a namespace of a reflected class's name", ("nested in a namespace of a reflected class",)),
    ("src/reflection/ names a type nested in it", ("names a type nested in it",)),
    ("a unit opens a namespace of its name (CTunable statics, a namespace-form subclass)", ("opens a namespace",)),
    ("a hand-written source defines a type of its name", ("a hand-written source defines",)),
    ("its reflection source does not convert", ("does not convert",)),
    ("its root's virtual table is not shown by src/reflection/", ("virtual table",)),
    ("excluded by data/class_scope.csv", ("excluded by data/class_scope.csv",)),
]
UNK_TYPE = re.compile(r"^(?:struct|class|union) (Unk\w*)\b[^;\n]*$", re.M)  # a definition, not a declaration


def hand_written_views(classes: list[str]) -> list[tuple[str, str]]:
    """(class, `file: Unk types`) for each declared class whose hand-written unit (a src/ or include/ path with a
    directory or file named for the class) defines an Unk... type: possibly a second view of the class, to be
    merged into data/class_members.csv and data/class_methods.csv. A heuristic report, not a gate."""
    short = {c.split("::")[-1]: c for c in classes}
    out = []
    for top in ("src", "include"):
        for p in sorted((ROOT / top).rglob("*")):
            rel = p.relative_to(ROOT).as_posix()
            if p.suffix not in (".h", ".cpp") or rel.startswith(("src/reflection", "src/clones/", "src/tables/",
                                                                     "src/lifted/", "include/reflected/")):
                continue
            names = {part for part in p.relative_to(ROOT / top).parts[:-1]} | {p.stem}
            hit = sorted(short[n] for n in names if n in short)
            if not hit:
                continue
            unk = sorted(set(UNK_TYPE.findall(p.read_text(encoding="utf-8", errors="replace"))))
            if unk:
                out += [(c, f"{rel}: {', '.join(unk)}") for c in hit]
    return sorted(out)


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--rule", action="store_true", help="count the classes the rule selects with no scope, and why the rest are not")
    ap.add_argument("--views", action="store_true",
                    help="list declared classes whose hand-written unit still defines an Unk... type (a second view, perhaps)")
    ap.add_argument("--version", help="accepted for tools/verify.py; the headers depend only on data/ and src/reflection/")
    args = ap.parse_args()
    types, fields = tables()
    try:
        extra = extra_tables()
    except LayoutError as e:
        print(f"error: {e}", file=sys.stderr)
        return 1
    refl = reflection_blocks()
    hand = hand_written_types({t.split("::")[-1] for t in types})
    if args.rule:
        why: dict[str, str] = {}
        classes, _ = selected(types, fields, extra, None, refl, why, hand)
        print(f"{len(classes)} of {len(types)} reflected classes pass the rule ({len(declared(types, classes))} headers)")
        tally: dict[str, int] = {}
        for reason in why.values():
            kind = next((k for k, pats in REASONS if any(p in reason for p in pats)), "other")
            tally[kind] = tally.get(kind, 0) + 1
        for kind, n in sorted(tally.items(), key=lambda kv: -kv[1]):
            print(f"  {n:5}  {kind}")
        return 0
    if args.views:
        for cls, where in hand_written_views(declared(types, selected(types, fields, extra, scope(), refl,
                                                                       hand_defined=hand)[0])):
            print(f"{cls}: {where}")
        return 0
    classes, errors = selected(types, fields, extra, scope(), refl, hand_defined=hand)
    for e in errors:
        print(f"error: {e}", file=sys.stderr)
    if errors:
        return 1
    refl_of = refl_functions()
    everyone = declared(types, classes)
    want = {OUT / (include_of(c)[len("reflected/"):]): header(c, types, fields, extra, refl_of,
                                                              nested_enums(c, refl[2], fields),
                                                              nested_classes(c, types, everyone))
            for c in everyone}
    want.update({OUT / (include_of(e)[len("reflected/"):]): enum_header(e, u) for e, u in top_level_enums().items()})
    have = {f: f.read_text(encoding="utf-8") for f in OUT.rglob("*.h")} if OUT.exists() else {}
    stale = [f for f in have if f not in want] + [f for f, t in want.items() if have.get(f) != t]
    if args.check:
        for f in stale:
            print(f"stale: {f.relative_to(ROOT).as_posix()}")
        return 1 if stale else 0
    for f in have:
        if f not in want:
            f.unlink()
    for f, text in want.items():
        if have.get(f) != text:
            f.parent.mkdir(parents=True, exist_ok=True)
            f.write_text(text, encoding="utf-8", newline="\n")
    print(f"{len(everyone)} class headers and {len(top_level_enums())} enum headers in {OUT.relative_to(ROOT).as_posix()}/ "
          f"({len(stale)} written or removed)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
