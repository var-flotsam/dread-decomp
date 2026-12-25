// CType (unit 81): the type a type is serialized as. Its "sSerializationType" attribute names it
// by string id, looked up in the registry of types by hash; a type without one is its own.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/animation/CBlendSpaceResource.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkTU83.h"
#include "types.h"

using base::global::CStrId;
using base::global::StringPoolEntry;
using base::reflection::CType;
using base::reflection::UnkReflValue;
using base::reflection::refl_ArgValue;

namespace {

// A copy of the attribute stored under `name`, or an empty value when the type has none.
inline UnkReflValue Attribute(const CType* type, const CStrId& name) {
    UnkReflValue r;
    if (base::reflection::Attributes* attrs = type->m_attributes) {
        UnkReflValue* it = attrs->values.Find(name);
        if (it != attrs->values.End()) {
            r.data = nullptr;
            r.type = nullptr;
            r.alloc_flags = it->alloc_flags;
            const CType* t = reinterpret_cast<const CType*>(it->type);
            const void* value = nullptr;
            if (t)
                value = it->by_reference == 1 || t->m_size > 8 ? it->data : static_cast<const void*>(it);
            fn_71000a18d4(&r, t, value, false);
            return r;
        }
    }
    r.data = nullptr;
    r.type = nullptr;
    r.alloc_flags = 2;
    r.by_reference = 1;
    return r;
}

// Whether `type` (not null) is T's type or derives from it.
template <class T>
inline bool IsKindOf(const CType* type) {
    const CType* base = base::reflection::ValueType<T>();
    do {
        if (type == base)
            return true;
        type = type->m_parent;
    } while (type);
    return false;
}

// The 64-bit hash of an id's string.
inline u64 HashOf(const CStrId& id) {
    return static_cast<const StringPoolEntry*>(id.data)->Key();
}

}  // namespace

const CType* fn_710009deb0(const CType* self) {
    static CStrId s_name("sSerializationType", true);
    UnkReflValue value = Attribute(self, s_name);
    // The registry's entries are the types themselves.
    const UnkVersionEntry* entry = reinterpret_cast<const UnkVersionEntry*>(self);
    if (value.type) {
        CStrId name;
        if (value.type && IsKindOf<CStrId>(reinterpret_cast<const CType*>(value.type)))
            name = *refl_ArgValue<CStrId>(&value);
        UnkVersionRegistry* registry = g_unk_7101d4c8d0;
        u64 hash = HashOf(name);
        entry = fn_71000a5118(registry, &hash);
    }
    fn_71000a1c60(&value);
    return reinterpret_cast<const CType*>(entry);
}
