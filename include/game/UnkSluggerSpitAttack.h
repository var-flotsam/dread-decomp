#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkSluggerListener.h"
#include "types.h"

struct UnkSluggerSpitAttack {
    void* vtable;
    u8 base_0x8[0x20];
    u64 field_0x28;
    u32 field_0x30;
    u8 pad_0x34[4];
    UnkSluggerListener field_0x38;
    u64 field_0x48[2];
    f32 field_0x58;
    f32 field_0x5c[9];
    u8 pad_0x80[8];
    u64 field_0x88[2];
    s32 field_0x98;
    f32 field_0x9c[12];
    u8 pad_0xcc[0x14];
    u64 field_0xe0;
};
