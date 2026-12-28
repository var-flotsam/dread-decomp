// CAIManager::CTunableAIManager: passes the last element's vector of the entry stored under a key to a callee.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU55.h"
#include "types.h"

struct UnkTunableItem_ldaad48 {
    u8 pad_0x0[0x8];
    u8 vec[0x10];
};

struct UnkTunableEntry_ldaad48 {
    UnkTunableItem_ldaad48* items;  // 0x0
    u32 count;                      // 0x8
    u8 pad_0xc[0x1c];
};

struct UnkTunableMap_ldaad48 {
    UnkTunableEntry_ldaad48* values;
    u32* keys;
    u32 count;

    UnkTunableEntry_ldaad48* End() { return &values[count]; }
    UnkTunableEntry_ldaad48* Find(u32 key) {
        for (u32 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &values[i];
        return End();
    }
    bool Has(u32 key) { return Find(key) != End(); }
    UnkTunableEntry_ldaad48& At(u32 key) {
        u64 i = 0;
        while (i < count && keys[i] != key)
            ++i;
        return values[i];
    }
};

struct UnkTunableManager_ldaad48 {
    u8 pad_0x0[0xbc8];
    UnkTunableMap_ldaad48 map;  // 0xbc8
};

bool fn_7100daad48(UnkTunableManager_ldaad48* self, u32 key, void* target) {
    if (!self->map.Has(key))
        return false;
    UnkTunableEntry_ldaad48& entry = self->map.At(key);
    if (entry.count == 0)
        return false;
    fn_710007b444(target, reinterpret_cast<const UnkVec3*>(&(&entry.items[entry.count])[-1].vec));
    return true;
}
