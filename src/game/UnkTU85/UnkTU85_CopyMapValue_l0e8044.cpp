// Unit 85: returns a copy of the value under a key's name in the flat map at +0x38 of the object (a member
// field's attributes, by the offsets), or the empty value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

using base::reflection::AttributeKey;
using base::reflection::UnkReflValue;

struct UnkValueMap_l0e8044 {
    u8 pad_0x0[0x38];
    UnkReflValue* values;  // 0x38
    u64* keys;             // 0x40, the names' CStrId words
    u32 count;             // 0x48

    UnkReflValue* Find(const u64& key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &values[i];
        return values + count;
    }
};

UnkReflValue fn_71000e8044(void* cls, const AttributeKey& key) {
    auto* self = static_cast<UnkValueMap_l0e8044*>(cls);
    UnkReflValue* it = self->Find(reinterpret_cast<const u64&>(key.name));
    if (it != self->values + self->count) {
        UnkReflValue r;
        r.data = nullptr;
        r.type = nullptr;
        r.alloc_flags = it->alloc_flags;
        const void* value = it->type ? base::reflection::refl_ArgValue<void>(it) : nullptr;
        fn_71000a18d4(&r, it->type, value, false);
        return r;
    }
    return base::reflection::refl_EmptyValue();
}
