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

extern UnkKey* g_unk_7172768960[3];

static bool Matches(UnkKeyed* self, UnkKey* key) {
    key->lookups++;
    return self->id == key->id;
}

s32 fn_7100b87a30(UnkKeyed* self) {
    s32 index = 0x7fffffff;
    if (Matches(self, g_unk_7172768960[0]))
        index = 0;
    else if (Matches(self, g_unk_7172768960[1]))
        index = 1;
    else if (Matches(self, g_unk_7172768960[2]))
        index = 2;
    return index;
}
