#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector4D.h"
#include "types.h"

struct UnkColorTarget252 {
    u8 pad_0x0[0x30];
    base::math::CVector4D* color;  // 0x30
};

struct UnkSlotRecord252 {
    u8 pad_0x0[0x14c];
    base::math::CVector4D field_0x14c[10];
    u8 pad_0x1ec[0x4];
    UnkColorTarget252* field_0x1f0[10];
    base::math::CVector4D field_0x240[10];
    UnkColorTarget252* field_0x2e0[10];
};
static_assert(__builtin_offsetof(UnkSlotRecord252, field_0x1f0) == 0x1f0, "UnkSlotRecord252 layout");
static_assert(__builtin_offsetof(UnkSlotRecord252, field_0x240) == 0x240, "UnkSlotRecord252 layout");
static_assert(__builtin_offsetof(UnkSlotRecord252, field_0x2e0) == 0x2e0, "UnkSlotRecord252 layout");
