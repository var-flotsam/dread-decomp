"""Reconstruct reflection attribute and member-field functions (a class getter's x3/x4).

Both kinds receive the class descriptor and are sequences of two statement forms
(include/base/reflection/ReflectedAttributes.h):

  class attribute:  TypeAttributes(cls)->Add<T>(KEY(), value);
  member field:     CVariable* field0 = AddReflectedField(cls, CStrId("name", true), TYPE(), offset, -1, -1);
                    field0->attrs.Add<T>(KEY(), value);   // zero or more

and, at the end of the CTunable* classes' field functions, a registration with a global
registry that is created on first use.

parse() turns one function's code into C++ by walking its calls and the values stored
between them. The result is only a candidate. verify() compiles every candidate in one
scratch translation unit and keeps those that are byte-identical to the original.
"""

from __future__ import annotations

import re
import struct
import subprocess
import sys
from dataclasses import dataclass, field
from pathlib import Path

import capstone

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(0, str(Path(__file__).resolve().parent / "recon"))
import asmdiff  # noqa: E402
import buildcfg  # noqa: E402
from dread.names import GUESSES  # noqa: E402
from image import BASE  # noqa: E402

GET_ATTRS = 0x710009DD6C
ADD_ATTR = 0x71000934B8
ADD_FIELD = 0x7100096524
ADD_FUNCTION = 0x7100097550
CSTRID_CTOR = 0x71000003D4
CSTRID_RELEASE = 0x71000803A4  # inlined ~CStrId
GLOBAL_CSTRID = 0x7101D470E0   # g_unk_7101d470e0
EMPTY_RNT_STRING = 0x7101D58D10  # g_unk_7101d58d10, base::global::CRntString::Empty()
# Field names declared with an accessor in base/reflection/ReflectedAttributes.h.
NAMED_FIELD_NAMES = {0x7101D5A450: "base::reflection::KeyFieldName()",
                     0x7101D5A458: "base::reflection::ElementFieldName()"}
TUNABLE_REGISTRY = 0x7101D47350  # g_unk_7101d47350, the global tunable registry
ALLOC = 0x71000839A0           # allocation (size, flags)
TUNABLE_REGISTRY_CTOR = 0x710013AC14
# Out-of-line parts of value types (include/base/global/): CRntString's constructors and
# destructor, CFilePathStrId's constructor, and the hash a CName is built from.
CRNT_CTOR = 0x710007E704
CRNT_COPY = 0x710007EA60
CRNT_DTOR = 0x710007ECD4
CFP_CTOR = 0x71000166C8
GLOBAL_CFP = 0x7101D470E8      # g_unk_7101d470e8, base::global::CFilePathStrId::Empty()
HASH = 0x7100001570
RESIZE_PARAM_ATTRS = 0x710009AE5C  # ResizeParameterAttributes(fn, fn->params.count)
ENSURE_POOL = 0x710007FDB4     # what an inlined string-id constructor calls when there's no pool yet
POOL_LOOKUP = 0x71000804F8     # and the string pool's lookup and insert, which it calls
POOL_INSERT = 0x71000801E4
LIST_CTOR = 0x7100228CA0       # UnkReflList<CRntString> from an initializer list
GUARD_ACQUIRE = 0x7101238DA0   # __cxa_guard_acquire
GUARD_RELEASE = 0x7101238DB0   # __cxa_guard_release
ATEXIT = 0x7100000250          # __cxa_atexit
# The game manager's string-id table, a guarded static built by this constructor (game/UnkGameManagerIdTable.h):
# default values copy one of its slots, written as the table's member (GameManagerIdTable().field_0x<offset>).
# Only the files that use it include the header (gen_reflection.with_final_includes).
ID_TABLE_CTOR = 0x7100031894
ID_TABLE_INCLUDE = '#include "game/UnkGameManagerIdTable.h"'
ID_TABLE_HEADER = Path(__file__).resolve().parent.parent / "include" / "game" / "UnkGameManagerIdTable.h"
# A default value read from a resource type's file extensions (UnkResType::extensions, at this offset): written
# as the type's member, with base/UnkResType.h included (gen_reflection.with_final_includes).
RES_TYPE_EXTENSIONS = 0x30
RES_TYPE_INCLUDE = '#include "base/UnkResType.h"'
_id_table_members: set[int] | None = None


def id_table_slot(ctor: int, disp: int) -> str | None:
    """The id in slot `disp` (a byte offset) of the table `ctor` builds, as a member of GameManagerIdTable();
    None for another table. A slot the header has no member for stops the run: add the member
    (base::global::CStrId field_0x<offset>) to UnkGameManagerIdTable."""
    global _id_table_members
    if ctor != ID_TABLE_CTOR:
        return None
    if _id_table_members is None:
        text = ID_TABLE_HEADER.read_text(encoding="utf-8")
        _id_table_members = {int(m, 16) for m in re.findall(r"\bCStrId field_0x([0-9a-f]+);", text)}
    if disp not in _id_table_members:
        raise SystemExit(f"refl_attrs: UnkGameManagerIdTable has no member for slot {disp:#x}; add "
                         f"`base::global::CStrId field_{disp:#x};` to {ID_TABLE_HEADER.name}")
    return f"GameManagerIdTable().field_{disp:#x}"


# Value type getter -> its string-id type with an inline constructor (StrIdInline).
INLINE_IDS = {0x7100009658: "CStrId", 0x710000AD9C: "base::global::CFilePathStrId"}
# Virtual calls on a reflected function, as negative call targets: its attributes and a
# parameter's attributes (CFunction's virtual Attrs() and ParamAttrs(), slots 9 and 11).
VCALL_ATTRS = -0x48
VCALL_PARAM_ATTRS = -0x58
# Calls that are never attribute keys; any other call in key position is one.
NOT_KEYS = {GET_ATTRS, ADD_ATTR, ADD_FIELD, ADD_FUNCTION, CSTRID_CTOR, CSTRID_RELEASE, ALLOC,
            TUNABLE_REGISTRY_CTOR, CRNT_CTOR, CRNT_COPY, CRNT_DTOR, CFP_CTOR, HASH, RESIZE_PARAM_ATTRS,
            ENSURE_POOL, GUARD_ACQUIRE, POOL_LOOKUP, POOL_INSERT, LIST_CTOR}
# Value type getter -> C++ type, as in ValueType (base/reflection/ReflectedAttributes.h).
# VALUE_TYPES_DECLARED: no header declares these by address any more (UnkReflTypeOf.h is gone), so a function that
# calls one declares it as it does any other type getter; tools/gen_reflection.py's types_by_type writes the call
# by its type and drops the declaration.
VALUE_TYPES = {0x7100005178: "u32", 0x7100014768: "s32", 0x71000081E8: "const char*", 0x7100009658: "base::global::CStrId",
               0x710000ABBC: "f32", 0x710000D228: "bool",
               0x7100024504: "base::math::CVector2D", 0x71000246E4: "base::math::CVector3D",
               0x71000248C4: "base::math::CVector4D", 0x7100007F84: "base::global::CRntString",
               0x710000AD9C: "base::global::CFilePathStrId", 0x710000FD7C: "base::global::CName"}

PRELUDE = [
    '#include "base/reflection/ReflectedAttributes.h"',
    "using base::global::CStrId;",
    "using base::reflection::CClass;",
    "using base::reflection::CVariable;",
    "using base::reflection::CFunction;",
]
INT_TYPES = {1: "u8", 2: "s16", 4: "s32", 8: "s64"}  # enum-like values typed by a global descriptor
# Values kept in a guarded weak static whose function a header defines: {(the static, the static its value is read
# from or None): the value as written}. The empty and the full set of timeline layers
# (base/global/timeline/TLayers.h), the defaults of the reflected TLayers fields.
KNOWN_ENUM_STATICS = {(0x7101d57cc8, None): "base::global::timeline::NoLayers().bits",
                      (0x7101d57cb8, 0x7101d57cc8): "base::global::timeline::AllLayers().bits"}


@dataclass
class Event:
    kind: str                # "bl" or "value"
    target: int = 0          # bl
    regs: dict = field(default_factory=dict)  # bl: register facts at the call
    value: tuple = ()        # value: (kind, payload)


def c_string(s: str) -> str:
    out = []
    for ch in s:
        if ch in '"\\':
            out.append("\\" + ch)
        elif 0x20 <= ord(ch) < 0x7F:
            out.append(ch)
        else:
            out.extend(f"\\{b:03o}" for b in ch.encode("utf-8"))
    return '"' + "".join(out) + '"'


def f32_literal(bits: int) -> str | None:
    """Shortest decimal literal that reads back as these float bits; None if not finite."""
    import math
    v = struct.unpack("<f", struct.pack("<I", bits))[0]
    if not math.isfinite(v):
        return None
    for digits in range(1, 10):
        s = f"{v:.{digits}g}"
        try:
            if struct.unpack("<I", struct.pack("<f", float(s)))[0] == bits:
                break
        except OverflowError:
            continue
    s = repr(float(s))  # the shortest digits, in Python's plain or exponent style
    return s + "f"


def _key(cs: capstone.Cs, reg: int) -> str:
    """Register identity: w8/x8 -> '8'; fp registers keep their bank."""
    name = cs.reg_name(reg)
    if name in ("wzr", "xzr"):
        return "zr"
    return name[1:] if name[0] in "wx" else name


def events(orig: asmdiff.Original, addr: int) -> list[Event] | None:
    cs = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
    cs.detail = True
    page: dict[str, int] = {}
    # register -> ("imm", n) | ("str", s) | ("ptr", a) | ("global", a) | ("cls", 0) | ("count", delta)
    facts: dict[str, tuple] = {"zr": ("imm", 0), "0": ("cls", 0)}
    slot: dict[str, int] = {}  # register -> the offset it was loaded from (a virtual table slot)
    ret: dict[str, int] = {}   # register -> the call whose result it holds
    fattr: dict[str, int] = {}  # register -> offset of an attribute container in a new field
    out: list[Event] = []
    for x in cs.disasm(orig.function(addr), addr):
        m, o = x.mnemonic, x.operands
        written = {_key(cs, r) for r in x.regs_access()[1]}
        new: dict[str, tuple] = {}
        if m == "ldr" and len(o) == 2 and o[1].type == capstone.arm64.ARM64_OP_MEM and not o[1].mem.index:
            slot[_key(cs, o[0].reg)] = o[1].mem.disp
        elif m != "blr":
            for r in written:
                slot.pop(r, None)
        if m == "add" and len(o) == 3 and o[2].type == capstone.arm64.ARM64_OP_IMM \
                and ret.get(_key(cs, o[1].reg)) == ADD_FIELD:
            fattr[_key(cs, o[0].reg)] = o[2].imm
        elif m == "mov" and len(o) == 2 and o[1].type == capstone.arm64.ARM64_OP_REG and _key(cs, o[1].reg) in fattr:
            fattr[_key(cs, o[0].reg)] = fattr[_key(cs, o[1].reg)]
        elif m not in ("bl", "blr"):
            for r in written:
                fattr.pop(r, None)
        if m == "mov" and len(o) == 2 and o[1].type == capstone.arm64.ARM64_OP_REG and _key(cs, o[1].reg) in ret:
            ret[_key(cs, o[0].reg)] = ret[_key(cs, o[1].reg)]
        elif m not in ("bl", "blr"):
            for r in written:
                ret.pop(r, None)
        if m == "adrp":
            page[_key(cs, o[0].reg)] = o[1].imm
        elif m == "add" and len(o) == 3 and _key(cs, o[1].reg) in page and o[2].type == capstone.arm64.ARM64_OP_IMM:
            a = page[_key(cs, o[1].reg)] + o[2].imm
            s = orig.img.cstring(a - BASE)
            new[_key(cs, o[0].reg)] = ("str", s) if s is not None else ("addr", a)
        elif m == "add" and len(o) == 3 and o[2].type == capstone.arm64.ARM64_OP_IMM \
                and facts.get(_key(cs, o[1].reg), ("",))[0] == "global" and not o[2].shift.type:
            # An address inside the object a global points to (only passed to calls).
            new[_key(cs, o[0].reg)] = ("gaddr", (facts[_key(cs, o[1].reg)][1], o[2].imm))
        elif m == "add" and len(o) == 3 and o[2].type == capstone.arm64.ARM64_OP_IMM \
                and facts.get(_key(cs, o[1].reg), ("",))[0] == "pfield" and not o[2].shift.type:
            # The same for a pointer member of a global object.
            new[_key(cs, o[0].reg)] = ("gaddr", (facts[_key(cs, o[1].reg)][1], o[2].imm))
        elif m in ("add", "sub") and len(o) == 3 and o[2].type == capstone.arm64.ARM64_OP_IMM \
                and facts.get(_key(cs, o[1].reg), ("",))[0] in ("imm", "count") and not o[2].shift.type:
            kind, v = facts[_key(cs, o[1].reg)]
            v = v + o[2].imm if m == "add" else v - o[2].imm
            new[_key(cs, o[0].reg)] = (kind, v & (2**64 - 1) if kind == "imm" else v)
        elif m == "ldr" and len(o) == 2 and o[1].type == capstone.arm64.ARM64_OP_MEM:
            base = _key(cs, o[1].mem.base)
            if base in page:
                target = orig.img.pointer(page[base] + o[1].mem.disp - BASE)
                if target is not None:
                    new[_key(cs, o[0].reg)] = ("ptr", BASE + target)
            elif facts.get(base) == ("cls", 0) and o[1].mem.disp == 0x120 and cs.reg_name(o[0].reg)[0] == "w":
                new[_key(cs, o[0].reg)] = ("count", 0)
            elif facts.get(base, ("",))[0] == "ptr" and o[1].mem.disp == 0:
                new[_key(cs, o[0].reg)] = ("global", facts[base][1])
            elif facts.get(base, ("",))[0] == "ptr" and o[1].mem.disp > 0 and o[1].mem.disp % 8 == 0 \
                    and cs.reg_name(o[0].reg)[0] == "x":
                # A pointer member of a global object.
                new[_key(cs, o[0].reg)] = ("pfield", (facts[base][1], o[1].mem.disp))
            elif facts.get(base, ("",))[0] == "pfield" and o[1].mem.disp == 0:
                new[_key(cs, o[0].reg)] = ("gfield", facts[base][1])
        elif m in ("mov", "movz", "orr") and o[-1].type == capstone.arm64.ARM64_OP_IMM \
                and (m != "orr" or _key(cs, o[1].reg) == "zr"):
            mask = 0xFFFFFFFF if cs.reg_name(o[0].reg)[0] == "w" else 0xFFFFFFFFFFFFFFFF
            new[_key(cs, o[0].reg)] = ("imm", o[-1].imm & mask)
        elif m == "mov" and len(o) == 2 and o[1].type == capstone.arm64.ARM64_OP_REG:
            src = facts.get(_key(cs, o[1].reg))
            if src:
                new[_key(cs, o[0].reg)] = src
        elif m == "movk":
            prev = facts.get(_key(cs, o[0].reg))
            if prev and prev[0] == "imm":
                shift = o[1].shift.value if o[1].shift.type else 0
                new[_key(cs, o[0].reg)] = ("imm", (prev[1] & ~(0xFFFF << shift)) | (o[1].imm << shift))
        elif m == "fmov" and o[1].type == capstone.arm64.ARM64_OP_FP:
            new[_key(cs, o[0].reg)] = ("fimm", o[1].fp)
        elif m in ("str", "strb", "strh", "stur", "sturb", "sturh") and \
                cs.reg_name(o[1].mem.base) in ("sp", "x29", "fp"):
            fact = facts.get(_key(cs, o[0].reg))
            if fact and fact[0] != "gaddr":
                width = {"strb": 1, "sturb": 1, "strh": 2, "sturh": 2}.get(m)
                if width is None:
                    width = 8 if cs.reg_name(o[0].reg)[0] in "xd" else 4
                out.append(Event("value", value=(fact[0], fact[1], width)))
        elif m in ("ldrb", "strb") and o[1].type == capstone.arm64.ARM64_OP_MEM and o[1].mem.disp == 0 \
                and facts.get(_key(cs, o[1].mem.base), ("",))[0] == "ptr":
            # Run-once flag (a global bool): test, then set to 1.
            g = facts[_key(cs, o[1].mem.base)][1]
            if m == "ldrb":
                out.append(Event("value", value=("flagtest", g, 1)))
            elif facts.get(_key(cs, o[0].reg)) == ("imm", 1):
                out.append(Event("value", value=("flagset", g, 1)))
        elif m == "cbz" and cs.reg_name(o[0].reg) == "x0" and not any(e.kind == "bl" for e in out):
            out.append(Event("value", value=("nullcheck", 0, 8)))
        elif m == "strh" and o[1].type == capstone.arm64.ARM64_OP_MEM and o[1].mem.disp == 0xb2 \
                and cs.reg_name(o[1].mem.base) not in ("sp", "x29", "fp") \
                and facts.get(_key(cs, o[0].reg), ("",))[0] == "imm":
            # A reflected function's two byte flags at +0xb2, set in one store (result_flags).
            out.append(Event("value", value=("u16store", (0xb2, facts[_key(cs, o[0].reg)][1] & 0xFFFF), 2)))
        elif m == "str" and o[1].type == capstone.arm64.ARM64_OP_MEM \
                and cs.reg_name(o[1].mem.base) not in ("sp", "x29", "fp") \
                and facts.get(_key(cs, o[0].reg), ("",))[0] == "ptr":
            out.append(Event("value", value=("ptrstore", (o[1].mem.disp, facts[_key(cs, o[0].reg)][1]), 8)))
        elif m == "stp" and o[2].type == capstone.arm64.ARM64_OP_MEM \
                and cs.reg_name(o[2].mem.base) not in ("sp", "x29", "fp") \
                and facts.get(_key(cs, o[0].reg), ("",))[0] == "ptr":
            out.append(Event("value", value=("ptrstore", (o[2].mem.disp, facts[_key(cs, o[0].reg)][1]), 8)))
        elif m == "stp" and cs.reg_name(o[2].mem.base) in ("sp", "x29", "fp"):
            # The type half of a value ref, when it is a global descriptor.
            fact = facts.get(_key(cs, o[0].reg))
            if fact and fact[0] == "ptr":
                out.append(Event("value", value=("reftype", fact[1], 8)))
            elif fact and fact[0] == "imm" and facts.get(_key(cs, o[1].reg), ("",))[0] == "imm":
                # A 16-byte value stored as two immediates (CVector4D).
                width = 8 if cs.reg_name(o[0].reg)[0] == "x" else 4
                for r in o[:2]:
                    out.append(Event("value", value=("imm", facts[_key(cs, r.reg)][1], width)))
        elif m == "bl" or (m == "blr" and slot.get(_key(cs, o[0].reg)) in (0x48, 0x58)):
            target = o[0].imm if m == "bl" else -slot[_key(cs, o[0].reg)]
            regs = dict(facts)
            if "0" in ret:
                regs["ret0"] = ("ret", ret["0"])  # x0 holds the result of an earlier call
            if "0" in fattr:
                regs["attroff"] = ("off", fattr["0"])  # x0 points into a new field
            out.append(Event("bl", target=target, regs=regs))
            for r in [str(i) for i in range(19)] + ["s0", "d0"]:
                facts.pop(r, None)
                page.pop(r, None)
                slot.pop(r, None)
                ret.pop(r, None)
                fattr.pop(r, None)
            ret["0"] = target
            continue
        elif m == "ret":
            out.append(Event("ret"))
        elif m in ("b", "br", "blr"):
            if m != "b":
                return None
        for r in written:
            facts.pop(r, None)
            if m != "adrp":
                page.pop(r, None)
        facts.update(new)
        facts["zr"] = ("imm", 0)
    return out


# A reflected function's two byte flags (CFunction::returns_reference at +0xb2 and returns_const at +0xb3, which a
# registration sets in one 16-bit store), and the word a registration macro takes for them
# (base::reflection::ResultPassing, base/reflection/ReflectedFields.h).
RESULT_WORDS = {(False, False): "ByValue", (False, True): "ByConstValue",
                (True, False): "ByReference", (True, True): "ByConstReference"}


def result_flags(value: int) -> tuple[bool, bool] | None:
    """(returns_reference, returns_const) of the 16-bit value stored at CFunction+0xb2; None when a byte of it is
    neither 0 nor 1 (not two bools)."""
    low, high = value & 0xFF, value >> 8 & 0xFF
    if value >> 16 or low > 1 or high > 1:
        return None
    return bool(low), bool(high)


def invoker_declaration(addr: int) -> str:
    """The declaration of the invoker at `addr` a registration stores (CFunction::invoker): a
    base::reflection::FunctionInvoker, the signature CFunction::Invoke calls it with."""
    return (f"base::reflection::CTypedValue fn_{addr:x}(void* data, void* object, "
            f"base::reflection::FunctionArguments* args);")


def result_statements(value: int, indent: str) -> list[str] | None:
    """The two statements that set a reflected function's flags from the stored 16-bit `value`, or None."""
    flags = result_flags(value)
    if flags is None:
        return None
    return [f"{indent}fn->returns_reference = {str(flags[0]).lower()};",
            f"{indent}fn->returns_const = {str(flags[1]).lower()};"]


def signed(v: int, width: int) -> int:
    v &= (1 << (8 * width)) - 1
    return v - (1 << (8 * width)) if v >> (8 * width - 1) else v


def index_expr(fact: tuple | None) -> str | None:
    """An AddField function index: -1 or a position relative to the class's function count."""
    if fact == ("imm", 2**64 - 1):
        return "-1"
    if fact and fact[0] == "count" and fact[1] < 0:
        return f"cls->m_functions.size() - {-fact[1]}"
    return None


def value_expr(type_name: str, vals: list[tuple]) -> str | None:
    """C++ expression for a stored attribute value, or None."""
    if type_name == "base::math::CVector4D":
        # Two 8-byte stores (x and y, z and w).
        if len(vals) != 2 or any(v[0] != "imm" or v[2] != 8 for v in vals):
            return None
        bits = [b for v in vals for b in (v[1] & 0xFFFFFFFF, v[1] >> 32)]
        parts = [f32_literal(b) for b in bits]
        if None in parts:
            return None
        return f"{type_name}{{{', '.join(parts)}}}"
    if type_name == "base::global::CFilePathStrId":
        if vals == [("global", GLOBAL_CFP, 8)]:
            return "base::global::CFilePathStrId(base::global::CFilePathStrId::Empty())"
        return None
    if type_name in ("base::math::CVector2D", "base::math::CVector3D"):
        # Components stored as immediates: x and y as one 8-byte store, z as a 4-byte one.
        wide = [v[1] for v in vals if v[0] == "imm" and v[2] == 8]
        narrow = [v[1] for v in vals if v[0] == "imm" and v[2] == 4]
        if len(wide) != 1 or len(vals) != 1 + (type_name.endswith("3D")) \
                or len(narrow) != (1 if type_name.endswith("3D") else 0):
            return None
        bits = [wide[0] & 0xFFFFFFFF, wide[0] >> 32] + [n & 0xFFFFFFFF for n in narrow]
        parts = [f32_literal(b) for b in bits]
        if None in parts:
            return None
        return f"{type_name}{{{', '.join(parts)}}}"
    stores = [v for v in vals if v[0] in ("imm", "str", "global", "fimm", "gfield")]
    if len(stores) != 1:
        return None
    kind, payload, width = stores[0]
    if type_name == "const char*" and kind == "str" and width == 8:
        return c_string(payload)
    if type_name == "base::global::CStrId" and kind == "global" and width == 8:
        # A copy of a global CStrId: the empty id (base/global/CStrId.h) by name.
        return "CStrId(CStrId::Empty())" if payload == GLOBAL_CSTRID else f"CStrId(g_unk_{payload:x})"
    if type_name == "base::global::CName" and kind == "imm" and width == 8:
        return f"base::global::CName(base::global::PrecomputedHash{{}}, {payload:#x}u)"
    if type_name == "base::global::CStrId" and kind == "gfield" and width == 8:
        if payload[1] == RES_TYPE_EXTENSIONS:
            # A resource type's first file extension (base/UnkResType.h).
            return f"CStrId(g_unk_{payload[0]:x}.extensions[0])"
        # A CStrId that a global object points to (its pointer array, indexed by offset).
        return f"CStrId(*g_unk_{payload[0]:x}[{payload[1] // 8}])"
    if type_name == "bool" and kind == "imm" and width == 1 and payload in (0, 1):
        return "true" if payload else "false"
    if type_name == "u32" and kind == "imm" and width == 4:
        return f"{payload & 0xFFFFFFFF:#x}u"
    if type_name == "s32" and kind == "imm" and width == 4:
        return str(signed(payload, 4))
    if type_name == "f32" and width == 4:
        if kind == "imm":
            return f32_literal(payload & 0xFFFFFFFF)
        if kind == "fimm":
            return f32_literal(struct.unpack("<I", struct.pack("<f", payload))[0])
    return None


def parse(orig: asmdiff.Original, addr: int, class_getters: set[int]) -> tuple[list[str], str] | None:
    """(extra declarations, definition) for one x3/x4 function, or None if the shape is unknown."""
    evs = events(orig, addr)
    if not evs:
        return None
    # Code after the first return that initialises a guarded static (the string pool an inlined
    # string-id constructor creates on first use) repeats nothing the statements need.
    rets = [k for k, e in enumerate(evs) if e.kind == "ret"]
    # The objects constructed there: object address -> constructor (the id table, id_table_slot).
    statics: dict[int, int] = {}
    statics_seen = False  # a guarded static is initialised after the first return
    flag_reads: set[int] = set()
    if rets and any(e.kind == "bl" and e.target == GUARD_ACQUIRE for e in evs[rets[0]:]):
        statics_seen = True
        statics = {e.regs["0"][1]: e.target for e in evs[rets[0]:] if e.kind == "bl"
                   and e.target not in (GUARD_ACQUIRE, GUARD_RELEASE, ATEXIT) and e.regs.get("0", ("",))[0] == "ptr"}
        # Byte reads of a guarded static there: the source of an enum default's complement.
        flag_reads = {e.value[1] for e in evs[rets[0]:] if e.kind == "value" and e.value[0] == "flagtest"}
        evs = evs[:rets[0]]
    evs = [e for e in evs if e.kind != "ret"]
    decls: list[str] = []
    body: list[str] = []
    i = 0
    n = len(evs)

    def next_bl(j: int) -> tuple[int, list[tuple]]:
        """Index of the next call at or after j, and the values stored before it."""
        vals = []
        while j < n and evs[j].kind != "bl":
            vals.append(evs[j].value)
            j += 1
        return j, vals

    def is_key(j: int) -> bool:
        return j < n and evs[j].kind == "bl" and evs[j].target > 0 and evs[j].target not in NOT_KEYS \
            and evs[j].target not in VALUE_TYPES and evs[j].target not in class_getters

    def attribute(j: int, target: str) -> tuple[int, str] | None:
        """KEY call at j, its value, the value type getter and the insert."""
        j, vals = next_bl(j)
        if vals or not is_key(j):
            return None
        key = evs[j].target
        decls.append(f"const base::reflection::AttributeKey& fn_{key:x}();")
        j, vals = next_bl(j + 1)
        if j >= n:
            return None
        if evs[j].target == ADD_ATTR:
            # Integer (enum) value typed by a global descriptor: no getter call.
            stores = [v for v in vals if v[0] == "imm"]
            types = [v[1] for v in vals if v[0] == "reftype"]
            held = [v[1] for v in vals if v[0] == "global" and v[2] == 4]
            if len(types) == 1 and len(held) == 1 and len(vals) == 2 and statics_seen:
                # A value kept in a guarded weak static (zero, or the complement of another's
                # low byte when the cold tail reads one).
                src = sorted(flag_reads - {held[0]})
                if len(src) > 1:
                    return None
                get = KNOWN_ENUM_STATICS.get((held[0], src[0] if src else None)) or (
                    f"base::reflection::refl_GetEnumNot8<{held[0]:#x}, {src[0]:#x}>()" if src
                    else f"base::reflection::refl_GetZeroValue<{held[0]:#x}>()")
                decls.append(f"extern base::reflection::CType g_unk_{types[0]:x};")
                return j + 1, f"    {target}Add<s32>(fn_{key:x}(), &g_unk_{types[0]:x}, s32({get}));"
            if len(types) != 1 or len(stores) != 1 or len(vals) != 2 or stores[0][2] not in INT_TYPES:
                return None
            width = stores[0][2]
            decls.append(f"extern base::reflection::CType g_unk_{types[0]:x};")
            return j + 1, (f"    {target}Add<{INT_TYPES[width]}>(fn_{key:x}(), &g_unk_{types[0]:x}, "
                           f"{signed(stores[0][1], width)});")
        if evs[j].target == CRNT_CTOR and not vals:
            # A list of strings: the initializer list's CRntStrings, the list, then the value.
            k, strs = j, []
            while k < n and evs[k].kind == "bl" and evs[k].target == CRNT_CTOR \
                    and evs[k].regs.get("1", ("",))[0] == "str":
                strs.append(evs[k].regs["1"][1])
                k, after = next_bl(k + 1)
                if after:
                    break
            if k < n and evs[k].target == LIST_CTOR and not after:
                regs = evs[k].regs
                if regs.get("2") != ("imm", len(strs)) or regs.get("4") != ("imm", 0) \
                        or regs.get("3", ("",))[0] != "imm" or regs.get("5", ("",))[0] != "imm":
                    return None
                k, vals = next_bl(k + 1)
                if k >= n or evs[k].target != ADD_ATTR or len(vals) != 4 or vals[0][0] != "imm" \
                        or vals[0][2] != 4 or vals[1:3] != [("imm", 0, 8)] * 2 or vals[3][0] != "reftype":
                    return None
                desc = vals[3][1]
                decls.append(f"extern base::reflection::CType g_unk_{desc:x};")
                items = ", ".join(c_string(x) for x in strs)
                k += 1
                # The list's and the strings' destructors.
                while k < n and ((evs[k].kind == "bl" and evs[k].target in (CRNT_DTOR, VCALL_ATTRS))
                                 or (evs[k].kind == "value" and evs[k].value == ("imm", 0, 4))):
                    k += 1
                return k, (f"    {target}Add(fn_{key:x}(), &g_unk_{desc:x}, base::reflection::UnkReflStringList("
                           f"{vals[0][1] & 0xFFFFFFFF:#x}, base::reflection::UnkReflList<base::global::CRntString>("
                           f"{{{items}}}, {regs['3'][1]:#x}, nullptr, {regs['5'][1]:#x})));")
        if evs[j].target in (CRNT_CTOR, CRNT_COPY, CFP_CTOR, HASH):
            return object_value(j, vals, key, target)
        if evs[j].target not in VALUE_TYPES and evs[j].target not in NOT_KEYS \
                and evs[j].target not in class_getters:
            # Integer (enum) value typed by its own type getter.
            getter = evs[j].target
            stores = [v for v in vals if v[0] == "imm"]
            if len(stores) != 1 or len(vals) != 1 or stores[0][2] not in INT_TYPES:
                return None
            width = stores[0][2]
            k, after = next_bl(j + 1)
            if k >= n or evs[k].target != ADD_ATTR or after:
                return None
            decls.append(f"const base::reflection::CType* fn_{getter:x}();")
            return k + 1, (f"    {target}Add<{INT_TYPES[width]}>(fn_{key:x}(), fn_{getter:x}(), "
                           f"{signed(stores[0][1], width)});")
        if evs[j].target == ENSURE_POOL and vals == [("imm", 0, 8)]:
            # A string id with its constructor inlined: data = nullptr, the pool check (creating
            # the pool on first use), for a non-empty literal the hash, lookup and insert, then
            # the pool's empty string if nothing was found.
            text, flag = "", "true"
            j, vals = next_bl(j + 1)
            if j < n and not vals and evs[j].target == HASH:
                s, length = evs[j].regs.get("0"), evs[j].regs.get("1")
                if not s or s[0] != "str" or length != ("imm", len(s[1].encode("utf-8"))) or not s[1]:
                    return None
                j, vals = next_bl(j + 1)
                if j >= n or vals or evs[j].target != POOL_LOOKUP:
                    return None
                j, vals = next_bl(j + 1)
                if j >= n or vals or evs[j].target != POOL_INSERT or evs[j].regs.get("2") != s \
                        or evs[j].regs.get("4") not in (("imm", 0), ("imm", 1)):
                    return None
                text, flag = s[1], "true" if evs[j].regs["4"][1] else "false"
                j, vals = next_bl(j + 1)
            if j >= n or vals or evs[j].target not in INLINE_IDS:
                return None
            type_name = VALUE_TYPES[evs[j].target]
            expr = f"{INLINE_IDS[evs[j].target]}(base::global::StrIdInline{{}}, {c_string(text)}, {flag})"
        elif evs[j].target == CSTRID_CTOR:
            s = evs[j].regs.get("1")
            if vals or not s or s[0] != "str" or evs[j].regs.get("2") != ("imm", 1):
                return None
            expr, type_name = f"CStrId({c_string(s[1])}, true)", "base::global::CStrId"
            j, vals = next_bl(j + 1)
            if j >= n or evs[j].target != 0x7100009658:
                return None
        elif VALUE_TYPES.get(evs[j].target) == "base::global::CStrId" and len(vals) == 1 \
                and vals[0][0] == "pfield" and vals[0][2] == 8 and vals[0][1][0] in statics:
            # A copy of an id in the string-id table built on first use.
            type_name = "base::global::CStrId"
            base, disp = vals[0][1]
            slot = id_table_slot(statics[base], disp)
            if slot is None:
                return None
            expr = f"CStrId({slot})"
        else:
            type_name = VALUE_TYPES.get(evs[j].target)
            expr = value_expr(type_name, vals) if type_name else None
            if expr and ".extensions[0]" in expr:
                decls.extend([f"extern const UnkResType g_unk_{v[1][0]:x};" for v in vals if v[0] == "gfield"])
            elif expr and "[" in expr:
                decls.extend([f"extern CStrId* g_unk_{v[1][0]:x}[];" for v in vals if v[0] == "gfield"])
            elif expr and expr.startswith("CStrId(g_unk_") and vals[0][1] != GLOBAL_CSTRID:
                decls.append(f"extern CStrId g_unk_{vals[0][1]:x};")
        if expr is None:
            return None
        j, vals = next_bl(j + 1)
        if j >= n or evs[j].target != ADD_ATTR or vals:
            return None
        type_arg = "CStrId" if type_name == "base::global::CStrId" else type_name
        return j + 1, f"    {target}Add<{type_arg}>(fn_{key:x}(), {expr});"

    def object_value(j: int, vals: list[tuple], key: int, target: str) -> tuple[int, str] | None:
        """A value built by an out-of-line call at j (CRntString, CFilePathStrId, CName)."""
        t, regs = evs[j].target, evs[j].regs
        if vals:
            return None
        s = regs.get("1")
        if t == CRNT_CTOR and s and s[0] == "str":
            type_name, expr = "base::global::CRntString", f"base::global::CRntString({c_string(s[1])})"
        elif t == CRNT_COPY and s == ("gaddr", (GLOBAL_CSTRID, 0x10)):
            type_name, expr = "base::global::CRntString", "base::global::CRntString(refl_GlobalRntString())"
        elif t == CRNT_COPY and s and s[0] == "gaddr" and isinstance(s[1][0], tuple) and s[1][1] == 0x10 \
                and s[1][0][0] in statics:
            # The same from an id in the string-id table built on first use.
            base, disp = s[1][0]
            slot = id_table_slot(statics[base], disp)
            if slot is None:
                return None
            type_name = "base::global::CRntString"
            expr = f"base::global::CRntString(base::reflection::refl_RntStringOf({slot}))"
        elif t == CRNT_COPY and s == ("ptr", EMPTY_RNT_STRING):
            type_name, expr = "base::global::CRntString", "base::global::CRntString(base::global::CRntString::Empty())"
        elif t == CRNT_COPY and s and s[0] == "ptr":
            decls.append(f"extern base::global::CRntString g_unk_{s[1]:x};")
            type_name, expr = "base::global::CRntString", f"base::global::CRntString(g_unk_{s[1]:x})"
        elif t == CFP_CTOR and s and s[0] == "str" and regs.get("2") == ("imm", 1):
            type_name, expr = "base::global::CFilePathStrId", f"base::global::CFilePathStrId({c_string(s[1])}, true)"
        elif t == HASH and regs.get("0", ("",))[0] == "str" \
                and regs.get("1") == ("imm", len(regs["0"][1].encode("utf-8"))):
            type_name, expr = "base::global::CName", f"base::global::CName({c_string(regs['0'][1])})"
        else:
            return None
        getter = [g for g, nm in VALUE_TYPES.items() if nm == type_name][0]
        j, vals = next_bl(j + 1)
        if j >= n or vals or evs[j].target != getter:
            return None
        j, vals = next_bl(j + 1)
        if j >= n or vals or evs[j].target != ADD_ATTR:
            return None
        j += 1
        if type_name == "base::global::CRntString":
            if j >= n or evs[j].kind != "bl" or evs[j].target != CRNT_DTOR:
                return None
            j += 1
        return j, f"    {target}Add<{type_name}>(fn_{key:x}(), {expr});"

    def skip_release(j: int) -> int:
        """Skip the release calls of inlined ~CStrId (and nothing else)."""
        while j < n and evs[j].kind == "bl" and evs[j].target == CSTRID_RELEASE:
            j += 1
        return j

    def function_attrs(k: int) -> tuple[int, list[str]] | None:
        """Attributes of a reflected function and of its parameters, after its initialiser."""
        lines: list[str] = []
        while True:
            j = skip_release(k)
            jb, vals = next_bl(j)
            if jb >= n or vals:
                return k, lines
            t = evs[jb].target
            if t == VCALL_ATTRS:
                r = attribute(jb + 1, "fn->Attrs()->")
            elif t == VCALL_PARAM_ATTRS and evs[jb].regs.get("1", ("",))[0] == "imm":
                r = attribute(jb + 1, f"fn->ParamAttrs({evs[jb].regs['1'][1]})->")
            elif t == RESIZE_PARAM_ATTRS:
                r = jb + 1, "    ResizeParameterAttributes(fn, fn->params.count);"
            elif t > 0 and evs[jb].regs.get("ret0") == ("ret", ADD_FUNCTION) and t not in NOT_KEYS \
                    and t not in VALUE_TYPES and t not in class_getters:
                # A call that takes the function (e.g. one that adds a parameter type).
                decls.append(f"void fn_{t:x}(CFunction* fn);")
                r = jb + 1, f"    fn_{t:x}(fn);"
            else:
                return k, lines
            if r is None:
                return None
            k, line = r
            lines.append("    " + line)

    def function(j: int) -> tuple[int, list[str]] | None:
        """fn = AddReflectedFunction(cls, CStrId(name)); then an inline or an out-of-line initialiser."""
        s = evs[j].regs.get("1")
        if not s or s[0] != "str" or evs[j].regs.get("2") != ("imm", 1):
            return None
        name = c_string(s[1])
        j, vals = next_bl(j + 1)
        if vals or evs[j].target != ADD_FUNCTION:
            return None
        k, vals = next_bl(skip_release(j + 1))
        if vals or k >= n:
            return None
        head = f"    if (CFunction* fn = AddReflectedFunction(cls, CStrId({name}, true)))"
        if evs[k].target == CSTRID_CTOR:
            # Inline initialiser (getters): name, return type, invoker.
            if evs[k].regs.get("1") != s or evs[k].regs.get("2") != ("imm", 1):
                return None
            def take_values(k: int) -> int:
                # The initialiser's stores, up to the next call or to a global CStrId load, which
                # starts the next statement (a field named by a global id).
                while k < n and evs[k].kind == "value" and evs[k].value[0] != "global":
                    stores.append(evs[k].value)
                    k += 1
                return k

            stores: list[tuple] = []
            k = take_values(skip_release(k + 1))
            # The moved-from temporary is left as &pool->empty (0x10 when there is no pool).
            stores = [v for v in stores if v != ("imm", 0x10, 8)]
            ret_global = [v[1][1] for v in stores if v[0] == "ptrstore" and v[1][0] == 0x38]
            if ret_global:
                # Return type from a global descriptor (e.g. void): no getter call.
                decls.append(f"extern base::reflection::CType g_unk_{ret_global[0]:x};")
                ret_expr = f"&g_unk_{ret_global[0]:x}"
                stores = [v for v in stores if v[0] != "ptrstore" or v[1][0] != 0x38]
            else:
                if stores or k >= n or evs[k].kind != "bl" or evs[k].target in NOT_KEYS:
                    return None
                ret_getter = evs[k].target
                ret = "base::reflection::CClass" if ret_getter in class_getters else "base::reflection::CType"
                decls.append(f"const {ret}* fn_{ret_getter:x}();")   # a value type's too (VALUE_TYPES_DECLARED)
                ret_expr = f"fn_{ret_getter:x}()"
                k = take_values(k + 1)
            flags = [v[1][1] for v in stores if v[0] == "u16store"]
            stores = [v for v in stores if v[0] != "u16store"]
            invoker = [v[1][1] for v in stores if v[0] == "ptrstore" and v[1][0] == 0x48]
            result = result_statements(flags[0] if flags else 0, "        ")
            if len(invoker) != 1 or len(stores) != 1 or len(flags) > 1 or result is None:
                return None
            decls.append(invoker_declaration(invoker[0]))
            r = function_attrs(k)
            if r is None:
                return None
            k, extra = r
            return k, [head + " {",
                       f"        fn->name.ReleaseAndTake(base::global::CStrId({name}, true));",
                       f"        fn->return_type = {ret_expr};",
                       *result,
                       "        fn->invoker_data = nullptr;",
                       f"        fn->invoker = &fn_{invoker[0]:x};",
                       *extra,
                       "    }"]
        # Out-of-line initialiser (setters): init(fn, name).
        if evs[k].regs.get("1") != s or evs[k].target in NOT_KEYS:
            return None
        init = evs[k].target
        decls.append(f"void fn_{init:x}(CFunction* fn, const char* name);")
        r = function_attrs(k + 1)
        if r is None:
            return None
        k, extra = r
        if not extra:
            return k, [head, f"        fn_{init:x}(fn, {name});"]
        return k, [head + " {", f"        fn_{init:x}(fn, {name});", *extra, "    }"]

    def field(j: int, name_expr: str) -> int | None:
        """AddField at j (or the field's type getter, then AddField) and the field's attributes."""
        nonlocal fields
        if evs[j].target == ADD_FIELD:
            t = evs[j].regs.get("2")
            if not t or t[0] != "ptr":
                return None
            decls.append(f"extern base::reflection::CType g_unk_{t[1]:x};")
            type_expr = f"&g_unk_{t[1]:x}"
        else:
            type_getter = evs[j].target
            if type_getter in NOT_KEYS:
                return None
            ret = "base::reflection::CClass" if type_getter in class_getters else "base::reflection::CType"
            decls.append(f"const {ret}* fn_{type_getter:x}();")   # a value type's too (VALUE_TYPES_DECLARED)
            type_expr = f"fn_{type_getter:x}()"
            j, vals = next_bl(j + 1)
            if j >= n or vals or evs[j].target != ADD_FIELD:
                return None
        regs = evs[j].regs
        off = regs.get("3")
        index = [index_expr(regs.get(r)) for r in ("4", "5")]
        if not off or off[0] != "imm" or None in index:
            return None
        var = f"field{fields}"
        fields += 1
        body.append(f"    CVariable* {var} = AddReflectedField(cls, {name_expr}, "
                    f"{type_expr}, {off[1]:#x}, {index[0]}, {index[1]});")
        i = j + 1
        while True:
            k = skip_release(i)
            kb, kvals = next_bl(k)
            if kvals or not is_key(kb):
                return k
            r = attribute(k, f"{var}->attrs.")
            if r is None:
                return None
            i, line = r
            # The field's element attributes (+0x70) instead of its own (+0x38).
            off = [e.regs.get("attroff") for e in evs[k:i] if e.kind == "bl" and e.target == ADD_ATTR]
            if off == [("off", 0x70)]:
                line = line.replace(f"{var}->attrs.", f"{var}->element_attrs.", 1)
            elif off not in ([("off", 0x38)], [None]):
                return None
            body.append(line)

    fields = 0
    # Optional run-once prologue: if (flag) return; flag = true; if (!cls) return;
    head = [e.value for e in evs[:3] if e.kind == "value"]
    if head and head[0][0] == "flagtest":
        g = head[0][1]
        if head != [("flagtest", g, 1), ("flagset", g, 1), ("nullcheck", 0, 8)]:
            return None
        decls.append(f"extern bool g_unk_{g:x};")
        body += [f"    if (g_unk_{g:x})", "        return;", f"    g_unk_{g:x} = true;",
                 "    if (!cls)", "        return;"]
        i = 3
    while True:
        i = skip_release(i)
        if i >= n:
            break
        j, vals = next_bl(i)
        if j >= n:
            return None
        # A field named by a global CStrId (copied into AddField's argument) starts with the load
        # of that global; anything else must start with a call.
        global_name = None
        if vals:
            if len(vals) != 1 or vals[0][0] != "global" or vals[0][2] != 8 or evs[j].target == CSTRID_CTOR:
                return None
            global_name = vals[0][1]
        if global_name in NAMED_FIELD_NAMES:
            r = field(j, NAMED_FIELD_NAMES[global_name])
            if r is None:
                return None
            i = r
        elif global_name is not None:
            decls.append(f"extern base::global::CStrId g_unk_{global_name:x};")
            r = field(j, f"g_unk_{global_name:x}")
            if r is None:
                return None
            i = r
        elif evs[j].target == HASH and evs[j].regs.get("0", ("",))[0] == "str" \
                and evs[j].regs.get("1") == ("imm", len(evs[j].regs["0"][1].encode("utf-8"))):
            # A call on the field named by a hash (e.g. setting a getter-backed field's function
            # index): fn_X(refl_FindField(cls, CName(name)), index).
            name = evs[j].regs["0"][1]
            k, vals = next_bl(j + 1)
            index = index_expr(evs[k].regs.get("1")) if k < n else None
            if vals or k >= n or evs[k].target in NOT_KEYS or evs[k].target <= 0 or index is None:
                return None
            decls.append(f"void fn_{evs[k].target:x}(CVariable* field, u64 index);")
            body.append(f"    fn_{evs[k].target:x}(base::reflection::refl_FindField(cls, "
                        f"base::global::CName({c_string(name)})), {index});")
            i = k + 1
        elif evs[j].target == GET_ATTRS:
            r = attribute(j + 1, "TypeAttributes(cls)->")
            if r is None:
                return None
            i, line = r
            body.append(line)
        elif evs[j].target == CSTRID_CTOR and (lambda k: k < n and evs[k].target == ADD_FUNCTION)(next_bl(j + 1)[0]):
            r = function(j)
            if r is None:
                return None
            i, lines = r
            body += lines
        elif evs[j].target == CSTRID_CTOR:
            s = evs[j].regs.get("1")
            if not s or s[0] != "str" or evs[j].regs.get("2") != ("imm", 1):
                return None
            j, vals = next_bl(j + 1)
            if j >= n or vals or evs[j].target == CSTRID_CTOR:
                return None
            r = field(j, f"CStrId({c_string(s[1])}, true)")
            if r is None:
                return None
            i = r
        elif evs[j].target == ALLOC:
            # Tunable registration: create the global registry on first use, then register.
            regs = evs[j].regs
            size, flags = regs.get("0"), regs.get("1")
            slot = [v[1] for v in regs.values() if v[0] == "global"]
            if not size or size[0] != "imm" or not flags or flags[0] != "imm" or len(slot) != 1:
                return None
            j, vals = next_bl(j + 1)
            if j >= n or vals or evs[j].target != TUNABLE_REGISTRY_CTOR:
                return None
            j, vals = next_bl(j + 1)
            if j >= n or vals:
                return None
            regs = evs[j].regs
            obj, name = regs.get("1"), regs.get("2")
            if not obj or obj[0] != "ptr" or not name or name[0] != "str":
                return None
            register = evs[j].target
            # The registration is the manager's function for this tunable's class, one copy per class
            # (base::refl_RegisterNamed in base/UnkNamedRegistry.h, which src/clones/ instantiates): it files the
            # tunable under "<category>|<short class name>" and returns it.
            decls += [f"extern base::tunable::CTunable g_unk_{obj[1]:x};",
                      f"base::tunable::CTunable* fn_{register:x}(base::tunable::CTunableManager* manager, "
                      "base::tunable::CTunable* tunable, const char* category);"]
            if (slot[0], size[1], flags[1]) == (TUNABLE_REGISTRY, 0x58, 0x3f):
                # The global manager, created on first use (base/tunable/CTunableManager.h).
                body += [f"    fn_{register:x}(base::tunable::TunableManager(), &g_unk_{obj[1]:x}, {c_string(name[1])});"]
            else:
                decls.insert(-2, f"extern base::tunable::CTunableManager* g_unk_{slot[0]:x};")
                body += [f"    base::tunable::CTunableManager* manager = g_unk_{slot[0]:x};",
                         "    if (!manager) {",
                         f"        manager = static_cast<base::tunable::CTunableManager*>(fn_71000839a0({size[1]:#x}, {flags[1]:#x}));",
                         "        CTunableManager_Construct(manager);",
                         f"        g_unk_{slot[0]:x} = manager;",
                         "    }",
                         f"    fn_{register:x}(manager, &g_unk_{obj[1]:x}, {c_string(name[1])});"]
            i = j + 1
        else:
            return None
    if not body:
        return None
    src = f"void fn_{addr:x}(CClass* cls) {{\n" + "\n".join(body) + "\n}"
    return list(dict.fromkeys(decls)), src


MEMCPY = 0x7101238E00


def parse_initialiser(orig: asmdiff.Original, addr: int, class_getters: set[int]) -> tuple[list[str], str] | None:
    """(declarations, definition) of an out-of-line reflected-function initialiser, or None.

    fn_X(fn, name): name (a CStrId taken with ReleaseAndTake), return type (a global descriptor or a getter
    call), invoker, the two flags at +0xb2 (one 16-bit store), then zero or more parameter types pushed onto
    fn->params.
    """
    cs = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
    cs.detail = True
    page: dict[str, int] = {}
    facts: dict[str, tuple] = {"zr": ("imm", 0), "0": ("fn", 0), "1": ("name", 0)}
    calls: list[int] = []
    tail: list[int] = []  # calls taking fn itself, after the initialisation
    pushes: list[tuple | None] = []
    stores: dict[int, tuple] = {}
    flag = None
    first = True
    for x in cs.disasm(orig.function(addr), addr):
        m, o = x.mnemonic, x.operands
        written = {_key(cs, r) for r in x.regs_access()[1]}
        new: dict[str, tuple] = {}
        if m == "adrp":
            page[_key(cs, o[0].reg)] = o[1].imm
        elif m == "ldr" and len(o) == 2 and o[1].type == capstone.arm64.ARM64_OP_MEM and _key(cs, o[1].mem.base) in page:
            target = orig.img.pointer(page[_key(cs, o[1].mem.base)] + o[1].mem.disp - BASE)
            if target is not None:
                new[_key(cs, o[0].reg)] = ("ptr", BASE + target)
        elif m in ("mov", "movz") and len(o) == 2 and o[1].type == capstone.arm64.ARM64_OP_IMM:
            new[_key(cs, o[0].reg)] = ("imm", o[1].imm & 0xFFFFFFFFFFFFFFFF)
        elif m == "mov" and len(o) == 2 and o[1].type == capstone.arm64.ARM64_OP_REG:
            if _key(cs, o[1].reg) in facts:
                new[_key(cs, o[0].reg)] = facts[_key(cs, o[1].reg)]
        elif m == "str" and o[1].type == capstone.arm64.ARM64_OP_MEM and o[1].mem.index:
            # PushBack's element store: data[count] = value.
            pushes.append(facts.get(_key(cs, o[0].reg)))
        elif m in ("str", "stp", "strh") and o[-1].type == capstone.arm64.ARM64_OP_MEM                 and cs.reg_name(o[-1].mem.base) == "x19" and not x.writeback:
            for k, r in enumerate(o[:-1]):
                fact = facts.get(_key(cs, r.reg))
                off = o[-1].mem.disp + 8 * k
                if m == "strh" and off == 0xB2 and fact and fact[0] == "imm":
                    flag = fact[1] & 0xFFFF
                elif m != "strh" and off in (0x38, 0x40, 0x48) and fact:
                    stores[off] = fact
        elif m == "bl":
            t = o[0].imm
            if first:
                if t != CSTRID_CTOR or facts.get("1") != ("name", 0) or facts.get("2") != ("imm", 1):
                    return None
                first = False
            elif t not in (CSTRID_RELEASE, MEMCPY, CSTRID_CTOR) and facts.get("0") == ("fn", 0):
                tail.append(t)
            elif t not in (CSTRID_RELEASE, MEMCPY, CSTRID_CTOR):
                if tail:
                    return None
                calls.append(t)
            elif t == CSTRID_CTOR:
                return None
            for r in [str(i) for i in range(19)]:
                facts.pop(r, None)
                page.pop(r, None)
            if t not in (CSTRID_RELEASE, MEMCPY):
                facts["0"] = ("call", t)
            continue
        for r in written:
            facts.pop(r, None)
            if m != "adrp":
                page.pop(r, None)
        facts.update(new)
        facts["zr"] = ("imm", 0)
    ret, inv = stores.get(0x38), stores.get(0x48)
    if first or flag is None or stores.get(0x40) != ("imm", 0) or not inv or inv[0] != "ptr"             or inv[1] not in orig.sizes or not ret:
        return None
    decls: list[str] = []

    def getter_expr(t: int) -> str:
        kind = "base::reflection::CClass" if t in class_getters else "base::reflection::CType"
        decls.append(f"const {kind}* fn_{t:x}();")   # a value type's too (VALUE_TYPES_DECLARED)
        return f"fn_{t:x}()"

    def type_expr(fact: tuple | None) -> str | None:
        if fact and fact[0] == "ptr" and fact[1] not in orig.sizes:
            decls.append(f"extern base::reflection::CType g_unk_{fact[1]:x};")
            return f"&g_unk_{fact[1]:x}"
        if fact and fact[0] == "call":
            return getter_expr(fact[1])
        return None

    # Every call is a type getter whose result is the return type or a parameter, in order.
    used = [f[1] for f in [ret] + pushes if f and f[0] == "call"]
    if used != calls:
        return None
    ret_expr = type_expr(ret)
    params = [type_expr(f) for f in pushes]
    if ret_expr is None or None in params:
        return None
    result = result_statements(flag, "    ")
    if result is None:
        return None
    decls.append(invoker_declaration(inv[1]))
    body = [f"void fn_{addr:x}(CFunction* fn, const char* name) {{",
            "    fn->name.ReleaseAndTake(base::global::CStrId(name, true));",
            f"    fn->return_type = {ret_expr};",
            *result,
            "    fn->invoker_data = nullptr;",
            f"    fn->invoker = &fn_{inv[1]:x};"]
    body += [f"    fn->params.PushBack({e});" for e in params]
    for t in tail:
        decls.append(f"void fn_{t:x}(CFunction* fn);")
        body.append(f"    fn_{t:x}(fn);")
    return list(dict.fromkeys(decls)), "\n".join(body + ["}"])


def statements(src: str) -> list[list[str]]:
    """The top-level statements of a generated definition (between its first and last line)."""
    out: list[list[str]] = []
    for line in src.split("\n")[1:-1]:
        if out and (line.startswith("        ") or line == "    }"):
            out[-1].append(line)
        else:
            out.append([line])
    return out


def is_function_statement(stmt: list[str]) -> bool:
    return stmt[0].startswith("    if (CFunction* fn = AddReflectedFunction(")


TYPED_ADD = re.compile(r"Add<(\w+)>\((fn_\w+\(\)), (fn_\w+)\(\), ")


def alternatives(src: str) -> list[str]:
    """Other forms of a definition that compile differently; candidates for verify().

    - Typed enum values: Add<T, &GETTER>(key, value) calls the type getter after the value
      is stored (Add<T>(key, GETTER(), value) calls it first).
    - The original registers a field's getter and setter functions through a helper that is
      inlined: its temporaries are allocated before the caller's (the inliner moves them to
      the start of the entry block), which changes the stack offsets. A lambda called in
      place reproduces that: each run of function statements in one lambda, or each function
      statement in its own.
    """
    typed = TYPED_ADD.sub(r"AddTyped<\1, &\3>(\2, ", src)
    out = [] if typed == src else [typed]
    for form in [src] + out:
        out += _lambda_forms(form)
    return [a for a in dict.fromkeys(out) if a != src]


def _lambda_forms(src: str) -> list[str]:
    stmts = statements(src)
    if not any(is_function_statement(st) for st in stmts):
        return []
    head, tail = src.split("\n")[0], src.split("\n")[-1]

    def wrap(group: list[list[str]]) -> list[str]:
        return ["    [&] {"] + ["    " + line for st in group for line in st] + ["    }();"]

    out = []
    for per_statement in (False, True):
        lines: list[str] = []
        run: list[list[str]] = []
        for st in stmts + [None]:
            if st is not None and is_function_statement(st):
                if per_statement:
                    lines += wrap([st])
                else:
                    run.append(st)
                continue
            if run:
                lines += wrap(run)
                run = []
            if st is not None:
                lines += st
        out.append("\n".join([head] + lines + [tail]))
    return out


def _compile(version: str, candidates: dict[int, tuple[list[str], str]], workdir: Path, name: str) -> set[int]:
    src = workdir / f"{name}.cpp"
    obj = workdir / f"{name}.o"
    decls: list[str] = []
    seen: set[str] = set()
    for d, _ in candidates.values():
        for line in d:
            if line not in seen:
                seen.add(line)
                decls.append(line)
    # The global tunable manager's helper, which registrations call (base/tunable/CTunableManager.h), and the
    # string-id constructors defined inline (base/global/StrIdInline.h), which default values build, and the
    # game manager's id table, whose slots default values copy: the generator includes each only in the files
    # that use it (gen_reflection.with_final_includes).
    text = PRELUDE + ['#include "base/tunable/CTunableManager.h"', '#include "base/global/StrIdInline.h"',
                      ID_TABLE_INCLUDE, RES_TYPE_INCLUDE] + decls \
        + [s for _, s in candidates.values()]
    src.write_text("\n".join(text) + "\n", encoding="utf-8")
    r = subprocess.run(buildcfg.cxx_command(src, obj), capture_output=True, text=True)
    if r.returncode != 0:
        raise SystemExit(f"candidate attribute functions failed to compile:\n{r.stderr[:4000]}")
    orig = asmdiff.Original(version)
    # strict: a byte match whose relocations name the wrong callee, global or GOT slot is rejected
    results = asmdiff.diff_object(obj, orig, strict=True)
    for line in asmdiff.reloc_rejects([res for res in results if res.address in candidates]):
        print(f"{name}: {line}")
    return {res.address for res in results if res.matching}


def verify(version: str, candidates: dict[int, tuple[list[str], str]], workdir: Path) -> set[int]:
    """Compile all candidates in one translation unit; return the addresses that match.

    Candidates that don't match are retried in their alternative forms (alternatives()); a
    form that matches replaces the candidate in `candidates`.
    """
    if not candidates:
        return set()
    workdir.mkdir(parents=True, exist_ok=True)
    ok = _compile(version, candidates, workdir, "candidates")
    for k in range(6):
        retry = {}
        for a in sorted(set(candidates) - ok):
            alts = alternatives(candidates[a][1])
            if k < len(alts):
                retry[a] = (candidates[a][0], alts[k])
        if not retry:
            break
        good = _compile(version, retry, workdir, f"alternatives_{k}") & set(retry)
        for a in good:
            candidates[a] = retry[a]
        ok |= good
    return ok


# The one-line form of a member field (base/reflection/ReflectedFields.h): AddField<T>(cls, "name", offset)
# followed by its attributes by key name. Used for the classes gen_reflection.py writes in the readable form.
FIELD_TYPES = {  # type getter -> the field's type as written
    0x7100005178: "u32", 0x71000081e8: "const char*", 0x7100009658: "CStrId", 0x7100014768: "s32",
    0x710000abbc: "f32", 0x710000d228: "bool", 0x7100024504: "base::math::CVector2D",
    0x71000246e4: "base::math::CVector3D", 0x71000248c4: "base::math::CVector4D",
    0x7100007f84: "base::global::CRntString", 0x710000ad9c: "base::global::CFilePathStrId",
    0x710000fd7c: "base::global::CName",
}
ATTRIBUTE_NAMES = {  # attribute key getter -> the name it registers (attr:: in base/reflection/ReflectedFields.h)
    0x7100005070: "Version", 0x7100007e80: "Description", 0x710000bf80: "Persistence",
    0x7100011040: "sBinaryDeserialize", 0x710001b9f0: "XmlAttribute", 0x7100026bf0: "sSerializationType",
    0x7100075240: "DefaultValue", 0x710008f920: "Name", 0x710008fa30: "UniqueId", 0x710008fb40: "DeleteElement",
    0x710008fc50: "EraseElement", 0x710008fd60: "CreateElement", 0x710008fe70: "InsertElement",
    0x710008ff80: "AfterElementDeserialization", 0x7100090090: "FixedCollection",
    0x71000901a0: "ElementKeyVariable", 0x71000903c0: "Required", 0x71000904d0: "RntFilePackedParams",
    0x7100090800: "bBinaryDumpable", 0x7100090910: "IsLink", 0x7100090a20: "EditorVisible",
    0x7100090c40: "CharEditorVisible", 0x7100090d50: "EventGroup", 0x7100090e60: "TrackGroup",
    0x7100091080: "MinValue", 0x7100091190: "MaxValue", 0x71000912a0: "EmptyTrack",
    0x71000913b0: "MinValueProperty", 0x71000914c0: "MaxValueProperty", 0x71000916e0: "MinValueI",
    0x71000917f0: "MaxValueI", 0x7100091900: "Extension", 0x7100091c30: "DisplayName",
    0x7100091d40: "TypeSelectionEnabled", 0x7100091e50: "SPointChClassSelectEnabled",
    0x7100091f60: "AddNewItemButtonEnabled", 0x7100092070: "DeleteItemButtonEnabled",
    0x71000923a0: "EditorModeDataFlow", 0x71000924b0: "bEditorModeDataFlowInit", 0x71000925c0: "bSkipDataFlowOrder",
    0x71000926d0: "CompleteGameModelActionTreeFrom", 0x7100092b10: "DisableListAddRemove",
    0x7100092c20: "DisableListAdd", 0x7100093170: "ShowInConfig", 0x7100093280: "ShowInDevConfig",
    0x7100093390: "DeprecatedVar", 0x7100234410: "WidgetReadOnly", 0x7100234780: "SetRenderItemSelectionIdCall",
    0x710025d990: "ePersistenceTarget", 0x710025daa0: "eLinkTarget", 0x710025dbb0: "bWeakLink",
    0x7100263720: "ePersistenceTargetExclude", 0x7100324af0: "ControlFloatStep", 0x7100324c00: "InternalTag",
    0x7100324d10: "ControlIntStep", 0x71003ba540: "InternalDevTag", 0x710075a400: "DefaultPasteValue",
    0x7100ed8b60: "FileFilter", 0x7100f9e870: "AssetType", 0x7100f9e980: "BasePath", 0x7100f9ea90: "FolderFilter",
    0x7100f9eba0: "FileNameOnly", 0x71010434d0: "eActorLinkToComponentLinkTransform",
}
TYPED_KEYS = {0x710000BF80: 0x7101D679F0, 0x71000923A0: 0x7101D55008}  # key -> its enum type (TypedAttrKey)
FIELD_RE = re.compile(r'^    CVariable\* (field\d+) = AddReflectedField\(cls, CStrId\(("(?:[^"\\]|\\.)*"), true\), '
                      r'(?:fn_([0-9a-f]{10})\(\)|&g_unk_([0-9a-f]{10})), (0x[0-9a-f]+, -1, -1|0xffffffff, '
                      r'cls->m_functions\.size\(\) - [12], (?:cls->m_functions\.size\(\) - 1|-1))\);$')
PROPERTY_TAILS = {  # a property's offset and accessor indices -> its macro (ReflectedFields.h)
    "0xffffffff, cls->m_functions.size() - 2, cls->m_functions.size() - 1": "DREAD_REFLECTED_PROPERTY",
    "0xffffffff, cls->m_functions.size() - 1, -1": "DREAD_REFLECTED_READ_ONLY_PROPERTY",
}
ATTR_RE = re.compile(r'^    (field\d+)->attrs\.Add<(.+?)>\(fn_([0-9a-f]{10})\(\), (.*)\);$')


def _deduced(type_: str, value: str) -> bool:
    """Whether a setter's template argument deduced from `value` is `type_` (the value's own type)."""
    if type_ == "f32":
        return re.fullmatch(r"-?(\d+\.\d*(e[-+]?\d+)?|inf|nan)f", value) is not None
    if type_ == "bool":
        return value in ("true", "false")
    if type_ == "s32" and re.fullmatch(r"-?\d+", value):
        return True
    if type_ == "const char*":
        return re.fullmatch(r'"(?:[^"\\]|\\.)*"', value) is not None
    return value.startswith(f"{type_}(") or value.startswith(f"{type_}{{")


def readable_fields(lines: list[str], class_types: dict[int, str] | None = None,
                    type_objects: dict[int, str] | None = None) -> list[str]:
    """Rewrite each field registration whose type and attributes all have names into one line.
    `class_types` maps the getters of classes in the namespace form to their names: a field of such a
    class reads DREAD_REFLECTED_CLASS_FIELD (the caller declares T::refl_GetClass). `type_objects` maps
    type objects that static initialisers build (enums, collections, links) to their names, which
    base/reflection/ReflectedTypes.h looks up: such a field reads DREAD_REFLECTED_FIELD_OF."""
    class_types = class_types or {}
    type_objects = type_objects or {}
    out: list[str] = []
    i = 0
    while i < len(lines):
        m = FIELD_RE.match(lines[i])
        known = m and (int(m.group(3), 16) in FIELD_TYPES or int(m.group(3), 16) in class_types if m.group(3)
                       else int(m.group(4), 16) in type_objects)
        if not known:
            out.append(lines[i])
            i += 1
            continue
        var, name, getter, obj, tail = m.groups()
        if obj:
            if not tail.endswith(", -1, -1"):
                out.append(lines[i])
                i += 1
                continue
            line = f'    DREAD_REFLECTED_FIELD_OF("{type_objects[int(obj, 16)]}", {name}, {tail[:-len(", -1, -1")]}'
        elif int(getter, 16) in class_types:
            if not tail.endswith(", -1, -1"):
                out.append(lines[i])
                i += 1
                continue
            line = f"    DREAD_REFLECTED_CLASS_FIELD({class_types[int(getter, 16)]}, {name}, {tail[:-len(', -1, -1')]}"
        elif tail in PROPERTY_TAILS:
            type_name = FIELD_TYPES[int(getter, 16)]
            line = f"    {PROPERTY_TAILS[tail]}({type_name}, {name}"
        elif tail.endswith(", -1, -1"):
            type_name = FIELD_TYPES[int(getter, 16)]
            line = f"    DREAD_REFLECTED_FIELD({type_name}, {name}, {tail[:-len(', -1, -1')]}"
        else:
            out.append(lines[i])
            i += 1
            continue
        j = i + 1
        while j < len(lines) and (a := ATTR_RE.match(lines[j])) and a.group(1) == var \
                and int(a.group(3), 16) in ATTRIBUTE_NAMES:
            type_, value = a.group(2), a.group(4)
            key = int(a.group(3), 16)
            if value.startswith("&"):
                typed = re.fullmatch(r"&g_unk_([0-9a-f]+), (.*)", value)
                if typed and obj and int(typed.group(1), 16) == int(obj, 16) and type_ == "s32" \
                        and re.fullmatch(r"-?\d+", typed.group(2)) and key not in TYPED_KEYS:
                    # a value of the field's own type: DREAD_REFLECTED_FIELD_OF adds an integer under it
                    line += f", ({ATTRIBUTE_NAMES[key]}, {typed.group(2)})"
                    j += 1
                    continue
                if not typed or TYPED_KEYS.get(key) != int(typed.group(1), 16):
                    break
                value = typed.group(2)
            elif key in TYPED_KEYS or (obj and type_ == "s32"):
                break  # (in a field of a type object, an untyped integer would read as one of that type)
            if not _deduced(type_, value):
                if not re.fullmatch(r"[\w:]+", type_):
                    break
                value = f"{type_}({value})"
            line += f", ({ATTRIBUTE_NAMES[int(a.group(3), 16)]}, {value})"
            j += 1
        if j < len(lines) and re.search(rf"\b{var}\b", lines[j]):
            out.append(lines[i])  # an attribute without a name yet: the field keeps its variable
            i += 1
            continue
        out.append(line + ");")
        i = j
    return out


FIELD_OBJECT_RE = re.compile(r'AddReflectedField\(cls, CStrId\(("(?:[^"\\]|\\.)*"), true\), &g_unk_([0-9a-f]{10}), ')


def type_object_names(sources: dict[str, str], field_types: dict[tuple[str, str], str],
                      excluded: set[int]) -> dict[int, str]:
    """{type object address: type name} for the type objects the fields in `sources` (class -> its
    refl_AddFields source) are typed by, named by data/reflection_fields.csv (`field_types`, (class, member)
    -> type). An object named two ways, or not by name, is left out, and so are the `excluded` ones."""
    seen: dict[int, set[str]] = {}
    for cls, src in sources.items():
        for name, obj in FIELD_OBJECT_RE.findall(src):
            typ = field_types.get((cls, name.strip('"')))
            seen.setdefault(int(obj, 16), set()).add(typ if typ and not typ.startswith("&") else "")
    return {a: next(iter(n)) for a, n in sorted(seen.items())
            if len(n) == 1 and "" not in n and a not in excluded and '"' not in next(iter(n))}


def type_objects_header(names: dict[int, str]) -> str:
    """src/reflection/ReflectedTypes.h: the named type objects and their lookup by name, for the generated
    reflection sources that use DREAD_REFLECTED_FIELD_OF (they include it). An object data/global_names.csv names is
    written by that name."""
    label = asmdiff.global_names.label
    lines = [
        "#pragma once",
        "",
        "// Generated by tools/gen_reflection.py from main; regenerate rather than edit.",
        "// The type objects that static initialisers build (enums, flag sets, collections, links), by the",
        "// names data/reflection_fields.csv gives them: a field typed by one reads",
        '// DREAD_REFLECTED_FIELD_OF("CGameLink<CActor>", ...) (base/reflection/ReflectedFields.h), which looks',
        "// it up here at compile time.",
        GUESSES,
        "",
        '#include "base/reflection/CClass.h"',
        "",
        "#include <string_view>",
        "",
    ]
    lines += [f"extern base::reflection::CType {label(a)};" for a in names]
    lines += [
        "",
        "namespace base::reflection {",
        "",
        "// The type object of that name; null for a name not listed (a compile error where it is used).",
        "constexpr const CType* TypeNamed(std::string_view name) {",
    ]
    lines += [f'    if (name == "{n}")\n        return &{label(a)};' for a, n in sorted(names.items(), key=lambda x: x[1])]
    lines += [
        "    return nullptr;",
        "}",
        "",
        "}  // namespace base::reflection",
        "",
    ]
    return "\n".join(lines)
