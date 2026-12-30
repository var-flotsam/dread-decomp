// Unit 110 (2D geometry): the outline of a box of the given size moved from one point to another:
// four corners when the move is along an axis, else six.
#include "base/math/CVector.h"
#include "types.h"

using base::math::CVector2D;

static const f32 kFloatMax = 3.4028235e+38f;
static const f32 kAxisEpsilon = 0.001f;

static inline void Set(CVector2D& p, f32 x, f32 y) {
    p.x = x;
    p.y = y;
}

// The corner of a box centred on (x, y), `dx` and `dy` away from the centre.
static inline void SetCorner(CVector2D& p, f32 x, f32 y, f32 dx, f32 dy) {
    Set(p, x + dx, y + dy);
}

// The box that holds every point it was extended by.
struct UnkBounds2D {
    CVector2D lo;
    CVector2D hi;

    UnkBounds2D() {
        Set(lo, kFloatMax, kFloatMax);
        Set(hi, -kFloatMax, -kFloatMax);
    }

    void Extend(const CVector2D& p) {
        lo.x = lo.x < p.x ? lo.x : p.x;
        lo.y = lo.y < p.y ? lo.y : p.y;
        hi.x = hi.x > p.x ? hi.x : p.x;
        hi.y = hi.y > p.y ? hi.y : p.y;
    }
};

static inline bool IsNearZero(const f32& v) {
    return v - kAxisEpsilon <= 0.0f && v + kAxisEpsilon >= 0.0f;
}

void fn_710012d4f0(const CVector2D* size, const CVector2D* a, const CVector2D* b, CVector2D* out, u32* count) {
    f32 hx = size->x * 0.5f;
    f32 hy = size->y * 0.5f;
    UnkBounds2D bounds;
    bounds.Extend(*a);
    bounds.Extend(*b);

    const CVector2D step{b->x - a->x, b->y - a->y};
    if (IsNearZero(step.x) || IsNearZero(step.y)) {
        f32 left = bounds.lo.x - hx;
        f32 bottom = bounds.lo.y - hy;
        f32 right = hx + bounds.hi.x;
        f32 top = hy + bounds.hi.y;
        Set(out[0], left, top);
        Set(out[1], right, top);
        Set(out[2], right, bottom);
        Set(out[3], left, bottom);
        *count = 4;
    } else {
        const CVector2D* left = a->x < b->x ? a : b;
        const CVector2D* right = a->x > b->x ? a : b;
        bool rising = right->y > left->y;
        SetCorner(out[0], left->x, left->y, -hx, hy);
        if (rising) {
            SetCorner(out[1], right->x, right->y, -hx, hy);
            SetCorner(out[2], right->x, right->y, hx, hy);
            SetCorner(out[3], right->x, right->y, hx, -hy);
            SetCorner(out[4], left->x, left->y, hx, -hy);
            SetCorner(out[5], left->x, left->y, -hx, -hy);
            *count = 6;
        } else {
            SetCorner(out[1], left->x, left->y, hx, hy);
            SetCorner(out[2], right->x, right->y, hx, hy);
            SetCorner(out[3], right->x, right->y, hx, -hy);
            SetCorner(out[4], right->x, right->y, -hx, -hy);
            SetCorner(out[5], left->x, left->y, -hx, -hy);
            *count = 6;
        }
    }
}
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
