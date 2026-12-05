// Unit 85 of tools/tu_map.py: resolves two typed values of an object (+0x18 and +0x28: an inline word
// and its type) that still hold a function's index (the 8-byte type, fn_7100010e58) into a pointer to
// that function of the class (CClass+0x110, 0xb8 bytes each; null for index -1), re-typed as the
// pointer type fn_710009ba1c: the old value destroyed (type +0x40), the new one copy-constructed (type
// +0x30). Names are placeholders.
#include "base/animation/CBlendSpaceResource.h"
#include "base/reflection/CClass.h"
#include "base/reflection/ReflectedAttributes.h"
#include "types.h"

using base::reflection::CClass;
using base::reflection::CType;

const CType* fn_710009ba1c();  // a pointer type's getter

struct UnkTypedWord_b52 {
    u64 value;
    const CType* type;
};

struct UnkFunctionRefs_b52 {
    u8 pad_0x0[0x18];
    UnkTypedWord_b52 field_0x18;
    UnkTypedWord_b52 field_0x28;
};

static inline void Resolve(UnkTypedWord_b52* slot, CClass* cls) {
    if (slot->type != fn_7100010e58())
        return;
    s64 index = slot->value;
    base::reflection::CFunction* fn = index != -1 ? &cls->m_functions.values[(u32)index] : nullptr;
    const CType* type = fn_710009ba1c();
    if (slot->type) {
        slot->type->m_destroy(slot);
        slot->type = nullptr;
    }
    if (type->m_copyConstruct) {
        // The constructor is reloaded after this store.
        slot->type = type;
        type->m_copyConstruct(slot, &fn);
    }
}

void fn_71000e7e54(UnkFunctionRefs_b52* self, CClass* cls) {
    Resolve(&self->field_0x18, cls);
    Resolve(&self->field_0x28, cls);
}
