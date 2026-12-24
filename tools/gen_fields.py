#!/usr/bin/env python3
"""The reflected members of every class, as a table: data/reflection_fields.csv.

A reflected class registers each of its members with a name, a type and an offset
(tools/refl_attrs.py reconstructs those functions; they are in src/reflection/). This reads them back
out of the generated sources into one table, so a layout can be looked up instead of derived again in
every file that touches the class: 6,087 members of 1,135 classes on 2.1.0. A class the generated sources
register no field of, whose member-field function a hand-written source defines (`void fn_<addr>(CClass* cls)`,
named `<class>::refl_AddFields` in data/functions/), is read from there, once every member type it lays out
at an offset is one tools/gen_classes.py can spell; until then it is held back and named in the output.

data/reflection_fields.csv columns: class,offset,name,type
  type: the member's reflected type by name, when its type expression is a getter that
  data/reflection_types.csv or src/reflection_types/ names, or (with --version) a type object one of
  those getters returns, or one a static initialiser builds under a name (an enum, a flag set, a
  collection, a link: the initialiser makes the name a string id and then calls the object's
  constructor with the object's address, taken from the GOT); else the expression as the source has
  it (`&g_unk_<addr>`).

Usage:
  python tools/gen_fields.py [--version 2.1.0]   # write the table (--version also names type objects, from the dump)
  python tools/gen_fields.py --class CActor      # the class's layout: its members and its bases', by offset
  python tools/gen_fields.py --member vBones     # every class with a member of that name
The table is generated: regenerate, never hand-edit. Without --version only tracked files are read.
"""

from __future__ import annotations

import argparse
import csv
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
OUT = ROOT / "data" / "reflection_fields.csv"
TYPES = ROOT / "data" / "reflection_types.csv"
# The type is an expression without a comma; the type named as a template argument, which may hold commas
# (`&base::reflection::TypeObject<T>::object`, `&base::reflection::PrimitiveType<T>::Get()`,
# `base::reflection::PointerType<T>::Get()`); or (hand-written sources) a parenthesised comma expression that
# calls the type's getter and then names its type object: `(fn_<getter>(), &g_unk_<object>)`.
NAMED_TYPE = re.compile(r"&?base::reflection::(?:TypeObject<(.+?)>::object|PrimitiveType<(.+?)>::Get\(\)"
                        r"|PointerType<(.+?)>::Get\(\))")
FIELD = re.compile(r'AddReflectedField\(cls, CStrId\("([^"]+)", true\),\s+'
                   r'(&?base::reflection::\w+<.+?>::(?:object|Get\(\))|\([^()]*\(\), [^,()]+\)|[^,]+), '
                   r'(0x[0-9a-f]+|\d+), ')
FUNCTION = re.compile(r"^void fn_(71[0-9a-f]{8})\((?:base::reflection::)?CClass\* cls\) \{\n(.*?)^\}", re.M | re.S)
GETTER = re.compile(r"DREAD_REFL_(?:ROOT_)?CLASS_GETTER(?:_INLINE_NAME)?\(([^)]*)\)")
NAMED = re.compile(r'(?:PointerTypeGetter|PrimitiveTypeDescription)<UnkRefl_fn_(71[0-9a-f]{8})>(?: : [^{]*)? \{\s*static constexpr const char\* name = "([^"]*)";')
KEYED_NAMED = re.compile(r'struct base::reflection::(?:Pointer|Primitive)TypeDescription<(?!Unk)(.+?)>(?: : [^{]*)? \{\s*'
                         r'static constexpr const char\* name = "([^"]*)";')


# The readable form (base/reflection/ReflectedClass.h, ReflectedFields.h): a class's functions in a
# namespace of its name, its fields one line each.
NAMESPACE = re.compile(r"^namespace ([\w:]+) \{\n(.*?)^\}  // namespace \1$", re.M | re.S)
ADD_FIELDS = re.compile(r"^void refl_AddFields\(CClass\* cls\) \{\n(.*?)^\}", re.M | re.S)
DECLARED_ADD_FIELDS = re.compile(r"^void ([\w:]+)::refl_AddFields\(CClass\* cls\) \{\n(.*?)^\}", re.M | re.S)
OFFSETOF = re.compile(r"offsetof\(\w+, (\w+)\)")
FIELD_LINE = re.compile(r'^    (DREAD_REFLECTED_(?:FIELD|CLASS_FIELD|PROPERTY|READ_ONLY_PROPERTY|FIELD_OF|PROPERTY_OF))\('
                        r'("[^"]*"|[^,]+), "([^"]+)"(?:, (0x[0-9a-f]+|\d+))?', re.M)


def readable_members(cls: str, body: str) -> list[tuple[str, int, str, str]]:
    """(class, offset, member, type expression) for one refl_AddFields in the readable form. A field line's
    type is turned back into the expression the long form has, or kept as a name."""
    import refl_attrs

    spelled = {v: f"fn_{k:x}()" for k, v in refl_attrs.FIELD_TYPES.items()}
    out = [(cls, int(off, 0), member, expr.strip()) for member, expr, off in FIELD.findall(body)]
    for macro, typ, member, off in FIELD_LINE.findall(body):
        offset = int(off, 0) if off else 0xFFFFFFFF
        if macro == "DREAD_REFLECTED_CLASS_FIELD":
            expr = typ
        elif macro in ("DREAD_REFLECTED_FIELD_OF", "DREAD_REFLECTED_PROPERTY_OF"):
            expr = typ.strip('"')
        else:
            expr = spelled.get(typ, typ)
        out.append((cls, offset, member, expr))
    return out


def members(text: str) -> list[tuple[str, int, str, str]]:
    """(class, offset, member, type expression) for the classes one generated reflection source registers."""
    bodies = {m.group(1): FIELD.findall(m.group(2)) for m in FUNCTION.finditer(text)}
    out = []
    for m in GETTER.finditer(text):
        args = [a.strip() for a in m.group(1).split(",")]
        name = next((a.strip('"') for a in args if a.startswith('"')), None)
        if name is None:
            continue
        out += [(name, int(off, 0), member, expr.strip()) for member, expr, off in bodies.get(args[-1], [])]
    for m in NAMESPACE.finditer(text):
        f = ADD_FIELDS.search(m.group(2))
        if f:
            out += readable_members(m.group(1), f.group(1))
    # A class tools/gen_classes.py declares: its members' offsets are offsetof(T, member), which its header asserts.
    declared = list(DECLARED_ADD_FIELDS.finditer(text))
    if declared:
        import gen_classes

        offsets = gen_classes.offsets()
        for m in declared:
            cls = m.group(1)
            body = OFFSETOF.sub(lambda o: hex(offsets[(cls, o.group(1))]), m.group(2))
            out += readable_members(cls, body)
    return out


# Generated sources: a class's member-field function there is read above, never as hand-written.
GENERATED = ("reflection", "reflection_types", "reflection_statics", "clones", "tables", "lifted")


def add_fields_functions() -> dict[int, str]:
    """{address: class} of the functions data/functions/ names `<class>::refl_AddFields`."""
    out = {}
    for f in sorted((ROOT / "data" / "functions").glob("main_*.csv")):
        with f.open(newline="", encoding="utf-8") as fh:
            for r in csv.DictReader(fh):
                m = re.fullmatch(r"(.+)::refl_AddFields", r["name"])
                if m:
                    out[int(r["address"], 16)] = m.group(1)
    return out


VALUE_TYPE = re.compile(r"base::reflection::ValueType<(.+)>\(\)")
TYPE_OBJECT = re.compile(r"(?:reinterpret_cast<(?:base::reflection::)?CType\*>\()?"
                         r"&base::reflection::TypeObject<(\w+)>::object\)?")
TYPE_OF = re.compile(r"TypeOf\((g_unk_71[0-9a-f]{8})\)")
GETTER_THEN_OBJECT = re.compile(r"\((fn_71[0-9a-f]{8}\(\)), &g_unk_71[0-9a-f]{8}\)")


def handwritten_type(expr: str) -> str:
    """A hand-written field's type expression as the generated sources have it: `ValueType<T>()` as the
    getter tools/refl_attrs.py spells T with (by its full name or its last part), `&TypeObject<E>::object`
    (or a cast of it to CType*) as the enum's name, `TypeOf(g_unk_<addr>)` as `&g_unk_<addr>`,
    `(fn_<getter>(), &g_unk_<object>)` as the getter's call; else unchanged."""
    import refl_attrs

    m = GETTER_THEN_OBJECT.fullmatch(expr)
    if m:
        return m.group(1)
    m = VALUE_TYPE.fullmatch(expr)
    if m:
        by_name = {v: k for k, v in refl_attrs.FIELD_TYPES.items()}
        by_short = {v.split("::")[-1]: k for k, v in refl_attrs.FIELD_TYPES.items()}
        getter = by_name.get(m.group(1)) or by_short.get(m.group(1))
        return f"fn_{getter:x}()" if getter else expr
    m = TYPE_OBJECT.fullmatch(expr)
    if m:
        return m.group(1)
    m = TYPE_OF.fullmatch(expr)
    return f"&{m.group(1)}" if m else expr


def handwritten_members(text: str, add_fields: dict[int, str]) -> list[tuple[str, int, str, str]]:
    """(class, offset, member, type expression) for the member-field functions a hand-written source defines
    by address (`void fn_<addr>(CClass* cls)`: the long form, the field macros of the readable form, or
    both), when data/functions/ names the address a class's refl_AddFields."""
    out = []
    for m in FUNCTION.finditer(text):
        cls = add_fields.get(int(m.group(1), 16))
        if cls:
            out += [(c, off, member, handwritten_type(expr))
                    for c, off, member, expr in readable_members(cls, m.group(2))]
    return out


def unread(text: str, add_fields: dict[int, str]) -> set[str]:
    """The classes of the hand-written member-field functions in `text` with a field call or field line
    handwritten_members cannot read: a partial read would lay the class out without the member."""
    out = set()
    for m in FUNCTION.finditer(text):
        cls = add_fields.get(int(m.group(1), 16))
        if cls:
            calls = m.group(2).count("AddReflectedField(cls,") + len(FIELD_LINE.findall(m.group(2)))
            if calls > len(readable_members(cls, m.group(2))):
                out.add(cls)
    return out


def unspelled(rows: list[tuple[str, int, str, str]], name_of) -> set[str]:
    """The classes among `rows` (class, offset, member, type expression) with a member at an offset whose type
    (named by `name_of`) tools/gen_classes.py cannot spell (data/class_member_types.csv has no row for it)."""
    import gen_classes

    return {c for c, off, _m, expr in rows if off != 0xFFFFFFFF and gen_classes.member_type(name_of(expr)) is None}


def getter_names(type_rows: list[dict], type_sources: list[str]) -> dict[int, str]:
    """{type getter address: type name} from data/reflection_types.csv and the generated type sources. A
    description keyed by its type (PointerType<T>, PrimitiveType<T>) carries no address: its getter is the
    function data/functions/ calls refl_GetType<T>."""
    names = {int(r["getter"], 16): r["type"] for r in type_rows if r.get("getter")}
    keyed = {}
    for text in type_sources:
        for addr, name in NAMED.findall(text):
            names.setdefault(int(addr, 16), name)
        keyed.update(KEYED_NAMED.findall(text))
    if keyed:
        by_type = keyed_getters()
        for t, name in keyed.items():
            a = by_type.get(t)
            if a is not None:
                names.setdefault(a, name)
    return names


def keyed_getters() -> dict[str, int]:
    """{T: address} of the functions data/functions/ calls refl_GetType<T>, by the sources' spelling of T."""
    from gen_types import source_spelling
    out = {}
    for f in sorted((ROOT / "data" / "functions").glob("main_*.csv")):
        with f.open(newline="", encoding="utf-8") as fh:
            for r in csv.DictReader(fh):
                m = re.fullmatch(r"base::reflection::refl_GetType<(.+)>", r["name"])
                if m:
                    out[source_spelling(m.group(1))] = int(r["address"], 16)
    return out


def objects_by_address(text: str) -> str:
    """A source's text with each type object data/global_names.csv names (g_type_<Type>) as its address,
    g_unk_<addr>, which the reads below take the object's name from."""
    from dread import global_names

    by_name = global_names.mapped().by_name
    return re.sub(r"\bg_type_\w+", lambda m: global_names.placeholder(by_name[m.group(0)])
                  if m.group(0) in by_name else m.group(0), text)


def type_name(expr: str, getters: dict[int, str], objects: dict[int, str]) -> str:
    m = re.fullmatch(r"fn_(71[0-9a-f]{8})\(\)", expr)
    if m:
        return getters.get(int(m.group(1), 16), expr)
    m = re.fullmatch(r"&g_unk_(71[0-9a-f]{8})", expr)
    if m:
        return objects.get(int(m.group(1), 16), expr)
    m = NAMED_TYPE.fullmatch(expr)
    return next(g for g in m.groups() if g is not None) if m else expr


def returned_objects(version: str, getters: dict[int, str]) -> dict[int, str]:
    """{type object address: type name}: the address each named getter returns (adrp + add into x0, or
    into a register moved to x0), read from the user's dump."""
    import asmdiff

    original = asmdiff.Original(version)
    out: dict[int, str] = {}
    for addr, name in getters.items():
        size = original.sizes.get(addr)
        if not size:
            continue
        page: dict[int, int] = {}
        full: dict[int, int] = {}
        for i, w in enumerate(struct.unpack_from(f"<{size // 4}I", original.data_at(addr, size))):
            rd, rn = w & 31, (w >> 5) & 31
            if w & 0x9F000000 == 0x90000000:
                page[rd] = asmdiff.adrp_target(w, addr + 4 * i)
                full.pop(rd, None)
            elif w & 0xFFC00000 == 0x91000000 and rn in page:
                full[rd] = page[rn] + ((w >> 10) & 0xFFF)
            elif w & 0xFFE0FFE0 == 0xAA0003E0 and ((w >> 16) & 31) in full:
                full[rd] = full[(w >> 16) & 31]
            elif w == 0xD65F03C0 and 0 in full:
                out.setdefault(full[0], name)
    return out


def text_at(data: bytes | None) -> str | None:
    """The printable C string at the start of `data`, if it is one of three characters or more."""
    if not data:
        return None
    end = data.find(b"\0")
    if end < 3 or any(c < 32 or c > 126 for c in data[:end]):
        return None
    return data[:end].decode("ascii")


def names_built(words, start: int, wanted: set[int], page_of, slot_target, string_at) -> dict[int, str]:
    """{object address: name} for the wanted objects one function builds.

    `words` are the function's instructions. An address reaches x0 by adrp + add or through a GOT slot
    (adrp + ldr; `slot_target` gives what the slot holds), a string reaches x1 or x2 by adrp + add
    (`string_at` reads it). The name of an object is the last string loaded before the first call
    that has the object's address in x0, when both are close to that call."""
    out: dict[int, str] = {}
    reg: dict[int, int] = {}
    last = None      # (instruction index, text)
    pending = None   # (instruction index, object address)
    for i, w in enumerate(words):
        rd, rn = w & 31, (w >> 5) & 31
        if w & 0x9F000000 == 0x90000000:                      # adrp
            reg[rd] = page_of(w, start + 4 * i)
        elif w & 0xFFC00000 == 0x91000000 and rn in reg:      # add x, x, #imm
            value = reg[rd] = reg[rn] + ((w >> 10) & 0xFFF)
            if rd == 0 and value in wanted:
                pending = (i, value)
            elif rd in (1, 2):
                text = string_at(value)
                if text:
                    last = (i, text)
        elif w & 0xFFC00000 == 0xF9400000:                    # ldr x, [x, #imm]
            value = slot_target(reg[rn] + ((w >> 10) & 0xFFF) * 8) if rn in reg else None
            reg.pop(rd, None)
            if value is not None:
                reg[rd] = value
                if rd == 0 and value in wanted:
                    pending = (i, value)
        elif w & 0xFFE0FFE0 == 0xAA0003E0:                    # mov x, x
            rm = (w >> 16) & 31
            reg.pop(rd, None)
            if rm in reg:
                reg[rd] = reg[rm]
                if rd == 0 and reg[rd] in wanted:
                    pending = (i, reg[rd])
        elif w & 0xFC000000 == 0x94000000:                    # bl
            if pending and last and i - pending[0] <= 12 and i - last[0] <= 40:
                out.setdefault(pending[1], last[1])
            pending = None
            reg = {r: v for r, v in reg.items() if r >= 19}
    return out


def built_objects(version: str, wanted: set[int]) -> dict[int, str]:
    """{type object address: type name} for the wanted objects that static initialisers build, read
    from the user's dump. The first function, by address, that builds an object names it."""
    import asmdiff

    original = asmdiff.Original(version)
    out: dict[int, str] = {}
    for addr, size in sorted(original.sizes.items()):
        code = original.data_at(addr, size)
        if not code or size < 8:
            continue
        words = struct.unpack_from(f"<{size // 4}I", code)
        found = names_built(words, addr, wanted, asmdiff.adrp_target, lambda slot: original.got_slot(slot)[0],
                            lambda a: text_at(original.data_at(a, 200)))
        for obj, name in found.items():
            out.setdefault(obj, name)
    return out


def layout(cls: str, rows: list[dict], types: dict[str, dict]) -> list[tuple[int, str, str, str]]:
    """(offset, member, type, declaring class) for a class and its bases, by offset."""
    out = []
    seen = set()
    while cls and cls not in seen:
        seen.add(cls)
        out += [(int(r["offset"], 16), r["name"], r["type"], cls) for r in rows if r["class"] == cls]
        cls = types.get(cls, {}).get("parent", "")
    return sorted(out)


def load() -> list[dict]:
    if not OUT.is_file():
        raise SystemExit(f"{OUT.relative_to(ROOT).as_posix()} is missing: run tools/gen_fields.py first")
    with OUT.open(newline="", encoding="utf-8") as f:
        return list(csv.DictReader(f))


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--version", help="also name type objects from orig/<version>")
    ap.add_argument("--class", dest="cls", help="print a class's layout")
    ap.add_argument("--member", help="print every class with a member of this name")
    args = ap.parse_args()
    with TYPES.open(newline="", encoding="utf-8") as f:
        type_rows = list(csv.DictReader(f))
    if args.cls or args.member:
        rows = load()
        if args.member:
            for r in rows:
                if r["name"] == args.member:
                    print(f"{r['class']}  {r['offset']}  {r['type']}")
            return 0
        types = {r["type"]: r for r in type_rows}
        names = [n for n in types if n == args.cls or n.endswith("::" + args.cls)]
        if not names:
            print(f"{args.cls}: not a reflected class in data/reflection_types.csv")
            return 1
        for name in names:
            t = types[name]
            print(f"{name}: {t['size'] or '?'} bytes, base {t['parent'] or 'none'}, getter {t['getter']}")
            for off, member, typ, owner in layout(name, rows, types):
                print(f"  {off:#06x}  {member:<32} {typ}" + (f"   ({owner})" if owner != name else ""))
        return 0

    sys.path.insert(0, str(Path(__file__).resolve().parent))
    getters = getter_names(type_rows, [p.read_text(encoding="utf-8")
                                       for p in sorted((ROOT / "src" / "reflection_types").glob("*.cpp"))])
    objects = returned_objects(args.version, getters) if args.version else {}
    found = []
    for p in sorted((ROOT / "src" / "reflection").glob("*.cpp")):
        found += members(objects_by_address(p.read_text(encoding="utf-8")))
    # A class whose member-field function is hand-written (outside the generated sources), for a class
    # the generated ones register no field of.
    generated_classes = {r[0] for r in found}
    add_fields = {a: c for a, c in add_fields_functions().items() if c not in generated_classes}
    handwritten, partial = [], set()
    for p in sorted((ROOT / "src").rglob("*.cpp")):
        if p.relative_to(ROOT / "src").parts[0] in GENERATED:
            continue
        text = objects_by_address(p.read_text(encoding="utf-8"))
        if "AddReflectedField(cls, " in text:
            handwritten += handwritten_members(text, add_fields)
            partial |= unread(text, add_fields)
    found += handwritten
    if args.version:
        unnamed = {int(m.group(1), 16) for _c, _o, _m, e in found
                   for m in [re.fullmatch(r"&g_unk_(71[0-9a-f]{8})", e)] if m} - set(objects)
        for obj, name in built_objects(args.version, unnamed).items():
            objects.setdefault(obj, name)
    # Until every member type of a hand-written class is spelled (data/class_member_types.csv), its rows are
    # left out: tools/gen_classes.py would otherwise drop the header it has (and its subclasses') today.
    # A class with a field this tool cannot read is held the same way: its read would be partial.
    held = unspelled(handwritten, lambda e: type_name(e, getters, objects))
    if partial:
        print(f"held back (a field this tool cannot read): {', '.join(sorted(partial))}")
    held |= partial
    if held - partial:
        print(f"held back (a member type is not spelled yet): {', '.join(sorted(held - partial))}")
    if held:
        found = [r for r in found if r[0] not in held]  # a held class has no generated rows (add_fields above)
    found.sort(key=lambda r: (r[0], r[1], r[2]))
    with OUT.open("w", newline="", encoding="utf-8") as f:
        w = csv.writer(f, lineterminator="\n")
        w.writerow(["class", "offset", "name", "type"])
        for cls, off, member, expr in found:
            w.writerow([cls, f"{off:#x}", member, type_name(expr, getters, objects)])
    named = sum(1 for _c, _o, _m, e in found if type_name(e, getters, objects) != e)
    print(f"{len(found)} members of {len({r[0] for r in found})} classes written to "
          f"{OUT.relative_to(ROOT).as_posix()}; {named} with a named type")
    return 0


if __name__ == "__main__":
    sys.exit(main())
