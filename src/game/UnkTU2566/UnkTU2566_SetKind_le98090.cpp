// Unit 2566 (hint CMinimapManager::CTunableMinimapManager): finds the record of an icon kind in a keyed
// table, adding one with that kind's tunable default value when missing.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "game/UnkTU2566.h"
#include "types.h"

struct UnkValue_le98090 {
    f32 x;
    f32 y;
    f32 z;
};

struct UnkEntry_le98090 {
    u64 field_0x0[6];
    u32 kind;                // 0x30
    UnkValue_le98090 value;  // 0x34
    u64 field_0x40[2];

    UnkEntry_le98090() {
        __builtin_memset(this, 0, sizeof(*this));
        fn_7100ea9dcc(this);
    }
};
static_assert(sizeof(UnkEntry_le98090) == 0x50, "UnkEntry_le98090 layout");

struct UnkEntryTable_le98090 {
    UnkEntry_le98090* values;  // 0x0
    u32* keys;                 // 0x8
    u32 count;                 // 0x10
    u32 capacity;              // 0x14
    u32 step;                  // 0x18

    UnkEntry_le98090* Find(u32 key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &values[i];
        return values + count;
    }
};

void fn_7100ea9c1c(UnkEntryTable_le98090* self, u32 capacity);

// The defaults inside the minimap tunables.
struct UnkTunableView_le98090 {
    u8 pad_0x0[0x24];
    UnkValue_le98090 fallback;  // 0x24
    u8 pad_0x30[0xfc];
    UnkValue_le98090 values[8];  // 0x12c
};

static inline const UnkValue_le98090& DefaultValue(u32 kind) {
    const UnkTunableView_le98090& tunable = reinterpret_cast<const UnkTunableView_le98090&>(g_tunable_minimap_manager);
    switch (kind) {
    case 1:
        return tunable.values[0];
    case 2:
        return tunable.values[1];
    case 3:
        return tunable.values[2];
    case 4:
        return tunable.values[3];
    case 5:
        return tunable.values[4];
    case 6:
        return tunable.values[5];
    case 7:
        return tunable.values[6];
    case 9:
        return tunable.values[7];
    default:
        return tunable.fallback;
    }
}

static inline UnkEntry_le98090* Back_le98090(UnkEntryTable_le98090* self) {
    return self->count ? self->values + self->count - 1 : self->values;
}

// CLEANUP(steering): fixed-store: the new entry is zeroed whole before its constructor call
UnkShape_le91414* fn_7100e98090(UnkEntryTable_le98090* self, u32 kind) {
    UnkEntry_le98090* entry = self->Find(kind);
    if (entry == self->values + self->count) {
        if (self->count == self->capacity)
            fn_7100ea9c1c(self, self->step + self->count);
        self->keys[self->count] = kind;
        new (&self->values[self->count]) UnkEntry_le98090();
        ++self->count;
        entry = Back_le98090(self);
        const UnkValue_le98090& value = DefaultValue(kind);
        entry->value.x = value.x;
        entry->value.y = value.y;
        entry->value.z = value.z;
    }
    entry->kind = kind;
    return reinterpret_cast<UnkShape_le91414*>(entry);
}
