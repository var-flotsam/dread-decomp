// Unit 106: distance from a point to an axis-aligned 2D box, optionally giving the closest point.
// Names and layouts are placeholders.
#include <math.h>

#include "types.h"

struct UnkPoint2D {
    f32 x;
    f32 y;
};

struct UnkBox2D {
    UnkPoint2D min;
    UnkPoint2D max;
};

f32 fn_710010d148(const UnkBox2D* box, const UnkPoint2D* point, UnkPoint2D* closest) {
    f32 px = point->x;
    f32 py = point->y;
    f32 x = box->max.x;
    if (!(px > x)) {
        x = px;
        if (px < box->min.x)
            x = box->min.x;
    }
    f32 y = box->max.y;
    if (!(y < py)) {
        y = py;
        if (box->min.y > py)
            y = box->min.y;
    }
    if (closest) {
        closest->x = x;
        closest->y = y;
    }
    const f32 eps = 0.001f;
    f32 distSq = 0.0f;
    if (!(x + eps >= point->x && x - eps <= point->x && y + eps >= point->y &&
          y - eps <= point->y)) {
        f32 dx = x - point->x;
        f32 dy = y - point->y;
        distSq = dx * dx + dy * dy;
    }
    return sqrtf(distSq);
}
