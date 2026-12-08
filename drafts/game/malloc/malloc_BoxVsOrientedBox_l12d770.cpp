// Unit 110 (malloc, the 2D shape tests): sweeps an oriented box against an axis-aligned box by
// moving the AABB into the oriented box's frame, then turns the contact back into world space.
// Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkBox2D.h"
#include "game/UnkContact2D.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;

// An oriented box: its centre, its two unit axes and its full size along them.
struct UnkOrientedBox2D {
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

static inline CVector2D Vec2(f32 x, f32 y) {
    CVector2D v;
    v.x = x;
    v.y = y;
    return v;
}

// The AABB in the oriented box's frame, as its lower and upper corners.
static inline void ToLocalBounds(const UnkOrientedBox2D* box, const UnkBox2D* aabb, UnkSegment2D* out) {
    f32 midX = (aabb->x1 + aabb->x0) * 0.5f;
    f32 midY = (aabb->y1 + aabb->y0) * 0.5f;
    CVector2D size = Vec2(aabb->x1 - aabb->x0, aabb->y1 - aabb->y0);
    CVector2D offset = Vec2(midX - box->center.x, midY - box->center.y);
    UnkVec2Result localCenter = box->ToLocal(offset);
    UnkVec2Result localSize = box->ToLocal(size);
    f32 halfW = localSize.x * 0.5f;
    f32 halfH = localSize.y * 0.5f;
    UnkSegment2D seg(Vec2(localCenter.x - halfW, localCenter.y - halfH),
                     Vec2(halfW + localCenter.x, halfH + localCenter.y));
    fn_7100125b44(out, &seg);
}

// A 3D vector of the box's frame, flattened, back in the world's.
static inline UnkVec2Result ToWorld(const UnkOrientedBox2D* box, const base::math::CVector3D* v) {
    CVector2D flat;
    fn_710007b430(&flat, v);
    return box->ToWorld(flat);
}

bool fn_710012d770(const UnkOrientedBox2D* box, const CVector2D* motion, const UnkBox2D* aabb,
                   UnkContact2D* out) {
    UnkSegment2D bounds;
    bounds.start.x = 0.0f;
    bounds.start.y = 0.0f;
    bounds.end.x = 0.0f;
    bounds.end.y = 0.0f;
    bounds.field_0x10 = -1.0f;

    ToLocalBounds(box, aabb, &bounds);

    f32 w = box->size.x;
    f32 h = box->size.y;
    UnkBox2D self;
    self.x0 = w * -0.5f;
    self.y0 = h * -0.5f;
    self.x1 = w * 0.5f;
    self.y1 = h * 0.5f;
    UnkVec2Result step = box->ToLocal(*motion);

    bool hit = fn_710012ce70(&self, step, &bounds, out);
    if (out != nullptr && hit) {
        UnkVec2Result p = ToWorld(box, &out->point);
        out->SetPoint(p.x + box->center.x, p.y + box->center.y);
        out->SetNormalA(ToWorld(box, &out->normal_a));
        out->SetNormalB(ToWorld(box, &out->normal_b));
    }
    return hit;
}
