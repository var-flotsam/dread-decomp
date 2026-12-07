// UnkTU883: for the entry keyed by `key` in a flat map (0x58-byte values, u64 keys, count), stores a float
// (-1 when flagged, else a tunable) in its first field. Names and layouts are placeholders.
#include "game/CCharClassLifeComponent.h"
#include "types.h"

struct UnkTunable_l5c10e4 {
    u8 pad_0x0[0x140];
    f32 field_0x140;
};

struct UnkMapEntry_l5c10e4 {
    f32 value;
    u8 pad_0x4[0x58 - 4];
};

struct UnkEntryMap_l5c10e4 {
    UnkMapEntry_l5c10e4* values;
    u64* keys;
    u32 count;

    UnkMapEntry_l5c10e4* Find(const u64& key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &values[i];
        return values + count;
    }
};

struct UnkHolder_l5c10e4 {
    u8 pad_0x0[0x149e0];
    UnkEntryMap_l5c10e4 map;
};

void fn_71005c10e4(UnkHolder_l5c10e4* self, const u64* key, bool flag) {
    UnkEntryMap_l5c10e4* map = &self->map;
    f32 amount = reinterpret_cast<UnkTunable_l5c10e4*>(&g_unk_717272fd38)->field_0x140;
    UnkMapEntry_l5c10e4* it = map->Find(*key);
    if (it != map->values + map->count) {
        if (flag)
            amount = -1.0f;
        map->Find(*key)->value = amount;
    }
}
