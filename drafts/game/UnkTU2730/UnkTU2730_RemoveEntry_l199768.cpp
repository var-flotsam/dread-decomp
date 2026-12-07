// Unit 2730: removes the first 16-byte entry equal to a key from an array, shifting later ones down.
// Names and layouts are placeholders.
#include "types.h"

struct UnkEntry_l199768 {
    u64 a;  // 0x0
    u64 b;  // 0x8

    ~UnkEntry_l199768() {}
};

struct UnkEntryList_l199768 {
    u8 pad_0x0[0x30];
    UnkEntry_l199768* data;  // 0x30
    u32 count;               // 0x38
};

void fn_7101199768(UnkEntryList_l199768* self, const UnkEntry_l199768* key) {
    u32 n = self->count;
    UnkEntry_l199768* data = self->data;
    u64 ka = key->a, kb = key->b;
    for (u64 i = 0; i != n; ++i) {
        if (data[i].b == kb && data[i].a == ka) {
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
