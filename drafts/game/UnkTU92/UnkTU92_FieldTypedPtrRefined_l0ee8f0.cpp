// Unit 92: the typed pointer of the field of a reflected object whose name hash matches, with the object typed
// by its dynamic type first; null when its class has no such field. Names and layouts are placeholders.
#include "base/UnkCloneHelpers.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkTypedRef;

struct UnkReflField;
UnkReflTypedPtr GetReflectedFieldTypedPtr(UnkReflField* field, const UnkReflTypedPtr* obj);

struct UnkField_l0ee8f0 {
    u8 pad_0x0[0xb0];
};

struct UnkFieldClass_l0ee8f0 {
    u8 pad_0x0[0xe8];
    UnkField_l0ee8f0* fields;  // 0xe8
    u64* keys;                 // 0xf0
    u32 count;                 // 0xf8

    UnkField_l0ee8f0* End() { return fields + count; }
    UnkField_l0ee8f0* Find(const u64* key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == *key)
                return &fields[i];
        return End();
    }
    UnkField_l0ee8f0* FindField(const u64* key) {
        UnkField_l0ee8f0* it = Find(key);
        return it != End() ? it : nullptr;
    }
};

struct UnkClassObject_l0ee8f0 {
    virtual const CType* GetClass();
};

UnkReflTypedPtr fn_71000ee8f0(const UnkReflTypedPtr* self, const u64* key) {
    UnkFieldClass_l0ee8f0* cls = reinterpret_cast<UnkFieldClass_l0ee8f0*>(self->type);
    char* type = nullptr;
    if (cls) {
        if (!fn_710009d50c(reinterpret_cast<UnkClassObject_l0ee8f0*>(cls)->GetClass(), fn_7100096100()))
            cls = nullptr;
        type = self->type;
    }
    UnkReflTypedPtr ref;
    void* ptr = self->ptr;
    ref.type = fn_710009dcd8(type, ptr);
    ref.ptr = ptr;
    UnkField_l0ee8f0* field = cls->FindField(key);
    UnkReflTypedPtr r;
    if (!field) {
        r.type = nullptr;
        r.bits = 0;
        return r;
    }
    return GetReflectedFieldTypedPtr(reinterpret_cast<UnkReflField*>(field), &ref);
}
