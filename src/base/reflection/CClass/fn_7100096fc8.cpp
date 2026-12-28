// base::reflection::CClass: the types a class refers to (vtable slot 0x30): the base's (fn_710009d020),
// then each field's type, only the persistent fields' when `persistentOnly` is set.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/reflection/CType.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"
#include "base/animation/CBlendSpaceResource.h"

using base::reflection::CType;
using base::reflection::UnkReflValue;

using UnkRefsFn_l096fc8 = void (*)(const CType*, base::global::CRntVector<const CType*>*, bool);

struct UnkClassField_l096fc8 {
    u8 pad_0x0[0x10];
    const CType* type;  // 0x10
    u8 pad_0x18[0x98];
};
static_assert(sizeof(UnkClassField_l096fc8) == 0xb0, "field size");

struct UnkClass_l096fc8 {
    u8 pad_0x0[0xe8];
    UnkClassField_l096fc8* fields;  // 0xe8
    u8 pad_0xf0[0x8];
    u32 count;  // 0xf8
};

// Whether the field persists: when it has no "Persistence" attribute, or the attribute is 1.
static inline bool Persistent(UnkClassField_l096fc8* f) {
    UnkReflValue v = fn_710000cf10(f, base::reflection::attr::PersistenceKey(), true);
    if (!v.type) {
        fn_71000a1c60(&v);
        return true;
    }
    const void* p = v.by_reference == 1 || v.type->m_size >= 9 ? v.data : &v;
    s32 value = *static_cast<const s32*>(p);
    fn_71000a1c60(&v);
    return value == 1;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100096fc8(UnkClass_l096fc8* self, base::global::CRntVector<const CType*>* out, bool persistentOnly) {
    reinterpret_cast<UnkRefsFn_l096fc8>(&CType_AppendParentType)(reinterpret_cast<const CType*>(self), out, persistentOnly);
    UnkClassField_l096fc8* end = self->fields + self->count;
    for (UnkClassField_l096fc8* f = self->fields; f != end; ++f) {
        if (!persistentOnly || Persistent(f)) {
            const CType* type = f->type;
            out->PushBack(type);
        }
    }
}
