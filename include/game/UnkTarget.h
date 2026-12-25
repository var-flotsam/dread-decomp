#pragma once

// One object that 2 files viewed in part (both pass it to fn_7100745440, declared in game/UnkTU1159.h; both views are 0x184 bytes).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkTarget {
    u8 pad_0x0[0x64];
    f32 field_0x64;
    f32 field_0x68;
    f32 field_0x6c;
    u8 pad_0x70[0xf0];
    f32 field_0x160;
    u8 pad_0x164[0x4];
    f32 field_0x168;
    u8 pad_0x16c[0x14];
    u8 field_0x180;
};
