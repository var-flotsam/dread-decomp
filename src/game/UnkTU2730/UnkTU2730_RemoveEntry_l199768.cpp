// Unit 2730: removes the first 16-byte entry equal to a key from an array, shifting later ones down.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkPairAssign.h"
#include "types.h"

struct UnkEntryList_l199768 {
    u8 pad_0x0[0x30];
    UnkPair* data;  // 0x30
    u32 count;      // 0x38
};

// Removes the first entry equal to `key`, shifting the later ones down.
static inline void RemoveEntry(UnkEntryList_l199768* self, const UnkPair& key) {
    u32 n = self->count;
    for (u64 i = 0; i != n; ++i) {
        if (self->data[i].field_0x8 == key.field_0x8 && self->data[i].field_0x0 == key.field_0x0) {
            u32 last = n - 1;
            if (last > (u32)i) {
                for (;;) {
                    AssignPairWords(&self->data[i], self->data[i + 1]);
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
    RemoveEntry(static_cast<UnkEntryList_l199768*>(manager), *static_cast<const UnkPair*>(entry));
}
