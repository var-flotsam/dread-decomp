// Unit 110 (2D geometry): a moving circle against an oriented box: fn_710012deb0 in the box's frame
// (the circle's start and step turned into it, the box made aligned and centred), the contact taken
// back to the world's.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkBox2D.h"
#include "game/UnkContact2D.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkPlacement2D;

struct UnkCircle2D {
    UnkVec2Result center;
    f32 radius;
    UnkCircle2D(const UnkVec2Result& c, f32 r) : center(c), radius(r) {}
};

// An oriented box: its centre, its two unit axes and its full size along them.
struct UnkOrientedBox2D_l12e400 {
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

// The step turned into the box's frame.
static inline void TurnStep(const UnkOrientedBox2D_l12e400* box, const CVector2D& step, CVector2D& local_step) {
    UnkVec2Result turned = box->ToLocal(step);
    local_step.x = turned.x;
    local_step.y = turned.y;
}

// The moving circle in the box's frame: returns the circle at its start, and fills its step and the
// box, aligned and centred. The frame is applied to the middle of the path and to the step.
static inline UnkCircle2D ToBoxFrame(const UnkOrientedBox2D_l12e400* box, const UnkCircle2D& circle, const CVector2D& move,
                                     CVector2D& local_step, UnkBox2D& aabb) {
    const CVector2D start{circle.center.x, circle.center.y};
    CVector2D rel = (start + start + move) * 0.5f - box->center;
    UnkVec2Result mid = box->ToLocal(rel);
    TurnStep(box, move, local_step);
    f32 x1 = box->size.x * 0.5f;
    f32 y1 = box->size.y * 0.5f;
    f32 x0 = box->size.x * -0.5f;
    f32 y0 = box->size.y * -0.5f;
    aabb.x0 = x0;
    aabb.y0 = y0;
    aabb.x1 = x1;
    aabb.y1 = y1;
    f32 hx = local_step.x * 0.5f;
    f32 hy = local_step.y * 0.5f;
    return UnkCircle2D(UnkVec2Result(mid.x - hx, mid.y - hy), circle.radius);
}

bool fn_710012e400(const UnkCircle2D& circle, void* x5, const UnkPlacement2D* a, UnkContactPoint* contact) {
    const CVector2D* move = static_cast<const CVector2D*>(x5);
    const UnkOrientedBox2D_l12e400* box = reinterpret_cast<const UnkOrientedBox2D_l12e400*>(a);
    UnkContact2D* out = reinterpret_cast<UnkContact2D*>(contact);

    CVector2D local_step;
    UnkBox2D aabb;
    UnkCircle2D local = ToBoxFrame(box, circle, *move, local_step, aabb);
    bool hit = fn_710012deb0(&local, reinterpret_cast<const UnkVec2Result*>(&local_step), &aabb, out);
    if (out && hit) {
        out->SetPoint(UnkLiftAt(box->ToWorld(UnkProjected(out->point)), box->center));
        out->SetNormalA(box->ToWorld(UnkProjected(out->normal_a)));
        out->SetNormalB(box->ToWorld(UnkProjected(out->normal_b)));
    }
    return hit;
}
