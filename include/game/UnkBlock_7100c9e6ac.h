#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// The block that fn_7100c9e6ac and fn_7100c9f9bc give fn_7100ca0118 with the set g_unk_7172795e08: four words.
struct UnkBlock_7100c9e6ac {
    u32 field_0x0;
    u32 field_0x4;
    s32 field_0x8;
    s32 field_0xc;

    UnkBlock_7100c9e6ac(u32 a, u32 b, s32 c, s32 d) : field_0x0(a), field_0x4(b), field_0x8(c), field_0xc(d) {}
};
