// CAbilityShinespark unit: how far the shape can move along a segment. Casts the segment against the
// collision tree, then sweeps the shape along it, and moves `out` from `pos` by the free distance (less one
// unit), flagging a hit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/RefCounted.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "game/UnkMatrix44_7100078c9c.h"
#include "game/UnkSweep2D.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "game/UnkTU54.h"
#include "game/logic/collision/UnkBvhTreeSweep.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkVectorHolder110;
f32 fn_7100125a3c(const UnkVectorHolder110* self);

struct UnkSweepRef_l32e328 {
    base::RefCounted* ptr;

    UnkSweepRef_l32e328() : ptr(nullptr) {}
    ~UnkSweepRef_l32e328() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkSweepVec_l32e328 {
    f32 x, y, z;
    UnkSweepVec_l32e328(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

struct UnkSweepHit_l32e328 {
    UnkSweepRef_l32e328 object;
    UnkSweepRef_l32e328 field_0x8;
    s32 id;
    UnkSweepVec_l32e328 point;
    UnkSweepVec_l32e328 field_0x20;
    UnkSweepVec_l32e328 normal;
    f32 fraction;  // 0x38: how far along the cast the hit is
    u32 flags;
    u32 field_0x40;

    UnkSweepHit_l32e328()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), fraction(0),
          flags(0), field_0x40(0) {}
};

struct UnkSweepQuery_l32e328 {
    void** vtable;
    UnkSweepHit_l32e328 hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    UnkSweepQuery_l32e328(f32 x, f32 y, f32 z) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = x;
        origin.y = y;
        origin.z = z;
        field_0x68 = 0;
    }
    UnkSweepQuery_l32e328(const Vector3& base, const Vector3& offset)
        : UnkSweepQuery_l32e328(base.x + offset.x, base.y + offset.y, base.z + offset.z) {}
    ~UnkSweepQuery_l32e328() { vtable = g_unk_7101a20ed8 + 2; }
};

static inline bool NearlyZero(f32 value) {
    return !(value + 0.001f < 0.0f || !(value - 0.001f <= 0.0f));
}

// The segment's direction, flat in the plane.
static inline CVector3D Direction(const UnkSweep2D* segment) {
    UnkVec2Result direction = fn_7100125a64(segment);
    return {direction.x, direction.y, 0.0f};
}

struct UnkSweepShape_l32e328 {
    void** vtable;

    // The shape's extent from its owner's position.
    Vector3 Offset() {
        typedef Vector3 (*OffsetFn)(UnkSweepShape_l32e328*);
        return reinterpret_cast<OffsetFn>(vtable[0x68 / 8])(this);
    }
};

struct UnkSweepBody_l32e328 {
    u8 pad_0x0[0x2c];
    Vector3 center;  // 0x2c
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710032e328(void* self, const Vector3* pos, const UnkSweepBody_l32e328* body, UnkTree* tree, const u32* mask,
                   UnkSweepShape_l32e328* shape, const UnkSweep2D* segment, Vector3* out, bool* hit) {
    UnkSweepQuery_l32e328 cast(segment->start.x, segment->start.y, 0.0f);
    bool cast_hit = fn_7100d5c518(tree, *mask, reinterpret_cast<const UnkBox*>(segment), &cast, 2);
    f32 length = fn_7100125a3c(reinterpret_cast<const UnkVectorHolder110*>(segment));
    f32 distance = (cast_hit ? length * cast.hit.fraction : length) - 1.0f;

    CVector3D direction = Direction(segment);

    UnkSweepQuery_l32e328 sweep(*pos, shape->Offset());
    Vector3 center(pos->x + body->center.x, pos->y + body->center.y, pos->z + body->center.z);
    Vector3 start(center.x - direction.x, center.y - direction.y, center.z);
    u32 sweep_mask = *mask;
    UnkMatrix44_7100078c9c transform = BuildTranslationMatrixFromVec3(start);
    CVector2D delta;
    CVector2D direction_2d;
    fn_710007b430(&direction_2d, &direction);
    delta.x = distance * direction_2d.x;
    delta.y = distance * direction_2d.y;
    if (SweepShapeAgainstCollisionTree(tree, sweep_mask, reinterpret_cast<UnkShape*>(shape),
                                       reinterpret_cast<const UnkMtx44*>(&transform),
                                       reinterpret_cast<const Vec2*>(&delta), &sweep, false)) {
        distance = distance * sweep.hit.fraction - 1.0f;
        *hit = true;
    }

    *out = *pos;
    if (!(distance + 0.001f >= 0.0f) || !(distance - 0.001f <= 0.0f)) {
        f32 x = distance * direction.x + out->x;
        f32 y = distance * direction.y + out->y;
        f32 z = distance * direction.z + out->z;
        out->x = x;
        out->y = y;
        out->z = z;
    }
}
