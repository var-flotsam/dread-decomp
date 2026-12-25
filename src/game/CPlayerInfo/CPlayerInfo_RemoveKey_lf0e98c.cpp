// CPlayerInfo unit: removes a key from the key list stored under two ids in a two-level flat map, drops
// the inner entry once its list no longer reports set, and marks an emptied outer entry.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CPlayerInfo.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU39.h"
#include "types.h"

struct UnkKeyEntry_lf0e98c {
    u8 pad_0x0[0xb0];
};

struct UnkKeyMap_lf0e98c {
    UnkKeyEntry_lf0e98c* values;  // 0x0
    u64* keys;                    // 0x8
    u32 count;                    // 0x10

    UnkKeyEntry_lf0e98c* Find(const u64& key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &values[i];
        return values + count;
    }
};

struct UnkPropertyArrays;
struct UnkPlayerInfoValue_ovb0071;
UnkPlayerInfoValue_ovb0071* fn_7100f0eaec(UnkPropertyArrays* self, UnkPlayerInfoValue_ovb0071* it);

inline void UnkRemoveKey_lf0e98c(UnkKeyMap_lf0e98c& map, const u64& entry_key, base::global::CStrId* key) {
    UnkKeyEntry_lf0e98c* entry = map.Find(entry_key);
    if (entry != &map.values[map.count]) {
        fn_710002ffb4(reinterpret_cast<UnkGuiKeyList*>(entry), key);
        if (!fn_710002fb70(entry))
            fn_7100f0eaec(reinterpret_cast<UnkPropertyArrays*>(&map),
                          reinterpret_cast<UnkPlayerInfoValue_ovb0071*>(entry));
    }
}

struct UnkGroup_lf0e98c {
    u8 state;  // 0x0
    u8 pad_0x1[0x7];
    UnkKeyMap_lf0e98c map;  // 0x8
    u8 pad_0x20[0x10];
};
static_assert(sizeof(UnkGroup_lf0e98c) == 0x30, "placeholder layout");

struct UnkGroupMap_lf0e98c {
    UnkGroup_lf0e98c* values;  // 0x0
    u64* keys;                 // 0x8
    u32 count;                 // 0x10

    UnkGroup_lf0e98c* Find(const u64& key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &values[i];
        return values + count;
    }
};

struct UnkPlayerInfo_lf0e98c {
    u8 pad_0x0[0x320];
    UnkGroupMap_lf0e98c groups;  // 0x320
};

void fn_7100f0e98c(void* info, void* group_key, void* entry_key, void* key) {
    UnkPlayerInfo_lf0e98c* self = static_cast<UnkPlayerInfo_lf0e98c*>(info);
    UnkGroup_lf0e98c* group = self->groups.Find(*static_cast<const u64*>(group_key));
    if (group == self->groups.values + self->groups.count)
        return;
    UnkRemoveKey_lf0e98c(group->map, *static_cast<const u64*>(entry_key),
                         static_cast<base::global::CStrId*>(key));
    if (group->map.count == 0 && group->state == 0)
        group->state = 2;
}
