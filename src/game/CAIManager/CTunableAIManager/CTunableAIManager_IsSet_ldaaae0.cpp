// CAIManager::CTunableAIManager: whether the entry stored under a key holds a non-zero value at +8.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkTunableEntry_ldaaae0 {
    u64 field_0x0;
    u32 field_0x8;
    u8 pad_0xc[0x1c];
};

struct UnkTunableMap_ldaaae0 {
    UnkTunableEntry_ldaaae0* values;
    u32* keys;
    u32 count;

    UnkTunableEntry_ldaaae0* End() { return &values[count]; }
    UnkTunableEntry_ldaaae0* Find(u32 key) {
        for (u32 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &values[i];
        return End();
    }
    bool Has(u32 key) { return Find(key) != End(); }
    UnkTunableEntry_ldaaae0& At(u32 key) {
        u64 i = 0;
        while (i < count && keys[i] != key)
            ++i;
        return values[i];
    }
};

struct UnkTunableManager_ldaaae0 {
    u8 pad_0x0[0xbc8];
    UnkTunableMap_ldaaae0 map;  // 0xbc8
};

bool fn_7100daaae0(UnkTunableManager_ldaaae0* self, u32 key) {
    if (!self->map.Has(key))
        return false;
    return self->map.At(key).field_0x8 != 0;
}
