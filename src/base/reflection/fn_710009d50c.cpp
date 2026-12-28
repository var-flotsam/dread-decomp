// The is-kind-of test of reflected types (declared in base/reflection/UnkReflCast.h): whether
// `type` is `base` or derives from it, walking the parent chain (CType::m_parent).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "base/reflection/UnkReflCast.h"
#include "base/UnkCloneCalls.h"

bool fn_710009d50c(const base::reflection::CType* type, const base::reflection::CType* base) {
    for (; type; type = type->m_parent) {
        if (type == base)
            return true;
    }
    return false;
}

// The same test that also accepts a type `current` is registered under in a type's (or an ancestor's)
// array at +0xb8: values (non-null when the type takes it) keyed by the hash of a type's name.
struct UnkTypeLinkTag;
using UnkTypeLinks = base::UnkKeyedArray<UnkTypeLinkTag, u64, void*>;

bool fn_710009d52c(const base::reflection::CType* type, const base::reflection::CType* current) {
    for (const base::reflection::CType* t = type; t; t = t->m_parent) {
        if (t == current)
            return true;
    }
    u64 key = current->sName.data->Key();
    // The type is not checked for null again (the original reads a null type's array).
    do {
        auto* links = reinterpret_cast<UnkTypeLinks*>(
            const_cast<base::global::CRntSmallDictionary<u64, base::reflection::TypeConverter*>*>(&type->m_conversions));
        void** slot = links->Find(key);
        if (slot != links->End())
            return *slot != nullptr;
    } while ((type = type->m_parent));
    return false;
}
