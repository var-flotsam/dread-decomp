// CAbilityShinespark unit: after hitting a surface, finds where the shinespark can go on along it. Probes
// the surface around the shape, sweeps the shape along the part that is found and gives the new position;
// at a wall it also gives the id of the action to take.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/RefCounted.h"
#include "base/UnkNoArg.h"
#include "base/math/CVector.h"
#include "base/math/IsNear.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "game/UnkAssignedSlot.h"
#include "game/UnkGameManager.h"
#include "game/UnkSweep2D.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "game/UnkTU53.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::math::CVector3D;
using base::math::Vector3;

struct UnkSweepBody_l32e328;
struct UnkSweepShape_l32e328;
// The sweep doesn't read its first parameter, and the original leaves it unloaded here.
// CLEANUP(steering): noescape: in the original the sweep is in this unit and is known not to keep the mask.
void fn_710032e328(UnkNoArg, const Vector3* pos, const UnkSweepBody_l32e328* body, UnkTree* tree,
                   __attribute__((noescape)) const u32* mask,
                   UnkSweepShape_l32e328* shape, const UnkSweep2D* segment, Vector3* out, bool* hit);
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

struct UnkHitVec_l32c000 {
    f32 x, y, z;

    UnkHitVec_l32c000(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkHitVec_l32c000& operator=(const UnkHitVec_l32c000& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

// The segment cast's callback object: the closest hit so far (the object hit and a second reference, an id,
// the point, two vectors, how far along the cast it is and flags) and the segment's origin.
struct UnkCast_l32c000 {
    void** vtable;
    UnkHitRef_l32c000 object;
    UnkHitRef_l32c000 field_0x10;
    s32 id;
    UnkHitVec_l32c000 point;
    UnkHitVec_l32c000 field_0x28;
    UnkHitVec_l32c000 normal;
    f32 fraction;  // 0x40
    u32 flags;
    u32 field_0x48;
    u8 pad_0x4c[0x4];
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;  // 0x58
    u64 field_0x68;

    explicit UnkCast_l32c000(const Vector3& o)
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x28(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), fraction(0.0f),
          flags(0), field_0x48(0) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkCast_l32c000() { vtable = g_unk_7101a20ed8 + 2; }
    UnkCast_l32c000& operator=(const UnkCast_l32c000& o) {
        object = o.object;
        field_0x10 = o.field_0x10;
        id = o.id;
        point = o.point;
        field_0x28 = o.field_0x28;
        normal = o.normal;
        fraction = o.fraction;
        flags = o.flags;
        field_0x48 = o.field_0x48;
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

static inline UnkVec2Result operator*(const UnkVec2Result& v, f32 s) {
    return UnkVec2Result(v.x * s, v.y * s);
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
static inline void SweepBetween(const Vector3* pos, const UnkSweepBody_l32e328* body, UnkTree* tree, const u32& mask,
                                UnkSweepShape_l32e328* shape, const UnkVec2Result& from, const UnkVec2Result& to,
                                Vector3* out) {
    UnkSweep2D segment = {{from.x, from.y}, {to.x, to.y}, {to.x - from.x, to.y - from.y}};
    bool hit = false;
    fn_710032e328(UnkNoArg(), pos, body, tree, &mask, shape, &segment, out, &hit);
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
static inline UnkVec2Result Blocked(UnkTree* tree, u32 mask, const UnkVec2Result& from, const UnkVec2Result& to) {
    UnkSegment_l32c000 segment(from, to);
    UnkCast_l32c000 cast(Vector3(from.x, from.y, 0.0f));
    UnkVec2Result blocked(0.0f, 0.0f);
    if (Cast(tree, mask, segment, &cast))
        blocked = segment.delta * (1.0f - cast.fraction + 0.001f);
    return blocked;
}

void fn_710032c000(UnkShinespark_l32c000* self, const Vector3* pos, const UnkContact_l32c000* contact, Vector3* out,
                   u64* action) {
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
        UnkVec2Result extent(contact->normal.x * ((bounds.max.x - bounds.min.x) * 0.5f + 1.0f),
                             contact->normal.y * ((bounds.max.y - bounds.min.y) * 0.5f + 1.0f));
        Vector3 upper = origin + Vector3(0.0f, 80.0f, 0.0f);
        Vector3 lower = origin + Vector3(0.0f, 0.0f, 0.0f);
        UnkSegment_l32c000 upper_segment(Flat(upper), Flat(upper) - extent);
        UnkSegment_l32c000 lower_segment(Flat(lower), Flat(lower) - extent);
        UnkCast_l32c000 upper_cast(upper);
        UnkCast_l32c000 lower_cast(lower);
        bool upper_hit = Cast(tree, mask, upper_segment, &upper_cast);
        bool lower_hit = Cast(tree, mask, lower_segment, &lower_cast);
        *out = *pos;
        if (!upper_hit) {
            SweepBetween(pos, body, tree, mask, sweep_shape, upper_segment.end, lower_segment.end, out);
        } else if (!lower_hit) {
            SweepBetween(pos, body, tree, mask, sweep_shape, lower_segment.end, upper_segment.end, out);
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
    UnkVec2Result behind_blocked = Blocked(tree, mask, Flat(origin), Flat(behind));
    UnkVec2Result under_blocked = Blocked(tree, mask, Flat(origin), Flat(behind));
    UnkVec2Result ahead_blocked = Blocked(tree, mask, Flat(origin), Flat(ahead));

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
        fn_710032e328(UnkNoArg(), pos, body, tree, &mask, sweep_shape, Sweep(segment), out, &hit);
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
        fn_710032e328(UnkNoArg(), pos, body, tree, &mask, sweep_shape, Sweep(segment), &moved, &hit);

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
                fn_710032e328(UnkNoArg(), pos, body, tree, &mask, sweep_shape, Sweep(segment), &moved, &hit);
            }
        }
        *out = moved;
    }
}
