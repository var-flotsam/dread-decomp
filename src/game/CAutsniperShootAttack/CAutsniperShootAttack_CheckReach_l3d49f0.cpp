// CAutsniperShootAttack's unit (tools/tu_map.py unit 576): whether the shot, fired from the muzzle along the
// ground, reaches its target: a segment query toward the target (or toward three of its collision bones) whose
// hit lies within twice the target's radius of that point.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/RefCounted.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CEnemyMovement.h"
#include "game/UnkActor.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "game/logic/collision/CCollider.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;
using base::reflection::ReflectedObject;

struct UnkAutsniperShootAttack_ovb0122;

struct UnkAutsniperAttack_l3d49f0 {
    void** vtable;
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x48];
    CVector3D muzzle;  // 0x58
    u8 pad_0x64[0xc];
    CVector3D field_0x70;
};
static_assert(__builtin_offsetof(UnkAutsniperAttack_l3d49f0, field_0x70) == 0x70, "layout");

// The movement's facing on the plane.
struct UnkSniperMovement_l3d49f0 {
    u8 pad_0x0[0x9dc];
    CVector2D facing;  // 0x9dc
};

// ---- the collision-tree segment query ----

// A reference to a counted object, released when the count drops to zero.
struct UnkHitRef_l3d49f0 {
    base::RefCounted* ptr;

    UnkHitRef_l3d49f0() : ptr(nullptr) {}
    ~UnkHitRef_l3d49f0() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkHitVec_l3d49f0 {
    f32 x, y, z;

    UnkHitVec_l3d49f0(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

// A collision hit (0x48 bytes): the object hit and a second reference, an id, the point, two normals
// and flags.
struct UnkCollisionHit_l3d49f0 {
    UnkHitRef_l3d49f0 object;
    UnkHitRef_l3d49f0 field_0x8;
    s32 id;
    UnkHitVec_l3d49f0 point;
    UnkHitVec_l3d49f0 field_0x20;
    UnkHitVec_l3d49f0 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkCollisionHit_l3d49f0()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkCollisionHit_l3d49f0) == 0x48, "UnkCollisionHit_l3d49f0 layout");

// The segment query's callback object: the closest hit so far and the segment's origin.
struct UnkSegmentHitQuery_l3d49f0 {
    void** vtable;
    UnkCollisionHit_l3d49f0 hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkSegmentHitQuery_l3d49f0(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkSegmentHitQuery_l3d49f0() { vtable = g_unk_7101a20ed8 + 2; }
};

// The segment fn_7100d5c518 tests: its two ends and the vector between them.
struct UnkHitSegment_l3d49f0 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    // From a point to `step` past it.
    UnkHitSegment_l3d49f0(const CVector2D& from, const CVector2D& step) {
        start.x = from.x;
        start.y = from.y;
        end.x = start.x + step.x;
        end.y = start.y + step.y;
        delta.x = end.x - start.x;
        delta.y = end.y - start.y;
    }
};

// A point projected onto the plane.
struct UnkPlanePoint_l3d49f0 : CVector2D {
    explicit UnkPlanePoint_l3d49f0(const CVector3D& v) { fn_710007b430(this, &v); }
};

static inline CVector3D Position_l3d49f0(const UnkActor* actor) {
    return CVector3D{actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

static inline CVector3D Translation_l3d49f0(const base::math::Matrix44& m) {
    return CVector3D{m.m[3], m.m[7], m.m[11]};
}

// Where the bone's shape stands on the plane.
static inline UnkPlanePoint_l3d49f0 BonePoint_l3d49f0(UnkShape* shape) {
    return UnkPlanePoint_l3d49f0(Translation_l3d49f0(fn_7100d36a2c(shape)));
}

// The step of length `range` that leads from `from` toward `to`.
static inline CVector2D StepToward_l3d49f0(const CVector2D& from, const CVector2D& to, f32 range) {
    CVector2D direction = to - from;
    Normalize(direction);
    return direction * range;
}

// Whether `pos` lies in the box of half-size `range` around `point`.
static inline bool IsNear_l3d49f0(const UnkHitVec_l3d49f0& point, const CVector3D& pos, f32 range) {
    if (point.x + range >= pos.x && point.x - range <= pos.x && point.y + range >= pos.y && point.y - range <= pos.y &&
        point.z + range >= pos.z && point.z - range <= pos.z)
        return true;
    return false;
}

static inline bool CastSegment_l3d49f0(UnkTree* tree, const UnkHitSegment_l3d49f0& segment,
                                       UnkSegmentHitQuery_l3d49f0& query) {
    return fn_7100d5c518(tree, 0x80421, reinterpret_cast<const UnkBox*>(&segment), &query, 2);
}

void fn_71003d49f0(UnkAutsniperShootAttack_ovb0122* attack, u8* out) {
    UnkAutsniperAttack_l3d49f0* self = reinterpret_cast<UnkAutsniperAttack_l3d49f0*>(attack);
    ReflectedObject* movement = static_cast<ReflectedObject*>(self->owner->field_0x1f0);
    if (!movement || !fn_710009d50c(movement->refl_GetDynamicClass(), fn_71010c74e0()) || fn_71010cc3a4(movement) != 1)
        return;

    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    CVector2D facing = reinterpret_cast<UnkSniperMovement_l3d49f0*>(movement)->facing;
    Normalize(facing);
    CVector2D start = UnkPlanePoint_l3d49f0(self->muzzle) + facing * self->owner->field_0x37c;
    f32 range = Length(UnkPlanePoint_l3d49f0(self->field_0x70) -
                       UnkPlanePoint_l3d49f0(Position_l3d49f0(self->owner))) +
                self->owner->field_0x37c;

    if (fn_7100d7c990(self->owner)->field_0x210) {
        CVector2D step =
            StepToward_l3d49f0(start, UnkPlanePoint_l3d49f0(Position_l3d49f0(fn_7100d7c990(self->owner))), range);
        UnkHitSegment_l3d49f0 segment(start, step);
        UnkSegmentHitQuery_l3d49f0 query(Position_l3d49f0(self->owner));
        if (CastSegment_l3d49f0(tree, segment, query)) {
            if (IsNear_l3d49f0(query.hit.point, Position_l3d49f0(fn_7100d7c990(self->owner)),
                               fn_7100d7c990(self->owner)->field_0x37c * 2.0f)) {
                *out = true;
                return;
            }
            *out = false;
        }
    } else {
        CStrId leg("RightLeg001", true);
        CStrId chest("Chest001", true);
        UnkCollisionContainer* collision = fn_7100d7c990(self->owner)->field_0x2a0;
        UnkShape* chest_shape = reinterpret_cast<UnkShape*>(fn_71008640a4(collision, &chest));
        UnkShape* listener_shape = reinterpret_cast<UnkShape*>(fn_71008640a4(collision, &GameManagerIdTable().field_0x1650));
        UnkShape* leg_shape = reinterpret_cast<UnkShape*>(fn_71008640a4(collision, &leg));

        CVector2D step = StepToward_l3d49f0(start, BonePoint_l3d49f0(listener_shape), range);
        UnkHitSegment_l3d49f0 segment(start, step);
        UnkSegmentHitQuery_l3d49f0 query(Position_l3d49f0(self->owner));
        if (CastSegment_l3d49f0(tree, segment, query)) {
            CVector3D target = Translation_l3d49f0(fn_7100d36a2c(listener_shape));
            if (IsNear_l3d49f0(query.hit.point, target, fn_7100d7c990(self->owner)->field_0x37c * 2.0f)) {
                *out = true;
                return;
            }
            *out = false;
        }

        step = StepToward_l3d49f0(start, BonePoint_l3d49f0(chest_shape), range);
        UnkHitSegment_l3d49f0 chest_segment(start, step);
        UnkSegmentHitQuery_l3d49f0 chest_query(Position_l3d49f0(self->owner));
        if (CastSegment_l3d49f0(tree, chest_segment, chest_query)) {
            CVector3D target = Translation_l3d49f0(fn_7100d36a2c(chest_shape));
            if (IsNear_l3d49f0(chest_query.hit.point, target, fn_7100d7c990(self->owner)->field_0x37c * 2.0f)) {
                *out = true;
                return;
            }
            *out = false;
        }

        step = StepToward_l3d49f0(start, BonePoint_l3d49f0(leg_shape), range);
        UnkHitSegment_l3d49f0 leg_segment(start, step);
        UnkSegmentHitQuery_l3d49f0 leg_query(Position_l3d49f0(self->owner));
        if (CastSegment_l3d49f0(tree, leg_segment, leg_query)) {
            CVector3D target = Translation_l3d49f0(fn_7100d36a2c(leg_shape));
            *out = IsNear_l3d49f0(leg_query.hit.point, target, fn_7100d7c990(self->owner)->field_0x37c * 2.0f);
        }
    }
}
