// Unit 92: the typed pointer of the field of a reflected object whose name hash matches, null when its class
// has no such field.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "game/IsLinkAttributeSet.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkTypedRef;

struct UnkReflField_ovb0221;

struct UnkField_l0eee7c {
    u8 pad_0x0[0xb0];
};

struct UnkFieldClass_l0eee7c {
    u8 pad_0x0[0xe8];
    UnkField_l0eee7c* fields;  // 0xe8
    u64* keys;                 // 0xf0
    u32 count;                 // 0xf8

    UnkField_l0eee7c* End() { return fields + count; }
    UnkField_l0eee7c* Find(u64 key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &fields[i];
        return End();
    }
    UnkField_l0eee7c* FindField(u64 key) {
        UnkField_l0eee7c* it = Find(key);
        return it != End() ? it : nullptr;
    }
};

struct UnkClassObject_l0eee7c {
    virtual const CType* GetClass();
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
UnkReflTypedPtr fn_71000eee7c(const UnkReflTypedPtr* self, const u64* key) {
    UnkFieldClass_l0eee7c* cls = reinterpret_cast<UnkFieldClass_l0eee7c*>(self->type);
    const CType* type = nullptr;
    if (cls) {
        bool isClass = fn_710009d50c(reinterpret_cast<UnkClassObject_l0eee7c*>(cls)->GetClass(), fn_7100096100());
        type = reinterpret_cast<const CType*>(self->type);
        if (!isClass)
            cls = nullptr;
    }
    UnkTypedRef ref;
    fn_71000a16e0(&ref, type, self->ptr);
    UnkField_l0eee7c* field = cls->FindField(*key);
    UnkReflTypedPtr r;
    if (!field) {
        r.type = nullptr;
        r.bits = 0;
        return r;
    }
    return fn_71000e7614(reinterpret_cast<UnkReflField_ovb0221*>(field), reinterpret_cast<const UnkReflTypedPtr*>(&ref));
}
