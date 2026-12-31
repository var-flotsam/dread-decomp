// Samples a quarter circle of probe points around an origin: starting straight above it at the
// given radius, steps the angle down in ten equal steps, handing each point to fn_7100118b94
// until a point lies further out than the limit, where the run ends with a point on the limit
// line and one below it, level with the origin. The sign of the direction's y picks the side. The
// unused first parameter is the owner.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "game/UnkTU108.h"
#include "game/UnkTilePoint.h"
#include "game/UnkVec2.h"
#include "types.h"

using base::math::CVector2D;

static inline CVector2D operator+(CVector2D a, CVector2D b) {
    return {a.x + b.x, a.y + b.y};
}
static inline CVector2D operator*(CVector2D v, f32 s) {
    return {v.x * s, v.y * s};
}

static inline CVector2D At(const UnkVec2* v) {
    return {v->x, v->y};
}

static inline UnkTilePoint OnPlane(const CVector2D& p) {
    return {p.x, p.y, 0.0f};
}

// -1, 0 or 1 by the sign of `v`.
static inline f32 Sign(f32 v) {
    return (f32)((v > 0.0f) - (v < 0.0f));
}

static inline void* AddPoint(void* sink, UnkTilePoint* point) {
    return fn_7100118b94(sink, reinterpret_cast<UnkVec3_71003e6530*>(point));
}

void* fn_71003e6530(void* owner, const UnkVec2* origin, f32 radius, f32 limit, const UnkVec2* dir, void* sink) {
    {
        UnkTilePoint point = OnPlane(At(origin) + CVector2D{0.0f, 1.0f} * radius);
        AddPoint(sink, &point);
    }
    const f32 step = 1.5707964f / 10.0f;
    f32 angle = 1.5707964f;
    while (angle > 0.0f) {
        angle -= step;
        f32 x = radius * cosf(angle);
        f32 y = radius * sinf(angle);
        f32 sign = Sign(dir->y);
        if (x > limit) {
            f32 edge = limit * sign;
            {
                UnkTilePoint point = OnPlane(CVector2D{edge, y} + At(origin));
                AddPoint(sink, &point);
            }
            UnkTilePoint point = OnPlane(CVector2D{edge + origin->x, origin->y});
            return AddPoint(sink, &point);
        }
        UnkTilePoint point = OnPlane(CVector2D{x * sign, y} + At(origin));
        AddPoint(sink, &point);
    }
    UnkTilePoint point = OnPlane(At(origin) + CVector2D{1.0f, 0.0f} * (Sign(dir->y) * radius));
    return AddPoint(sink, &point);
}
