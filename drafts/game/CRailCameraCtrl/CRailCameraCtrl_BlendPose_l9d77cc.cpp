// Unit CRailCameraCtrl: blends two poses (position, direction) by a factor; the direction is renormalised.
// Names and layouts are placeholders.
#include <math.h>

#include "base/math/Vector3.h"
#include "types.h"

struct UnkRailPose_l9d77cc {
    base::math::Vector3 pos;
    base::math::Vector3 dir;
    UnkRailPose_l9d77cc() : pos(0.0f, 0.0f, 0.0f), dir(0.0f, 0.0f, 0.0f) {}
};

UnkRailPose_l9d77cc fn_71009d77cc(f32 t, const UnkRailPose_l9d77cc* a, const UnkRailPose_l9d77cc* b) {
    UnkRailPose_l9d77cc r;
    base::math::Vector3 p;
    if (t < 1.0f) {
        f32 keep = 1.0f - t;
        p.x = keep * a->pos.x + b->pos.x * t;
        p.y = keep * a->pos.y + b->pos.y * t;
        p.z = keep * a->pos.z + b->pos.z * t;
    } else {
        p = b->pos;
    }
    r.pos = p;
    f32 inv = 1.0f - t;
    f32 px = a->dir.x * b->dir.x;
    f32 py = a->dir.y * b->dir.y;
    f32 pz = a->dir.z * b->dir.z;
    f32 w = sqrtf(px * px + py * py + pz * pz) >= 0.0f ? t : -t;
    f32 x = inv * a->dir.x + w * b->dir.x;
    f32 y = inv * a->dir.y + w * b->dir.y;
    f32 z = inv * a->dir.z + w * b->dir.z;
    f32 s = 1.0f / (sqrtf(x * x + y * y + z * z) + 0.0001f);
    r.dir.x = x * s;
    r.dir.y = y * s;
    r.dir.z = z * s;
    return r;
}
