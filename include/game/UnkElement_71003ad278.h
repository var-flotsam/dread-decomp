#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector4D.h"
#include "types.h"

// An element of the array of eight at +0x14818 of CBossAIComponent, counted at +0x14814 (fn_71003ad278).
struct UnkElement_71003ad278 {
    u32 field_0x0;
    u32 id;                       // 0x4: a slot's id, as fn_71001c2764 (game/UnkSlots.h) takes it
    base::math::CVector4D value;  // 0x8: a slot's value, likewise
};
static_assert(sizeof(UnkElement_71003ad278) == 0x18, "UnkElement_71003ad278 layout");
