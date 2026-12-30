#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/Vector3.h"
#include "types.h"

// A position, and the sum of the distances between the points up to it.
struct UnkGhostAuraPoint_l308a90 {
    base::math::Vector3 pos;
    f32 distance;
    bool field_0x10;
    bool field_0x11;

    UnkGhostAuraPoint_l308a90(const base::math::Vector3& pos, f32 distance, bool flag)
        : pos(pos), distance(distance), field_0x10(flag), field_0x11(false) {}
};

using UnkGhostAuraPoints_l308a90 = base::global::CRntVector<UnkGhostAuraPoint_l308a90>;
