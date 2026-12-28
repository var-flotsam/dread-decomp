// Unit 2730: removes the first 16-byte entry equal to a key from an array, shifting later ones down.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkEntry_l199768 {
    u64 field_0x0;
    u64 field_0x8;

    UnkEntry_l199768& operator=(const UnkEntry_l199768& other) {
        field_0x0 = other.field_0x0;
        field_0x8 = other.field_0x8;
        return *this;
    }
};

struct UnkEntryList_l199768 {
    u8 pad_0x0[0x30];
    UnkEntry_l199768* data;  // 0x30
    u32 count;               // 0x38
};

// Removes the first entry equal to `key`, shifting the later ones down.
static inline void RemoveEntry(UnkEntryList_l199768* self, const UnkEntry_l199768& key) {
    u32 n = self->count;
    for (u64 i = 0; i != n; ++i) {
        if (self->data[i].field_0x8 == key.field_0x8 && self->data[i].field_0x0 == key.field_0x0) {
            u32 last = n - 1;
            if (last > (u32)i) {
                for (;;) {
                    self->data[i] = self->data[i + 1];
                    ++i;
                    last = self->count - 1;
                    if (i >= last)
                        break;
                }
            }
            self->count = last;
            return;
        }
    }
}

void fn_7101199768(void* manager, void* entry) {
    RemoveEntry(static_cast<UnkEntryList_l199768*>(manager), *static_cast<const UnkEntry_l199768*>(entry));
}
