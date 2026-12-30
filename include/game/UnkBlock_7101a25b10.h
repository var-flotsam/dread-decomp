#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/UnkOptional.h"
#include "types.h"

// The kind-5 block (game_s2/UnkParams.h) with the vector and the flag at +0x8 as one value. Other views:
// UnkParams_7101a25b10 (game/UnkParams_7101a25b10.h) and UnkParamsVector_71006f4b0c
// (game_s2/UnkParamsVector_71006f4b0c.h).
struct UnkBlock_7101a25b10 {
    void** vtable;
    UnkOptional<base::math::CVector3D> field_0x8;
    u32 field_0x18;
    u8 field_0x1c;
    u8 pad_0x1d[3];
    void* field_0x20;
    void* field_0x28;
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;
    u8 pad_0x38;
    u8 field_0x39;
    u8 pad_0x3a;
    u8 field_0x3b;
    u8 pad_0x3c;
    u8 field_0x3d;
};
static_assert(__builtin_offsetof(UnkBlock_7101a25b10, field_0x3d) == 0x3d, "UnkBlock_7101a25b10 layout");
