#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkCreateEffect_l15439c;
struct UnkCreateOwner_l15439c;

struct UnkCreateComponent_l15439c {
    u8 pad_0x0[0x30];
    UnkCreateOwner_l15439c* owner;  // 0x30
    u8 pad_0x38[0x8];
    u32 field_0x40;
    u8 pad_0x44[0x8];
    f32 scale;  // 0x4c
    u8 pad_0x50[0x50];
    UnkCreateEffect_l15439c* current;  // 0xa0
};
static_assert(__builtin_offsetof(UnkCreateComponent_l15439c, current) == 0xa0, "UnkCreateComponent_l15439c layout");
