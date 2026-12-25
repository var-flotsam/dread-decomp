// Unit 883: for the entry keyed by `key` in the flat map at +0x149e0 (0x58-byte values), stores a
// time in its first field: -1 when flagged, else a tunable.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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
    bool Contains(const u64& key) { return Find(key) != &values[count]; }
    u64 IndexOf(const u64& key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == key)
                return i;
        return count;
    }
};

struct UnkHolder_l5c10e4 {
    u8 pad_0x0[0x149e0];
    UnkEntryMap_l5c10e4 map;
};

void fn_71005c10e4(UnkHolder_l5c10e4* self, const u64* key, bool flag) {
    f32 amount = reinterpret_cast<const UnkTunable_l5c10e4&>(g_tunable_char_class_life_component).field_0x140;
    if (self->map.Contains(*key)) {
        if (flag)
            amount = -1.0f;
        self->map.values[self->map.IndexOf(*key)].value = amount;
    }
}
