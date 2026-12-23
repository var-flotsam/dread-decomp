// Unit 110 (2D geometry): a moving oriented box against an aligned box: the aligned box is taken
// into the oriented box's frame and the contact back to the world's. Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkBox2D.h"
#include "game/UnkContact2D.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// An oriented box: its centre, its two unit axes and its full size along them.
struct UnkOrientedBox2D_l12d770 {
    CVector2D center;
    CVector2D axis_x;
    CVector2D axis_y;
    CVector2D size;
    f32 field_0x20;  // the rotation is the sum of these two angles
    f32 field_0x24;
    // A vector in the box's frame: its dot products with the two axes.
    UnkVec2Result ToLocal(const CVector2D& v) const asm("fn_71001106cc");
    // A vector of the box's frame back in the world's: rotated by the box's angle.
    UnkVec2Result ToWorld(const CVector2D& v) const asm("fn_71001106f8");
};

// A 3D vector's x and y (fn_710007b430), as a temporary.
struct UnkProjected : CVector2D {
    explicit UnkProjected(const CVector3D& v) { fn_710007b430(this, &v); }
};

static inline CVector3D UnkLiftAt(const UnkVec2Result& v, const CVector2D& origin) {
    return CVector3D{v.x + origin.x, v.y + origin.y, 0.0f};
}

static inline CVector2D Vec2(f32 x, f32 y) {
    CVector2D v;
    v.x = x;
    v.y = y;
    return v;
}

// The aligned box in the oriented box's frame, as its lower and upper corners.
static inline void ToLocalBounds(const UnkOrientedBox2D_l12d770* box, const UnkBox2D* aabb, UnkSegment2D* out) {
    f32 mid_x = (aabb->x1 + aabb->x0) * 0.5f;
    f32 mid_y = (aabb->y1 + aabb->y0) * 0.5f;
    CVector2D size = Vec2(aabb->x1 - aabb->x0, aabb->y1 - aabb->y0);
    CVector2D offset = Vec2(mid_x - box->center.x, mid_y - box->center.y);
    UnkVec2Result center = box->ToLocal(offset);
    UnkVec2Result extent = box->ToLocal(size);
    f32 hx = extent.x * 0.5f;
    f32 hy = extent.y * 0.5f;
    UnkSegment2D seg(CVector2D{center.x - hx, center.y - hy}, CVector2D{hx + center.x, hy + center.y});
    fn_7100125b44(out, &seg);
}

bool fn_710012d770(const UnkOrientedBox2D_l12d770* box, const CVector2D* motion, const UnkBox2D* aabb,
                   UnkContact2D* out) {
    UnkSegment2D bounds;
    bounds.start.x = 0.0f;
    bounds.start.y = 0.0f;
    bounds.end.x = 0.0f;
    bounds.end.y = 0.0f;
    bounds.field_0x10 = -1.0f;
    ToLocalBounds(box, aabb, &bounds);

    // The oriented box in its own frame: aligned, centred on the origin.
    UnkBox2D self;
    f32 width = box->size.x;
    f32 height = box->size.y;
    f32 half_width = width * 0.5f;
    self.x0 = width * -0.5f;
    self.y0 = height * -0.5f;
    self.x1 = half_width;
    self.y1 = height * 0.5f;
    UnkVec2Result step = box->ToLocal(*motion);

    bool hit = fn_710012ce70(&self, step, &bounds, out);
    if (out && hit) {
        out->SetPoint(UnkLiftAt(box->ToWorld(UnkProjected(out->point)), box->center));
        out->SetNormalA(box->ToWorld(UnkProjected(out->normal_a)));
        out->SetNormalB(box->ToWorld(UnkProjected(out->normal_b)));
    }
    return hit;
}
