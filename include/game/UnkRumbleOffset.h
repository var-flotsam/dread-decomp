#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "types.h"

// The offset of a rumble's parameters or definition: three floats assigned one by one (a defaulted copy
// constructor). game/UnkRumbleWords3.h is the same slot as words.
struct UnkRumbleOffset {
    f32 x, y, z;
    UnkRumbleOffset(const base::math::CVector3D& v) : x(v.x), y(v.y), z(v.z) {}
    UnkRumbleOffset& operator=(const UnkRumbleOffset& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};
