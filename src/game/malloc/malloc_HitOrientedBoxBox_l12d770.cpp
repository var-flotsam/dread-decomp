// Unit 110 (2D geometry): a moving oriented box against a segment: the segment is taken into the box's
// frame and the contact back to the world's.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkSegment2D.h"
#include "base/spatial/COBox2D.h"
#include "game/UnkBox2D.h"
#include "game/UnkContact2D.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// The oriented box with the two changes of frame this unit calls.
struct UnkOrientedBox2D_l12d770 : base::spatial::COBox2D {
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

// The segment in the oriented box's frame: its middle and its direction, each turned.
static inline void ToLocalSegment(const UnkOrientedBox2D_l12d770* box, const UnkSegment2D* segment, UnkSegment2D* out) {
    f32 mid_x = (segment->end.x + segment->start.x) * 0.5f;
    f32 mid_y = (segment->end.y + segment->start.y) * 0.5f;
    CVector2D direction = Vec2(segment->end.x - segment->start.x, segment->end.y - segment->start.y);
    CVector2D offset = Vec2(mid_x - box->center.x, mid_y - box->center.y);
    UnkVec2Result center = box->ToLocal(offset);
    UnkVec2Result turned = box->ToLocal(direction);
    f32 hx = turned.x * 0.5f;
    f32 hy = turned.y * 0.5f;
    UnkSegment2D seg(CVector2D{center.x - hx, center.y - hy}, CVector2D{hx + center.x, hy + center.y});
    fn_7100125b44(out, &seg);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_710012d770(const base::spatial::COBox2D* obb, const CVector2D* delta, const UnkSegment2D* segment,
                   UnkContact2D* out) {
    const UnkOrientedBox2D_l12d770* box = static_cast<const UnkOrientedBox2D_l12d770*>(obb);
    UnkSegment2D local;
    local.start.x = 0.0f;
    local.start.y = 0.0f;
    local.end.x = 0.0f;
    local.end.y = 0.0f;
    local.field_0x10 = -1.0f;
    ToLocalSegment(box, segment, &local);

    // The oriented box in its own frame: aligned, centred on the origin.
    UnkBox2D self;
    f32 width = box->size.x;
    f32 height = box->size.y;
    f32 half_width = width * 0.5f;
    self.x0 = width * -0.5f;
    self.y0 = height * -0.5f;
    self.x1 = half_width;
    self.y1 = height * 0.5f;
    UnkVec2Result step = box->ToLocal(*delta);

    bool hit = fn_710012ce70(&self, step, &local, out);
    if (out && hit) {
        out->SetPoint(UnkLiftAt(box->ToWorld(UnkProjected(out->point)), box->center));
        out->SetNormalA(box->ToWorld(UnkProjected(out->normal_a)));
        out->SetNormalB(box->ToWorld(UnkProjected(out->normal_b)));
    }
    return hit;
}
