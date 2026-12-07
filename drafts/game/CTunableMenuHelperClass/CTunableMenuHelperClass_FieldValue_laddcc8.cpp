// CTunableMenuHelperClass's unit: the value of the field of a reflected class named by a hash, read from
// an object; an empty value when the class has no such field. Names and layouts are placeholders.
#include "base/UnkCloneHelpers.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;
using base::reflection::UnkTypedRef;

struct UnkReflField_laddcc8;
UnkReflValue fn_71000e77dc(UnkReflField_laddcc8* field, const UnkReflTypedPtr* obj);

struct UnkClassField_laddcc8 {
    u8 pad_0x0[0xb0];
};

struct UnkFieldClass_laddcc8 {
    u8 pad_0x0[0xe8];
    UnkClassField_laddcc8* fields;  // 0xe8
    u64* keys;                      // 0xf0
    u32 count;                      // 0xf8

    UnkClassField_laddcc8* End() { return fields + count; }
    UnkClassField_laddcc8* Find(u64 key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &fields[i];
        return End();
    }
    UnkClassField_laddcc8* FindField(u64 key) {
        UnkClassField_laddcc8* it = Find(key);
        return it != End() ? it : nullptr;
    }
};

struct UnkTypeObject_laddcc8 {
    virtual const CType* GetType();
};

UnkReflValue fn_7100addcc8(const UnkTypedRef* self, const u64* key) {
    UnkFieldClass_laddcc8* cls = nullptr;
    const CType* type = nullptr;
    if (self->type) {
        auto* obj = reinterpret_cast<UnkTypeObject_laddcc8*>(const_cast<CType*>(self->type));
        bool isClass = fn_710009d50c(obj->GetType(), fn_7100096100());
        type = self->type;
        if (isClass)
            cls = reinterpret_cast<UnkFieldClass_laddcc8*>(obj);
    }
    UnkTypedRef ref;
    fn_71000a16e0(&ref, type, self->ptr);
    if (UnkClassField_laddcc8* field = cls->FindField(*key))
        return fn_71000e77dc(reinterpret_cast<UnkReflField_laddcc8*>(field), reinterpret_cast<const UnkReflTypedPtr*>(&ref));
    UnkReflValue r;
    r.data = nullptr;
    r.type = nullptr;
    r.kind = 2;
    r.by_reference = 1;
    return r;
}
