#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "types.h"

struct UnkPolygonShape_ee29a0;

struct UnkObject_71009ade14_0x1f0_0x10 {
    u8 pad_0x0[0x158];
    UnkPolygonShape_ee29a0* field_0x158;
};

struct UnkObject_71009ade14_0x1f0 {
    u8 pad_0x0[0x10];
    UnkObject_71009ade14_0x1f0_0x10* field_0x10;
};

// The object fn_71009ade14 and fn_71009ae460 take first.
struct UnkObject_71009ade14 {
    u8 pad_0x0[0x1d0];
    base::math::CVector2D field_0x1d0;
    base::math::CVector2D field_0x1d8;
    u8 pad_0x1e0[4];
    u32 field_0x1e4;  // polygon index in the high half, edge index in the low one
    u8 pad_0x1e8[8];
    UnkObject_71009ade14_0x1f0* field_0x1f0;
};
