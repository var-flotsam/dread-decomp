// CCharClassCollisionComponent: looks a u32 value up by u64 key in the component's table, with a default
// value when the key is missing. Names and layouts are placeholders.
#include "types.h"

struct UnkCollisionTable_l79a8b8 {
    u8 pad_0x0[0x98];
    u32 defaultValue;  // 0x98
    u8 pad_0x9c[4];
    u32* values;  // 0xa0
    u64* keys;    // 0xa8
    u32 count;    // 0xb0

    u32* End() { return &values[count]; }
    u32* Find(const u64& key) {
        for (u32 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &values[i];
        return End();
    }
    bool Has(const u64& key) { return Find(key) != End(); }
    u32& At(const u64& key) {
        u32* value = values;
        u64* k = keys;
        for (u32 n = count; n; --n, ++k, ++value)
            if (*k == key)
                return *value;
        return values[count];
    }
};

u32 fn_710079a8b8(UnkCollisionTable_l79a8b8* self, const u64* key) {
    if (!self->Has(*key))
        return self->defaultValue;
    return self->At(*key);
}
