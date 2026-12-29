#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAttack.h"
#include "types.h"

struct UnkRodomithonXSuckAttack : CAttack {
    struct {
        u8 pad_0x0[0x8];
        s32 field_0x8;
        f32 field_0xc;
        f32 field_0x10;
    } field_0x28;
};
static_assert(sizeof(UnkRodomithonXSuckAttack) == 0x40, "layout");
static_assert(__builtin_offsetof(UnkRodomithonXSuckAttack, field_0x28) == 0x28, "layout");
