// Unit CRailCameraCtrl: blends two poses (position, direction) by a factor; the direction is renormalised.
// Names and layouts are placeholders.
#include <math.h>

#include "types.h"

struct UnkRailVec_l9d77cc {
    f32 v[3];
};

struct UnkRailPose_l9d77cc {
    UnkRailVec_l9d77cc pos;
    f32 dir[3];
};

UnkRailPose_l9d77cc fn_71009d77cc(f32 t, const UnkRailPose_l9d77cc* a, const UnkRailPose_l9d77cc* b) {
    UnkRailPose_l9d77cc r = {};
    f32 inv = 1.0f - t;
    UnkRailVec_l9d77cc p;
    if (t < 1.0f) {
        p.v[0] = inv * a->pos.v[0] + b->pos.v[0] * t;
        p.v[1] = inv * a->pos.v[1] + b->pos.v[1] * t;
        p.v[2] = inv * a->pos.v[2] + b->pos.v[2] * t;
    } else {
        p = b->pos;
    }
    r.pos = p;
    f32 px = a->dir[0] * b->dir[0];
    f32 py = a->dir[1] * b->dir[1];
    f32 pz = a->dir[2] * b->dir[2];
    f32 w = sqrtf(px * px + py * py + pz * pz) >= 0.0f ? t : -t;
    f32 x = inv * a->dir[0] + w * b->dir[0];
    f32 y = inv * a->dir[1] + w * b->dir[1];
    f32 z = inv * a->dir[2] + w * b->dir[2];
    f32 s = 1.0f / (sqrtf(x * x + y * y + z * z) + 0.0001f);
    r.dir[0] = x * s;
    r.dir[1] = y * s;
    r.dir[2] = z * s;
    return r;
}
