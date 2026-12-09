#pragma once

// Reflection attributes: (key, typed value) pairs attached to a type (CType+0x80) or to a
// member field. The keys are guarded static objects named by their own strings
// ("Description", "TrackGroup", ...); their getters are declared here under those names
// (base::reflection::attr::Description()); the two keys whose values are of their own enum type are
// PersistenceKey() and EditorModeDataFlowKey(). A value is passed type-erased, as its type descriptor
// plus a pointer.
//
// AttributeKey, Attributes and TypedValueRef are our names for what they hold; the engine's names
// for them are not known. An attribute's value is a base::reflection::CTypedValue (the engine's name,
// base/reflection/CTypedValue.h).

#include <initializer_list>

#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CName.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/CVector.h"
#include "base/math/CVector4D.h"
#include "base/reflection/CClass.h"
#include "base/reflection/CPointerType.h"
#include "base/reflection/CTypedValue.h"
#include "base/reflection/PrimitiveType.h"
#include "types.h"

namespace base::reflection {

// What an element's attributes belong to (the engine's enum, registered by src/game_s1/fn_7100094300.cpp with
// these four names and values).
enum class EAttributeTarget : s32 {
    Type = 0,
    Variable = 1,
    Function = 2,
    FunctionParameter = 3,
};

// An attribute key: a guarded static built by its getter (refl_GetAttrKey<G>, UnkReflStatics.h)
// from its name and its value type's descriptor. The destructor is out of line. The attribute registry
// keeps a copy of every key (fn_710008f3b0 hands each key's getter result to fn_71000a5174, which appends
// the key's five members to the registry's keys by name); the attribute insertion and the attribute digest
// read the copies.
struct AttributeKey {
    base::global::CStrId name;
    const CType* type;  // the value type
    // What the attribute may be attached to, a bit per EAttributeTarget. The insertion
    // (src/base/reflection/UnkReflAttrs.cpp) takes a new value only when the registry's copy has the bit of
    // the element's target; the keys' values are small masks: 0x2 (Variable) in most, then 0x1, 0x8, 0x6,
    // 0x3, 0xa, 0xf and 0x4.
    u32 targets;
    // Set by the registration (fn_71000a5174) when the key is registered while g_unk_7101d5bdd8, the
    // "_EditorOnly" default, is on (the same global marks the types registered then "_EditorOnly",
    // fn_710009ec00); the insertion takes no new value under such a key. The name is inferred.
    bool editor_only;
    // Whether the attribute's value goes into its element's digest: HashFlaggedAttributeKeysAndValues
    // (src/game/UnkTU70/UnkTU70_Digest_l093bb8.cpp) hashes the key and the value of exactly the attributes whose
    // registry copy has it set. Set by 13 keys (Version, Name, IsLink, Persistence, sSerializationType,
    // sBinaryDeserialize, bBinaryDumpable, eLinkTarget, ...; HashedAttributeKey in UnkReflStatics.h). The name
    // is inferred.
    bool hashed;

    AttributeKey(const base::global::CStrId& name, const CType* type, u32 targets)
        : name(name), type(type), targets(targets), editor_only(false), hashed(false) {}
    ~AttributeKey();
};
static_assert(sizeof(AttributeKey) == 0x18, "AttributeKey layout");
struct Attributes;   // an element's attributes (0x38 bytes), created on first use
struct CVariable;    // a member field descriptor; its attributes are at +0x38
// A reflected function (0xb8 bytes, in CClass+0x110). Getter/setter-backed fields register
// one getter and one setter function and then a field that refers to them by index.
// (CFunction's definition follows Attributes', below: it holds them by value.)
struct CFunction;

// The hand-written sources' older name for the object a CTunable* class registers with the tunable manager
// (a base::tunable::CTunable; the manager is in base/tunable/CTunableManager.h), which they declare themselves.
struct UnkTunable;

// A value passed type-erased: its type's descriptor and where it is.
struct TypedValueRef {
    const CType* type;
    const void* value;
};

}  // namespace base::reflection

// Get (creating on first use) a type's attribute container (CType+0x80).
base::reflection::Attributes* TypeAttributes(base::reflection::CType* type);
// Insert a (key, value) pair.
void SetAttribute(base::reflection::Attributes* attrs, const base::reflection::AttributeKey& key,
                   const base::reflection::TypedValueRef& value);

// Register a member field: name, type, offset in the object (0xffffffff for a property, which has
// none), and for a property the indices of its getter and setter among the class's functions (-1 for
// a field, and for the setter of a read-only property).
base::reflection::CVariable* AddReflectedField(base::reflection::CClass* cls, base::global::CStrId name,
                                              const base::reflection::CType* type, u64 offset, s64 getter_index,
                                              s64 setter_index);

// The names of an associative collection's entry fields, "key" and "element", built once at start-up.
extern base::global::CStrId g_unk_7101d5a450;
extern base::global::CStrId g_unk_7101d5a458;
namespace base::reflection {
inline base::global::CStrId& KeyFieldName() { return g_unk_7101d5a450; }
inline base::global::CStrId& ElementFieldName() { return g_unk_7101d5a458; }
}  // namespace base::reflection

// Add a function named `name` to a class; null if the class already has one by that name.
base::reflection::CFunction* AddReflectedFunction(base::reflection::CClass* cls, const base::global::CStrId& name);

// Resize a function's parameter attribute containers (0x38 bytes each, at +0x88) to `count`.
void ResizeParameterAttributes(base::reflection::CFunction* fn, u32 count);

// The CRntString inside the string the global empty id base::global::CStrId::Empty() (base/global/CStrId.h)
// points to (+0x10), whose u32 at +0x44 counts these uses; default values copy it.
inline const base::global::CRntString& refl_GlobalRntString() {
    u8* str = reinterpret_cast<u8*>(base::global::CStrId::Empty().data);
    ++*reinterpret_cast<u32*>(str + 0x44);
    return *reinterpret_cast<const base::global::CRntString*>(str + 0x10);
}

namespace base::reflection {

// The same for an id in a string-id table (UnkStrIdTable): the count is incremented through a
// may_alias pointer, so the id is reloaded after it, as in the original.
inline const base::global::CRntString& refl_RntStringOf(const base::global::CStrId& id) {
    typedef u32 __attribute__((may_alias)) a_u32;
    ++*reinterpret_cast<a_u32*>(reinterpret_cast<u8*>(id.data) + 0x44);
    return *reinterpret_cast<const base::global::CRntString*>(reinterpret_cast<u8*>(id.data) + 0x10);
}

// A list value (base::global::CRntVector's layout) built from an initializer list, moved into a
// reflected value and destroyed like CRntVector::Free.
template <class T>
struct UnkReflList {
    T* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;

    // Out of line (fn_7100228ca0 for CRntString).
    UnkReflList(std::initializer_list<T> items, u32 step, base::IAllocator* allocator, u32 flags);
    UnkReflList(UnkReflList&& other)
        : data(other.data), count(other.count), capacity(other.capacity), step(other.step),
          field_0x14(other.field_0x14), flags(other.flags), allocator(other.allocator) {
        other.data = nullptr;
        other.count = 0;
        other.capacity = 0;
    }
    ~UnkReflList() {
        if (data) {
            for (u32 i = 0; i < count; ++i)
                data[i].~T();
            count = 0;
            allocator->Free(data);
            capacity = 0;
        }
    }
};

template <>
UnkReflList<base::global::CRntString>::UnkReflList(std::initializer_list<base::global::CRntString> items, u32 step,
                                                   base::IAllocator* allocator, u32 flags);  // fn_7100228ca0

// A default value made of a u32 and a list of strings (e.g. "vSegments:*:vPos"), typed by a
// global descriptor.
struct UnkReflStringList {
    u32 field_0x0;
    UnkReflList<base::global::CRntString> items;

    UnkReflStringList(u32 a, UnkReflList<base::global::CRntString>&& list)
        : field_0x0(a), items(static_cast<UnkReflList<base::global::CRntString>&&>(list)) {}
};

}  // namespace base::reflection

namespace base::reflection {

// A table of string ids built once on first use by a weak function-local static (guard and
// object reached through the GOT; destroyed through __cxa_atexit). Default values copy one of
// its ids. CTOR is its constructor's address and names the table; the size is a placeholder.
template <u64 CTOR>
struct UnkStrIdTable {
    base::global::CStrId ids[0x400];

    UnkStrIdTable();  // fn_<CTOR>
    ~UnkStrIdTable();
};

template <u64 CTOR>
UnkStrIdTable<CTOR>& refl_GetStrIdTable() {
    static UnkStrIdTable<CTOR> s_table;
    return s_table;
}

// Enum default values kept in weak function-local statics, shared program-wide (one per
// ADDR, the static's address): zero, set by a dynamic initialiser (a non-constexpr call), and
// the complement of another one's low byte.
inline u32 refl_EnumZero() {
    return 0;
}

template <u64 ADDR>
const u32& refl_GetEnumZero() {
    static u32 s_value = refl_EnumZero();
    return s_value;
}

template <u64 ADDR, u64 SRC>
const u32& refl_GetEnumNot8() {
    static u32 s_value = u8(~refl_GetEnumZero<SRC>());
    return s_value;
}

// The pair at 0x7101d57cb8 and 0x7101d57cc8 is the empty and the full set of timeline layers, the defaults of the
// reflected TLayers fields: these are the statics of NoLayers() and AllLayers() (base/global/timeline/TLayers.h).
template <>
inline const u32& refl_GetEnumZero<0x7101d57cc8>() {
    return base::global::timeline::NoLayers().bits;
}

template <>
inline const u32& refl_GetEnumNot8<0x7101d57cb8, 0x7101d57cc8>() {
    return base::global::timeline::AllLayers().bits;
}

}  // namespace base::reflection

// Attribute keys: guarded statics, each built by its getter from its name and value type.
namespace base::reflection::attr {
// The keys whose values are of their own enum type, "Persistence" and "EditorModeDataFlow"
// (Persistence() and EditorModeDataFlow() in base/reflection/ReflectedFields.h pair each with that type).
const AttributeKey& PersistenceKey();
const AttributeKey& EditorModeDataFlowKey();
// The other keys, each named by the string it registers.
const AttributeKey& Version();
const AttributeKey& Description();
const AttributeKey& sBinaryDeserialize();
const AttributeKey& XmlAttribute();
const AttributeKey& sSerializationType();
const AttributeKey& DefaultValue();
const AttributeKey& Name();
const AttributeKey& UniqueId();
const AttributeKey& DeleteElement();
const AttributeKey& EraseElement();
const AttributeKey& CreateElement();
const AttributeKey& InsertElement();
const AttributeKey& AfterElementDeserialization();
const AttributeKey& FixedCollection();
const AttributeKey& ElementKeyVariable();
const AttributeKey& Required();
const AttributeKey& RntFilePackedParams();
const AttributeKey& bBinaryDumpable();
const AttributeKey& IsLink();
const AttributeKey& EditorVisible();
const AttributeKey& CharEditorVisible();
const AttributeKey& EventGroup();
const AttributeKey& TrackGroup();
const AttributeKey& MinValue();
const AttributeKey& MaxValue();
const AttributeKey& EmptyTrack();
const AttributeKey& MinValueProperty();
const AttributeKey& MaxValueProperty();
const AttributeKey& MinValueI();
const AttributeKey& MaxValueI();
const AttributeKey& Extension();
const AttributeKey& DisplayName();
const AttributeKey& TypeSelectionEnabled();
const AttributeKey& SPointChClassSelectEnabled();
const AttributeKey& AddNewItemButtonEnabled();
const AttributeKey& DeleteItemButtonEnabled();
const AttributeKey& bEditorModeDataFlowInit();
const AttributeKey& bSkipDataFlowOrder();
const AttributeKey& CompleteGameModelActionTreeFrom();
const AttributeKey& DisableListAddRemove();
const AttributeKey& DisableListAdd();
const AttributeKey& ShowInConfig();
const AttributeKey& ShowInDevConfig();
const AttributeKey& DeprecatedVar();
const AttributeKey& WidgetReadOnly();
const AttributeKey& SetRenderItemSelectionIdCall();
const AttributeKey& ePersistenceTarget();
const AttributeKey& eLinkTarget();
const AttributeKey& bWeakLink();
const AttributeKey& ePersistenceTargetExclude();
const AttributeKey& ControlFloatStep();
const AttributeKey& InternalTag();
const AttributeKey& ControlIntStep();
const AttributeKey& InternalDevTag();
const AttributeKey& DefaultPasteValue();
const AttributeKey& FileFilter();
const AttributeKey& AssetType();
const AttributeKey& BasePath();
const AttributeKey& FolderFilter();
const AttributeKey& FileNameOnly();
const AttributeKey& eActorLinkToComponentLinkTransform();
}  // namespace base::reflection::attr

// The getters of the attribute and field value types' descriptors (refl_GetType<T>: a plain type's is
// PrimitiveType<T>::Get, base/reflection/PrimitiveType.h; a string literal's, "char const*", is the pointer
// type's, base/reflection/CPointerType.h). Each is defined in one unit of src/reflection_types/ and called here.
extern template const base::reflection::CType& base::reflection::PrimitiveType<u32>::Get();
extern template const base::reflection::CType& base::reflection::PrimitiveType<s32>::Get();
extern template const base::reflection::CType& base::reflection::PrimitiveType<f32>::Get();
extern template const base::reflection::CType& base::reflection::PrimitiveType<bool>::Get();
extern template const base::reflection::CType& base::reflection::PrimitiveType<base::global::CStrId>::Get();
extern template const base::reflection::CType& base::reflection::PrimitiveType<base::global::CRntString>::Get();
extern template const base::reflection::CType& base::reflection::PrimitiveType<base::global::CFilePathStrId>::Get();
extern template const base::reflection::CType& base::reflection::PrimitiveType<base::global::CName>::Get();
extern template const base::reflection::CType& base::reflection::PrimitiveType<base::math::CVector2D>::Get();
extern template const base::reflection::CType& base::reflection::PrimitiveType<base::math::CVector3D>::Get();
extern template const base::reflection::CType& base::reflection::PrimitiveType<base::math::CVector4D>::Get();
extern template const base::reflection::CType* base::reflection::PointerType<const char*>::Get();

namespace base::reflection {

// The descriptor of a value's type T.
template <class T>
inline const CType* ValueType() {
    return &PrimitiveType<T>::Get();
}
template <>
inline const CType* ValueType<const char*>() {
    return PointerType<const char*>::Get();
}

// An attribute key whose values are enum values of the key's own enum type.
struct TypedAttrKey {
    const AttributeKey& key;
    const CType* type;
};

// An element's attributes (0x38 bytes): values under their keys' names, created empty by the element (a type's
// on first use, TypeAttributes, fn_710009dd6c; a field's two by its constructor, fn_71000e6e4c). The insertion
// is SetAttribute (src/base/reflection/UnkReflAttrs.cpp).
struct Attributes {
    // The values under their keys' names (base::global::CRntSmallDictionary<base::global::CStrId,
    // base::reflection::CTypedValue>, one of the dictionaries the reflection registers).
    global::CRntSmallDictionary<global::CStrId, CTypedValue> values;
    // The type a new value is converted to when the registry names none for its key: the field's own type in
    // a field's first container, null in a type's and in a field's second (fn_710009dd6c, fn_71000e6e4c).
    const CType* default_type;
    // The element the attributes belong to; a key whose targets lack it takes no value. A type's are Type, a
    // field's two are Variable.
    EAttributeTarget target;

    // Empty, its dictionary allocating with flags 0x3e (a field's two, fn_71000e6e4c).
    Attributes(const CType* default_type, EAttributeTarget target)
        : values(0x3e), default_type(default_type), target(target) {}

    template <class T>
    void Add(const AttributeKey& key, const T& value) {
        SetAttribute(this, key, TypedValueRef{ValueType<T>(), &value});
    }
    // With an explicit type descriptor (enum values of a field typed by a global descriptor).
    template <class T>
    void Add(const AttributeKey& key, const CType* type, const T& value) {
        SetAttribute(this, key, TypedValueRef{type, &value});
    }
    template <class T>
    void Add(const TypedAttrKey& key, const T& value) {
        Add<T>(key.key, key.type, value);
    }
    // The same with the type getter called after the value is stored.
    template <class T, auto Get>
    void AddTyped(const AttributeKey& key, const T& value) {
        SetAttribute(this, key, TypedValueRef{Get(), &value});
    }
};
static_assert(sizeof(Attributes) == 0x38, "Attributes layout");

// A value of at most 8 bytes held in place, with its type (16 bytes; the name is inferred). Set through the type's
// functions: the old value destroyed (CType::m_destroy), the new one constructed in `storage` (m_moveConstruct or
// m_copyConstruct) and `type` set (fn_71000e8118, fn_71000e8180, fn_71000e7e54).
struct InlineValue {
    u64 storage;
    const CType* type;
};
static_assert(sizeof(InlineValue) == 0x10, "InlineValue layout");

// A class's member field (CClass::m_fields; CVariable is the engine's name, its reflected description gives the
// size). The layout is the field's constructor's (fn_71000e6e4c) and AddReflectedField's; the member names are
// inferred from their use.
struct CVariable {
    // The field's name (AddReflectedField stores it; the dictionary's key is its hash).
    global::CStrId name;
    // Where the field is in the object, or 0xffffffff for a property, which is reached through its accessors
    // (the field walk and the value read and write, src/game/UnkTU85/, src/base/reflection/UnkUnit85/).
    u32 offset;
    const CType* type;
    // The property's accessors: first the index of each among the class's functions (CClass::m_functions; a u64,
    // set by fn_71000e8118 and fn_71000e8180 when AddReflectedField is given one), then, once the class is set
    // up, a `const CFunction*` to it (fn_71000e7e54; null for index -1). Reading a property calls its getter's
    // Invoke; a field is writable when it has a setter, an offset, or a getter that returns a mutable reference
    // (fn_71000e7354).
    InlineValue getter;
    InlineValue setter;
    // The field's attributes: their default type is the field's type.
    Attributes attrs;
    // The attributes of a collection field's elements (no default type): the keys registered here are
    // element-level ones (AfterElementDeserialization, TypeSelectionEnabled on vectors of pointers, eLinkTarget
    // and bWeakLink on vectors of links, FileFilter, AssetType).
    Attributes element_attrs;
    // Two flags the field's constructor clears with one 16-bit store (fn_71000e6e4c) and the copy copies
    // (fn_71000e6fd8). The first says the field is its parent class's (the name is inferred): the class's
    // finalization (fn_7100096884) sets it, clearing the second with the same store, on each copy of a parent's
    // field it adds to the class (CFunction::inherited is the same for functions). CDaivoAIComponent's fields set
    // the second on the inherited field they show under another name (fn_71004ded68); no function of the
    // reflection reads it, so what it means is not shown.
    bool inherited;
    // Documented unknown (data/documented_unknowns.csv): cleared and copied with `inherited`, set only by
    // fn_71004ded68, read nowhere in the binary.
    bool field_0xa9;

    // Its own reflection: the functions its descriptor points to and the description naming them
    // (src/reflection/, tools/gen_reflection.py).
    static bool refl_Equals(const void* a, const void* b);
    static s32 refl_Hash();
    static const CType& refl_TypeOf(const void* obj);
    static void refl_CopyConstruct(void* dst, const void* src);
    static void refl_MoveConstruct(void* dst, const void* src);
    static void refl_Destroy(void* obj);
    struct refl_Description;
};
static_assert(sizeof(CVariable) == 0xb0, "CClass::m_fields stride; CVariable's description gives the size");

// The arguments of a reflected call (CFunction::Invoke): the values, in parameter order. The name is inferred.
struct FunctionArguments {
    CTypedValue* values;
    u64 count;
};

// The function a reflected function calls its accessor through (CFunction::invoker; the name is inferred): Invoke
// (fn_710009ad50) calls it with the function's invoker_data, the object and the converted arguments, and returns
// its result, a reflected value that holds the accessor's result (empty for a function that returns nothing).
using FunctionInvoker = CTypedValue (*)(void* data, void* object, FunctionArguments* args);

// A reflected function (CFunction is the engine's name; 0xb8 bytes, CClass::m_functions). A polymorphic class:
// its virtual table (0x7101a1b460) holds a type-info entry and 14 slots, and no other table derives from it. The
// slots are matched as free functions under their addresses (the destructor in
// src/base/reflection/reflection_FunctionAttrs_ovb0102.cpp, the rest generated); the virtual functions' names and
// the member names are inferred from what each does.
struct CFunction {  // vtable g_unk_7101a1b460
    // Slots 0 and 1: the destructor (fn_710009aae8: the parameter attributes, the attributes, the name, the
    // parameter types) and the deleting destructor (fn_710009ad28).
    virtual ~CFunction();  // fn_710009aae8
    // Slot 2 (fn_710009ad50): calls the function on `object`, each argument whose type is not a kind of its
    // parameter's converted first; an empty value when there is no invoker, too few arguments, or an argument
    // that cannot be converted. Otherwise the invoker's result: invoker(invoker_data, object, args).
    virtual CTypedValue Invoke(void* object, FunctionArguments* args);
    // Slot 3 (fn_710009b670): `inherited`.
    virtual bool IsInherited() const;
    // Slot 4 (fn_710009b678): returns field_0xb1. Documented unknown (data/documented_unknowns.csv): no caller
    // in the binary, its only references the two vtable entries.
    virtual bool vf_0x20() const;
    // Slot 5 (fn_710009b680): the return type.
    virtual const CType* GetReturnType() const;
    // Slots 6 and 7 (fn_710009b688 CFunction_ReturnsReference, fn_710009b690 CFunction_ReturnsMutableReference):
    // whether the result is a reference, and a reference to a mutable value.
    virtual bool ReturnsReference() const;
    virtual bool ReturnsMutableReference() const;
    // Slots 8 and 9 (fn_710009b6b0, fn_710009b6b8, the same body): the function's attributes. The registrations
    // call the second, so it is the one a non-const function gets.
    virtual const Attributes* Attrs() const;
    virtual Attributes* Attrs();
    // Slots 10 and 11 (fn_710009b6c0, fn_710009b6d0, the same body): a parameter's attributes.
    virtual const Attributes* ParamAttrs(u32 index) const;
    virtual Attributes* ParamAttrs(u32 index);
    // Slot 12 (fn_710009b6e0): the count of the parameters' attributes.
    virtual u32 ParamAttrCount() const;
    // Slot 13 (fn_710009b6e8): the name. The class's finalization (fn_7100096884) matches a parent's functions to
    // the class's own by it.
    virtual const base::global::CStrId& GetName() const;

    base::global::CRntVector<const CType*> params;  // parameter types (fn_7100a19530 adds one)
    base::global::CStrId name;
    const CType* return_type;
    // Data for the invoker: Invoke passes it as the invoker's first argument (invoker(invoker_data, object, args);
    // the name is inferred). Every registration sets it null and every invoker ignores its first parameter
    // (base/reflection/UnkReflValue.h), so what an invoker would keep there is not shown.
    void* invoker_data;
    FunctionInvoker invoker;  // the function that calls the accessor
    // The function's attributes (slots 8 and 9 return them) and its parameters' (slots 10 and 11 return one,
    // slot 12 the count; ResizeParameterAttributes sizes them).
    Attributes attrs;
    base::global::CRntVector<Attributes> param_attrs;
    // Whether the function is also its parent class's (the name is inferred; slot 3 returns it). The class's
    // finalization (fn_7100096884) sets it, clearing field_0xb1 with the same 16-bit store, on every function it
    // takes from the parent: on a copy of the parent's when the class has none by that name, and through
    // fn_710009b594, which adds the parent's attributes to the class's own, when it has one. No registration sets
    // it.
    bool inherited;
    // Documented unknown (data/documented_unknowns.csv): cleared with `inherited`, copied by the move
    // constructor, read only by slot 4, set nowhere in the binary.
    bool field_0xb1;
    // Two byte flags, at 0xb2 and 0xb3; the names are inferred. Four functions of the binary read them: the
    // function's virtuals CFunction_ReturnsReference (slot 6: the first) and CFunction_ReturnsMutableReference
    // (slot 7: the first and not the second), the move constructor, which copies both, and one unmatched
    // function.
    // returns_reference: of the 1,117 registrations that set it, 1,116 have an invoker that ends by wrapping a
    // pointer to the result in place (the result constructor called with 1 as its last argument), and every
    // registration of a non-void function that leaves it clear has one that wraps a copy (0 there).
    // returns_const: a dictionary's TKeyElementIterator registers its element getter with the first flag
    // alone and its TKeyElementConstIterator registers the same getter with both (matched
    // src/game/animtree/CAnimTreeDef/fn_71002db4a0.cpp; 205 element getters each way across the binary).
    bool returns_reference;
    bool returns_const;
};
static_assert(sizeof(CFunction) == 0xb8, "function array stride");

// A class's member field under the hash of its name (CClass::m_fields), or the end of the fields. The search
// counts with a 64-bit index, unlike CRntSmallDictionary::Find's.
inline CVariable* refl_FindFieldOrEnd(CClass* cls, u64 key) {
    auto& fields = cls->m_fields;
    for (u64 i = 0; i < fields.count; ++i)
        if (fields.keys[i] == key)
            return &fields.values[i];
    return fields.End();
}

// A class's member field by name, or null.
inline CVariable* refl_FindField(CClass* cls, const base::global::CName& name) {
    CVariable* it = refl_FindFieldOrEnd(cls, name.hash);
    return it == cls->m_fields.End() ? nullptr : it;
}

}  // namespace base::reflection
