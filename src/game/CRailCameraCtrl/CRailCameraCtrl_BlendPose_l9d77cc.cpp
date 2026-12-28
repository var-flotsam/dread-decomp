// Unit CRailCameraCtrl: blends two poses (position, direction) by a factor; the direction is renormalised.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/Vector3.h"
#include "types.h"

struct UnkRailPose_l9d77cc {
    base::math::Vector3 pos;
    base::math::Vector3 dir;
    UnkRailPose_l9d77cc() : pos(0.0f, 0.0f, 0.0f), dir(0.0f, 0.0f, 0.0f) {}
};

inline base::math::Vector3 Weighted_l9d77cc(f32 s, const base::math::Vector3& v) {
    return base::math::Vector3(s * v.x, s * v.y, s * v.z);
}

inline base::math::Vector3 Scaled_l9d77cc(const base::math::Vector3& v, f32 s) {
    return base::math::Vector3(v.x * s, v.y * s, v.z * s);
}

inline base::math::Vector3 Sum_l9d77cc(const base::math::Vector3& a, const base::math::Vector3& b) {
    return base::math::Vector3(a.x + b.x, a.y + b.y, a.z + b.z);
}

inline f32 Length_l9d77cc(const base::math::Vector3& v) {
    return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
}

inline base::math::Vector3 LerpPos_l9d77cc(const base::math::Vector3& a, const base::math::Vector3& b, f32 t) {
    if (!(t >= 1.0f))
        return Sum_l9d77cc(Weighted_l9d77cc(1.0f - t, a), Scaled_l9d77cc(b, t));
    return b;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
UnkRailPose_l9d77cc fn_71009d77cc(f32 t, const UnkRailPose_l9d77cc* a, const UnkRailPose_l9d77cc* b) {
    UnkRailPose_l9d77cc r;
    r.pos = LerpPos_l9d77cc(a->pos, b->pos, t);
    f32 inv = 1.0f - t;
    base::math::Vector3 product(a->dir.x * b->dir.x, a->dir.y * b->dir.y, a->dir.z * b->dir.z);
    f32 w = Length_l9d77cc(product) >= 0.0f ? t : -t;
    base::math::Vector3 dir = Sum_l9d77cc(Weighted_l9d77cc(inv, a->dir), Weighted_l9d77cc(w, b->dir));
    f32 s = 1.0f / (Length_l9d77cc(dir) + 0.0001f);
    r.dir.x = dir.x * s;
    r.dir.y = dir.y * s;
    r.dir.z = dir.z * s;
    return r;
}
