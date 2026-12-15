"""tools/gen_types.py: C++ emission, declaration selection and the constructor emulator on
hand-assembled code in a fake module (no game data)."""

import struct
import tempfile
import unittest
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401
import gen_types as gt

BASE = 0x7100000000
DATA_PAGE = 0x7100004000
KIND_STR = DATA_PAGE + 0x100
NAME_STR = DATA_PAGE + 0x200
GOT_SLOT = DATA_PAGE + 0x800
COPY_FN = 0x7100000040        # a type-specific function the constructor stores
POINTEE_GETTER = 0x7100000080
TAIL = 0x71000000C0


class Asm:
    def __init__(self, pc: int):
        self.start = self.pc = pc
        self.words: list[int] = []

    def _emit(self, w):
        self.words.append(w)
        self.pc += 4
        return self

    def movz(self, rd, imm):
        return self._emit(0xD2800000 | (imm << 5) | rd)

    def mov(self, rd, rm):
        return self._emit(0xAA0003E0 | (rm << 16) | rd)

    def add(self, rd, rn, imm):
        return self._emit(0x91000000 | (imm << 10) | (rn << 5) | rd)

    def adrp(self, rd, target):
        off = ((target >> 12) - (self.pc >> 12)) & 0x1FFFFF
        return self._emit(0x90000000 | ((off & 3) << 29) | ((off >> 2) << 5) | rd)

    def addr(self, rd, target):
        return self.adrp(rd, target).add(rd, rd, target & 0xFFF)

    def ldr(self, rt, rn, off):
        return self._emit(0xF9400000 | ((off // 8) << 10) | (rn << 5) | rt)

    def str(self, rt, rn, off):  # rt 31 = xzr
        return self._emit(0xF9000000 | ((off // 8) << 10) | (rn << 5) | rt)

    def bl(self, target):
        return self._emit(0x94000000 | (((target - self.pc) >> 2) & 0x3FFFFFF))

    def b(self, target):
        return self._emit(0x14000000 | (((target - self.pc) >> 2) & 0x3FFFFFF))

    def ret(self):
        return self._emit(0xD65F03C0)

    def code(self):
        return b"".join(struct.pack("<I", w) for w in self.words)


class FakeImage:
    def __init__(self, strings: dict[int, str], pointers: dict[int, int]):
        data = bytearray(DATA_PAGE - BASE + 0x1000)
        for a, s in strings.items():
            data[a - BASE:a - BASE + len(s) + 1] = s.encode() + b"\0"
        self.data = bytes(data)
        self.ptrs = {a - BASE: t - BASE for a, t in pointers.items()}

    def cstring(self, a):
        if not 0 <= a < len(self.data):
            return None
        end = self.data.find(b"\0", a)
        return self.data[a:end].decode("ascii") if end > a else (None if end < 0 else "")

    def pointer(self, a):
        return self.ptrs.get(a)


class FakeOriginal:
    def __init__(self, asms, strings, pointers, extra_sizes=()):
        self.code = {a.start: a.code() for a in asms}
        self.sizes = {a: len(c) for a, c in self.code.items()}
        self.sizes.update({a: 4 for a in extra_sizes})
        self.img = FakeImage(strings, pointers)

    def function(self, address):
        return self.code[address]


def pointer_ctor(start=0x7100001000, size=0x10, flag=1, missing_slot=None) -> Asm:
    """A CPointerType constructor: kind hash, size, flag, slot functions, the pointee getter's result."""
    a = Asm(start)
    a.mov(19, 0).addr(8, KIND_STR).mov(0, 8).movz(1, len(gt.POINTER_KIND)).bl(gt.KIND_HASH)
    a.movz(8, size).str(8, 19, 0x18).movz(8, flag).str(8, 19, 0xE0)
    a.adrp(9, GOT_SLOT).ldr(9, 9, GOT_SLOT & 0xFFF).str(9, 19, 0x28)
    for off in gt.SLOTS:
        if off not in (0x28, missing_slot):
            a.str(31, 19, off)
    a.bl(POINTEE_GETTER).str(0, 19, 0xE8)
    return a.b(TAIL)


def fake(*asms) -> FakeOriginal:
    return FakeOriginal(asms, {KIND_STR: gt.POINTER_KIND, NAME_STR: "CFoo*"}, {GOT_SLOT: COPY_FN},
                        extra_sizes=(COPY_FN,))


class Emulate(unittest.TestCase):
    def test_kind_stores_and_tail(self):
        a = pointer_ctor()
        kind, stores, tail = gt.emulate(fake(a), a.start)
        self.assertEqual(kind, gt.POINTER_KIND)
        self.assertEqual(tail, TAIL)
        self.assertEqual(stores[0x18], ("imm", 0x10))
        self.assertEqual(stores[0xE0], ("imm", 1))
        self.assertEqual(stores[0x28], ("fn", COPY_FN))
        self.assertEqual(stores[0x30], ("imm", 0))
        self.assertEqual(stores[0xE8], ("call", POINTEE_GETTER))

    def test_traits_lines(self):
        a = pointer_ctor()
        decls: set[str] = set()
        lines = gt.traits(fake(a), a.start, decls)
        self.assertEqual(lines[0], "    static constexpr u64 size = 0x10;")
        self.assertEqual(lines[1], "    static constexpr bool owned = true;")
        self.assertIn("    static constexpr SlotFn construct = &fn_7100000040;", lines)
        self.assertIn("    static constexpr SlotFn copy_construct = nullptr;", lines)
        self.assertEqual(lines[-1], "    static const CType* pointee() { return fn_7100000080(); }")
        self.assertEqual(decls, {"void fn_7100000040();", "const base::reflection::CType* fn_7100000080();"})

    def test_traits_rejects_missing_slot_and_bad_flag(self):
        for a in (pointer_ctor(missing_slot=0x100), pointer_ctor(flag=2)):
            with self.subTest():
                self.assertIsNone(gt.traits(fake(a), a.start, set()))

    def test_local_pointee_needs_a_constant(self):
        a = pointer_ctor()
        self.assertIsNone(gt.local_pointee(fake(a), a.start))  # the call's result is stored

    def test_getter_facts(self):
        g = Asm(0x7100002000)
        g.addr(1, NAME_STR).bl(gt.CSTRID_CTOR).bl(0x7100001000).ret()
        self.assertEqual(gt.getter_facts(fake(g), g.start), ("CFoo*", 0x7100001000))

    def test_getter_facts_without_name(self):
        g = Asm(0x7100002000)
        g.bl(0x7100001000).ret()
        self.assertIsNone(gt.getter_facts(fake(g), g.start))


class Emission(unittest.TestCase):
    BODY = ["    static constexpr u64 size = 0x8;"]

    def test_pointer_pair(self):
        out = gt.emit(0x7100000010, 'CFoo"*', 0x7100000020, self.BODY)
        self.assertEqual(out[:2], ["struct UnkRefl_fn_7100000020;", "struct UnkRefl_fn_7100000010;"])
        self.assertIn(self.BODY[0], out)
        self.assertIn('    static constexpr const char* name = "CFoo\\"*";', out)
        self.assertIn("    using Init = UnkRefl_fn_7100000020;", out)
        self.assertTrue(out[-1].startswith("template const base::reflection::CType* "
                                           "base::reflection::refl_GetPointerType<UnkRefl_fn_7100000010>"))

    def test_kinds_name_their_traits(self):
        cases = {
            "EnumTypeDescription": gt.emit_enum(0x7100000020, self.BODY),
            "CollectionTypeDescription": gt.emit_collection(0x7100000020, self.BODY),
            "FlagsetTypeDescription": gt.emit_flagset(0x7100000020, self.BODY),
        }
        for traits, out in cases.items():
            with self.subTest(traits=traits):
                self.assertEqual(out[0], "struct UnkRefl_fn_7100000020;")
                self.assertEqual(out[2], f"struct base::reflection::{traits}<UnkRefl_fn_7100000020> {{")
                self.assertTrue(out[-1].startswith("template base::reflection::C"))

    def test_primitive_and_inline_pointer(self):
        prim = gt.emit_primitive(0x7100000030, self.BODY)
        self.assertIn("refl_GetPrimitiveType<UnkRefl_fn_7100000030>", prim[-1])
        inline = gt.emit_inline_pointer(0x7100000030, "CBar*", self.BODY)
        self.assertEqual(inline[0], "struct UnkReflInline_7100000030;")
        self.assertIn("    using Init = UnkReflInline_7100000030;", inline)
        self.assertFalse(any("CPointerType::CPointerType" in ln for ln in inline))


class EnumValueOps(unittest.TestCase):
    BODY = ["    static constexpr u64 size = 0x4;",
            "    static constexpr SlotFn construct = &fn_7100000040;",
            "    static const CType* underlying() { return fn_7100000050(); }"]

    def test_declaration_scopes_become_namespaces(self):
        self.assertEqual(gt.enum_declaration("EFoo", "u32"), "enum class EFoo : u32;")
        self.assertEqual(gt.enum_declaration("base::CBar::EFoo", "s32"), "namespace base::CBar { enum class EFoo : s32; }")

    def test_declaration_takes_the_descriptor_underlying_type(self):
        with mock.patch.dict(gt.ENUM_UNDERLYING, {"EFoo": "s32", "EBar": "u32"}, clear=True):
            self.assertEqual(gt.enum_declaration("EFoo"), "enum class EFoo : s32;")
            self.assertEqual(gt.enum_declaration("a::EBar"), "namespace a { enum class EBar : u32; }")  # not described
            self.assertEqual(gt.enum_declaration("EBar"), "enum class EBar : u32;")
        self.assertTrue(gt.TYPE_DECL_RE.match("namespace a::B { enum class E : s32; }"))
        self.assertTrue(gt.TYPE_DECL_RE.match("enum class E : u32;"))

    def test_descriptor_underlying(self):
        getters = {0x7100000050: "s32"}
        self.assertEqual(gt.descriptor_underlying(self.BODY, getters), "s32")
        self.assertIsNone(gt.descriptor_underlying(self.BODY, {}))
        self.assertIsNone(gt.descriptor_underlying(self.BODY[:2], getters))

    def test_registration_passed_with_the_type_object(self):
        ctor, obj, values, other = 0x7100003000, 0x7100004010, 0x7100003100, 0x7100003200
        s = Asm(0x7100002000)
        # x0 the type object, x2 the registration (kept across the CStrId call in x20), then the constructor
        s.addr(19, obj).addr(20, values).bl(gt.CSTRID_CTOR).mov(0, 19).mov(2, 20).bl(ctor)
        # another call of it with another object, and a call with x2 lost across a call: not counted
        s.addr(0, obj + 8).addr(2, other).bl(ctor).addr(2, other).bl(gt.CSTRID_CTOR).mov(0, 19).bl(ctor).ret()

        class WithData(FakeOriginal):
            def data_at(self, address, size):
                return self.code.get(address)

        orig = WithData([s], {}, {}, extra_sizes=(values, other, ctor))
        self.assertEqual(gt.enum_registrations(orig, {ctor: obj}), {obj: {values}})

    def test_named_form(self):
        out = gt.emit_enum_ops(0x7100000020, "base::EFoo", 0x7101000000, self.BODY)
        self.assertIn("const CType& base::reflection::ValueOps<base::EFoo>::TypeOf(const void*) "
                      "{ return g_unk_7101000000; }", out)
        self.assertIn("template struct base::reflection::ValueOps<base::EFoo>;", out)
        self.assertIn("struct base::reflection::EnumTypeDescription<base::EFoo> "
                      ": base::reflection::ValueOpsDescription<base::EFoo> {", out)
        self.assertNotIn(self.BODY[1], out)  # the slots come from ValueOpsDescription
        self.assertIn(self.BODY[2], out)
        self.assertFalse(any("fn_7100000020" in ln for ln in out))
        self.assertTrue(out[-1].endswith(", base::EFoo*);"))

    def test_qualified_names_only(self):
        self.assertTrue(gt.QUALIFIED_RE.fullmatch("CFoo::EBar"))
        self.assertFalse(gt.QUALIFIED_RE.fullmatch("CFoo<int>::EBar"))

    def test_constructor_alias(self):
        import asmdiff
        self.assertEqual(asmdiff.name_aliases("base::reflection::refl_InitType<base::EFoo>"),
                         ["base::reflection::CEnumType::CEnumType<base::EFoo>",
                          "base::reflection::CFlagsetType::CFlagsetType<base::EFoo>",
                          "base::reflection::CPointerType::CPointerType<base::EFoo>",
                          "base::reflection::CCollectionType::CCollectionType<base::EFoo>"])
        self.assertEqual(asmdiff.name_aliases("base::reflection::refl_GetType<a::CFoo*>"),
                         ["base::reflection::PointerType<a::CFoo*>::Get",
                          "base::reflection::PrimitiveType<a::CFoo*>::Get"])


class TypeKeyed(unittest.TestCase):
    BODY = ["    static constexpr u64 size = 0x8;", "    static constexpr bool owned = false;",
            "    static constexpr SlotFn construct = &fn_7100000010;", "    static constexpr SlotFn get = &fn_7100000020;",
            "    static const CType* pointee() { return fn_7100000030(); }"]

    def test_pointer_keyed_by_type(self):
        out = gt.emit_pointer_ops(0x7100000100, "a::CFoo*", 0x7100000200, self.BODY, "a::CFoo*", keyed=True)
        self.assertFalse(any("UnkRefl" in ln or "fn_7100000100" in ln or "fn_7100000200" in ln for ln in out))
        self.assertIn("struct base::reflection::PointerTypeDescription<a::CFoo*> "
                      ": base::reflection::ValueOpsDescription<a::CFoo*> {", out)
        self.assertIn('    static constexpr const char* name = "a::CFoo*";', out)
        self.assertNotIn(self.BODY[0], out)  # size comes from the base
        self.assertNotIn(self.BODY[2], out)  # so does construct
        self.assertIn(self.BODY[3], out)
        self.assertEqual(out[-2], "template base::reflection::CPointerType::CPointerType("
                                  "const base::global::CStrId&, a::CFoo**, void*);")
        self.assertEqual(out[-1], "template const base::reflection::CType* base::reflection::PointerType<a::CFoo*>::Get();")
        self.assertEqual(gt.KEYED_INIT_RE.findall("\n".join(out)), ["a::CFoo*"])

    def test_keyed_only_when_one_getter_has_the_name(self):
        pairs = [(1, "a::CFoo*", 10, []), (2, "a::CBar*", 20, []), (3, "a::CBaz*", 30, [])]
        with mock.patch.dict(gt.POINTER_NAMES, {"a::CFoo*": 1, "a::CBar*": 2, "a::CBaz*": 1}, clear=True):
            keyed = gt.keyed_pointers({1: "a::CFoo*", 2: "a::CBar*", 3: "a::CBaz*"}, pairs, [(9, "a::CBaz*", [])])
        self.assertEqual(keyed, {1: "a::CFoo*"})

    def test_local_pointers_keyed_by_type(self):
        # (getter, name, init, traits, pointee getter): a plain pointer, a name two getters have, an owning
        # pointer (its name is not a T*), a type another file's pointer type already is, an inline getter's
        # name, a slot a hand-written source defines
        local = [(1, "a::CFoo*", 10, [], 100), (2, "a::CBar*", 20, [], 100), (3, "std::unique_ptr<a::CFoo>", 30, [], 100),
                 (4, "a::CQux*", 40, [], 100), (5, "a::CBaz*", 50, [], 100), (6, "a::CHand*", 60, [], 100)]
        names = {"a::CFoo*": 1, "a::CBar*": 2, "std::unique_ptr<a::CFoo>": 1, "a::CQux*": 1, "a::CBaz*": 1, "a::CHand*": 1}
        with mock.patch.dict(gt.POINTER_NAMES, names, clear=True), \
                mock.patch.object(gt, "pointer_slots", side_effect=lambda orig, init: {0x28: init + 1}), \
                mock.patch.object(gt, "defined_by_hand", return_value={61}):
            keyed = gt.keyed_local_pointers(None, local, [(7, "a::CQux *", 70, [])], [(9, "a::CBaz*", [])])
            self.assertEqual(keyed, {1: "a::CFoo*"})
            # without its slots (one holds no function), a type keeps its address form
            with mock.patch.object(gt, "pointer_slots", return_value=None):
                self.assertEqual(gt.keyed_local_pointers(None, local, [], []), {})

    def test_local_pointer_names(self):
        with mock.patch.object(gt, "pointer_slots", return_value={0x28: 11, 0x68: 12}):
            names = gt.local_pointer_names(None, 1, 10, "a::CFoo const*")
        self.assertEqual(names, {1: "base::reflection::refl_GetType<a::CFoo const*>",
                                 10: "base::reflection::refl_InitType<a::CFoo const*>",
                                 11: "base::reflection::ValueOps<a::CFoo const*>::Construct",
                                 12: "base::reflection::ValueOps<a::CFoo const*>::TypeOf"})

    def test_related_types_by_type(self):
        block = ["template <>", "struct base::reflection::PointerTypeDescription<a::CFoo**> {",
                 "    static const CType* pointee() { return fn_7100000100(); }",
                 "    static const CType* element() { return fn_7100000200(); }", "};"]
        out = gt.related_by_type(block, {0x7100000100: "a::CFoo*"})
        self.assertIn("    static const CType* pointee() { return base::reflection::PointerType<a::CFoo*>::Get(); }", out)
        self.assertIn("    static const CType* element() { return fn_7100000200(); }", out)
        ext = "extern template const base::reflection::CType* base::reflection::PointerType<a::CFoo*>::Get();"
        self.assertLess(out.index(ext), out.index("template <>"))
        self.assertIn("namespace a { class CFoo; }", out)
        defn = "template const base::reflection::CType* base::reflection::PointerType<a::CFoo*>::Get();"
        self.assertEqual(gt.settle_externs([ext, "x", ext]), [ext, "x"])
        self.assertEqual(gt.settle_externs([ext, "x", defn]), ["x", defn])

    def test_plain_type_keyed_by_type(self):
        body = ['    static constexpr const char* name = "int";', "    static constexpr u64 length = 3;",
                "    static constexpr u64 size = 0x4;", "    static constexpr SlotFn construct = &fn_7100000010;",
                "    static constexpr SlotFn add_attributes = &fn_7100000070;"]
        out = gt.emit_primitive(0x7100000300, body, "int", keyed="int")
        self.assertFalse(any("UnkRefl" in ln or "fn_7100000300" in ln for ln in out))
        self.assertIn("const CType& base::reflection::ValueOps<int>::TypeOf(const void*) "
                      "{ return base::reflection::PrimitiveType<int>::Get(); }", out)
        self.assertIn("struct base::reflection::PrimitiveTypeDescription<int> : base::reflection::ValueOpsDescription<int> {",
                      out)
        self.assertNotIn(body[2], out)  # size comes from the base
        self.assertNotIn(body[3], out)  # so does construct
        self.assertIn(body[4], out)
        self.assertEqual(out[-1], "template const base::reflection::CType& base::reflection::PrimitiveType<int>::Get();")
        self.assertEqual(gt.KEYED_PLAIN_RE.findall("\n".join(out)), ["int"])
        self.assertEqual(gt.keyed_primitives({1: "int", 2: "float", 3: "float"}), {1: "int"})
        self.assertEqual(gt.type_keyed_names(1, None, "int"), {1: "base::reflection::refl_GetType<int>"})

    def test_plain_class_keyed_by_type(self):
        body = ['    static constexpr const char* name = "base::global::CStrId";', "    static constexpr u64 length = 20;",
                "    static constexpr u64 size = 0x8;", "    static constexpr SlotFn construct = &fn_7100000010;"]
        self.assertEqual(gt.primitive_class(body), "base::global::CStrId")
        self.assertIsNone(gt.primitive_class(['    static constexpr const char* name = "int";']))
        self.assertIsNone(gt.primitive_class(['    static constexpr const char* name = "a b";']))
        out = gt.emit_primitive(0x7100000300, body, None, keyed="base::global::CStrId")
        self.assertEqual(out[0], "namespace base::global { class CStrId; }")
        self.assertIn("struct base::reflection::PrimitiveTypeDescription<base::global::CStrId> {", out)
        self.assertIn(body[3], out)  # the slots stay by address
        self.assertEqual(out[-1], "template const base::reflection::CType& "
                                  "base::reflection::PrimitiveType<base::global::CStrId>::Get();")
        rel = gt.related_by_type(["    static const CType* key() { return fn_7100000300(); }"], {}, frozenset(),
                                 {0x7100000300: "base::global::CStrId"})
        self.assertEqual(rel[0], "namespace base::global { class CStrId; }")

    def test_related_plain_types_by_type(self):
        block = ["template <>", "struct base::reflection::PointerTypeDescription<int*> {",
                 "    static const CType* pointee() { return fn_7100000100(); }", "};"]
        out = gt.related_by_type(block, {}, frozenset(), {0x7100000100: "int"})
        self.assertIn("    static const CType* pointee() { return &base::reflection::PrimitiveType<int>::Get(); }", out)
        ext = "extern template const base::reflection::CType& base::reflection::PrimitiveType<int>::Get();"
        self.assertLess(out.index(ext), out.index("template <>"))
        defn = "template const base::reflection::CType& base::reflection::PrimitiveType<int>::Get();"
        ptr = "template const base::reflection::CType* base::reflection::PointerType<int>::Get();"
        self.assertEqual(gt.settle_externs([ext, "x", defn]), ["x", defn])
        self.assertEqual(gt.settle_externs([ext, "x", ptr]), [ext, "x", ptr])  # a different getter

    def test_collections_keyed_once_per_type(self):
        colls = {10: ("V<int>", "int", {"count"}), 20: ("V<int>", "int", {"count"}), 30: ("V<float>", "float", {"count"})}
        self.assertEqual(gt.keyed_collections(colls), {30})
        self.assertEqual(gt.type_keyed_names(None, 30, "V<float>"), {30: "base::reflection::refl_InitType<V<float>>"})
        self.assertEqual(gt.type_keyed_names(1, 10, "a::CFoo*"),
                         {10: "base::reflection::refl_InitType<a::CFoo*>", 1: "base::reflection::refl_GetType<a::CFoo*>"})

    def test_flagset_named_form(self):
        body = ["    static constexpr u64 size = 0x4;", "    static constexpr SlotFn hash = &fn_7100000044;",
                "    static const CType* underlying() { return fn_7100000050(); }"]
        out = gt.emit_flagset_ops(0x7100000020, "a::TFlags", 0x7101000000, body)
        self.assertEqual(out[0], "namespace a { struct TFlags { u32 bits = 0; bool operator==(const TFlags& other) "
                                 "const { return bits == other.bits; } }; }")
        self.assertIn("struct base::reflection::FlagsetTypeDescription<a::TFlags> "
                      ": base::reflection::ValueOpsDescription<a::TFlags> {", out)
        self.assertNotIn(body[1], out)
        self.assertTrue(out[-1].endswith("(const base::global::CStrId&, a::TFlags*);"))

    def test_flagset_with_a_header_is_included(self):
        for name, header in gt.FLAGSET_HEADERS.items():
            with self.subTest(name=name):
                self.assertEqual(gt.flagset_definition(name), f'#include "{header}"')
                # the header defines the type as the generator would have
                text = (gt.ROOT / "include" / header).read_text(encoding="utf-8")
                scope, _, leaf = name.rpartition("::")
                if scope:  # a namespaced one defines it inside its namespace
                    self.assertIn(f"namespace {scope} {{\n", text)
                    self.assertIn(f"}}  // namespace {scope}\n", text)
                self.assertIn(f"struct {leaf} {{\n    u32 bits = 0;\n    bool operator==(const {leaf}& other) const "
                              f"{{ return bits == other.bits; }}\n}};", text)


class TypeNames(unittest.TestCase):
    def test_canonical_as_cxxfilt_prints(self):
        cases = {"char const*": "char const*", "unsigned*": "unsigned int*",
                 "base::global::CRntVector<base::global::CStrId>const*":
                     "base::global::CRntVector<base::global::CStrId> const*",
                 "A<B, C> const *": "A<B, C> const*", "const CFoo*": "CFoo const*",
                 "unsigned int const*": "unsigned int const*", "long long*": "long long*"}
        for text, want in cases.items():
            with self.subTest(text=text):
                self.assertEqual(gt.canonical_type(text), want)
                self.assertEqual(gt.canonical_type(want), want)  # a canonical spelling parses back

    def test_unparsed_names(self):
        for text in ("std::vector<CFoo>", "std::unique_ptr<CFoo, CDeleter>", "CArray<A, EnumClass<E>::Count, E>*",
                     "A<B>::C*", "A<"):
            with self.subTest(text=text):
                self.assertIsNone(gt.parse_type(text))
                self.assertEqual(gt.canonical_type(text), text)

    def test_unique_ptr(self):
        # the one std:: template a name may use: <memory> declares it, and data/functions/ spells it as
        # llvm-cxxfilt prints libc++'s instantiation
        node = gt.parse_type("base::global::CRntVector<std::unique_ptr<CFoo::SBar>>")
        self.assertEqual(gt.type_declarations(node), [
            "namespace CFoo { class SBar; }", "namespace base::global { template <class> class CRntVector; }",
            "#include <memory>"])
        name = "base::reflection::CollectionTypeMapper<base::global::CRntVector<std::unique_ptr<CFoo>>>::Count"
        libcxx = ("base::reflection::CollectionTypeMapper<base::global::CRntVector<std::__1::unique_ptr<CFoo, "
                  "std::__1::default_delete<CFoo>>>>::Count")
        self.assertEqual(gt.demangled_spelling(name), libcxx)
        self.assertEqual(gt.source_spelling(libcxx), name)
        self.assertEqual(gt.pointer_value_type(
            "base::reflection::CollectionTypeMapper<base::global::CRntVector< std::unique_ptr<CFoo> >>::"
            "TElementIterator")[0], name.replace("::Count", "::TElementIterator"))

    def test_key_iterators(self):
        # a vector's key-element iterator holds an element: only a whole one (a pointer, an enum, ...)
        key = "base::reflection::CollectionTypeMapper<base::global::CRntVector<{}>>::TKeyElement{}Iterator"
        self.assertEqual(gt.pointer_value_type(key.format("CActor *", ""))[0], key.format("CActor*", ""))
        self.assertEqual(gt.pointer_value_type(key.format("EFoo", "Const"), frozenset({"EFoo"}))[0],
                         key.format("EFoo", "Const"))
        self.assertIsNone(gt.pointer_value_type(key.format("CFoo", "")))
        self.assertIsNone(gt.pointer_value_type(
            "base::reflection::CollectionTypeMapper<base::global::CRntSmallDictionary<CFoo*, CBar*>>::TKeyElementIterator"))

    def test_declarations(self):
        node = gt.parse_type("base::global::CRntDictionary<base::global::CStrId, CFoo::SBar>*")
        self.assertEqual(gt.type_declarations(node), [
            "namespace CFoo { class SBar; }", "namespace base::global { class CStrId; }",
            "namespace base::global { template <class, class> class CRntDictionary; }"])
        for line in gt.type_declarations(node) + [gt.enum_declaration("A::E")]:
            self.assertTrue(gt.TYPE_DECL_RE.match(line), line)

    def test_pointer_named_form(self):
        body = ["    static constexpr u64 size = 0x8;", "    static constexpr SlotFn construct = &fn_7100000040;",
                "    static constexpr SlotFn get = &fn_7100000044;"]
        out = gt.emit_pointer_ops(0x7100000010, "CFoo const*", 0x7100000020, body, "CFoo const*")
        self.assertEqual(out[0], "class CFoo;")
        self.assertIn("template struct base::reflection::ValueOps<CFoo const*>;", out)
        self.assertIn("struct base::reflection::PointerTypeDescription<UnkRefl_fn_7100000020> "
                      ": base::reflection::ValueOpsDescription<CFoo const*> {", out)
        self.assertNotIn(body[1], out)
        self.assertIn(body[2], out)
        self.assertIn('    static constexpr const char* name = "CFoo const*";', out)


    def test_iterator_value_type(self):
        name = "base::reflection::CollectionTypeMapper<base::global::CRntVector<base::core::AssetName> >::TElementIterator"
        canon, node = gt.pointer_value_type(name)
        self.assertEqual(canon, "base::reflection::CollectionTypeMapper<"
                                "base::global::CRntVector<base::core::AssetName>>::TElementIterator")
        self.assertEqual(gt.type_declarations(node), [
            "namespace base::core { class AssetName; }",
            "namespace base::global { template <class> class CRntVector; }"])
        self.assertEqual(gt.pointer_value_type(canon)[0], canon)
        self.assertIsNone(gt.pointer_value_type(
            "base::reflection::CollectionTypeMapper<base::global::CRntVector<X>>::TKeyElementIterator"))
        self.assertIsNone(gt.pointer_value_type("CFoo"))
        self.assertEqual(gt.pointer_value_type("unsigned int*")[0], "unsigned int*")


    def test_iterators_join_without_clashes(self):
        it = "base::reflection::CollectionTypeMapper<{}>::TElementIterator"
        pairs = [(1, "CFoo*", 11, None), (2, "base::global::CRntVector<CBar>*", 12, None),
                 (3, it.format("base::global::CRntVector<CFoo::SItem>"), 13, None),
                 (4, it.format("base::global::CRntVector<CBar, false>"), 14, None),
                 (5, it.format("base::global::CRntVector<CBaz>"), 15, None)]
        # (no hand-written source defines the made-up slot, so the scan of src/ is left out: friction audit B49)
        with mock.patch.object(gt, "pointer_slots", return_value={0x28: 1}), \
                mock.patch.object(gt, "defined_by_hand", return_value=set()):
            out = gt.named_pointers(None, pairs)
        self.assertEqual(sorted(out), [1, 2, 5])


    def test_primitive_named_form(self):
        body = ['    static constexpr const char* name = "unsigned";', "    static constexpr u64 length = 8;",
                "    static constexpr u64 size = 0x4;"]
        body += [f"    static constexpr SlotFn {m} = &fn_{0x7100000040 + 4 * i:x};"
                 for i, m in enumerate(gt.PRIMITIVE_SLOTS.values())]
        self.assertEqual(gt.primitive_value_type(body), "unsigned int")
        out = gt.emit_primitive(0x7100000010, body, "unsigned int")
        self.assertIn("template struct base::reflection::ValueOps<unsigned int>;", out)
        self.assertIn("struct base::reflection::PrimitiveTypeDescription<UnkRefl_fn_7100000010> "
                      ": base::reflection::ValueOpsDescription<unsigned int> {", out)
        self.assertNotIn(body[3], out)
        self.assertIn("    static constexpr SlotFn add_attributes = &fn_7100000064;", out)
        names = gt.primitive_ops_names(body, "unsigned int")
        self.assertEqual(names[0x7100000040], "base::reflection::ValueOps<unsigned int>::Construct")
        self.assertEqual(len(names), 9)
        self.assertIsNone(gt.primitive_value_type([line.replace('"unsigned"', '"CFoo"') for line in body]))
        self.assertIsNone(gt.primitive_value_type([line.replace("&fn_7100000044", "nullptr") for line in body]))

    def test_vector_collection_named_form(self):
        slots = ["construct", "copy_construct", "move_construct", "destroy", "copy_assign", "move_assign",
                 "equals", "hash", "type_of"] + gt.COLLECTION_SLOTS
        body = ["    static constexpr u64 size = 0x28;", "    static constexpr u32 kind = 0x1;",
                "    static const CType* key() { return fn_7100000500(); }",
                "    static const CType* element() { return fn_7100000510(); }",
                "    static const CType* iterator() { return fn_7100000520(); }",
                "    static const CType* const_iterator() { return fn_7100000530(); }"]
        body += [f"    static constexpr SlotFn {m} = &fn_{0x7100000100 + 0x10 * i:x};" for i, m in enumerate(slots)]
        vector = "base::global::CRntVector<CActor*>"
        named = {0x7100000520: f"base::reflection::CollectionTypeMapper<{vector}>::TElementIterator"}
        self.assertEqual(gt.mapped_vector(body, named, frozenset()), (vector, "CActor*"))
        # a keyed collection or a std:: element other than a unique_ptr: not a vector written here
        for other in ("base::global::CRntDictionary<CFoo, CBar>", "base::global::CRntVector<std::vector<CFoo>>"):
            named_other = {0x7100000520: f"base::reflection::CollectionTypeMapper<{other}>::TElementIterator"}
            self.assertIsNone(gt.mapped_vector(body, named_other, frozenset()))
        # a class element only declared: the slots that touch the header alone
        foo = "base::global::CRntVector<CFoo>"
        self.assertEqual(gt.mapped_vector(body, {0x7100000520: named[0x7100000520].replace("CActor*", "CFoo")},
                                          frozenset()), (foo, "CFoo"))
        self.assertEqual(gt.mapper_slots(foo), gt.VECTOR_HEADER_SLOTS + ("type_of",))
        owned = "base::global::CRntVector<std::unique_ptr<CFoo>>"
        named_owned = {0x7100000520: named[0x7100000520].replace("CActor*", "std::unique_ptr<CFoo>")}
        self.assertEqual(gt.mapped_vector(body, named_owned, frozenset()), (owned, "std::unique_ptr<CFoo>"))
        # an element whose size is known: the slots that index it too
        self.assertEqual(gt.mapper_slots(owned), gt.VECTOR_ACCESS_SLOTS + ("type_of",))
        out = gt.emit_collection_ops(0x7100000010, body, owned, "std::unique_ptr<CFoo>",
                                     frozenset(gt.VECTOR_ACCESS_SLOTS))
        self.assertIn("struct base::reflection::CollectionTypeDescription<UnkRefl_fn_7100000010> "
                      f": base::reflection::VectorAccessMapperDescription<{owned}> {{", out)
        self.assertTrue(gt.sized_element("base::global::CRntVector<CFoo>"))
        self.assertFalse(gt.sized_element("CFoo") or gt.sized_element("std::unique_ptr<CFoo>*"))
        out = gt.emit_collection_ops(0x7100000010, body, foo, "CFoo", frozenset(gt.VECTOR_HEADER_SLOTS))
        self.assertIn("struct base::reflection::CollectionTypeDescription<UnkRefl_fn_7100000010> "
                      f": base::reflection::VectorHeaderMapperDescription<{foo}> {{", out)
        self.assertIn("class CFoo;", out)
        # a TypeOf that returns the collection's own descriptor
        out = gt.emit_collection_ops(0x7100000010, body, foo, "CFoo", frozenset({"count", "type_of"}),
                                     type_of_global=0x7100000600)
        self.assertIn("template <> const base::reflection::CType& base::reflection::CollectionTypeMapper<"
                      f"{foo}>::TypeOf(const void*) {{ return g_unk_7100000600; }}", out)
        self.assertFalse(any(" type_of = " in line for line in out))
        # a class with a header that gives the mapper what it needs
        asset = "base::global::CRntVector<base::core::AssetName>"
        self.assertEqual(gt.mapped_vector(body, {0x7100000520: named[0x7100000520].replace("CActor*", "base::core::AssetName")},
                                          frozenset()), (asset, "base::core::AssetName"))
        self.assertIn('#include "base/core/AssetName.h"',
                      gt.emit_collection_ops(0x7100000010, body, asset, "base::core::AssetName", frozenset({"count"})))
        self.assertEqual(gt.mapped_vector(body, {0x7100000520: named[0x7100000520].replace("CActor*", "EFoo")},
                                          frozenset({"EFoo"})), ("base::global::CRntVector<EFoo>", "EFoo"))
        self.assertIsNone(gt.mapped_vector(body, {0x7100000520: named[0x7100000520] + "x"}, frozenset()))
        self.assertIsNone(gt.mapped_vector([line.replace("0x28", "0x48") for line in body], named, frozenset()))
        members = frozenset(gt.MAPPER_SLOTS) - {"erase"}  # erase defined by hand: kept by address
        out = gt.emit_collection_ops(0x7100000010, body, vector, "CActor*", members)
        self.assertIn("struct base::reflection::CollectionTypeDescription<UnkRefl_fn_7100000010> "
                      f": base::reflection::CollectionMapperDescription<{vector}> {{", out)
        self.assertIn("class CActor;", out)
        self.assertIn(f"extern template void {vector}::InsertCopy(CActor* const&, u32);", out)
        self.assertIn("    static constexpr SlotFn erase = &fn_71000001d0;", out)
        self.assertIn(f"extern template CActor*& {vector}::GrowAt(u32);", out)
        self.assertFalse(any(" count = " in line or " construct = " in line or " equals = " in line for line in out))
        self.assertEqual(gt.MAPPER_DESC_RE.findall("\n".join(out)), [vector])


    def test_small_dictionary_named_form(self):
        slots = ["construct", "copy_construct", "move_construct", "destroy", "copy_assign", "move_assign",
                 "equals", "hash", "type_of"] + gt.COLLECTION_SLOTS
        body = ["    static constexpr u64 size = 0x28;", "    static constexpr u32 kind = 0x2;",
                "    static const CType* key() { return fn_7100000500(); }",
                "    static const CType* element() { return fn_7100000510(); }",
                "    static const CType* iterator() { return fn_7100000520(); }",
                "    static const CType* const_iterator() { return fn_7100000530(); }"]
        body += [f"    static constexpr SlotFn {m} = &fn_{0x7100000100 + 0x10 * i:x};" for i, m in enumerate(slots)]
        dict_ = "base::global::CRntSmallDictionary<base::global::CStrId, CEntity*>"
        named = {0x7100000520: f"base::reflection::CollectionTypeMapper<{dict_}>::TElementIterator"}
        self.assertEqual(gt.mapped_collection(body, named, frozenset()), (dict_, "CEntity*"))
        self.assertIsNone(gt.mapped_vector(body, named, frozenset()))
        self.assertEqual(gt.split_template_args("A<B, C>, D"), ["A<B, C>", "D"])
        # a class value without a known header: the slots that touch the header alone
        other = dict_.replace("CEntity*", "SGeoData")
        self.assertEqual(gt.mapped_collection(
            body, {0x7100000520: f"base::reflection::CollectionTypeMapper<{other}>::TElementIterator"}, frozenset()),
            (other, "SGeoData"))
        self.assertEqual(gt.mapper_slots(other), gt.SMALL_DICT_HEADER_SLOTS + ("type_of",))
        self.assertIn(f": base::reflection::SmallDictionaryHeaderMapperDescription<{other}> {{", "\n".join(
            gt.emit_collection_ops(0x7100000010, body, other, "SGeoData", frozenset(gt.SMALL_DICT_HEADER_SLOTS))))
        # string-id keys compare, so the keyed slots are written too; a string key's are not
        self.assertEqual(gt.mapper_slots(dict_), gt.SMALL_DICT_SLOTS + gt.SMALL_DICT_KEYED_SLOTS + ("type_of",))
        self.assertEqual(gt.mapper_slots("base::global::CRntSmallDictionary<base::global::CRntString, int>"),
                         gt.SMALL_DICT_SLOTS + ("type_of",))
        members = frozenset(gt.SMALL_DICT_SLOTS + gt.SMALL_DICT_KEYED_SLOTS)
        out = gt.emit_collection_ops(0x7100000010, body, dict_, "CEntity*", members)
        self.assertIn("struct base::reflection::CollectionTypeDescription<UnkRefl_fn_7100000010> "
                      f": base::reflection::SmallDictionaryKeyedMapperDescription<{dict_}> {{", out)
        self.assertIn('#include "base/global/CRntSmallDictionary.h"', out)
        self.assertIn('#include "base/global/CStrId.h"', out)
        self.assertIn("    static constexpr SlotFn erase = &fn_71000001d0;", out)
        self.assertFalse(any(" find = " in line or "extern template" in line for line in out))
        self.assertFalse(any(" count = " in line or " construct = " in line for line in out))
        self.assertEqual(gt.MAPPER_DESC_RE.findall("\n".join(out)), [dict_])

    def test_iterator_name_keeps_a_space_between_words(self):
        name = ("base::reflection::CollectionTypeMapper<base::global::CRntDictionary<base::global::CStrId, "
                "game::logic::collision::CShape const*>>::TElementIterator")
        self.assertIn("CShape const*", gt.pointer_value_type(name)[0])

    def test_dictionary_named_form(self):
        slots = ["construct", "copy_construct", "move_construct", "destroy", "copy_assign", "move_assign",
                 "equals", "hash", "type_of"] + gt.COLLECTION_SLOTS
        body = ["    static constexpr u64 size = 0x48;", "    static constexpr u32 kind = 0x2;",
                "    static const CType* iterator() { return fn_7100000520(); }"]
        body += [f"    static constexpr SlotFn {m} = &fn_{0x7100000100 + 0x10 * i:x};" for i, m in enumerate(slots)
                 if m not in ("copy_construct", "move_construct", "copy_assign", "move_assign")]
        dict_ = "base::global::CRntDictionary<base::global::CStrId, CActor*>"
        named = {0x7100000520: f"base::reflection::CollectionTypeMapper<{dict_}>::TElementIterator"}
        self.assertEqual(gt.mapped_collection(body, named, frozenset()), (dict_, "CActor*"))
        self.assertEqual(gt.mapper_slots(dict_), gt.DICT_SLOTS + gt.DICT_FIND_SLOTS + ("type_of",))
        # a class value is not whole here: no Find; a CName key does not hash
        preset = "base::global::CRntDictionary<base::global::CStrId, sound::CAudioPreset>"
        self.assertEqual(gt.mapper_slots(preset), gt.DICT_SLOTS + ("type_of",))
        cname = "base::global::CRntDictionary<base::global::CName, CActor*>"
        self.assertIsNone(gt.mapped_collection(
            body, {0x7100000520: f"base::reflection::CollectionTypeMapper<{cname}>::TElementIterator"}, frozenset()))
        out = gt.emit_collection_ops(0x7100000010, body, dict_, "CActor*", frozenset(gt.mapper_slots(dict_)))
        self.assertIn("struct base::reflection::CollectionTypeDescription<UnkRefl_fn_7100000010> "
                      f": base::reflection::DictionaryFindMapperDescription<{dict_}> {{", out)
        self.assertIn('#include "base/global/CRntDictionary.h"', out)
        self.assertIn('#include "base/global/CStrId.h"', out)
        self.assertEqual(gt.MAPPER_DESC_RE.findall("\n".join(out)), [dict_])


class Declarations(unittest.TestCase):
    DECLS = {"void fn_7100000010();", "extern base::reflection::CType g_unk_7100000020;",
             "void fn_7100000030();"}

    def test_used_decls_sorted_and_filtered(self):
        used = gt.used_decls(["x = &fn_7100000010;", "y = &g_unk_7100000020;"], self.DECLS)
        self.assertEqual(used, ["extern base::reflection::CType g_unk_7100000020;", "void fn_7100000010();"])

    def test_name_must_be_whole(self):
        self.assertEqual(gt.used_decls(["fn_71000000100();"], self.DECLS), [])

    def test_write_chunks(self):
        blocks = [["a = &fn_7100000010;"], ["b = &fn_7100000030;"], ["c = 1;"]]
        with tempfile.TemporaryDirectory() as tmp, mock.patch.object(gt, "OUT", Path(tmp)), \
                mock.patch.object(gt, "CHUNK", 2):
            gt.write_chunks("pointer", blocks, self.DECLS, ["// header"])
            names = sorted(p.name for p in Path(tmp).iterdir())
            first = (Path(tmp) / "pointer_00.cpp").read_text(encoding="utf-8")
            second = (Path(tmp) / "pointer_01.cpp").read_text(encoding="utf-8")
        self.assertEqual(names, ["pointer_00.cpp", "pointer_01.cpp"])
        self.assertTrue(first.startswith("// header\n" + gt.PRELUDE[0]))
        self.assertIn("void fn_7100000010();", first)
        self.assertIn("void fn_7100000030();", first)
        self.assertNotIn("g_unk_7100000020", first)
        self.assertNotIn("fn_7100000010", second)
        self.assertTrue(second.endswith("c = 1;\n"))


if __name__ == "__main__":
    unittest.main()
