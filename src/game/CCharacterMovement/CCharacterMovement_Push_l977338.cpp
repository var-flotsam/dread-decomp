// CCharacterMovement unit: the push-out vector that moves a point off a box's edge, picking the box
// corner the given direction faces in X and Y.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "game/UnkVec3fOps.h"
#include "types.h"

using base::math::Vector3;

struct UnkBox_l977338 {
    Vector3 field_0x0;  // 0x0
    Vector3 field_0xc;  // 0xc
};

static inline bool IsNearZero_l977338(f32 v) {
    return v - 0.001f <= 0.0f && v + 0.001f >= 0.0f;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
Vector3 fn_7100977338(const Vector3& point, const Vector3& dir, const UnkBox_l977338& box) {
    const Vector3 normal = Normalized(dir);
    const f32 dotY = Dot(normal, Vector3(0.0f, 1.0f, 0.0f));
    const f32 dotX = Dot(normal, Vector3(1.0f, 0.0f, 0.0f));

    const f32 cornerX = (dotX > 0.0f ? box.field_0x0 : box.field_0xc).x;
    const f32 pointX = point.x;
    const f32 pointY = point.y;
    const f32 cornerY = (dotY > 0.0f ? box.field_0x0 : box.field_0xc).y;

    Vector3 result(0.0f, 0.0f, 0.0f);
    const f32 distX = fabsf(pointX - cornerX);
    const f32 offsetY = pointY - cornerY;
    const f32 distY = fabsf(offsetY);

    if (IsNearZero_l977338(fabsf(dotY)) || IsNearZero_l977338(fabsf(dotX))) {
        if (distX > 0.001f && (IsNearZero_l977338(offsetY) || distX < distY))
            result.x = pointX - cornerX;
        else if (offsetY < 0.0f || offsetY > 0.0f)
            result.y = offsetY;
        return result;
    }

    f32 dist = 0.0f;
    if (distX > 0.001f && (IsNearZero_l977338(offsetY) || distX < distY))
        dist = distX;
    else if (!IsNearZero_l977338(offsetY))
        dist = distY;

    const f32 length = dist * sinf(acosf(fabsf(dotX)));
    Vector3 push = dir;
    push.x *= length;
    push.y *= length;
    push.z *= length;
    result = push;
    return result;
}
