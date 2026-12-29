#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "game/UnkElem.h"
#include "types.h"

struct UnkPathPoint_b0151 {
    base::math::CVector2D pos;
    u32 kind;
};

// Unit 442's path: its points, and the length and the element of each leg.
struct UnkPath_b0151 {
    base::global::CRntVector<UnkPathPoint_b0151> points;  // 0x0
    f32 field_0x28;
    u8 closed;  // 0x2c
    u8 pad_0x2d[0x1b];
    base::global::CRntVector<f32> lengths;    // 0x48
    base::global::CRntVector<UnkElem> elems;  // 0x70
    u8 pad_0x98[0x1008];
    void* field_0x10a0;
};
static_assert(__builtin_offsetof(UnkPath_b0151, lengths) == 0x48, "UnkPath_b0151 layout");
static_assert(__builtin_offsetof(UnkPath_b0151, elems) == 0x70, "UnkPath_b0151 layout");
static_assert(__builtin_offsetof(UnkPath_b0151, field_0x10a0) == 0x10a0, "UnkPath_b0151 layout");
