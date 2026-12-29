#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkUnit443Vec3 {
    f32 x;
    f32 y;
    f32 z;
    UnkUnit443Vec3(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkUnit443Vec3(const UnkUnit443Vec3& o) : x(o.x), y(o.y), z(o.z) {}
    UnkUnit443Vec3 operator*(f32 s) const { return UnkUnit443Vec3(x * s, y * s, z * s); }
    UnkUnit443Vec3 operator+(const UnkUnit443Vec3& o) const { return UnkUnit443Vec3(x + o.x, y + o.y, z + o.z); }
};
