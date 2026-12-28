#!/usr/bin/env python3
"""Generate src/reflection_types/: descriptors of non-class types.

Pointer types (CPointerType, include/base/reflection/CPointerType.h): getters
(refl_GetType<T>) share one code shape, a guarded static descriptor built from the type name
by the type's descriptor constructor, with its destructor registered at exit.
Enums (CEnumType, include/base/reflection/CEnumType.h): only the descriptor constructors;
the descriptors themselves are globals built by each TU's static initialiser.

  1. Candidates are the functions whose instruction sequence (mnemonics only) equals that of a
     verified reference: the getter REF_GETTER and the enum constructor REF_ENUM (pointer
     constructors are taken from the getters). Reference shapes are read from the binary at
     run time; nothing derived from code is stored here.
  2. Each constructor's stores are emulated to recover the kind, size, the type-specific
     function pointers and the kind's own fields; the getter gives the type name and its
     constructor.
  3. All candidates are compiled in one scratch translation unit; only byte-identical
     functions are written out (for pointer types, only pairs where both match).

It also writes data/reflection_enum_values.csv (enum,value,name): the names and values each named enum's
value registration gives it, where the registration has the one shape tools/gen_clones.py reads
(registered_values); tools/gen_classes.py declares those enums with them.

Usage: python tools/gen_types.py --version 2.1.0
Outputs are deterministic. Regenerate, never edit them.
"""

from __future__ import annotations

import argparse
import csv
import re
import shutil
import subprocess
import sys
from pathlib import Path

import capstone

sys.path.insert(0, str(Path(__file__).resolve().parent))
import asmdiff  # noqa: E402
import buildcfg  # noqa: E402
import refl_attrs  # noqa: E402
from dread.names import GUESSES  # noqa: E402
from dread.paths import worktree_scratch  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
OUT = ROOT / "src" / "reflection_types"
LOCAL_OUT = ROOT / "src" / "reflection"  # tools/gen_reflection.py's: the pointer types of a local class
BASE = 0x7100000000
REF_GETTER = 0x71000081E8          # refl_GetType<char const*>
KIND_HASH = 0x7100001570
CSTRID_CTOR = 0x71000003D4
ALLOCATOR_GETTER = 0x7100083990
POINTER_KIND = "base::reflection::CPointerType"
ENUM_KIND = "base::reflection::CEnumType"
REF_ENUM = 0x71000145E8         # a CEnumType constructor
CHUNK = 200  # getter/constructor pairs per generated file

# CType/CPointerType slots filled by the constructor: offset -> description member (the roles
# ReflectedClass.h's ClassDescription names, then CPointerType's own).
SLOTS = {0x28: "construct", 0x30: "copy_construct", 0x38: "move_construct", 0x40: "destroy",
         0x48: "copy_assign", 0x50: "move_assign", 0x58: "equals", 0x60: "hash", 0x68: "type_of",
         0xF0: "get", 0xF8: "set", 0x100: "increment"}
# CCollectionType's accessors from +0x108 (CCollectionType.h).
COLLECTION_SLOTS = ["count", "clear", "add_copy", "add_move", "erase", "at", "find", "set_copy",
                    "set_move", "begin", "end", "const_begin", "const_end"]

CS = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
CS.detail = True


def disasm(orig: asmdiff.Original, addr: int) -> list:
    return list(CS.disasm(orig.function(addr), addr))


def shape(orig: asmdiff.Original, addr: int) -> list[str]:
    return [x.mnemonic for x in disasm(orig, addr)]


def reg(x, op) -> str:
    """Register name, with w<n> folded into x<n> (a 32-bit write zero-extends)."""
    name = CS.reg_name(op.reg)
    return "x" + name[1:] if name[0] == "w" else name


def emulate(orig: asmdiff.Original, addr: int, base: str = "x19") -> tuple[str | None, dict, int | None]:
    """A descriptor constructor's kind string, its stores to the object and its tail call.

    Stores are keyed by offset from the object (`base`, including pre-index writebacks):
    off -> ('fn'|'data'|'call'|'imm'|'arg', value).
    """
    page: dict[str, int] = {}
    val: dict[str, tuple] = {"xzr": ("imm", 0), "x1": ("arg", 1), "x2": ("arg", 2), "x3": ("arg", 3)}
    stores: dict[int, tuple] = {}
    kind = tail = None
    delta = 0  # x19 - object, after pre-index writebacks
    for x in disasm(orig, addr):
        m, o = x.mnemonic, x.operands
        if m == "adrp":
            page[reg(x, o[0])] = o[1].imm
            val.pop(reg(x, o[0]), None)
            continue
        if m == "add" and len(o) == 3 and o[2].type == capstone.arm64.ARM64_OP_IMM and reg(x, o[1]) in page:
            a = page[reg(x, o[1])] + o[2].imm
            s = orig.img.cstring(a - BASE)
            val[reg(x, o[0])] = ("str", s) if s is not None else ("data", a)
            continue
        if m == "ldr" and o[1].type == capstone.arm64.ARM64_OP_MEM and CS.reg_name(o[1].mem.base) in page:
            target = orig.img.pointer(page[CS.reg_name(o[1].mem.base)] + o[1].mem.disp - BASE)
            if target is not None:
                t = BASE + target
                # Loaded through the GOT: marked, since a TU's own statics are addressed directly.
                val[reg(x, o[0])] = ("fn", t) if t in orig.sizes else ("data", t, "got")
            continue
        if m in ("mov", "movz") and len(o) == 2 and o[1].type == capstone.arm64.ARM64_OP_IMM:
            val[reg(x, o[0])] = ("imm", o[1].imm & (2**64 - 1))
            continue
        if m == "mov" and len(o) == 2 and o[1].type == capstone.arm64.ARM64_OP_REG and reg(x, o[0]) != base:
            src = val.get(reg(x, o[1]))
            if src:
                val[reg(x, o[0])] = src
            else:
                val.pop(reg(x, o[0]), None)
            continue
        if m == "bl":
            if o[0].imm == KIND_HASH:
                kind = val.get("x0", ("", None))[1]
            val["x0"] = ("call", o[0].imm)
            for r in [f"x{i}" for i in range(1, 19)]:
                val.pop(r, None)
            continue
        if m == "b" and o[0].imm not in range(addr, addr + orig.sizes[addr]):
            tail = o[0].imm
            continue
        if m in ("str", "stp", "strb") and CS.reg_name(o[-1].mem.base) == base:
            regs = [reg(x, op) for op in o[:-1]]
            raw = CS.reg_name(o[0].reg)
            size = 8 if raw[0] in "xd" else 4
            for k, r in enumerate(regs):
                stores[delta + o[-1].mem.disp + k * size] = val.get(r, ("?", r))
            if x.writeback:
                delta += o[-1].mem.disp
            continue
        for r in [CS.reg_name(r) for r in x.regs_access()[1]]:
            r = "x" + r[1:] if r[0] == "w" else r
            val.pop(r, None)
            page.pop(r, None)
    return kind, stores, tail


def getter_facts(orig: asmdiff.Original, addr: int) -> tuple[str, int] | None:
    """(type name, constructor address) from a getter with the reference shape."""
    name = ctor = None
    page: dict[str, int] = {}
    strings: dict[str, str] = {}
    seen_name = False
    for x in disasm(orig, addr):
        m, o = x.mnemonic, x.operands
        if m == "adrp":
            page[reg(x, o[0])] = o[1].imm
        elif m == "add" and len(o) == 3 and reg(x, o[1]) in page and o[2].type == capstone.arm64.ARM64_OP_IMM:
            s = orig.img.cstring(page[reg(x, o[1])] + o[2].imm - BASE)
            if s is not None:
                strings[reg(x, o[0])] = s
        elif m == "bl":
            if o[0].imm == CSTRID_CTOR and not seen_name:
                name, seen_name = strings.get("x1"), True
            elif seen_name and ctor is None:
                ctor = o[0].imm
    return (name, ctor) if name and ctor else None


def local_pointee(orig: asmdiff.Original, init: int) -> int | None:
    """The pointee getter of a constructor that calls it but stores a constant address.

    When the pointee's getter is defined in the same TU, Clang replaces the call's result by
    the address of the getter's static descriptor; the call stays for its side effect."""
    kind, st, _ = emulate(orig, init)
    p = st.get(0xE8)
    if kind != POINTER_KIND or not p or p[0] != "data":
        return None
    calls = [x.operands[0].imm for x in disasm(orig, init) if x.mnemonic == "bl"]
    calls = [c for c in calls if c not in (KIND_HASH, ALLOCATOR_GETTER)]
    return calls[-1] if calls else None


def traits(orig: asmdiff.Original, init: int, decls: set[str], local: int | None = None,
           base: str = "x19") -> list[str] | None:
    """Traits lines; with `local`, the pointee is that getter, defined in the same TU. `base` is
    the object's register (another one when the constructor is inlined into its getter)."""
    kind, st, _ = emulate(orig, init, base)
    if kind != POINTER_KIND:
        return None
    size = st.get(0x18)
    if not size or size[0] != "imm":
        return None
    flag = st.get(0xE0)
    if not flag or flag[0] != "imm" or flag[1] not in (0, 1):
        return None
    lines = [f"    static constexpr u64 size = {size[1]:#x};",
             f"    static constexpr bool owned = {'true' if flag[1] else 'false'};"]
    for off, member in SLOTS.items():
        v = st.get(off)
        if v == ("imm", 0):
            lines.append(f"    static constexpr SlotFn {member} = nullptr;")
        elif v and v[0] == "fn":
            decls.add(f"void fn_{v[1]:x}();")
            lines.append(f"    static constexpr SlotFn {member} = &fn_{v[1]:x};")
        else:
            return None
    p = st.get(0xE8)
    if local is not None:
        lines.append(f"    static const CType* pointee() {{ return fn_{local:x}(); }}")
    elif p and p[0] == "call":
        decls.add(f"const base::reflection::CType* fn_{p[1]:x}();")
        lines.append(f"    static const CType* pointee() {{ return fn_{p[1]:x}(); }}")
    elif p and p[0] == "data":
        decls.add(f"extern base::reflection::CType g_unk_{p[1]:x};")
        lines.append(f"    static const CType* pointee() {{ return &g_unk_{p[1]:x}; }}")
    else:
        return None
    return lines


def emit(getter: int, name: str, init: int, body: list[str]) -> list[str]:
    return [f"struct UnkRefl_fn_{init:x};",
            f"struct UnkRefl_fn_{getter:x};",
            "template <>",
            f"struct base::reflection::PointerTypeDescription<UnkRefl_fn_{init:x}> {{",
            *body,
            "};",
            "template <>",
            f"struct base::reflection::PointerTypeGetter<UnkRefl_fn_{getter:x}> {{",
            f"    static constexpr const char* name = {refl_attrs.c_string(name)};",
            f"    using Init = UnkRefl_fn_{init:x};",
            "};",
            f"template base::reflection::CPointerType::CPointerType(const base::global::CStrId&, "
            f"UnkRefl_fn_{init:x}*, void*);",
            f"template const base::reflection::CType* "
            f"base::reflection::refl_GetPointerType<UnkRefl_fn_{getter:x}>();"]


def enum_traits(orig: asmdiff.Original, init: int, decls: set[str]) -> list[str] | None:
    kind, st, tail = emulate(orig, init)
    if kind != ENUM_KIND or tail is None or st.get(0xE8) != ("arg", 2):
        return None
    size, under = st.get(0x18), st.get(0xE0)
    if not size or size[0] != "imm" or not under or under[0] != "call":
        return None
    lines = [f"    static constexpr u64 size = {size[1]:#x};"]
    for off in (0x28, 0x30, 0x38, 0x40, 0x48, 0x50, 0x58, 0x60, 0x68):
        v = st.get(off)
        if v == ("imm", 0):
            lines.append(f"    static constexpr SlotFn {SLOTS[off]} = nullptr;")
        elif v and v[0] == "fn":
            decls.add(f"void fn_{v[1]:x}();")
            lines.append(f"    static constexpr SlotFn {SLOTS[off]} = &fn_{v[1]:x};")
        else:
            return None
    decls.add(f"const base::reflection::CType* fn_{under[1]:x}();")
    decls.add(f"void fn_{tail:x}(void* values, u32 count);")
    lines += [f"    static const CType* underlying() {{ return fn_{under[1]:x}(); }}",
              f"    static void reserve(void* values, u32 count) {{ fn_{tail:x}(values, count); }}"]
    return lines


def emit_enum(init: int, body: list[str]) -> list[str]:
    return [f"struct UnkRefl_fn_{init:x};",
            "template <>",
            f"struct base::reflection::EnumTypeDescription<UnkRefl_fn_{init:x}> {{",
            *body,
            "};",
            f"template base::reflection::CEnumType::CEnumType(const base::global::CStrId&, const void*, "
            f"UnkRefl_fn_{init:x}*);"]


# An enum's value operations (include/base/reflection/ValueOps.h): slot offset -> ValueOps member.
VALUE_OPS = {0x28: "Construct", 0x30: "CopyConstruct", 0x38: "MoveConstruct", 0x40: "Destroy",
             0x48: "CopyAssign", 0x50: "MoveAssign", 0x58: "Equals", 0x60: "Hash", 0x68: "TypeOf"}
# A qualified name a declaration can spell: identifiers joined by `::`.
QUALIFIED_RE = re.compile(r"[A-Za-z_]\w*(?:::[A-Za-z_]\w*)*")


# Type names as the game spells them ("base::global::CRntVector<CFoo>const*"): parsed so that a source can
# declare what they name and so that data/functions/ can spell them as llvm-cxxfilt does.
TYPE_TOKEN_RE = re.compile(r"\s*([A-Za-z_]\w*(?:::[A-Za-z_]\w*)*|[<>,*&])")
BUILTIN_TYPES = {"unsigned": "unsigned int", "char": "char", "int": "int", "void": "void", "bool": "bool",
                 "float": "float", "double": "double", "short": "short", "long": "long",
                 "unsigned int": "unsigned int", "unsigned char": "unsigned char", "unsigned short": "unsigned short",
                 "unsigned long": "unsigned long", "long long": "long long", "signed char": "signed char"}


def parse_type(text: str):
    """(name, template arguments or None, modifiers) for a type name made of qualified names, template
    arguments that are types, `const` and `*`; None for anything else (a non-type template argument, a
    member of a template, a name in std::)."""
    toks = TYPE_TOKEN_RE.findall(text)
    if "".join(toks) != re.sub(r"\s+", "", text):
        return None

    def one(i: int):
        const = toks[i] == "const"
        i += const
        if (i >= len(toks) or not re.fullmatch(r"[A-Za-z_][\w:]*", toks[i])
                or toks[i] in ("const", "true", "false")):
            raise ValueError
        name, args = toks[i], None
        i += 1
        # Two-word builtins ("unsigned int", "long long", ...), as canonical spellings have them.
        while name in ("unsigned", "signed", "long", "short") and i < len(toks) and toks[i] in ("int", "char", "short", "long"):
            name, i = f"{name} {toks[i]}", i + 1
        if i < len(toks) and toks[i] == "<":
            args, i = [], i + 1
            while True:
                arg, i = one(i)
                args.append(arg)
                if toks[i] == ",":
                    i += 1
                elif toks[i] == ">":
                    i += 1
                    break
                else:
                    raise ValueError
        mods = ["const"] if const else []
        while i < len(toks) and toks[i] in ("const", "*"):
            mods.append(toks[i])
            i += 1
        return (name, args, mods), i

    try:
        node, end = one(0)
    except (ValueError, IndexError):
        return None
    classes, templates = type_names(node)
    if end != len(toks) or any(n.startswith("std::") for n in classes | set(templates) - {UNIQUE_PTR}):
        return None
    if templates.get(UNIQUE_PTR, 1) != 1:
        return None
    return node


# The one std:: template a reflected name may use, as <memory> declares it.
UNIQUE_PTR = "std::unique_ptr"


def _top_level_args(text: str) -> list[str]:
    """`text` split at its commas outside angle brackets."""
    out, depth, start = [], 0, 0
    for i, ch in enumerate(text):
        depth += (ch == "<") - (ch == ">")
        if ch == "," and depth == 0:
            out.append(text[start:i].strip())
            start = i + 1
    return out + [text[start:].strip()]


def _respell(name: str, head: str, spell) -> str:
    """`name` with every `head<args>` replaced by spell(its argument list split at the top level)."""
    i = name.find(head)
    if i < 0:
        return name
    depth, k = 1, i + len(head)
    while depth:
        depth += (name[k] == "<") - (name[k] == ">")
        k += 1
    args = [_respell(a, head, spell) for a in _top_level_args(name[i + len(head):k - 1])]
    return name[:i] + spell(args) + _respell(name[k:], head, spell)


def demangled_spelling(name: str) -> str:
    """A name written with `std::unique_ptr<T>` as llvm-cxxfilt prints its libc++ instantiation
    (`std::__1::unique_ptr<T, std::__1::default_delete<T>>`), the spelling data/functions/ names use."""
    return _respell(name, UNIQUE_PTR + "<",
                    lambda a: f"std::__1::unique_ptr<{a[0]}, std::__1::default_delete<{a[0]}>>")


def source_spelling(name: str) -> str:
    """demangled_spelling's inverse: a data/functions/ name as the generated sources write it."""
    return _respell(name, "std::__1::unique_ptr<", lambda a: f"{UNIQUE_PTR}<{a[0]}>")


def type_names(node) -> tuple[set[str], dict[str, int]]:
    """The class names and the templates (with their argument counts) a parsed type refers to."""
    classes: set[str] = set()
    templates: dict[str, int] = {}

    def walk(n):
        name, args, _ = n
        if name in BUILTIN_TYPES:
            return
        if args is None:
            classes.add(name)
        else:
            templates[name] = len(args)
            for a in args:
                walk(a)
    walk(node)
    return classes, templates


def render_type(node) -> str:
    """A parsed type as llvm-cxxfilt prints it: `const` after what it qualifies, `unsigned int`."""
    name, args, mods = node
    out = BUILTIN_TYPES.get(name, name)
    if args is not None:
        out += "<" + ", ".join(render_type(a) for a in args) + ">"
    return out + "".join(" const" if m == "const" else m for m in mods)


def canonical_type(text: str) -> str:
    """`text` as llvm-cxxfilt prints it, or `text` itself when it does not parse."""
    node = parse_type(text)
    return render_type(node) if node else text


def declare_in(scope: str, decl: str) -> str:
    return f"namespace {scope} {{ {decl} }}" if scope else decl


def type_declarations(node, enums: frozenset[str] = frozenset()) -> list[str]:
    """Declarations of the classes and templates a parsed type names, `enums` declared as the enums they
    are (enum_declaration); an enclosing class is declared as a namespace, which mangles the same."""
    classes, templates = type_names(node)
    out = []
    for c in sorted(classes):
        scope, _, leaf = c.rpartition("::")
        out.append(enum_declaration(c) if c in enums else declare_in(scope, f"class {leaf};"))
    for t, n in sorted(templates.items()):
        if t == UNIQUE_PTR:
            out.append("#include <memory>")
            continue
        scope, _, leaf = t.rpartition("::")
        out.append(declare_in(scope, f"template <{', '.join(['class'] * n)}> class {leaf};"))
    return out


def pointer_slots(orig: asmdiff.Original, init: int) -> dict[int, int] | None:
    """{slot offset: function} of a pointer constructor's CType slots, when every one holds a function."""
    _, st, _ = emulate(orig, init)
    out = {}
    for off in VALUE_OPS:
        v = st.get(off)
        if not v or v[0] != "fn":
            return None
        out[off] = v[1]
    return out


# An element iterator's descriptor (base/reflection/CollectionTypeMapper.h), named for its collection.
ITERATOR_RE = re.compile(r"base::reflection::CollectionTypeMapper<(.+)>::(TElementIterator|TElementConstIterator)")
# A vector's key-element iterator (base::UnkCollectionIter), which holds a copy of an element.
KEY_ITERATOR_RE = re.compile(r"base::reflection::CollectionTypeMapper<(.+)>::(TKeyElementIterator|TKeyElementConstIterator)")


def pointer_value_type(name: str, enums: frozenset[str] = frozenset()):
    """(the name as llvm-cxxfilt prints it, the parsed type whose names it declares) of a pointer type
    whose value operations can come from ValueOps.h: a plain pointer (`T*`, `T const*`), an element
    iterator of a collection whose name parses, or a key-element iterator of a vector whose element the
    generated file has whole (whole_element, `enums` the enums it declares); None for anything else."""
    # spaces go, except one between two words (`CShape const*`)
    name = re.sub(r"(?<=\w)\s+(?=\w)", " ", re.sub(r"\s+(?!\w)|(?<!\w)\s+", "", name))
    k = KEY_ITERATOR_RE.fullmatch(name)
    if k:
        node = parse_type(k.group(1))
        v = VECTOR_RE.fullmatch(render_type(node)) if node and not node[2] else None
        if v and whole_element(v.group(1), enums, CLASS_ELEMENT_HEADERS):
            return f"base::reflection::CollectionTypeMapper<{render_type(node)}>::{k.group(2)}", node
        return None
    m = ITERATOR_RE.fullmatch(name)
    if m:
        node = parse_type(m.group(1))
        if node and not node[2]:
            return f"base::reflection::CollectionTypeMapper<{render_type(node)}>::{m.group(2)}", node
        return None
    node = parse_type(name)
    if node and node[2] and node[2][-1] == "*":
        return render_type(node), node
    return None


def _scopes_of(full: str) -> set[str]:
    parts = full.split("::")
    return {"::".join(parts[:k]) for k in range(1, len(parts))}


def declaration_clashes(nodes: list, enums: frozenset[str] = frozenset()) -> set[str]:
    """The names whose declarations would collide if `nodes` (parsed types) and `enums` shared a
    translation unit: a class some name also uses as a scope, and a template named with two argument
    counts or also as a class."""
    names = [type_names(n) for n in nodes]
    classes = set().union(*(c for c, _ in names)) | set(enums)
    types = classes | set().union(*(set(t) for _, t in names))
    clash = types & set().union(*(_scopes_of(f) for f in types))
    counts: dict[str, set[int]] = {}
    for _, templates in names:
        for t, n in templates.items():
            counts.setdefault(t, set()).add(n)
    return clash | {t for t, ns in counts.items() if len(ns) > 1 or t in classes}


def named_pointers(orig: asmdiff.Original, pairs: list, enums: frozenset[str] = frozenset()) -> dict[int, str]:
    """{getter: name} of the pointer types (pointer_value_type) whose value operations can come from
    ValueOps.h: a name that parses, every CType slot a function, and no name whose declaration would
    collide with another's (declaration_clashes). The plain pointers are taken first, all together;
    each element iterator then joins only if it adds no collision."""
    by_hand = defined_by_hand()
    cands = {}
    for g, name, init, _ in pairs:
        vt = pointer_value_type(name, enums)
        slots = pointer_slots(orig, init)
        # a slot a hand-written source defines keeps its address, and with it the whole type
        if vt and slots and not set(slots.values()) & by_hand:
            cands[g] = vt
    refs = {g: (lambda c, t: c | set(t))(*type_names(n)) for g, (_, n) in cands.items()}
    plain = {g for g, (canon, _) in cands.items() if not (ITERATOR_RE.fullmatch(canon) or KEY_ITERATOR_RE.fullmatch(canon))}
    clash = declaration_clashes([cands[g][1] for g in plain], enums)
    out: dict[int, str] = {}
    for g in plain:
        canon = cands[g][0]
        if not any(f in clash or _scopes_of(f) & clash for f in refs[g]) and canon not in out.values():
            out[g] = canon
    taken = [cands[g][1] for g in out]
    base = declaration_clashes(taken, enums)
    for g, (canon, node) in cands.items():
        if g in plain or canon in out.values():
            continue
        if declaration_clashes(taken + [node], enums) <= base:
            out[g] = canon
            taken.append(node)
    return out


# The lines a description base derives from the type itself (ValueOps.h, CollectionTypeMapper.h): its size,
# sizeof(T), and a collection's kind. A description with such a base leaves them out.
DERIVED_LINES = ("    static constexpr u64 size = ", "    static constexpr u32 kind = ")


def underived(body: list[str]) -> list[str]:
    return [line for line in body if not line.startswith(DERIVED_LINES)]


def emit_pointer_ops(getter: int, name: str, init: int, body: list[str], canon: str,
                     enums: frozenset[str] = frozenset(), keyed: bool = False) -> list[str]:
    """A pointer type's description with its CType slots from ValueOps<T> (ValueOps.h), T spelled
    `canon`; the pointer-specific slots (get, set, increment) and the getter (whose string is `name`)
    stay as they are. `keyed`: the description, the getter (PointerType<T>::Get) and the constructor are
    keyed by T itself (keyed_pointers), not by address tags."""
    slot_members = {f" {m} = " for m in SLOTS.values() if m not in ("get", "set", "increment")}
    rest = [line for line in underived(body) if not any(m in line for m in slot_members)]
    if keyed:
        return type_declarations(pointer_value_type(canon, enums)[1], enums) + [
            "template <>",
            f"const CType& base::reflection::ValueOps<{canon}>::TypeOf(const void*) "
            f"{{ return *base::reflection::PointerType<{canon}>::Get(); }}",
            f"template struct base::reflection::ValueOps<{canon}>;",
            "template <>",
            f"struct base::reflection::PointerTypeDescription<{canon}> : base::reflection::ValueOpsDescription<{canon}> {{",
            f"    static constexpr const char* name = {refl_attrs.c_string(name)};",
            *rest,
            "};",
            f"template base::reflection::CPointerType::CPointerType(const base::global::CStrId&, {canon}*, void*);",
            f"template const base::reflection::CType* base::reflection::PointerType<{canon}>::Get();"]
    out = emit(getter, name, init, rest)
    name = canon
    head = out.index("template <>")
    desc = f"struct base::reflection::PointerTypeDescription<UnkRefl_fn_{init:x}> {{"
    out[out.index(desc)] = (f"struct base::reflection::PointerTypeDescription<UnkRefl_fn_{init:x}> "
                            f": base::reflection::ValueOpsDescription<{name}> {{")
    ops = ["template <>",
           f"const CType& base::reflection::ValueOps<{name}>::TypeOf(const void*) "
           f"{{ return *base::reflection::refl_GetPointerType<UnkRefl_fn_{getter:x}>(); }}",
           f"template struct base::reflection::ValueOps<{name}>;"]
    return type_declarations(pointer_value_type(canon, enums)[1], enums) + out[:head] + ops + out[head:]


def keyed_pointers(named_ptrs: dict[int, str], pairs: list, inline_ptrs: list) -> dict[int, str]:
    """{getter: T} of the named pointer types (named_pointers) keyed by T itself: those whose name is one
    getter's in the original (POINTER_NAMES, set by scan), so that refl_GetType<T> names one function."""
    inline = {name for _, name, _ in inline_ptrs}
    names = {g: name for g, name, _, _ in pairs}
    return {g: canon for g, canon in named_ptrs.items()
            if POINTER_NAMES.get(names[g]) == 1 and names[g] not in inline}


def keyed_local_pointers(orig: asmdiff.Original, local: list, pairs: list, inline_ptrs: list) -> dict[int, str]:
    """{getter: T} of the pointer types with a local pointee (scan's local pairs, which
    tools/gen_reflection.py writes in the pointee's file) that can be keyed by T itself there: a name that
    parses (pointer_value_type), every CType slot a function no hand-written source defines, the name one
    getter's in the original (POINTER_NAMES) and T no other pointer type's. Whether T's classes are declared
    in that file is the file's to say (gen_reflection.local_pointers_by_type)."""
    by_hand = defined_by_hand()
    inline = {name for _, name, _ in inline_ptrs}
    taken = {vt[0] for _, name, _, _ in pairs if (vt := pointer_value_type(name))}
    out: dict[int, str] = {}
    for g, name, init, _, _ in local:
        vt = pointer_value_type(name)
        slots = pointer_slots(orig, init)
        if (vt and slots and not set(slots.values()) & by_hand and POINTER_NAMES.get(name) == 1
                and name not in inline and vt[0] not in taken and vt[0] not in out.values()):
            out[g] = vt[0]
    return out


def local_pointer_names(orig: asmdiff.Original, getter: int, init: int, canon: str) -> dict[int, str]:
    """data/functions/ names of a type-keyed local pointer type: its getter (refl_GetType<T>), its descriptor
    constructor (refl_InitType<T>) and its value operations (ValueOps<T>), as llvm-cxxfilt spells them."""
    names = {**type_keyed_names(getter, init, canon), **pointer_ops_names(orig, init, canon)}
    return {a: demangled_spelling(n) for a, n in names.items()}


# A related type's getter (key, element, iterator, const_iterator, pointee) called by address, and the
# explicit instantiation (definition or declaration) of a type-keyed getter, a pointer type's or a plain type's.
RELATED_RE = re.compile(r"^(    static const CType\* \w+\(\) \{ return )fn_([0-9a-f]{10})\(\); \}$")
GET_DEF_RE = re.compile(r"^template const base::reflection::CType[*&] base::reflection::(Pointer|Primitive)Type<(.+)>::Get\(\);$")
GET_EXTERN_RE = re.compile(r"^extern template const base::reflection::CType[*&] "
                           r"base::reflection::(Pointer|Primitive)Type<(.+)>::Get\(\);$")


def related_by_type(block: list[str], getters: dict[int, str], enums: frozenset[str] = frozenset(),
                    plain: dict[int, str] | None = None) -> list[str]:
    """`block` with each related type whose getter is a type-keyed pointer type's (`getters`: {getter: T},
    keyed_pointers) called by its type, PointerType<T>::Get(), and each whose getter is a type-keyed plain
    type's (`plain`, keyed_primitives) by &PrimitiveType<T>::Get(): T's declarations and an explicit
    instantiation declaration go first, so that the call stays a call (settle_externs drops those a file
    defines)."""
    out, first = [], []
    for line in block:
        m = RELATED_RE.match(line)
        if m and int(m.group(2), 16) in getters:
            name = getters[int(m.group(2), 16)]
            line = f"{m.group(1)}base::reflection::PointerType<{name}>::Get(); }}"
            first += type_declarations(pointer_value_type(name, enums)[1], enums)
            first.append(f"extern template const base::reflection::CType* base::reflection::PointerType<{name}>::Get();")
        elif m and plain and int(m.group(2), 16) in plain:
            name = plain[int(m.group(2), 16)]
            line = f"{m.group(1)}&base::reflection::PrimitiveType<{name}>::Get(); }}"
            if name not in PRIMITIVE_VALUE_TYPES.values():
                first.append(class_declaration(name))
            first.append(f"extern template const base::reflection::CType& base::reflection::PrimitiveType<{name}>::Get();")
        out.append(line)
    return list(dict.fromkeys(first)) + out


def settle_externs(lines: list[str]) -> list[str]:
    """lines without the explicit instantiation declarations of the getters they define, and with each other
    one only where it first appears."""
    defined = {m.groups() for line in lines if (m := GET_DEF_RE.match(line))}
    seen: set[tuple[str, str]] = set()
    out = []
    for line in lines:
        m = GET_EXTERN_RE.match(line)
        if m:
            if m.groups() in defined or m.groups() in seen:
                continue
            seen.add(m.groups())
        out.append(line)
    return out


def keyed_collections(named_colls: dict) -> set[int]:
    """The named collections (constructor addresses) keyed by their collection type: one per type."""
    counts: dict[str, int] = {}
    for v in named_colls.values():
        counts[v[0]] = counts.get(v[0], 0) + 1
    return {i for i, v in named_colls.items() if counts[v[0]] == 1}


def keyed_primitives(named_prims: dict[int, str]) -> dict[int, str]:
    """{getter: T} of the plain types (`named_prims`: those with value operations from ValueOps.h,
    primitive_value_type, and the classes, primitive_class) keyed by T itself: one getter per type, so that
    refl_GetType<T> names one function."""
    counts: dict[str, int] = {}
    for v in named_prims.values():
        counts[v] = counts.get(v, 0) + 1
    return {g: v for g, v in named_prims.items() if counts[v] == 1}


def type_keyed_names(getter: int | None, init: int | None, name: str) -> dict[int, str]:
    """data/functions/ names of a type-keyed description's getter (refl_GetType<T>, defined as
    PointerType<T>::Get or PrimitiveType<T>::Get) and descriptor constructor (refl_InitType<T>; a plain type
    has none); asmdiff.name_aliases maps them."""
    out = {init: f"base::reflection::refl_InitType<{name}>"} if init is not None else {}
    if getter is not None:
        out[getter] = f"base::reflection::refl_GetType<{name}>"
    return out


def pointer_ops_names(orig: asmdiff.Original, init: int, name: str) -> dict[int, str]:
    """data/functions/ names of a pointer type's value operations (pointer_value_type)."""
    return {a: f"base::reflection::ValueOps<{name}>::{VALUE_OPS[off]}"
            for off, a in (pointer_slots(orig, init) or {}).items()}


def enum_slots(orig: asmdiff.Original, init: int) -> dict[int, int] | None:
    """{slot offset: function} of an enum constructor, when it stores a function in every CType slot."""
    _, st, _ = emulate(orig, init)
    out = {}
    for off in VALUE_OPS:
        v = st.get(off)
        if not v or v[0] != "fn":
            return None
        out[off] = v[1]
    return out


def returned_object(orig: asmdiff.Original, addr: int) -> int | None:
    """The global a function returns from its GOT slot (`adrp; ldr x0, [slot]; ret`), or None."""
    ins = disasm(orig, addr)
    if [x.mnemonic for x in ins] != ["adrp", "ldr", "ret"]:
        return None
    page, mem = ins[0].operands[1].imm, ins[1].operands[1].mem
    target = orig.img.pointer(page + mem.disp - BASE)
    return BASE + target if target is not None else None


def enum_names(orig: asmdiff.Original, version: str, enums: list) -> dict[int, tuple[str, int]]:
    """{constructor: (enum name, its descriptor)} for the enums whose static initialiser names them
    (tools/gen_fields.py's built_objects) under a name a declaration can spell."""
    import gen_fields
    objects = {}
    for init, _ in enums:
        slots = enum_slots(orig, init)
        obj = returned_object(orig, slots[0x68]) if slots else None
        if obj is not None:
            objects[init] = obj
    names = gen_fields.built_objects(version, set(objects.values()))
    return {init: (names[obj], obj) for init, obj in objects.items()
            if obj in names and QUALIFIED_RE.fullmatch(names[obj])}


def enum_declaration(name: str, underlying: str | None = None) -> str:
    """`namespace A::B { enum class E : s32; }`: an enclosing class is declared as a namespace, which mangles the
    same. The underlying type is `underlying`, else the one E's descriptor gives (enum_underlying)."""
    scope, _, leaf = name.rpartition("::")
    decl = f"enum class {leaf} : {underlying or enum_underlying(name)};"
    return f"namespace {scope} {{ {decl} }}" if scope else decl


# {enum: the spelling of its underlying type}, as its descriptor gives it: set by main() from the descriptors it
# scans, else read from src/reflection_types/ (tools/gen_classes.py, reflected_enums) on first use.
ENUM_UNDERLYING: dict[str, str] = {}
# The getters an enum descriptor's `underlying()` returns, by the name data/functions/ gives them.
UNDERLYING_SPELLINGS = {"base::reflection::refl_GetType<int>": "s32", "base::reflection::refl_GetType<unsigned int>": "u32"}
UNDERLYING_RE = re.compile(r"^    static const CType\* underlying\(\) \{ return fn_([0-9a-f]{10})\(\); \}$")


def enum_underlying(name: str) -> str:
    """The spelling of enum `name`'s underlying type: the one a hand-written source gives an enum at namespace scope
    where generated code meets it (tools/gen_classes.py, hand_enum_bases: two would not compile together), else its
    descriptor's (ENUM_UNDERLYING); u32 for an enum no descriptor describes."""
    import gen_classes
    if not ENUM_UNDERLYING:
        ENUM_UNDERLYING.update(gen_classes.reflected_enums())
    return gen_classes.hand_enum_bases().get(name) or ENUM_UNDERLYING.get(name, "u32")


def underlying_getters() -> dict[int, str]:
    """{getter: the spelling of the type it describes} of the getters an enum's underlying type can be, by the
    names data/functions/ gives them (UNDERLYING_SPELLINGS)."""
    out = {}
    for f in sorted((ROOT / "data" / "functions").glob("main_*.csv")):
        with f.open(newline="", encoding="utf-8") as fh:
            out.update((int(r["address"], 16), UNDERLYING_SPELLINGS[r["name"]])
                       for r in csv.DictReader(fh) if r["name"] in UNDERLYING_SPELLINGS)
    return out


def descriptor_underlying(body: list[str], getters: dict[int, str]) -> str | None:
    """The spelling of the underlying type an enum's traits lines (enum_traits) give, by `getters`
    (underlying_getters); None when the getter is not one of them."""
    for line in body:
        m = UNDERLYING_RE.match(line)
        if m:
            return getters.get(int(m.group(1), 16))
    return None


# --- Enum values ---------------------------------------------------------------------------------------------
# An enum's names and values are what its value registration gives the type: the function a static initialiser
# passes the enum's constructor beside the type object (game/UnkTUInit.h, InitEnum: ctor(type, name, values,
# nullptr)), which the constructor keeps (+0xE8, enum_traits) and the type calls to fill itself.
ENUM_VALUES_CSV = ROOT / "data" / "reflection_enum_values.csv"
ENUM_VALUES_COLUMNS = ("enum", "value", "name")


def enum_registrations(orig: asmdiff.Original, ctors: dict[int, int]) -> dict[int, set[int]]:
    """{type object: the functions passed as its value registration} for each call of an enum's constructor
    (`ctors`: {constructor: its type object}) with its object in x0 and a function's address in x2, as a static
    initialiser makes it. Registers are followed through adrp, add, a GOT load and mov, as gen_fields.names_built
    follows them; a call keeps only the callee-saved ones."""
    import struct
    out: dict[int, set[int]] = {}
    for addr, size in sorted(orig.sizes.items()):
        code = orig.data_at(addr, size)
        if not code or size < 8:
            continue
        reg: dict[int, int] = {}
        for i, w in enumerate(struct.unpack_from(f"<{size // 4}I", code)):
            rd, rn = w & 31, (w >> 5) & 31
            if w & 0x9F000000 == 0x90000000:                      # adrp
                reg[rd] = asmdiff.adrp_target(w, addr + 4 * i)
            elif w & 0xFFC00000 == 0x91000000:                    # add x, x, #imm
                if rn in reg:
                    reg[rd] = reg[rn] + ((w >> 10) & 0xFFF)
                else:
                    reg.pop(rd, None)
            elif w & 0xFFC00000 == 0xF9400000:                    # ldr x, [x, #imm]
                value = orig.got_slot(reg[rn] + ((w >> 10) & 0xFFF) * 8)[0] if rn in reg else None
                reg.pop(rd, None)
                if value is not None:
                    reg[rd] = value
            elif w & 0xFFE0FFE0 == 0xAA0003E0:                    # mov x, x
                rm = (w >> 16) & 31
                reg.pop(rd, None)
                if rm in reg:
                    reg[rd] = reg[rm]
            elif w & 0xFC000000 == 0x94000000:                    # bl
                target = asmdiff.branch_target(w, addr + 4 * i)
                obj = ctors.get(target)
                if obj is not None and reg.get(0) == obj and reg.get(2) in orig.sizes:
                    out.setdefault(obj, set()).add(reg[2])
                reg = {r: v for r, v in reg.items() if r >= 19}
    return out


def enum_values(orig: asmdiff.Original, named: dict[int, tuple[str, int]]) -> dict[str, list[tuple[str, int]]]:
    """{enum: [(name, value)] in registration order} of the enums named by their static initialisers (`named`:
    {constructor: (enum, type object)}, enum_names) whose one value registration has the shape
    tools/gen_clones.py reads (registered_values). An enum passed no registration, or two, is left out."""
    import gen_clones
    regs = enum_registrations(orig, {init: obj for init, (_, obj) in named.items()})
    out = {}
    for init, (name, obj) in sorted(named.items(), key=lambda kv: kv[1][0]):
        fns = regs.get(obj, set())
        if len(fns) != 1:
            continue
        found = gen_clones.registered_values(orig, gen_clones.instructions(orig, next(iter(fns))))
        if found:
            out[name] = found[1]
    return out


def write_enum_values(values: dict[str, list[tuple[str, int]]]) -> None:
    """data/reflection_enum_values.csv: one row per registered value, by enum and then in registration order;
    `value` as the 32 bits registered, in hex."""
    with ENUM_VALUES_CSV.open("w", newline="", encoding="utf-8") as f:
        w = csv.writer(f, lineterminator="\n")
        w.writerow(ENUM_VALUES_COLUMNS)
        for enum in sorted(values):
            w.writerows((enum, f"{v:#x}", n) for n, v in values[enum])


def emit_enum_ops(init: int, name: str, obj: int, body: list[str]) -> list[str]:
    """An enum's description and value operations, named by the enum (ValueOps.h). `body` is
    enum_traits' lines; the slot lines and the size give way to ValueOpsDescription."""
    rest = [line for line in underived(body) if " SlotFn " not in line]
    return ["template <>",
            f"const CType& base::reflection::ValueOps<{name}>::TypeOf(const void*) {{ return g_unk_{obj:x}; }}",
            f"template struct base::reflection::ValueOps<{name}>;",
            "template <>",
            f"struct base::reflection::EnumTypeDescription<{name}> "
            f": base::reflection::ValueOpsDescription<{name}> {{",
            *rest,
            "};",
            f"template base::reflection::CEnumType::CEnumType(const base::global::CStrId&, const void*, {name}*);"]


def enum_ops_names(orig: asmdiff.Original, init: int, name: str) -> dict[int, str]:
    """data/functions/ names of an enum's constructor and value operations, as its symbols demangle
    (asmdiff.name_aliases maps refl_InitType<E> to the constructor)."""
    out = {a: f"base::reflection::ValueOps<{name}>::{VALUE_OPS[off]}"
           for off, a in (enum_slots(orig, init) or {}).items()}
    out[init] = f"base::reflection::refl_InitType<{name}>"
    return out


ENUM_OPS_RE = re.compile(r"^template struct base::reflection::ValueOps<(.+)>;$", re.M)
# A descriptor constructor instantiated for the type itself (a type-keyed description), not for a tag.
KEYED_INIT_RE = re.compile(r"^template base::reflection::C(?:Pointer|Collection)Type::C(?:Pointer|Collection)Type\("
                           r"const base::global::CStrId&, (?!Unk)(.+)\*, void\*\);$", re.M)


# A plain type's getter keyed by the type (keyed_primitives).
KEYED_PLAIN_RE = re.compile(r"^template const base::reflection::CType& base::reflection::PrimitiveType<(.+)>::Get\(\);$",
                            re.M)


def reflection_names(orig: asmdiff.Original, version: str, keyed: dict[int, str] | None = None) -> dict[int, str]:
    """data/functions/ names of the enums, flag sets, pointer and plain types written in their named form in
    src/reflection_types/, and of the pointer types of a local class written keyed by type in src/reflection/
    (tools/gen_functions_csv.py). `keyed` receives those of the type-keyed descriptions' getters and
    constructors (type_keyed_names), which replace the names reflection data gives them."""
    texts_all = [f.read_text(encoding="utf-8") for f in OUT.glob("*_types_*.cpp")]
    written = {m.group(1) for text in texts_all for m in ENUM_OPS_RE.finditer(text)}
    keyed_written = {m.group(1) for text in texts_all for m in KEYED_INIT_RE.finditer(text)}
    keyed_plain_written = {m.group(1) for text in texts_all for m in KEYED_PLAIN_RE.finditer(text)}
    keyed_found: dict[int, str] = {}
    pairs, local, enums, _ = scan(orig)
    local_inits = {p[0]: p[2] for p in local}
    out = {}
    named = enum_names(orig, version, enums)
    for init, (name, _) in named.items():
        if name in written:
            out.update(enum_ops_names(orig, init, name))
    flags = enum_names(orig, version, scan_flagsets(orig, set()))
    for init, (name, _) in flags.items():
        if name in written:
            out.update(enum_ops_names(orig, init, name))
    inits = {g: i for g, _, i, _ in pairs}
    known = frozenset(name for name, _ in list(named.values()) + list(flags.values()))
    prims, inline_ptrs = scan_primitives(orig, set())
    by_type = keyed_pointers(named_pointers(orig, pairs, known), pairs, inline_ptrs)
    for g, canon in named_pointers(orig, pairs, known).items():
        if canon in written:
            out.update(pointer_ops_names(orig, inits[g], canon))
            if g in by_type and canon in keyed_written:
                keyed_found.update(type_keyed_names(g, inits[g], canon))
    # the pointer types of a local class that src/reflection/ writes keyed by type (tools/gen_reflection.py)
    local_written = {m.group(1) for f in sorted(LOCAL_OUT.glob("*.cpp"))
                     for m in KEYED_INIT_RE.finditer(f.read_text(encoding="utf-8"))}
    for g, canon in keyed_local_pointers(orig, local, pairs, inline_ptrs).items():
        if canon in local_written:
            out.update(pointer_ops_names(orig, local_inits[g], canon))
            keyed_found.update(type_keyed_names(g, local_inits[g], canon))
    named_prims = {g: v for g, b in prims if (v := primitive_value_type(b))}
    named_prims.update({g: c for g, b in prims if (c := primitive_class(b))})
    for g, v in keyed_primitives(named_prims).items():
        if (v in written or v not in PRIMITIVE_VALUE_TYPES.values()) and v in keyed_plain_written:
            keyed_found.update(type_keyed_names(g, None, v))
    for g, body in prims:
        value_type = primitive_value_type(body)
        if value_type and value_type in written:
            out.update(primitive_ops_names(body, value_type))
    texts = [f.read_text(encoding="utf-8") for f in OUT.glob("collection_types_*.cpp")]
    mapped = {m.group(1) for text in texts for m in MAPPER_DESC_RE.finditer(text)}
    # a mapper slot the generated description keeps by address (it did not match) keeps its fn_ name
    by_address = {int(a, 16) for text in texts for a in re.findall(r" = &fn_([0-9a-f]+);", text)}
    named_ptrs = named_pointers(orig, pairs, known)
    colls, _ = scan_collections(orig, set())
    by_hand = defined_by_hand()
    for init, body in colls:
        v = mapped_collection(body, named_ptrs, frozenset(name for name, _ in named.values()))
        if v and v[0] in mapped:
            slots = collection_slots(body)
            enums = frozenset(name for name, _ in named.values())
            members = {d for d in mapper_members(orig, body, by_hand, v[0], enums) if slots[d] not in by_address}
            out.update(collection_ops_names(orig, body, *v, members))
            if v[0] in keyed_written:
                keyed_found.update(type_keyed_names(None, init, v[0]))
    keyed_found = {a: demangled_spelling(n) for a, n in keyed_found.items()}
    out.update(keyed_found)
    if keyed is not None:
        keyed.update(keyed_found)
    return {a: demangled_spelling(n) for a, n in out.items()}


COLLECTION_KIND = "base::reflection::CCollectionType"


def local_element(orig: asmdiff.Original, init: int) -> int | None:
    """The element class getter of a collection constructor that calls it but stores a constant
    address (the getter is defined in the same TU, as for local_pointee)."""
    kind, st, _ = emulate(orig, init)
    e = st.get(0xF0)
    if kind != COLLECTION_KIND or not e or e[0] != "data" or len(e) > 2:
        return None
    calls = [x.operands[0].imm for x in disasm(orig, init) if x.mnemonic == "bl"]
    calls = [c for c in calls if c not in (KIND_HASH, ALLOCATOR_GETTER)]
    return calls[1] if len(calls) > 1 else None


def collection_traits(orig: asmdiff.Original, init: int, decls: set[str],
                      local: int | None = None) -> list[str] | None:
    """Traits of a CCollectionType constructor whose key, element and iterator types come from
    getter calls; with `local`, the element is that class getter, defined in the same TU."""
    kind, st, _ = emulate(orig, init)
    if kind != COLLECTION_KIND:
        return None
    size, flag = st.get(0x18), st.get(0xE0)
    if not size or size[0] != "imm" or not flag or flag[0] != "imm":
        return None
    lines = [f"    static constexpr u64 size = {size[1]:#x};",
             f"    static constexpr u32 kind = {flag[1]:#x};"]

    def fn(off: int) -> str | None:
        v = st.get(off)
        if v == ("imm", 0):
            return "nullptr"
        if v and v[0] == "fn":
            decls.add(f"void fn_{v[1]:x}();")
            return f"&fn_{v[1]:x}"
        return None

    for off in (0x28, 0x30, 0x38, 0x40, 0x48, 0x50, 0x58, 0x60, 0x68):
        f = fn(off)
        if f is None:
            return None
        lines.append(f"    static constexpr SlotFn {SLOTS[off]} = {f};")
    for off, member in ((0xE8, "key"), (0xF0, "element"), (0xF8, "iterator"), (0x100, "const_iterator")):
        v = st.get(off)
        if off == 0xF0 and local is not None:
            lines.append(f"    static const CType* element() {{ return fn_{local:x}(); }}")
            continue
        if v and v[0] == "data" and len(v) > 2:  # a global descriptor, through the GOT
            decls.add(f"extern base::reflection::CType g_unk_{v[1]:x};")
            lines.append(f"    static const CType* {member}() {{ return &g_unk_{v[1]:x}; }}")
            continue
        if not v or v[0] != "call":
            return None
        decls.add(f"const base::reflection::CType* fn_{v[1]:x}();")
        lines.append(f"    static const CType* {member}() {{ return fn_{v[1]:x}(); }}")
    for off, member in zip(range(0x108, 0x170, 8), COLLECTION_SLOTS):
        f = fn(off)
        if f is None:
            return None
        lines.append(f"    static constexpr SlotFn {member} = {f};")
    return lines


def emit_collection(init: int, body: list[str]) -> list[str]:
    return [f"struct UnkRefl_fn_{init:x};",
            "template <>",
            f"struct base::reflection::CollectionTypeDescription<UnkRefl_fn_{init:x}> {{",
            *body,
            "};",
            f"template base::reflection::CCollectionType::CCollectionType(const base::global::CStrId&, "
            f"UnkRefl_fn_{init:x}*, void*);"]


# A vector's collection descriptor written from CollectionTypeMapper<C> (base/reflection/CollectionTypeMapper.h):
# description member -> the mapper's function. The other slots keep their addresses until written.
MAPPER_SLOTS = {"construct": "Construct", "copy_construct": "CopyConstruct", "move_construct": "MoveConstruct",
                "destroy": "Destroy", "copy_assign": "CopyAssign", "move_assign": "MoveAssign", "hash": "Hash",
                "count": "Count", "clear": "Clear", "add_copy": "AddCopy", "add_move": "AddMove", "at": "At",
                "find": "Find", "begin": "Begin", "end": "End", "equals": "Equals", "erase": "Erase",
                "set_copy": "SetCopy", "set_move": "SetMove", "const_begin": "ConstBegin", "const_end": "ConstEnd",
                "type_of": "TypeOf"}
# The CRntVector member each calls out of line, and its declaration (E: the element type).
# Class elements whose header gives CollectionTypeMapper what it needs: the include a generated file adds.
CLASS_ELEMENT_HEADERS = {"base::core::AssetName": "base/core/AssetName.h"}

MAPPER_HELPERS = {"add_copy": ("InsertCopy", "void {C}::InsertCopy({E} const&, u32)"),
                  "add_move": ("InsertMove", "void {C}::InsertMove({E}&&, u32)"),
                  "set_copy": ("GrowAt", "{E}& {C}::GrowAt(u32)"),
                  "set_move": ("GrowAt", "{E}& {C}::GrowAt(u32)")}
VECTOR_RE = re.compile(r"base::global::CRntVector<(.+)>")
SMALL_DICT_RE = re.compile(r"base::global::CRntSmallDictionary<(.+)>")
DICT_RE = re.compile(r"base::global::CRntDictionary<(.+)>")
MAPPER_DESC_RE = re.compile(r": base::reflection::(?:Collection|Vector(?:Header|Access)|SmallDictionary(?:Keyed|Header)?"
                            r"|Dictionary(?:Find)?)MapperDescription<(.+)> \{$", re.M)
# The slots that touch only a vector's header, for an element that is only declared
# (VectorHeaderMapperDescription).
VECTOR_HEADER_SLOTS = ("construct", "move_construct", "hash", "count", "begin")
# And those that also index its elements, for an element whose size is known though what it holds is only
# declared, a std::unique_ptr or a vector (VectorAccessMapperDescription).
VECTOR_ACCESS_SLOTS = VECTOR_HEADER_SLOTS + ("at", "find", "end")
SIZED_ELEMENT_TEMPLATES = (UNIQUE_PTR, "base::global::CRntVector")
# The slots CollectionTypeMapper writes for a small dictionary so far (SmallDictionaryMapperDescription), and
# those of them that touch only its header, for a value that is only declared
# (SmallDictionaryHeaderMapperDescription).
SMALL_DICT_SLOTS = ("construct", "move_construct", "hash", "count", "at", "begin", "end")
SMALL_DICT_HEADER_SLOTS = ("construct", "move_construct", "hash", "count", "begin")
# And those that compare keys, for a key of DICT_KEY_TYPES or a plain number
# (SmallDictionaryKeyedMapperDescription).
SMALL_DICT_KEYED_SLOTS = ("move_assign", "equals", "find", "set_copy", "set_move")
DICT_KEY_TYPES = ("base::global::CStrId",)
# The slots CollectionTypeMapper writes for a dictionary keyed by a string id of DICT_HASH_KEYS
# (DictionaryMapperDescription), and those that look a key up or clear when the value is whole: a pointer, a plain number,
# a class of DICT_VALUE_HEADERS or one of DICT_WHOLE_VALUES (DictionaryFindMapperDescription).
DICT_SLOTS = ("construct", "equals", "hash", "count", "begin", "end")
DICT_FIND_SLOTS = ("clear", "find", "set_copy", "set_move")
DICT_HASH_KEYS = ("base::global::CStrId", "base::global::CFilePathStrId")
# Class values whole through the headers a dictionary's file already includes.
DICT_WHOLE_VALUES = ("base::global::CRntVector<base::global::CStrId>",)
# Value classes a small dictionary's mapper needs whole (At and End take their size), and their headers.
DICT_VALUE_HEADERS = {"base::global::CStrId": "base/global/CStrId.h",
                      "base::global::CFilePathStrId": "base/global/CFilePathStrId.h"}


def collection_slots(body: list[str]) -> dict[str, int]:
    """{description member: function} of a collection's address-form traits."""
    return {m: int(a, 16) for m, a in re.findall(r" (\w+) = &fn_([0-9a-f]+);", "\n".join(body))}


def whole_element(element: str, enums: frozenset[str], headers) -> bool:
    """Whether a generated file can have a collection's element whole: a pointer, an enum, a plain number or
    a class of `headers`."""
    return (element.endswith("*") or element in enums or element in PRIMITIVE_VALUE_TYPES.values()
            or element in headers)


def declarable_element(element: str) -> bool:
    """Whether an element type the generated file only declares can be named there: it parses (in std::,
    only a std::unique_ptr)."""
    return parse_type(element) is not None


def mapped_vector(body: list[str], named_ptrs: dict[int, str], enums: frozenset[str]) -> tuple[str, str] | None:
    """(C, element) of a vector collection whose slots CollectionTypeMapper<C> writes today: kind 1 and 0x28
    bytes, C named by its element iterator's named form (named_pointers), and every mapper slot a function;
    all of them for a whole element (whole_element), the header's (VECTOR_HEADER_SLOTS) for one that is
    only declared."""
    text = "\n".join(body)
    if "size = 0x28;" not in text or "kind = 0x1;" not in text:
        return None
    it = element_iterator(body, named_ptrs)
    v = VECTOR_RE.fullmatch(it.group(1)) if it else None
    if v is None:
        return None
    element = v.group(1)
    if whole_element(element, enums, CLASS_ELEMENT_HEADERS):
        return (it.group(1), element) if set(MAPPER_SLOTS) <= set(collection_slots(body)) else None
    if declarable_element(element) and set(VECTOR_HEADER_SLOTS) <= set(collection_slots(body)):
        return it.group(1), element
    return None


def sized_element(element: str) -> bool:
    """Whether a declared element's size is known without its declarations: a std::unique_ptr or a vector of
    anything (SIZED_ELEMENT_TEMPLATES)."""
    node = parse_type(element)
    return node is not None and node[1] is not None and not node[2] and node[0] in SIZED_ELEMENT_TEMPLATES


def element_iterator(body: list[str], named_ptrs: dict[int, str]) -> re.Match | None:
    """ITERATOR_RE's match of a collection's element iterator named form, or None."""
    m = re.search(r"static const CType\* iterator\(\) \{ return fn_([0-9a-f]+)\(\); \}", "\n".join(body))
    canon = named_ptrs.get(int(m.group(1), 16)) if m else None
    it = ITERATOR_RE.fullmatch(canon) if canon else None
    return it if it and it.group(2) == "TElementIterator" else None


def split_template_args(args: str) -> list[str]:
    """A template argument list split at its top-level commas."""
    out, depth, cur = [], 0, ""
    for ch in args:
        depth += ch == "<"
        depth -= ch == ">"
        if ch == "," and depth == 0:
            out.append(cur.strip())
            cur = ""
        else:
            cur += ch
    return out + [cur.strip()]


def mapped_small_dictionary(body: list[str], named_ptrs: dict[int, str],
                            enums: frozenset[str]) -> tuple[str, str] | None:
    """(C, value) of a small dictionary whose slots CollectionTypeMapper<C> writes: kind 2 and 0x28 bytes, C
    named by its element iterator's named form, and every mapper slot a function; SMALL_DICT_SLOTS for a whole
    value (whole_element with DICT_VALUE_HEADERS), SMALL_DICT_HEADER_SLOTS for one that is only declared."""
    text = "\n".join(body)
    if "size = 0x28;" not in text or "kind = 0x2;" not in text:
        return None
    it = element_iterator(body, named_ptrs)
    d = SMALL_DICT_RE.fullmatch(it.group(1)) if it else None
    if d is None:
        return None
    args = split_template_args(d.group(1))
    if len(args) != 2:
        return None
    value = args[1]
    if whole_element(value, enums, DICT_VALUE_HEADERS):
        return (it.group(1), value) if set(SMALL_DICT_SLOTS) <= set(collection_slots(body)) else None
    if (all(declarable_element(a) for a in args)
            and set(SMALL_DICT_HEADER_SLOTS) <= set(collection_slots(body))):
        return it.group(1), value
    return None


def mapped_dictionary(body: list[str], named_ptrs: dict[int, str]) -> tuple[str, str] | None:
    """(C, value) of a dictionary whose DICT_SLOTS CollectionTypeMapper<C> writes: kind 2 and 0x48 bytes, C named
    by its element iterator's named form and keyed by one of DICT_HASH_KEYS."""
    text = "\n".join(body)
    if "size = 0x48;" not in text or "kind = 0x2;" not in text:
        return None
    it = element_iterator(body, named_ptrs)
    d = DICT_RE.fullmatch(it.group(1)) if it else None
    if d is None or not set(DICT_SLOTS) <= set(collection_slots(body)):
        return None
    args = split_template_args(d.group(1))
    if len(args) != 2 or args[0] not in DICT_HASH_KEYS:
        return None
    return it.group(1), args[1]


def dictionary_finds(collection: str) -> bool:
    """Whether a dictionary's mapper writes DICT_FIND_SLOTS: its value is whole."""
    d = DICT_RE.fullmatch(collection)
    if d is None:
        return False
    value = split_template_args(d.group(1))[1]
    return (value.endswith("*") or value in PRIMITIVE_VALUE_TYPES.values() or value in DICT_VALUE_HEADERS
            or value in DICT_WHOLE_VALUES)


def mapped_collection(body: list[str], named_ptrs: dict[int, str], enums: frozenset[str]):
    """mapped_vector's, mapped_small_dictionary's or mapped_dictionary's (C, element or value)."""
    return (mapped_vector(body, named_ptrs, enums) or mapped_small_dictionary(body, named_ptrs, enums)
            or mapped_dictionary(body, named_ptrs))


def keyed_small_dictionary(collection: str) -> bool:
    """Whether collection is a small dictionary whose keys compare (SMALL_DICT_KEYED_SLOTS)."""
    d = SMALL_DICT_RE.fullmatch(collection)
    if d is None:
        return False
    key = split_template_args(d.group(1))[0]
    return key in DICT_KEY_TYPES or key in PRIMITIVE_VALUE_TYPES.values()


def whole_collection(collection: str, enums: frozenset[str]) -> bool:
    """Whether a vector's element or a small dictionary's value is whole (whole_element)."""
    if v := VECTOR_RE.fullmatch(collection):
        return whole_element(v.group(1), enums, CLASS_ELEMENT_HEADERS)
    if d := SMALL_DICT_RE.fullmatch(collection):
        return whole_element(split_template_args(d.group(1))[-1], enums, DICT_VALUE_HEADERS)
    return True


def mapper_slots(collection: str, enums: frozenset[str] = frozenset()) -> tuple[str, ...]:
    """The description members CollectionTypeMapper<collection> can write; type_of for every kind, when the
    slot returns the descriptor from its GOT slot (mapper_members)."""
    if SMALL_DICT_RE.fullmatch(collection):
        if not whole_collection(collection, enums):
            return SMALL_DICT_HEADER_SLOTS + ("type_of",)
        return (SMALL_DICT_SLOTS + (SMALL_DICT_KEYED_SLOTS if keyed_small_dictionary(collection) else ())
                + ("type_of",))
    if DICT_RE.fullmatch(collection):
        return DICT_SLOTS + (DICT_FIND_SLOTS if dictionary_finds(collection) else ()) + ("type_of",)
    if whole_collection(collection, enums):
        return tuple(MAPPER_SLOTS)
    v = VECTOR_RE.fullmatch(collection)
    return (VECTOR_ACCESS_SLOTS if v and sized_element(v.group(1)) else VECTOR_HEADER_SLOTS) + ("type_of",)


def call_target(orig: asmdiff.Original, addr: int) -> int | None:
    """The one function a slot calls (a `bl`, or the branch it ends with); None for none or several."""
    insns = disasm(orig, addr)
    calls = [x.operands[0].imm for x in insns
             if x.mnemonic == "bl" and x.operands[0].type == capstone.arm64.ARM64_OP_IMM]
    if insns and insns[-1].mnemonic == "b" and insns[-1].operands[0].type == capstone.arm64.ARM64_OP_IMM:
        calls.append(insns[-1].operands[0].imm)
    return calls[0] if len(calls) == 1 else None


def mapper_helpers(orig: asmdiff.Original, body: list[str], members, collection: str = "") -> dict[str, int]:
    """{member: the CRntVector member it calls} for the members of `members` that call one (none for a small
    dictionary's)."""
    if SMALL_DICT_RE.fullmatch(collection) or DICT_RE.fullmatch(collection):
        return {}
    slots = collection_slots(body)
    return {d: t for d in members if d in MAPPER_HELPERS and (t := call_target(orig, slots[d])) is not None}


def mapper_members(orig: asmdiff.Original, body: list[str], by_hand: set[int],
                   collection: str = "", enums: frozenset[str] = frozenset()) -> frozenset[str]:
    """The description members the mapper writes for a collection: every one of mapper_slots whose slot no
    hand-written source defines (those keep their addresses). The CRntVector member a slot calls is only
    declared here (emit_collection_ops), so a hand-written definition of it takes nothing from the mapper."""
    slots = collection_slots(body)
    return frozenset(d for d in mapper_slots(collection, enums) if d in slots and slots[d] not in by_hand
                     and (d != "type_of" or returned_object(orig, slots[d]) is not None))


def collection_ops_names(orig: asmdiff.Original, body: list[str], vector: str, element: str,
                         members) -> dict[int, str]:
    """data/functions/ names of a vector collection's mapper functions (`members`) and of the CRntVector
    members they call."""
    slots = collection_slots(body)
    out = {slots[d]: f"base::reflection::CollectionTypeMapper<{vector}>::{MAPPER_SLOTS[d]}" for d in members}
    for d, target in mapper_helpers(orig, body, members, vector).items():
        out[target] = f"base::global::CRntVector<{element}>::{MAPPER_HELPERS[d][0]}"
    return out


def emit_collection_ops(init: int, body: list[str], vector: str, element: str, members,
                        enums: frozenset[str] = frozenset(), type_of_global: int | None = None,
                        keyed: bool = False) -> list[str]:
    """A vector collection's description with the mapper's functions (CollectionMapperDescription<C>) for
    `members`, the others by address; the CRntVector members they call are declared instantiated elsewhere,
    so that only the slots are emitted. type_of is the mapper's only with the descriptor it returns."""
    if type_of_global is None:
        members = frozenset(members) - {"type_of"}
    rest = [line for line in underived(body) if not any(f" {d} = " in line for d in members)]
    out = emit_collection(init, rest)
    desc = f"struct base::reflection::CollectionTypeDescription<UnkRefl_fn_{init:x}> {{"
    small_dict = SMALL_DICT_RE.fullmatch(vector) is not None
    dictionary = DICT_RE.fullmatch(vector) is not None
    whole = whole_collection(vector, enums)
    base = ("SmallDictionaryHeaderMapperDescription" if small_dict and not whole
            else "SmallDictionaryKeyedMapperDescription" if keyed_small_dictionary(vector)
            else "SmallDictionaryMapperDescription" if small_dict
            else "DictionaryFindMapperDescription" if dictionary_finds(vector)
            else "DictionaryMapperDescription" if dictionary
            else "CollectionMapperDescription" if whole
            else "VectorAccessMapperDescription" if sized_element(element) else "VectorHeaderMapperDescription")
    out[out.index(desc)] = (f"struct base::reflection::CollectionTypeDescription<UnkRefl_fn_{init:x}> "
                            f": base::reflection::{base}<{vector}> {{")
    if keyed:
        # keyed by the collection type (keyed_collections): no tag, and the constructor instantiated for it
        out = [line.replace(f"UnkRefl_fn_{init:x}", vector) for line in out
               if line != f"struct UnkRefl_fn_{init:x};"]
    node = pointer_value_type(f"base::reflection::CollectionTypeMapper<{vector}>::TElementIterator")[1]
    helpers = sorted({"extern template " + MAPPER_HELPERS[d][1].format(C=vector, E=element) + ";"
                      for d in members if d in MAPPER_HELPERS and not small_dict and not dictionary})
    if small_dict or dictionary:
        key = split_template_args((SMALL_DICT_RE.fullmatch(vector) or DICT_RE.fullmatch(vector)).group(1))[0]
        header = "CRntSmallDictionary.h" if small_dict else "CRntDictionary.h"
        include = [f'#include "base/global/{header}"'] + [
            f'#include "{DICT_VALUE_HEADERS[t]}"' for t in dict.fromkeys((key, element)) if t in DICT_VALUE_HEADERS]
    else:
        include = [f'#include "{CLASS_ELEMENT_HEADERS[element]}"'] if element in CLASS_ELEMENT_HEADERS else []
    type_of = []
    if "type_of" in members:
        # the collection's own descriptor, which a hand-written static initialiser builds
        type_of = [f"extern base::reflection::CType g_unk_{type_of_global:x};",
                   f"template <> const base::reflection::CType& base::reflection::CollectionTypeMapper<{vector}>::"
                   f"TypeOf(const void*) {{ return g_unk_{type_of_global:x}; }}"]
    return type_declarations(node, enums) + include + helpers + type_of + out


_BY_HAND: set[int] | None = None


def defined_by_hand() -> set[int]:
    """Functions defined in src/ outside the generators' outputs (tools/gen_lift.py's scan, read once): a
    slot one of them defines keeps its address."""
    global _BY_HAND
    if _BY_HAND is None:
        import gen_lift
        _BY_HAND = gen_lift.defined_outside(gen_lift.OUT, also=gen_lift.TAGGED_DIRS)
    return _BY_HAND


_KIND_CALLERS: dict[int, list[int]] = {}


def kind_hash_callers(orig: asmdiff.Original) -> list[int]:
    """`U`/`O` functions that call the kind hash within their first 16 instructions (cached)."""
    if id(orig) not in _KIND_CALLERS:
        rows = []
        for f in sorted((ROOT / "data" / "functions").glob("main_*.csv")):
            with f.open(newline="", encoding="utf-8") as fh:
                rows += [int(r["address"], 16) for r in csv.DictReader(fh) if r["status"] in ("U", "O")]
        _KIND_CALLERS[id(orig)] = [a for a in rows if a in orig.sizes and any(
            x.mnemonic == "bl" and x.operands[0].imm == KIND_HASH for x in disasm(orig, a)[:16])]
    return _KIND_CALLERS[id(orig)]


FLAGSET_KIND = "base::reflection::CFlagsetType"


def flagset_traits(orig: asmdiff.Original, init: int, decls: set[str]) -> list[str] | None:
    kind, st, tail = emulate(orig, init)
    if kind != FLAGSET_KIND or tail is not None:
        return None
    size, under, second = st.get(0x18), st.get(0xE0), st.get(0xE8)
    if not size or size[0] != "imm" or not under or under[0] != "call":
        return None
    if not second or second[0] != "data" or len(second) < 3:
        return None
    lines = [f"    static constexpr u64 size = {size[1]:#x};"]
    for off in (0x28, 0x30, 0x38, 0x40, 0x48, 0x50, 0x58, 0x60, 0x68):
        v = st.get(off)
        if v == ("imm", 0):
            lines.append(f"    static constexpr SlotFn {SLOTS[off]} = nullptr;")
        elif v and v[0] == "fn":
            decls.add(f"void fn_{v[1]:x}();")
            lines.append(f"    static constexpr SlotFn {SLOTS[off]} = &fn_{v[1]:x};")
        else:
            return None
    decls.add(f"const base::reflection::CType* fn_{under[1]:x}();")
    decls.add(f"extern base::reflection::CType g_unk_{second[1]:x};")
    lines += [f"    static const CType* underlying() {{ return fn_{under[1]:x}(); }}",
              f"    static const CType* field_0xe8() {{ return &g_unk_{second[1]:x}; }}"]
    return lines


def emit_flagset(init: int, body: list[str]) -> list[str]:
    return [f"struct UnkRefl_fn_{init:x};",
            "template <>",
            f"struct base::reflection::FlagsetTypeDescription<UnkRefl_fn_{init:x}> {{",
            *body,
            "};",
            f"template base::reflection::CFlagsetType::CFlagsetType(const base::global::CStrId&, "
            f"UnkRefl_fn_{init:x}*);"]


# Flag sets whose value type a header under include/ declares (other code names them: a reflected class's
# member): the generated file includes it instead of defining the type itself. The header's definition is the
# one flagset_definition would write.
FLAGSET_HEADERS = {
    "TEventPropsFlags": "base/global/timeline/TEventPropsFlags.h",
    "base::global::timeline::TLayers": "base/global/timeline/TLayers.h",
    "TActionInsertFlagset": "game/TActionInsertFlagset.h",
}


def flagset_definition(name: str) -> str:
    """A flag set's value type: its 32 bits, zero by default and compared whole. Only the alias name
    survives in the game (its CStrId), so the value is a struct of that name. A flag set of
    FLAGSET_HEADERS is included from its header instead."""
    if name in FLAGSET_HEADERS:
        return f'#include "{FLAGSET_HEADERS[name]}"'
    scope, _, leaf = name.rpartition("::")
    return declare_in(scope, f"struct {leaf} {{ u32 bits = 0; bool operator==(const {leaf}& other) const "
                             f"{{ return bits == other.bits; }} }};")


def emit_flagset_ops(init: int, name: str, obj: int, body: list[str]) -> list[str]:
    """A flag set's description and value operations, named by the flag set (ValueOps.h)."""
    rest = [line for line in underived(body) if " SlotFn " not in line]
    return [flagset_definition(name),
            "template <>",
            f"const CType& base::reflection::ValueOps<{name}>::TypeOf(const void*) {{ return g_unk_{obj:x}; }}",
            f"template struct base::reflection::ValueOps<{name}>;",
            "template <>",
            f"struct base::reflection::FlagsetTypeDescription<{name}> "
            f": base::reflection::ValueOpsDescription<{name}> {{",
            *rest,
            "};",
            f"template base::reflection::CFlagsetType::CFlagsetType(const base::global::CStrId&, {name}*);"]


def scan_flagsets(orig: asmdiff.Original, decls: set[str]) -> list:
    """CFlagsetType constructors: (init, traits lines)."""
    out = []
    for a in kind_hash_callers(orig):
        body = flagset_traits(orig, a, decls)
        if body:
            out.append((a, body))
    return out


def scan_collections(orig: asmdiff.Original, decls: set[str]) -> tuple[list, list]:
    """CCollectionType constructors (the descriptors are globals built by static initialisers):
    (init, traits lines), and those with a local element class as (init, traits lines, element
    getter), which tools/gen_reflection.py generates in that class's file. Candidates are the
    functions that call the kind hash."""
    out, local = [], []
    for a in kind_hash_callers(orig):
        element = local_element(orig, a)
        body = collection_traits(orig, a, decls, element)
        if body and element is not None:
            local.append((a, body, element))
        elif body:
            out.append((a, body))
    return out, local


def inline_getter(orig: asmdiff.Original, addr: int) -> tuple[str, str, int, str] | None:
    """(object register, type name, kind length, kind string) of a guarded getter whose descriptor
    constructor is inlined: a guard, the name's string id, the kind hash, the object's stores,
    the name's release, __cxa_atexit and the guard release."""
    insns = disasm(orig, addr)
    if not any(x.mnemonic == "ldarb" for x in insns[:12]):
        return None
    # The object: the base register of most stores.
    bases: dict[str, int] = {}
    for x in insns:
        if x.mnemonic in ("str", "stp", "strb") and x.operands[-1].type == capstone.arm64.ARM64_OP_MEM:
            b = CS.reg_name(x.operands[-1].mem.base)
            bases[b] = bases.get(b, 0) + 1
    if not bases:
        return None
    base = max(bases, key=bases.get)
    if base == "sp":
        return None
    page: dict[str, int] = {}
    val: dict[str, tuple] = {}
    name = length = kind = None
    calls = []
    for x in insns:
        m, o = x.mnemonic, x.operands
        if m == "adrp":
            page[reg(x, o[0])] = o[1].imm
        elif m == "add" and len(o) == 3 and o[2].type == capstone.arm64.ARM64_OP_IMM and reg(x, o[1]) in page:
            val[reg(x, o[0])] = ("str", orig.img.cstring(page[reg(x, o[1])] + o[2].imm - BASE))
        elif m in ("mov", "movz") and len(o) == 2 and o[1].type == capstone.arm64.ARM64_OP_IMM:
            val[reg(x, o[0])] = ("imm", o[1].imm)
        elif m == "mov" and len(o) == 2 and o[1].type == capstone.arm64.ARM64_OP_REG:
            val[reg(x, o[0])] = val.get(reg(x, o[1]), ("?",))
        elif m == "bl":
            t = o[0].imm
            calls.append(t)
            if t == CSTRID_CTOR and name is None:
                name = val.get("x1", ("?", None))[1]
            elif t == KIND_HASH and length is None:
                kind = val.get("x0", ("?", None))[1]
                if not isinstance(kind, str) or val.get("x1", ("?",))[0] != "imm":
                    return None
                length = val["x1"][1]
    if not name or not kind or length != len(kind.encode("utf-8")):
        return None
    if calls[:3] != [0x7101238DA0, CSTRID_CTOR, KIND_HASH]:
        return None
    if [c for c in calls[3:] if c != ALLOCATOR_GETTER] != [0x71000803A4, 0x7100000250, 0x7101238DB0]:
        return None
    return base, name, length, kind


def primitive_traits(orig: asmdiff.Original, addr: int, decls: set[str]) -> list[str] | None:
    """Traits of a plain CType getter (refl_GetPrimitiveType): a guarded static whose descriptor
    is built inline, named by the string that is also hashed as its kind."""
    g = inline_getter(orig, addr)
    if not g or g[1] != g[3]:
        return None
    base, name, length, _ = g
    _, st, _ = emulate(orig, addr, base)
    size = st.get(0x18)
    if not size or size[0] != "imm" or st.get(0x78) != ("imm", 0):
        return None
    lines = [f"    static constexpr const char* name = {refl_attrs.c_string(name)};",
             f"    static constexpr u64 length = {length};",
             f"    static constexpr u64 size = {size[1]:#x};"]
    for off in (0x28, 0x30, 0x38, 0x40, 0x48, 0x50, 0x58, 0x60, 0x68, 0x70):
        v = st.get(off)
        member = PRIMITIVE_SLOTS[off]
        if v == ("imm", 0):
            lines.append(f"    static constexpr SlotFn {member} = nullptr;")
        elif v and v[0] == "fn":
            decls.add(f"void fn_{v[1]:x}();")
            lines.append(f"    static constexpr SlotFn {member} = &fn_{v[1]:x};")
        else:
            return None
    return lines


# A plain type's CType slots by role (PrimitiveType.h): the value operations and CType+0x70.
PRIMITIVE_SLOTS = {**{off: SLOTS[off] for off in VALUE_OPS}, 0x70: "add_attributes"}

# The plain types, by the name the game gives them, whose value operations come from ValueOps.h:
# the C++ arithmetic types.
PRIMITIVE_VALUE_TYPES = {name: name for name in (
    "bool", "char", "signed char", "unsigned char", "short", "unsigned short", "int", "long", "long long",
    "unsigned long", "unsigned long long", "float", "double")}
PRIMITIVE_VALUE_TYPES["unsigned"] = "unsigned int"


def primitive_value_type(body: list[str]) -> str | None:
    """The C++ type a plain type's traits describe, when its value operations can come from
    ValueOps.h (PRIMITIVE_VALUE_TYPES) and every slot is a function."""
    m = re.search(r'static constexpr const char\* name = "([^"]*)";', "\n".join(body))
    if not m or m.group(1) not in PRIMITIVE_VALUE_TYPES:
        return None
    if any(f" {SLOTS[off]} = nullptr;" in line for line in body for off in VALUE_OPS):
        return None
    return PRIMITIVE_VALUE_TYPES[m.group(1)]


def primitive_class(body: list[str]) -> str | None:
    """The class a plain type's traits describe when its name is one a declaration can spell (CStrId,
    CVector3D, ...): its value operations stay by address."""
    m = re.search(r'static constexpr const char\* name = "([^"]*)";', "\n".join(body))
    if not m or m.group(1) in PRIMITIVE_VALUE_TYPES or not QUALIFIED_RE.fullmatch(m.group(1)):
        return None
    return m.group(1)


def class_declaration(name: str) -> str:
    """`namespace A::B { class C; }`: an enclosing class is declared as a namespace, which mangles the same."""
    scope, _, leaf = name.rpartition("::")
    return declare_in(scope, f"class {leaf};")


def emit_primitive(getter: int, body: list[str], value_type: str | None = None, keyed: str | None = None) -> list[str]:
    """A plain type's traits and getter; with `value_type`, its CType slots come from
    ValueOps<value_type> (ValueOps.h). `keyed` (keyed_primitives) is the type the description and getter are
    keyed by, PrimitiveType<T>::Get (refl_GetType<T>): the value type, or a class (primitive_class) whose
    slots stay by address."""
    if keyed and not value_type:
        return [class_declaration(keyed),
                "template <>",
                f"struct base::reflection::PrimitiveTypeDescription<{keyed}> {{",
                *body,
                "};",
                f"template const base::reflection::CType& base::reflection::PrimitiveType<{keyed}>::Get();"]
    if value_type and keyed:
        slot_members = {f" {SLOTS[off]} = " for off in VALUE_OPS}
        body = [line for line in underived(body) if not any(m in line for m in slot_members)]
        return ["template <>",
                f"const CType& base::reflection::ValueOps<{value_type}>::TypeOf(const void*) "
                f"{{ return base::reflection::PrimitiveType<{value_type}>::Get(); }}",
                f"template struct base::reflection::ValueOps<{value_type}>;",
                "template <>",
                f"struct base::reflection::PrimitiveTypeDescription<{value_type}> "
                f": base::reflection::ValueOpsDescription<{value_type}> {{",
                *body,
                "};",
                f"template const base::reflection::CType& base::reflection::PrimitiveType<{value_type}>::Get();"]
    head = f"struct base::reflection::PrimitiveTypeDescription<UnkRefl_fn_{getter:x}> {{"
    ops = []
    if value_type:
        slot_members = {f" {SLOTS[off]} = " for off in VALUE_OPS}
        body = [line for line in underived(body) if not any(m in line for m in slot_members)]
        head = (f"struct base::reflection::PrimitiveTypeDescription<UnkRefl_fn_{getter:x}> "
                f": base::reflection::ValueOpsDescription<{value_type}> {{")
        ops = ["template <>",
               f"const CType& base::reflection::ValueOps<{value_type}>::TypeOf(const void*) "
               f"{{ return base::reflection::refl_GetPrimitiveType<UnkRefl_fn_{getter:x}>(); }}",
               f"template struct base::reflection::ValueOps<{value_type}>;"]
    return [f"struct UnkRefl_fn_{getter:x};",
            *ops,
            "template <>",
            head,
            *body,
            "};",
            f"template const base::reflection::CType& "
            f"base::reflection::refl_GetPrimitiveType<UnkRefl_fn_{getter:x}>();"]


def primitive_ops_names(body: list[str], value_type: str) -> dict[int, str]:
    """data/functions/ names of a plain type's value operations, read from its address-form traits."""
    out = {}
    for off in VALUE_OPS:
        m = re.search(rf" {SLOTS[off]} = &fn_([0-9a-f]+);", "\n".join(body))
        if m:
            out[int(m.group(1), 16)] = f"base::reflection::ValueOps<{value_type}>::{VALUE_OPS[off]}"
    return out


def emit_inline_pointer(getter: int, name: str, body: list[str]) -> list[str]:
    """A pointer type getter with its constructor inlined: the constructor isn't instantiated
    explicitly, and its tag carries no address (nothing out of line to match)."""
    return [f"struct UnkReflInline_{getter:x};",
            f"struct UnkRefl_fn_{getter:x};",
            "template <>",
            f"struct base::reflection::PointerTypeDescription<UnkReflInline_{getter:x}> {{",
            *body,
            "};",
            "template <>",
            f"struct base::reflection::PointerTypeGetter<UnkRefl_fn_{getter:x}> {{",
            f"    static constexpr const char* name = {refl_attrs.c_string(name)};",
            f"    using Init = UnkReflInline_{getter:x};",
            "};",
            f"template const base::reflection::CType* "
            f"base::reflection::refl_GetPointerType<UnkRefl_fn_{getter:x}>();"]


def scan_primitives(orig: asmdiff.Original, decls: set[str]) -> tuple[list, list]:
    """Getters with an inlined descriptor constructor: plain CType getters as (getter, traits
    lines) and pointer type getters as (getter, name, traits lines). Candidates call the
    string-id constructor and the kind hash."""
    out, ptrs = [], []
    for f in sorted((ROOT / "data" / "functions").glob("main_*.csv")):
        with f.open(newline="", encoding="utf-8") as fh:
            for r in csv.DictReader(fh):
                a = int(r["address"], 16)
                if r["status"] not in ("U", "O") or a not in orig.sizes or orig.sizes[a] > 1024:
                    continue
                g = inline_getter(orig, a)
                if not g:
                    continue
                if g[1] == g[3]:
                    body = primitive_traits(orig, a, decls)
                    if body:
                        out.append((a, body))
                elif g[3] == POINTER_KIND:
                    body = traits(orig, a, decls, base=g[0])
                    if body:
                        ptrs.append((a, g[1], body))
    return out, ptrs


PRELUDE = ['#include "base/global/CRntVector.h"',
           '#include "base/reflection/CCollectionType.h"',
           '#include "base/reflection/CEnumType.h"',
           '#include "base/reflection/CFlagsetType.h"',
           '#include "base/reflection/CollectionTypeMapper.h"',
           '#include "base/reflection/CPointerType.h"',
           '#include "base/reflection/PrimitiveType.h"',
           '#include "base/reflection/ValueOps.h"',
           "using base::reflection::CType;",
           "using base::reflection::SlotFn;"]
NAME_RE = re.compile(r"\b(?:fn|g_unk)_[0-9a-f]{10}\b")


# The declarations of the types a named form uses (type_declarations, enum_declaration), gathered at
# the top of each file.
TYPE_DECL_RE = re.compile(r"^(?:namespace [\w:]+ \{ )?(?:template <[^>]*> )?(?:class|enum class) \w+(?: : [su]32)?;(?: \})?$")


def write_chunks(prefix: str, blocks: list[list[str]], decls: set[str], header: list[str]) -> None:
    for k in range(0, len(blocks), CHUNK):
        lines = settle_externs([line for b in blocks[k:k + CHUNK] for line in b])
        body = [line for line in lines if not TYPE_DECL_RE.match(line)]
        used = used_decls(body, decls) + sorted({line for line in lines if TYPE_DECL_RE.match(line)})
        (OUT / f"{prefix}_{k // CHUNK:02d}.cpp").write_text("\n".join(header + PRELUDE + used + body) + "\n",
                                                           encoding="utf-8")


# {type name: how many getters of the original build a pointer descriptor under it}, every getter scan()
# recognises, those it leaves out included: a type is keyed by type only when its name is one getter's.
POINTER_NAMES: dict[str, int] = {}


def scan(orig: asmdiff.Original) -> tuple[list, list, list, set[str]]:
    """Candidates: (pointer pairs, pointer pairs with a local pointee, enums, declarations).

    A pair is (getter, name, init, traits lines); a local pair adds its pointee getter, which
    tools/gen_reflection.py generates in the same file."""
    rows = []
    for f in sorted((ROOT / "data" / "functions").glob("main_*.csv")):
        with f.open(newline="", encoding="utf-8") as fh:
            rows += [int(r["address"], 16) for r in csv.DictReader(fh) if r["status"] in ("U", "O")]
    getter_shape = shape(orig, REF_GETTER)
    enum_shape = shape(orig, REF_ENUM)
    n = len(getter_shape) * 4

    pairs = []  # (getter, name, init, traits lines)
    local = []  # (getter, name, init, traits lines, pointee getter)
    POINTER_NAMES.clear()
    enums = []  # (init, traits lines)
    decls: set[str] = set()
    for a in rows:
        size = orig.sizes.get(a)
        if size == len(enum_shape) * 4 and shape(orig, a) == enum_shape:
            body = enum_traits(orig, a, decls)
            if body:
                enums.append((a, body))
            continue
        if size != n or shape(orig, a) != getter_shape:
            continue
        facts = getter_facts(orig, a)
        if not facts:
            continue
        name, init = facts
        POINTER_NAMES[name] = POINTER_NAMES.get(name, 0) + 1
        if init not in orig.sizes:
            continue
        pointee = local_pointee(orig, init)
        body = traits(orig, init, decls, pointee)
        if body and pointee is not None:
            local.append((a, name, init, body, pointee))
        elif body:
            pairs.append((a, name, init, body))
    # One constructor may serve several getters; emit it once (first getter wins).
    seen: set[int] = set()
    pairs = [p for p in pairs if not (p[2] in seen or seen.add(p[2]))]
    local = [p for p in local if not (p[2] in seen or seen.add(p[2]))]
    return pairs, local, enums, decls


def used_decls(lines: list[str], decls: set[str]) -> list[str]:
    """The declarations of decls that lines refer to."""
    by_name = {NAME_RE.search(d.split("(")[0]).group(0): d for d in decls}
    names = {n for line in lines for n in NAME_RE.findall(line)}
    return sorted(d for n, d in by_name.items() if n in names)


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--version", required=True)
    args = ap.parse_args()
    orig = asmdiff.Original(args.version)

    pairs, _, enums, decls = scan(orig)
    colls, _ = scan_collections(orig, decls)
    prims, inline_ptrs = scan_primitives(orig, decls)
    flagsets = scan_flagsets(orig, decls)
    # Enums named by their static initialisers get their value operations from ValueOps.h; a name
    # two descriptors share, or a named form that does not match, keeps the address form.
    named = enum_names(orig, args.version, enums)
    # A pointer type's name may mention an enum (a dictionary of them): declared as the enum it is.
    enum_names_known = frozenset(name for name, _ in named.values())
    counts: dict[str, int] = {}
    for name, _ in named.values():
        counts[name] = counts.get(name, 0) + 1
    named = {i: v for i, v in named.items() if counts[v[0]] == 1}
    for _, o in named.values():
        decls.add(f"extern base::reflection::CType g_unk_{o:x};")
    # Each named enum is declared with the underlying type its descriptor gives, and its values, where its
    # registration can be read, go to data/reflection_enum_values.csv (tools/gen_classes.py declares them).
    getters = underlying_getters()
    bodies = dict(enums)
    ENUM_UNDERLYING.clear()
    ENUM_UNDERLYING.update({name: u for i, (name, _) in named.items()
                            if (u := descriptor_underlying(bodies[i], getters))})
    write_enum_values(enum_values(orig, named))

    named_flags = enum_names(orig, args.version, flagsets)  # the same slots, named the same way
    named_flags = {i: v for i, v in named_flags.items()
                   if v[0] not in enum_names_known and list(named_flags.values()).count(v) == 1}
    for _, o in named_flags.values():
        decls.add(f"extern base::reflection::CType g_unk_{o:x};")
    named_ptrs = named_pointers(orig, pairs, enum_names_known | {name for name, _ in named_flags.values()})
    named_prims = {g: v for g, b in prims if (v := primitive_value_type(b))}
    class_prims = {g: c for g, b in prims if (c := primitive_class(b))}
    prim_bodies = dict(prims)

    def plain_keyed() -> dict[int, str]:
        return keyed_primitives({**named_prims, **class_prims})
    known_types = enum_names_known | {name for name, _ in named_flags.values()}
    by_hand = defined_by_hand()
    # (C, element, the members the mapper writes); a slot a hand-written source defines keeps its address
    named_colls = {i: (*v, m) for i, b in colls if (v := mapped_collection(b, named_ptrs, enum_names_known))
                   and (m := mapper_members(orig, b, by_hand, v[0], enum_names_known))}
    coll_bodies = dict(colls)

    def collection_block(init: int, body: list[str]) -> list[str]:
        return related_by_type(collection_form(init, body), keyed_pointers(named_ptrs, pairs, inline_ptrs),
                               enum_names_known, plain_keyed())

    def collection_form(init: int, body: list[str]) -> list[str]:
        if init in named_colls:
            members = named_colls[init][2]
            obj = returned_object(orig, collection_slots(body)["type_of"]) if "type_of" in members else None
            return emit_collection_ops(init, body, *named_colls[init], known_types, obj,
                                       keyed=init in keyed_collections(named_colls))
        return emit_collection(init, body)

    def flagset_block(init: int, body: list[str]) -> list[str]:
        if init in named_flags:
            return emit_flagset_ops(init, *named_flags[init], body)
        return emit_flagset(init, body)

    def pointer_block(getter: int, name: str, init: int, body: list[str]) -> list[str]:
        return related_by_type(pointer_form(getter, name, init, body), keyed_pointers(named_ptrs, pairs, inline_ptrs),
                               enum_names_known, plain_keyed())

    def primitive_block(getter: int, body: list[str]) -> list[str]:
        return emit_primitive(getter, body, named_prims.get(getter), plain_keyed().get(getter))

    def pointer_form(getter: int, name: str, init: int, body: list[str]) -> list[str]:
        if getter in named_ptrs:
            return emit_pointer_ops(getter, name, init, body, named_ptrs[getter], enum_names_known,
                                    keyed=getter in keyed_pointers(named_ptrs, pairs, inline_ptrs))
        return emit(getter, name, init, body)

    def enum_block(init: int, body: list[str]) -> list[str]:
        if init in named:
            name, o = named[init]
            return [enum_declaration(name)] + emit_enum_ops(init, name, o, body)
        return emit_enum(init, body)

    work = worktree_scratch("gen_types")
    work.mkdir(parents=True, exist_ok=True)
    src, obj = work / "candidates.cpp", work / "candidates.o"
    for attempt in range(2):
        text = settle_externs(PRELUDE + sorted(decls) + [line for p in pairs for line in pointer_block(*p)]
                + [line for i, b in enums for line in enum_block(i, b)]
                + [line for i, b in colls for line in collection_block(i, b)]
                + [line for g, b in prims for line in primitive_block(g, b)]
                + [line for p in inline_ptrs for line in emit_inline_pointer(*p)]
                + [line for i, b in flagsets for line in flagset_block(i, b)])
        # every include first, the project's headers before the library's, as the generated files have them: a
        # header's own [[noreturn]] __assert_fail (CRntDictionary.h) must come before <memory> brings musl's
        includes = sorted(dict.fromkeys(line for line in text if line.startswith("#include")))
        text = includes + [line for line in text if not line.startswith("#include")]
        src.write_text("\n".join(text) + "\n", encoding="utf-8")
        r = subprocess.run(buildcfg.cxx_command(src, obj), capture_output=True, text=True)
        if r.returncode != 0:
            raise SystemExit(f"candidates failed to compile:\n{r.stderr[:4000]}")
        # The named forms' symbols carry no address: they map through the names data/functions/
        # will give them.
        expected = {n: a for i, (name, _) in named.items() for a, n in enum_ops_names(orig, i, name).items()}
        expected.update({n: a for i, (name, _) in named_flags.items() for a, n in enum_ops_names(orig, i, name).items()})
        inits = {g: i for g, _, i, _ in pairs}
        expected.update({n: a for g, canon in named_ptrs.items()
                         for a, n in pointer_ops_names(orig, inits[g], canon).items()})
        expected.update({n: a for g, v in named_prims.items() for a, n in primitive_ops_names(prim_bodies[g], v).items()})
        coll_names = {i: collection_ops_names(orig, coll_bodies[i], *v) for i, v in named_colls.items()}
        expected.update({n: a for names in coll_names.values() for a, n in names.items()})
        # the type-keyed getters and constructors, by the names data/functions/ will give them
        expected.update({n: a for g, canon in keyed_pointers(named_ptrs, pairs, inline_ptrs).items()
                         for a, n in type_keyed_names(g, inits[g], canon).items()})
        expected.update({n: a for i in keyed_collections(named_colls)
                         for a, n in type_keyed_names(None, i, named_colls[i][0]).items()})
        expected.update({n: a for g, v in plain_keyed().items()
                         for a, n in type_keyed_names(g, None, v).items()})
        expected = {demangled_spelling(n): a for n, a in expected.items()}
        expected.update({alias: a for n, a in list(expected.items()) for alias in asmdiff.name_aliases(n)})
        symbols = [f.symbol for f in asmdiff.read_object(obj)]
        demangled = asmdiff.demangle(symbols)
        # strict: a byte match whose relocations name the wrong callee, global or GOT slot is rejected
        results = asmdiff.diff_object(obj, orig, resolve=lambda sym: expected.get(demangled.get(sym, sym)),
                                      strict=True)
        ok = {res.address for res in results if res.matching}
        failed = {i for i, (name, _) in named.items() if not set(enum_ops_names(orig, i, name)) <= ok}
        failed_ptrs = {g for g, canon in named_ptrs.items()
                       if not set(pointer_ops_names(orig, inits[g], canon)) | {g, inits[g]} <= ok}
        failed_flags = {i for i, (name, _) in named_flags.items() if not set(enum_ops_names(orig, i, name)) <= ok}
        failed_prims = {g for g, v in named_prims.items()
                        if not set(primitive_ops_names(prim_bodies[g], v)) | {g} <= ok}
        # the helpers are not emitted: the slots that call them match only if the call names them
        # {collection: the mapper members that do not match}; those keep their addresses, and a collection
        # whose constructor or every member fails is kept by address whole
        failed_colls = {i: frozenset(d for d in v[2] if collection_slots(coll_bodies[i])[d] not in ok)
                        for i, v in named_colls.items()}
        failed_colls = {i: bad for i, bad in failed_colls.items() if bad or i not in ok}
        failed_class_prims = {g for g in class_prims if g in plain_keyed() and g not in ok}
        if (not failed and not failed_ptrs and not failed_flags and not failed_prims and not failed_colls
                and not failed_class_prims):
            break
        print(f"named forms that do not match, kept by address: enums {' '.join(f'{i:x}' for i in sorted(failed))}; "
              f"pointer types {' '.join(f'{g:x}' for g in sorted(failed_ptrs))}")
        named = {i: v for i, v in named.items() if i not in failed}
        named_ptrs = {g: v for g, v in named_ptrs.items() if g not in failed_ptrs}
        named_flags = {i: v for i, v in named_flags.items() if i not in failed_flags}
        named_prims = {g: v for g, v in named_prims.items() if g not in failed_prims}
        class_prims = {g: c for g, c in class_prims.items() if g not in failed_class_prims}
        named_colls = {i: (*v[:2], v[2] - failed_colls.get(i, frozenset())) for i, v in named_colls.items()}
        named_colls = {i: v for i, v in named_colls.items() if v[2] and i in ok}
        if failed_colls:
            print("collection slots kept by address: " + "; ".join(
                f"{i:x} {' '.join(sorted(bad)) or '(constructor)'}" for i, bad in sorted(failed_colls.items())))
        if failed_prims or failed_class_prims:
            print(f"plain types kept by address: {' '.join(f'{g:x}' for g in sorted(failed_prims | failed_class_prims))}")
        if failed_flags:
            print(f"flag sets kept by address: {' '.join(f'{i:x}' for i in sorted(failed_flags))}")
    for line in asmdiff.reloc_rejects(results):
        print(line)
    good = [p for p in pairs if p[0] in ok and p[2] in ok]
    good_enums = [e for e in enums if e[0] in ok]
    good_colls = [c for c in colls if c[0] in ok]
    good_prims = [p for p in prims if p[0] in ok]
    good_inline = [p for p in inline_ptrs if p[0] in ok]
    good_flagsets = [f for f in flagsets if f[0] in ok]

    if OUT.exists():
        shutil.rmtree(OUT)
    OUT.mkdir(parents=True)
    note = "// Generated by tools/gen_types.py from main; regenerate rather than edit.\n" + GUESSES
    write_chunks("pointer_types", [pointer_block(*p) for p in good] + [emit_inline_pointer(*p) for p in good_inline], decls,
                 [note, "// Getters (refl_GetType<T>) and descriptor constructors (refl_InitType<T>) of pointer",
                  "// types, byte-identical to the original."])
    write_chunks("enum_types", [enum_block(*e) for e in good_enums], decls,
                 [note, "// Descriptor constructors (refl_InitType<E>) of enums, byte-identical to the original."])
    write_chunks("collection_types", [collection_block(*c) for c in good_colls], decls,
                 [note, "// Descriptor constructors of collection types (globals built by static initialisers),",
                  "// byte-identical to the original."])
    write_chunks("flagset_types", [flagset_block(*f) for f in good_flagsets], decls,
                 [note, "// Descriptor constructors of flag sets, byte-identical to the original."])
    write_chunks("primitive_types", [primitive_block(g, b) for g, b in good_prims], decls,
                 [note, "// Getters (refl_GetType<T>) of plain CType descriptors, byte-identical to the original."])
    print(f"pointer types: {len(pairs)} getter/constructor candidates, {len(good)} pairs byte-identical "
          f"({sum(p[0] in named_ptrs for p in good)} with named value operations); "
          f"enums: {len(enums)} constructor candidates, {len(good_enums)} byte-identical "
          f"({sum(e[0] in named for e in good_enums)} with named value operations); "
          f"collections: {len(colls)} constructor candidates, {len(good_colls)} byte-identical "
          f"({sum(c[0] in named_colls for c in good_colls)} with the mapper's functions); "
          f"plain types: {len(prims)} getter candidates, {len(good_prims)} byte-identical "
          f"({sum(p[0] in named_prims for p in good_prims)} with named value operations); "
          f"pointer types with an inlined constructor: {len(inline_ptrs)} getter candidates, "
          f"{len(good_inline)} byte-identical; "
          f"flag sets: {len(flagsets)} constructor candidates, {len(good_flagsets)} byte-identical "
          f"({sum(f[0] in named_flags for f in good_flagsets)} with named value operations); "
          f"keyed by type: {len(keyed_pointers(named_ptrs, pairs, inline_ptrs))} pointer types, "
          f"{len(keyed_collections(named_colls))} collections, "
          f"{sum(p[0] in plain_keyed() for p in good_prims)} plain types")
    return 0


if __name__ == "__main__":
    sys.exit(main())
