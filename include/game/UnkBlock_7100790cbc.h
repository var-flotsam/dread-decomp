#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "game/UnkWord_b49.h"
#include "types.h"

// GrabLimits (game/GrabDescription.h, which describes the members) with a user-written copy of its last two words.
struct UnkBlock_7100790cbc {
    base::math::Vector3 field_0x0;
    base::math::Vector3 field_0xc;
    f32 field_0x18;
    f32 field_0x1c;
    UnkWord_b49 field_0x20;
    UnkWord_b49 field_0x24;
};
static_assert(sizeof(UnkBlock_7100790cbc) == 0x28, "UnkBlock_7100790cbc layout");
