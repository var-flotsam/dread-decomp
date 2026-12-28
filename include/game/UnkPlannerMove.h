#pragma once

// The move an actor's planner answers (fn_71010d43f8): a velocity, a scale and a weight.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "types.h"

// Unit scale, no velocity and no time (its weight) until the planner sets them.
struct UnkPlannerMove_l108004 {
    base::math::Vector3 velocity;
    base::math::Vector3 scale;
    f32 weight;  // 0x18
    u8 pad_0x1c[0x4];

    UnkPlannerMove_l108004() {
        velocity.x = 0.0f;
        velocity.y = 0.0f;
        velocity.z = 0.0f;
        scale.x = 1.0f;
        scale.y = 1.0f;
        scale.z = 1.0f;
        weight = 0.0f;
    }
};
static_assert(sizeof(UnkPlannerMove_l108004) == 0x20, "layout");
