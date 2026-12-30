// build-flags: debug-info
// CAbilityShinespark unit: the slide along a surface. The sweep moves the shape along a segment as far as it
// is free; the slide probes the surface around the shape after a hit, sweeps the shape along the part that is
// found and gives the new position; at a wall it also gives the id of the action to take.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/RefCounted.h"
#include "base/math/CVector.h"
#include "base/math/IsNear.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "game/UnkAssignedSlot.h"
#include "game/UnkCollisionHit_7101a20ed8.h"
#include "game/UnkGameManager.h"
#include "game/UnkMatrix44_7100078c9c.h"
#include "game/UnkSweep2D.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "game/UnkTU53.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3fOps.h"
#include "game/logic/collision/UnkBvhTreeSweep.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkVectorHolder110;
f32 fn_7100125a3c(const UnkVectorHolder110* self);

struct UnkSweepQuery_l32e328 {
    void** vtable;
    UnkCollisionHit_7101a20ed8 hit;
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

// The segment's direction, flat in the plane.
static inline CVector3D DirectionOf(const UnkSweep2D* segment) {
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

void fn_710032e328(void* self, const Vector3* pos, const UnkSweepBody_l32e328* body, UnkTree* tree, const u32* mask,
                   UnkSweepShape_l32e328* shape, const UnkSweep2D* segment, Vector3* out, bool* hit) {
    UnkSweepQuery_l32e328 cast(segment->start.x, segment->start.y, 0.0f);
    bool cast_hit = fn_7100d5c518(tree, *mask, reinterpret_cast<const UnkBox*>(segment), &cast, 2);
    f32 length = fn_7100125a3c(reinterpret_cast<const UnkVectorHolder110*>(segment));
    f32 distance = (cast_hit ? length * cast.hit.fraction : length) - 1.0f;

    CVector3D direction = DirectionOf(segment);

    UnkSweepQuery_l32e328 sweep(*pos, shape->Offset());
    Vector3 center = body->center;
    center.x += pos->x;
    center.y += pos->y;
    center.z += pos->z;
    Vector3 start = center - Vector3(direction.x, direction.y, 0.0f);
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

f32 fn_71000764a0(const UnkPoint3f* from, const UnkPoint3f* to, const UnkPoint3f* planePoint, UnkPoint3f* outHit,
                  const UnkPoint3f* givenDir, f32* outDist);

// A reference to a counted object, released when the count drops to zero; assigned out of line.
struct UnkHitRef_l32c000 {
    base::RefCounted* ptr;

    UnkHitRef_l32c000() : ptr(nullptr) {}
    ~UnkHitRef_l32c000() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
    UnkHitRef_l32c000& operator=(const UnkHitRef_l32c000& other) {
        fn_71002a5d1c(reinterpret_cast<UnkAssignedSlot*>(this), reinterpret_cast<const UnkAssignedSlot*>(&other));
        return *this;
    }
};

// A hit: the object and a second reference, an id, the point, two vectors, how far along it is and flags.
struct UnkHit_l32c000 {
    UnkHitRef_l32c000 object;
    UnkHitRef_l32c000 field_0x8;
    s32 id;
    Vector3 point;
    Vector3 field_0x20;
    Vector3 normal;
    f32 fraction;  // 0x38
    u32 flags;
    u32 field_0x40;

    UnkHit_l32c000()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), fraction(0.0f),
          flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkHit_l32c000) == 0x48, "UnkHit_l32c000 layout");

// The segment cast's callback object: the closest hit so far and the segment's origin.
struct UnkCast_l32c000 {
    void** vtable;
    UnkHit_l32c000 hit;  // 0x8
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;  // 0x58
    u64 field_0x68;

    explicit UnkCast_l32c000(const Vector3& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkCast_l32c000() { vtable = g_unk_7101a20ed8 + 2; }
    UnkCast_l32c000& operator=(const UnkCast_l32c000& o) {
        hit.object = o.hit.object;
        hit.field_0x8 = o.hit.field_0x8;
        hit.id = o.hit.id;
        hit.point = o.hit.point;
        hit.field_0x20 = o.hit.field_0x20;
        hit.normal = o.hit.normal;
        hit.fraction = o.hit.fraction;
        hit.flags = o.hit.flags;
        hit.field_0x40 = o.hit.field_0x40;
        field_0x50 = o.field_0x50;
        origin.x = o.origin.x;
        origin.y = o.origin.y;
        origin.z = o.origin.z;
        field_0x68 = o.field_0x68;
        return *this;
    }
};
static_assert(sizeof(UnkCast_l32c000) == 0x70, "UnkCast_l32c000 layout");

// A segment: its two ends and the vector between them.
struct UnkSegment_l32c000 {
    UnkVec2Result start;
    UnkVec2Result end;
    UnkVec2Result delta;

    UnkSegment_l32c000(const UnkVec2Result& s, const UnkVec2Result& e) : start(s), end(e), delta(e.x - s.x, e.y - s.y) {}
    UnkSegment_l32c000& operator=(const UnkSegment_l32c000& other) asm("fn_71001259f4");
};

struct UnkBounds_l32c000 {
    CVector3D min;
    CVector3D max;
};

struct UnkShape_l32c000 {
    void** vtable;
    u8 field_0x8[0x10];

    UnkBounds_l32c000 Bounds() {
        typedef UnkBounds_l32c000 (*BoundsFn)(UnkShape_l32c000*, const void*);
        return reinterpret_cast<BoundsFn>(vtable[0x28 / 8])(this, &field_0x8);
    }
    // The shape's extent from its owner's position.
    Vector3 Offset() {
        typedef Vector3 (*OffsetFn)(UnkShape_l32c000*);
        return reinterpret_cast<OffsetFn>(vtable[0x68 / 8])(this);
    }
};

struct UnkCollider_l32c000 {
    u8 pad_0x0[0x158];
    UnkShape_l32c000* shape;  // 0x158
};

struct UnkMover_l32c000 {
    void** vtable;
    u8 pad_0x8[0x58 - 0x8];
    Vector3 direction;  // 0x58
    u8 pad_0x64[0x3cc - 0x64];
    u32 mask;  // 0x3cc

    UnkCollider_l32c000* Collider() {
        typedef UnkCollider_l32c000* (*ColliderFn)(UnkMover_l32c000*);
        return reinterpret_cast<ColliderFn>(vtable[0x2a8 / 8])(this);
    }
};

struct UnkBody_l32c000 {
    u8 pad_0x0[0x58];
    Vector3 direction;  // 0x58
    u8 pad_0x64[0x2325 - 0x64];
    bool field_0x2325;
};

struct UnkActor_l32c000 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x1f8 - 0x78];
    UnkMover_l32c000* mover;  // 0x1f8
    u8 pad_0x200[0x8];
    UnkBody_l32c000* body;  // 0x208
};

struct UnkOwner_l32c000 {
    u8 pad_0x0[0x30];
    UnkActor_l32c000* actor;  // 0x30
};

struct UnkShinespark_l32c000 {
    u8 pad_0x0[0xc0];
    UnkOwner_l32c000* owner;  // 0xc0
};

struct UnkContact_l32c000 {
    u8 pad_0x0[0x14];
    Vector3 point;  // 0x14
    u8 pad_0x20[0xc];
    Vector3 normal;  // 0x2c
};

static inline UnkVec2Result Flat(Vector3 v) {
    return UnkVec2Result(v.x, v.y);
}

static inline UnkVec2Result operator-(const UnkVec2Result& a, const UnkVec2Result& b) {
    return UnkVec2Result(a.x - b.x, a.y - b.y);
}

static inline const UnkPoint3f* AsPoint(const Vector3& v) {
    return reinterpret_cast<const UnkPoint3f*>(&v);
}

// Dot (game/UnkVec3fOps.h) with its operands by value.
static inline f32 DotOf(Vector3 a, Vector3 b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static inline Vector3 Scaled(const Vector3& a, const Vector3& b) {
    return Vector3(a.x * b.x, a.y * b.y, a.z * b.z);
}

static inline const UnkSweep2D* Sweep(const UnkSegment_l32c000& segment) {
    return reinterpret_cast<const UnkSweep2D*>(&segment);
}

// Sweeps the shape from one point to the other; whether it hit something is not kept.
static inline void SweepBetween(UnkShinespark_l32c000* self, const Vector3* pos, const UnkSweepBody_l32e328* body, UnkTree* tree, const u32& mask,
                                UnkSweepShape_l32e328* shape, const UnkVec2Result& from, const UnkVec2Result& to,
                                Vector3* out) {
    UnkSweep2D segment = {{from.x, from.y}, {to.x, to.y}, {to.x - from.x, to.y - from.y}};
    bool hit = false;
    fn_710032e328(self, pos, body, tree, &mask, shape, &segment, out, &hit);
}

static inline bool Cast(UnkTree* tree, u32 mask, const UnkSegment_l32c000& segment, UnkCast_l32c000* cast) {
    return fn_7100d5c518(tree, mask, reinterpret_cast<const UnkBox*>(&segment), cast, 2);
}

// Where the actor faces: the mover's direction without a body, the transform's forward axis while the body
// is held, else the body's own.
static inline Vector3 Facing(UnkActor_l32c000* actor) {
    UnkBody_l32c000* body = actor->body;
    if (!body) {
        UnkMover_l32c000* mover = actor->mover;
        if (!mover)
            return Vector3(0.0f, 0.0f, 0.0f);
        return mover->direction;
    }
    if (body->field_0x2325 || fn_71009e1310(body)) {
        const base::math::Matrix44& m = fn_710002614c(&actor->transform);
        return Vector3(m.m[2], m.m[6], m.m[10]);
    }
    return body->direction;
}

// How much of the way from `from` to `to` is behind a surface; nothing when the way is free.
static inline UnkVec2Result Blocked(UnkTree* tree, const u32& mask, Vector3 from, Vector3 to) {
    UnkSweep2D segment = {{from.x, from.y}, {to.x, to.y}, {to.x - from.x, to.y - from.y}};
    from.z = 0.0f;
    UnkCast_l32c000 cast(from);
    UnkVec2Result blocked(0.0f, 0.0f);
    if (fn_7100d5c518(tree, mask, reinterpret_cast<const UnkBox*>(&segment), &cast, 2)) {
        const f32 rest = 1.0f - cast.hit.fraction + 0.001f;
        blocked = UnkVec2Result(rest * segment.delta.x, segment.delta.y * rest);
    }
    return blocked;
}

void fn_710032c000(UnkShinespark_l32c000* self, const base::math::Vector3* pos, const UnkContact_l32c000* contact,
                   base::math::Vector3* out, u64* action) {
    UnkMover_l32c000* mover = self->owner->actor->mover;
    UnkShape_l32c000* shape = mover->Collider()->shape;
    UnkBounds_l32c000 bounds = shape->Bounds();
    Vector3 origin = *pos + shape->Offset();
    bool wall = IsNear(fabsf(DotOf(contact->normal, Vector3(1.0f, 0.0f, 0.0f))), 1.0f);
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    u32 mask = mover->mask;
    const UnkSweepBody_l32e328* body = reinterpret_cast<const UnkSweepBody_l32e328*>(contact);
    UnkSweepShape_l32e328* sweep_shape = reinterpret_cast<UnkSweepShape_l32e328*>(shape);

    if (wall) {
        // A wall: probe it above and below, then the floor in front.
        Vector3 upper = origin + Vector3(0.0f, 80.0f, 0.0f);
        Vector3 lower = origin + Vector3(0.0f, 0.0f, 0.0f);
        UnkVec2Result extent(contact->normal.x * ((bounds.max.x - bounds.min.x) * 0.5f + 1.0f),
                             contact->normal.y * ((bounds.max.y - bounds.min.y) * 0.5f + 1.0f));
        UnkSegment_l32c000 upper_segment(Flat(upper), Flat(upper) - extent);
        UnkSegment_l32c000 lower_segment(Flat(lower), Flat(lower) - extent);
        UnkCast_l32c000 upper_cast(upper);
        UnkCast_l32c000 lower_cast(lower);
        bool upper_hit = Cast(tree, mask, upper_segment, &upper_cast);
        bool lower_hit = Cast(tree, mask, lower_segment, &lower_cast);
        *out = *pos;
        if (!upper_hit) {
            SweepBetween(self, pos, body, tree, mask, sweep_shape, upper_segment.end, lower_segment.end, out);
        } else if (!lower_hit) {
            SweepBetween(self, pos, body, tree, mask, sweep_shape, lower_segment.end, upper_segment.end, out);
        }

        Vector3 moved = *out + shape->Offset();
        {
            Vector3 down = moved + Vector3(0.0f, -60.0f, 0.0f);
            UnkSegment_l32c000 segment(Flat(down), Flat(down) - extent);
            UnkCast_l32c000 cast(down);
            if (!Cast(tree, mask, segment, &cast))
                *action = 0x2e50d1210d1a09d3;
        }
        Vector3 floor = moved + Vector3(0.0f, (bounds.max.y - bounds.min.y) * -0.5f, 0.0f) + Vector3(0.0f, -5.0f, 0.0f);
        UnkSegment_l32c000 segment(Flat(moved), Flat(floor));
        if (Cast(tree, mask, segment, nullptr))
            *action = 0xb9a004a8036ac78e;
        return;
    }

    Vector3 direction;
    f32 upright = fabsf(DotOf(contact->normal, Vector3(0.0f, 1.0f, 0.0f)));
    if (upright + 0.001f >= 1.0f && upright - 0.001f <= 1.0f) {
        direction = Facing(self->owner->actor);
    } else {
        f32 side = static_cast<f32>((contact->normal.x < 0.0f) - (contact->normal.x > 0.0f));
        direction = Vector3(side, side * 0.0f, side * 0.0f);
    }

    // A slope or a floor: probe it behind, under and ahead of the shape, along its tangent.
    Vector3 tangent = Cross(Vector3(0.0f, 0.0f, 1.0f), contact->normal);
    f32 angle = atan2f(tangent.y, tangent.x);
    f32 distance = fn_71000764a0(AsPoint(contact->point), AsPoint(tangent + contact->point), AsPoint(origin), nullptr,
                                 nullptr, nullptr);

    Vector3 behind = origin + RotateVec3AboutZ(Scaled(direction, Vector3(-50.0f, 0.0f, 0.0f)), angle);
    Vector3 under = origin + RotateVec3AboutZ(Scaled(direction, Vector3(41.5f, 0.0f, 0.0f)), angle);
    Vector3 ahead = origin + RotateVec3AboutZ(Scaled(direction, Vector3(105.0f, 0.0f, 0.0f)), angle);
    Vector3 toward = contact->normal * (distance + 1.0f);

    // The second probe starts from the same point as the first, as in the original.
    UnkVec2Result behind_blocked = Blocked(tree, mask, origin, behind);
    UnkVec2Result under_blocked = Blocked(tree, mask, origin, behind);
    UnkVec2Result ahead_blocked = Blocked(tree, mask, origin, ahead);

    UnkSegment_l32c000 behind_segment(Flat(behind), Flat(behind) - Flat(toward));
    UnkSegment_l32c000 under_segment(Flat(under), Flat(under) - Flat(toward));
    UnkSegment_l32c000 ahead_segment(Flat(ahead), Flat(ahead) - Flat(toward));
    UnkCast_l32c000 behind_cast(behind);
    UnkCast_l32c000 under_cast(under);
    UnkCast_l32c000 ahead_cast(ahead);
    bool behind_hit = Cast(tree, mask, behind_segment, &behind_cast);
    bool under_hit = Cast(tree, mask, under_segment, &under_cast);
    bool ahead_hit = Cast(tree, mask, ahead_segment, &ahead_cast);

    if (!behind_hit) {
        UnkVec2Result start(behind_segment.end);
        // On to the other probe's end when nothing blocks, else back by the blocked part.
        f32 end_x;
        f32 end_y;
        if (behind_blocked.x + 0.001f >= 0.0f && behind_blocked.x - 0.001f <= 0.0f &&
            behind_blocked.y + 0.001f >= 0.0f && behind_blocked.y - 0.001f <= 0.0f) {
            end_x = under_segment.end.x;
            end_y = under_segment.end.y;
        } else {
            end_x = start.x - behind_blocked.x;
            end_y = start.y - behind_blocked.y;
        }
        UnkSegment_l32c000 segment(start, UnkVec2Result(end_x, end_y));
        bool hit = false;
        fn_710032e328(self, pos, body, tree, &mask, sweep_shape, Sweep(segment), out, &hit);
    } else if (!ahead_hit) {
        UnkVec2Result start(ahead_segment.end);
        f32 end_x;
        f32 end_y;
        if (ahead_blocked.x + 0.001f >= 0.0f && ahead_blocked.x - 0.001f <= 0.0f &&
            ahead_blocked.y + 0.001f >= 0.0f && ahead_blocked.y - 0.001f <= 0.0f) {
            end_x = behind_segment.end.x;
            end_y = behind_segment.end.y;
        } else {
            end_x = start.x - ahead_blocked.x;
            end_y = start.y - ahead_blocked.y;
        }
        UnkSegment_l32c000 segment(start, UnkVec2Result(end_x, end_y));
        bool hit = false;
        Vector3 moved(0.0f, 0.0f, 0.0f);
        fn_710032e328(self, pos, body, tree, &mask, sweep_shape, Sweep(segment), &moved, &hit);

        Vector3 next = moved + shape->Offset() + RotateVec3AboutZ(Scaled(direction, Vector3(-50.0f, 0.0f, 0.0f)), angle);
        behind_cast = UnkCast_l32c000(next);
        bool next_hit = Cast(tree, mask, UnkSegment_l32c000(Flat(next), Flat(next) - Flat(toward)), &behind_cast);
        if (!next_hit) {
            if (under_hit) {
                moved = *pos;
            } else {
                UnkVec2Result under_start(under_segment.end);
                f32 end_x;
                f32 end_y;
                if (under_blocked.x + 0.001f >= 0.0f && under_blocked.x - 0.001f <= 0.0f &&
                    under_blocked.y + 0.001f >= 0.0f && under_blocked.y - 0.001f <= 0.0f) {
                    end_x = behind_segment.end.x;
                    end_y = behind_segment.end.y;
                } else {
                    end_x = under_start.x - under_blocked.x;
                    end_y = under_start.y - under_blocked.y;
                }
                segment = UnkSegment_l32c000(under_start, UnkVec2Result(end_x, end_y));
                fn_710032e328(self, pos, body, tree, &mask, sweep_shape, Sweep(segment), &moved, &hit);
            }
        }
        *out = moved;
    }
}
