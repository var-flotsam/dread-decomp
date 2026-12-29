#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/logic/collision/UnkShapeQuery_d56604.h"
#include "types.h"

// What a sweep test fills on a hit: the point, two normals, where along the sweep, and which are set.
struct UnkSweepContact {
    Vec3_d56604 point;
    Vec3_d56604 normal_a;
    Vec3_d56604 normal_b;
    f32 param;
    u32 flags;

    UnkSweepContact()
        : point(0.0f, 0.0f, 0.0f), normal_a(0.0f, 0.0f, 0.0f), normal_b(0.0f, 0.0f, 0.0f), param(0.0f), flags(0) {}
    UnkSweepContact(const UnkSweepContact& o)
        : point(o.point), normal_a(o.normal_a), normal_b(o.normal_b), param(o.param), flags(o.flags) {}
};
