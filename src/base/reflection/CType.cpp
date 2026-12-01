// Two helpers of reflected types (base::reflection::CType's unit, 0x710009c7b4): the dynamic
// type of an object through a descriptor's getter, and the assignment of a typed value into
// another type's value (declared in base/reflection/UnkReflTypedPtr.h and
// base/UnkCloneHelpers.h).
#include "base/UnkCloneHelpers.h"
#include "base/animation/CBlendSpaceResource.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "game/UnkTU83.h"

// The object's dynamic type through `type`'s getter (CType+0x68), null when it has none.
char* fn_710009dcd8(char* type, void* obj) {
    auto* t = reinterpret_cast<base::reflection::CType*>(type);
    if (t->m_typeOf)
        return reinterpret_cast<char*>(const_cast<base::reflection::CType*>(&t->m_typeOf(obj)));
    return nullptr;
}

// A new object of `type` from the default allocator, built in place by the type's constructor
// (CType+0x28) and paired with its dynamic type; both null when the allocation fails or the type
// has no constructor. CType declares that constructor without parameters (SlotFn), but it takes the
// object: the original leaves the allocation's result in x0 for it, which x86-64 does not forward.
base::reflection::UnkReflTypedPtr fn_710009d6d0(const base::reflection::CType* type, u32 flags) {
    base::reflection::UnkReflTypedPtr r;
    void* obj = GetDefaultAllocator()->vf_0x40(type->m_size, 8, flags);
    base::reflection::SlotFn ctor = type->m_construct;
    if (obj && ctor) {
        reinterpret_cast<void (*)(void*)>(ctor)(obj);
        r.type = type->m_typeOf
                     ? reinterpret_cast<char*>(const_cast<base::reflection::CType*>(&type->m_typeOf(obj)))
                     : nullptr;
        r.ptr = obj;
        return r;
    }
    r.type = nullptr;
    r.ptr = nullptr;
    return r;
}

namespace {
// A conversion registered for a type (the container at CType+0xb8: keys at +0xc0, values at
// +0xb8, count at +0xc8): a function at +0x10 taking the destination and source pointers.
struct UnkTypeConversion {
    u64 field_0x0;
    u64 field_0x8;
    void (*convert)(void* dst, void* src);
};

struct UnkConversionLookup {
    UnkTypeConversion** values;
    u64* keys;
    u32 count;

    UnkTypeConversion** End() { return &values[count]; }
    UnkTypeConversion** Find(u64 key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &values[i];
        return End();
    }
};
}  // namespace

// NON_MATCHING(minor): same behaviour; the original tests the found slot against the end of the
// array without folding the miss case and lays the equal-type branch out last (16%).
bool fn_710009d7a8(const base::reflection::CType* type, base::reflection::UnkTypedRef* dst,
                   base::reflection::UnkTypedRef* src) {
    using namespace base::reflection;
    const CType* t = src->type;
    if (t != type) {
        u64 key = *reinterpret_cast<const u64*>(reinterpret_cast<const char*>(type->sName.data) + 0x30);
        do {
            UnkConversionLookup a{static_cast<UnkTypeConversion**>(t->m_conversions.data),
                                  static_cast<u64*>(t->m_conversions.keys), t->m_conversions.count};
            UnkTypeConversion** p = a.Find(key);
            if (p != a.End()) {
                if (!*p)
                    return false;
                (*p)->convert(dst->ptr, src->ptr);
                return true;
            }
            t = t->m_parent;
        } while (t);
        return false;
    }
    if (type->m_copyAssign) {
        type->m_copyAssign(dst->ptr, src->ptr);
        return true;
    }
    return false;
}

// ---- fn_710009ec00: registering a type ----

#include "base/reflection/ReflectedAttributes.h"

extern base::reflection::CType* g_unk_7101d5bdc0;  // the registry's list of types (linked through CType+0x88)
using base::reflection::AttributeKey;

// The type's attribute container (CType+0x80), created on first use (fn_710009dd6c inlined).
struct UnkReflAttrsInit {
    void* values;
    void* keys;
    u32 count;
    u32 capacity;
    u32 step;
    u32 flags;
    base::IAllocator* allocator;
    void* field_0x28;
    u32 field_0x30;
};
static inline base::reflection::Attributes* AttrsOf(base::reflection::CType* type) {
    auto* attrs = reinterpret_cast<UnkReflAttrsInit*>(type->m_attributes);
    if (!attrs) {
        attrs = static_cast<UnkReflAttrsInit*>(fn_71000839a0(0x38, 0x3e));
        attrs->values = nullptr;
        attrs->keys = nullptr;
        attrs->count = 0;
        attrs->capacity = 0;
        attrs->step = 10;
        attrs->flags = 0x3e;
        attrs->allocator = GetDefaultAllocator();
        attrs->field_0x28 = nullptr;
        attrs->field_0x30 = 0;
        type->m_attributes = reinterpret_cast<base::reflection::Attributes*>(attrs);
    }
    return reinterpret_cast<base::reflection::Attributes*>(attrs);
}

// Adds `type` to the front of the registry's list; in editor builds it is first marked "_EditorOnly".
void fn_710009ec00(void* list, void* object) {
    auto* type = static_cast<base::reflection::CType*>(object);
    if (g_unk_7101d5bdd8) {
        base::reflection::Attributes* attrs = AttrsOf(type);
        const base::reflection::AttributeKey& key = fn_710000d120();
        bool value = true;
        attrs->Add(key, value);
    }
    if (g_unk_7101d5bdc0)
        type->m_nextRegistered = g_unk_7101d5bdc0;
    g_unk_7101d5bdc0 = type;
}
