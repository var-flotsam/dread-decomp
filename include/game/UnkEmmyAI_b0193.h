#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "types.h"

struct UnkEmmyOwner_b0193;

struct UnkEmmyAI_b0193 {
    u8 unk_0x0[0x30];
    UnkEmmyOwner_b0193* field_0x30;
    u8 unk_0x38[0x29418 - 0x38];
    u8 field_0x29418[0x10];  // a timer (fn_710002fb70)
    u8 unk_0x29428[0x29f26 - 0x29428];
    bool field_0x29f26;
    u8 unk_0x29f27[0x2a258 - 0x29f27];
    bool field_0x2a258;
    u8 unk_0x2a259[0x3];
    base::math::CVector3D point;  // 0x2a25c
};
static_assert(__builtin_offsetof(UnkEmmyAI_b0193, point) == 0x2a25c, "UnkEmmyAI_b0193 layout");
