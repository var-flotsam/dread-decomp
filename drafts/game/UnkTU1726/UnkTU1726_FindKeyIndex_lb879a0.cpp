// UnkTU1726: returns which of three global keys the object's id (+0x20) equals, or 0x7fffffff.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkKey {
    u8 pad_0x0[0x30];
    u64 id;  // 0x30
    u8 pad_0x38[0xc];
    u32 lookups;  // 0x44
};

struct UnkKeyed {
    u8 pad_0x0[0x20];
    u64 id;  // 0x20
};

extern UnkKey* g_unk_7172768948[3];

static bool Matches(UnkKeyed* self, UnkKey* key) {
    key->lookups++;
    return self->id == key->id;
}

s32 fn_7100b879a0(UnkKeyed* self) {
    s32 index = 0;
    for (UnkKey* key : g_unk_7172768948) {
        if (Matches(self, key))
            return index;
        index++;
    }
    return 0x7fffffff;
}
