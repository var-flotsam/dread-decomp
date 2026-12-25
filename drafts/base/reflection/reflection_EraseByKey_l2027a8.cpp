// Unit 281 (base::reflection): removes the first 0x28-byte entry whose key matches from a list,
// shifting the later entries down.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>
#include "types.h"

struct UnkEraseEntry_l2027a8 {
    u64 key;       // 0x0
    u64 field_0x8;
    u32 field_0x10;
    u64 field_0x14 __attribute__((packed));
    u32 field_0x1c;
    u8 field_0x20;
    u8 pad_0x21[7];

    UnkEraseEntry_l2027a8& operator=(const UnkEraseEntry_l2027a8& o) {
        key = o.key;
        field_0x8 = o.field_0x8;
        field_0x10 = o.field_0x10;
        field_0x14 = o.field_0x14;
        field_0x1c = o.field_0x1c;
        field_0x20 = o.field_0x20;
        return *this;
    }
};

struct UnkEraseList_l2027a8 {
    u8 pad_0x0[8];
    UnkEraseEntry_l2027a8* entries;  // 0x8
    u32 count;                       // 0x10
};

bool fn_71002027a8(UnkEraseList_l2027a8* self, u64 key) {
    UnkEraseEntry_l2027a8* end = self->entries + self->count;
    UnkEraseEntry_l2027a8* it = self->entries;
    if (self->count == 0)
        return false;
    if (it->key != key) {
        u32 left = self->count;
        do {
            if (--left == 0)
                return false;
            ++it;
        } while (it->key != key);
    }
    if (it == end)
        return false;
    u32 index = it - self->entries;
    if (index < self->count) {
        u32 last = self->count - 1;
        if (index < last) {
            u32 i = index;
            do {
                self->entries[i] = self->entries[i + 1];
                i++;
                last = self->count - 1;
            } while (i < last);
        }
        self->count = last;
    }
    return true;
}
