#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/color/CColor4F.h"
#include "types.h"

// A blend of a slot's colour: the entries of UnkSlots (game/UnkSlots.h) seen whole.
struct UnkSlotBlend {
    base::color::CColor4F from;
    base::color::CColor4F to;
    f32 time;  // left, counting down to 0
    f32 duration;
    u32 id;
    u32 kind;
    u32 mode;
};
static_assert(__builtin_offsetof(UnkSlotBlend, id) == 0x28, "UnkSlotBlend layout");
