#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "types.h"

struct WeakHandle;

// As include/game/CollisionHit.h's CollisionHit, with its constructor.
struct UnkBlock_71010d0754 {
    WeakHandle* field_0x0 = nullptr;
    WeakHandle* field_0x8 = nullptr;
    s32 field_0x10 = -1;
    base::math::Vector3 field_0x14{0.0f, 0.0f, 0.0f};
    base::math::Vector3 field_0x20{0.0f, 0.0f, 0.0f};
    base::math::Vector3 field_0x2c{0.0f, 0.0f, 0.0f};
    u32 field_0x38 = 0;
    u32 field_0x3c = 0;
    u32 field_0x40 = 0;
};
