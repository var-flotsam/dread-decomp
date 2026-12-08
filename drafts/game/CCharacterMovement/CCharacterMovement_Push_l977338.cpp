// CCharacterMovement unit: the push-out vector that moves a point off a box's edge along a direction,
// picking the box corner the direction faces in X and Y. Names and layouts are placeholders.
#include <math.h>

#include "base/math/Vector3.h"
#include "types.h"

using base::math::Vector3;

struct UnkBox_l977338 {
    Vector3 a;  // 0x0
    Vector3 b;  // 0xc
};

static inline bool IsNearZero(f32 v) {
    return v - 0.001f <= 0.0f && v + 0.001f >= 0.0f;
}

Vector3 fn_7100977338(const Vector3& point, const Vector3& dir, const UnkBox_l977338& box) {
    f32 inv = 1.0f / (sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z) + 0.0001f);
    f32 nx = dir.x * inv;
    f32 ny = dir.y * inv;
    f32 nz = inv * dir.z;
    f32 dotX = nx * 1.0f + ny * 0.0f + nz * 0.0f;
    f32 dotY = nx * 0.0f + ny * 1.0f + nz * 0.0f;

    f32 px = point.x;
    f32 py = point.y;
    f32 cornerX = (dotX > 0.0f ? box.a : box.b).x;
    f32 cornerY = (dotY > 0.0f ? box.a : box.b).y;

    Vector3 result(0.0f, 0.0f, 0.0f);
    f32 dx = fabsf(px - cornerX);
    f32 dy = py - cornerY;
    f32 ady = fabsf(dy);

    if (IsNearZero(fabsf(dotY)) || IsNearZero(fabsf(dotX))) {
        if (dx > 0.001f && (dx < ady || IsNearZero(dy)))
            result.x = px - cornerX;
        else if (dy < 0.0f || dy > 0.0f)
            result.y = dy;
        return result;
    }

    f32 dist;
    if (dx > 0.001f && (dx < ady || IsNearZero(dy)))
        dist = dx;
    else if (!IsNearZero(dy))
        dist = ady;
    else
        dist = 0.0f;

    f32 scale = dist * sinf(acosf(dotX));
    result.x = dir.x * scale;
    result.y = scale * dir.y;
    result.z = scale * dir.z;
    return result;
}
