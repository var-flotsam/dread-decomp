// base::spatial::CAABox2D's unit: the distance from a point to the box (0 inside it), with the box's
// closest point to it, if asked.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVectorOps.h"
#include "base/math/IsNear.h"
#include "types.h"

using base::math::CVector2D;

namespace base::spatial {

struct CAABox2D {
    CVector2D min;
    CVector2D max;
};

}  // namespace base::spatial

// The box's closest point to a point: the point moved into the box. Also returned.
inline CVector2D GetClosestPoint(const base::spatial::CAABox2D* box, const CVector2D* point, CVector2D* closest) {
    closest->y = point->y;
    closest->x = point->x;
    if (closest->x > box->max.x)
        closest->x = box->max.x;
    else if (closest->x < box->min.x)
        closest->x = box->min.x;
    if (closest->y > box->max.y)
        closest->y = box->max.y;
    else if (closest->y < box->min.y)
        closest->y = box->min.y;
    return *closest;
}

inline bool IsNear(const CVector2D& a, const CVector2D& b) {
    return IsNear(a.x, b.x) && a.y + 0.001f >= b.y && a.y - 0.001f <= b.y;
}

// The squared distance between two points: 0 when they are as good as equal.
inline f32 DistanceSq(const CVector2D& a, const CVector2D& b) {
    if (IsNear(a, b))
        return 0.0f;
    const CVector2D from = b;
    return LengthSq(a - from);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
f32 fn_710010d148(const base::spatial::CAABox2D* box, const CVector2D* point, CVector2D* closest) {
    CVector2D clamped;
    CVector2D result = GetClosestPoint(box, point, &clamped);
    if (closest)
        *closest = result;
    return sqrtf(DistanceSq(clamped, *point));
}
