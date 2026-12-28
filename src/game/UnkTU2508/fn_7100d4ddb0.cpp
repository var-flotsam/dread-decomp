// Unit 2508: a + b * (target - dot(a, b)), a vec3 result returned in memory.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkTU2508Vec3 {
    f32 x, y, z;
    UnkTU2508Vec3() {}
    UnkTU2508Vec3(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkTU2508Vec3(const UnkTU2508Vec3& o) : x(o.x), y(o.y), z(o.z) {}
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
UnkTU2508Vec3 fn_7100d4ddb0(f32 target, const UnkTU2508Vec3* a, const UnkTU2508Vec3* b) {
    f32 r = target - (a->x * b->x + a->y * b->y + a->z * b->z);
    return UnkTU2508Vec3(a->x + b->x * r, a->y + b->y * r, a->z + b->z * r);
}
