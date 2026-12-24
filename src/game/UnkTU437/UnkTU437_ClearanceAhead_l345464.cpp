// Unit 437 (aim component): rates the room in front of the owner along its facing (or against it): the player's
// probe gives a reach, that segment is tested against the scenario's collision tree, and the result (never below
// zero) depends on how far the hit is and on what was hit.
// Inferred names, layouts and comments are unchecked unless marked.
#include "base/UnkDestructors.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "game/UnkTU367.h"
#include "types.h"

#include <math.h>

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

extern void* g_unk_7101a23e70[];

struct UnkCamera_l0e6680;
bool fn_71010e6680(UnkCamera_l0e6680* self, const CVector3D* position, const f32* facing, f32* ahead, f32* behind, f32* outside);

// A reference to a counted object, released when the count drops to zero.
struct UnkHitRef_l345464 {
    base::RefCounted* ptr;

    UnkHitRef_l345464() : ptr(nullptr) {}
    ~UnkHitRef_l345464() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkHitVec_l345464 {
    f32 x, y, z;

    UnkHitVec_l345464(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

struct UnkCollisionHit_l345464 {
    UnkHitRef_l345464 object;
    UnkHitRef_l345464 field_0x8;
    s32 id;
    UnkHitVec_l345464 point;
    UnkHitVec_l345464 field_0x20;
    UnkHitVec_l345464 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkCollisionHit_l345464()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkCollisionHit_l345464) == 0x48, "layout");

// The query's callback object. Its base: the closest hit so far and where the segment starts. The vtables (reached
// through the GOT) are the callback's and its base's.
struct UnkClearanceQueryBase_l345464 {
    void** vtable;
    UnkCollisionHit_l345464 hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkClearanceQueryBase_l345464(const CVector3D& o)
        : vtable(g_unk_7101a20ed8 + 2), field_0x50(false), origin(o), field_0x68(0) {}
    ~UnkClearanceQueryBase_l345464() { vtable = g_unk_7101a20ed8 + 2; }
};

struct UnkClearanceQuery_l345464 : UnkClearanceQueryBase_l345464 {
    bool field_0x70;
    u32 field_0x74;
    CVector3D field_0x78;
    u64 field_0x88;

    explicit UnkClearanceQuery_l345464(const CVector3D& o) : UnkClearanceQueryBase_l345464(o) {
        vtable = g_unk_7101a23e70 + 2;
        field_0x70 = false;
        field_0x78 = o;
        field_0x88 = 0;
    }
};
static_assert(sizeof(UnkClearanceQuery_l345464) == 0x90, "layout");

// The segment fn_7100d5c518 tests: its two ends and the vector between them.
struct UnkClearanceSegment_l345464 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkClearanceSegment_l345464(const CVector2D& s, const CVector2D& e) {
        start.x = s.x;
        start.y = s.y;
        end.x = e.x;
        end.y = e.y;
        delta.x = end.x - start.x;
        delta.y = end.y - start.y;
    }
};

struct UnkClearanceComponent_l345464 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x28];
    UnkWeakTarget* lock;  // 0x30
};

struct UnkClearanceEntity_l345464 {
    u8 pad_0x0[0x10];
    UnkClearanceComponent_l345464* component;
};

struct UnkClearanceObject_l345464 {
    u8 pad_0x0[0x10];
    UnkClearanceEntity_l345464* entity;
};

struct UnkClearanceActor_l345464 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;
    Vector3 Position() const { return Vector3(transform.m[3], transform.m[7], transform.m[11]); }
};

struct UnkClearanceOwner_l345464 {
    u8 pad_0x0[0x30];
    UnkClearanceActor_l345464* actor;
};

static inline Vector3 Facing_l345464(const UnkClearanceActor_l345464* actor) {
    const base::math::Matrix44& m = fn_710002614c(&actor->transform);
    return Vector3(m.m[2], m.m[6], m.m[10]);
}

struct UnkAimCtrl_l3525a4;

// A point on the plane: a vector's x and y.
struct UnkClearancePoint_l345464 : CVector2D {
    explicit UnkClearancePoint_l345464(const Vector3& v) { fn_710007b430(this, reinterpret_cast<const CVector3D*>(&v)); }
};

// Whether `mark` lies within 10 units of `depth`.
static inline bool Near_l345464(f32 depth, f32 mark) {
    return depth - 10.0f <= mark && depth + 10.0f >= mark;
}

// Whether the hit object is a collision component that guards a door lock.
static inline bool HitsDoorLock_l345464(const UnkClearanceQuery_l345464& query) {
    auto* object = reinterpret_cast<UnkClearanceObject_l345464*>(query.hit.object.ptr);
    if (!object || !object->entity)
        return false;
    UnkClearanceComponent_l345464* component = object->entity->component;
    if (!component || !fn_710009d50c(component->refl_GetDynamicClass(), fn_710085fc44()))
        return false;
    return component->lock && fn_71002af860(component->lock);
}

// Asks the player's probe for the reach from the actor's position, along its facing or against it.
static inline bool ProbeReach_l345464(void* camera, const UnkClearanceActor_l345464* actor, bool backwards,
                                      f32* ahead_out, f32* reach, f32* outside) {
    Vector3 pos = actor->Position();
    Vector3 ahead = Facing_l345464(actor);
    Vector3 facing = backwards ? Vector3(-ahead.x, -ahead.y, -ahead.z) : ahead;
    return fn_71010e6680(static_cast<UnkCamera_l0e6680*>(camera), reinterpret_cast<const CVector3D*>(&pos), &facing.x, ahead_out,
                         reach, outside);
}

f32 fn_7100345464(UnkAimCtrl_l3525a4* self_, bool backwards) {
    auto* self = reinterpret_cast<UnkClearanceOwner_l345464*>(self_);
    void* camera = fn_7100defcec(g_unk_7101d47310);
    f32 ahead;
    f32 reach;
    f32 outside;
    if (ProbeReach_l345464(camera, self->actor, backwards, &ahead, &reach, &outside)) {
        UnkGameManager* gm = g_unk_7101d47310;
        UnkTree* tree = gm->field_0x608 ? static_cast<UnkTree*>(gm->field_0x608->field_0x820) : nullptr;
        UnkClearancePoint_l345464 start(self->actor->Position());
        UnkClearancePoint_l345464 dir(Facing_l345464(self->actor));
        f32 sign = backwards ? -1.0f : 1.0f;
        dir.x = sign * dir.x;
        dir.y = sign * dir.y;
        const CVector2D offset = {dir.x * reach, dir.y * 0.0f};
        UnkClearanceSegment_l345464 segment(start, start - offset);
        UnkClearanceQuery_l345464 query(CVector3D{start.x, start.y, 0.0f});
        f32 clearance;
        if (!fn_7100d5c518(tree, 9, reinterpret_cast<const UnkBox*>(&segment), &query, 2)) {
            clearance = 200.0f - (reach - 200.0f);
        } else {
            f32 dist = fabsf(start.x - query.hit.point.x);
            f32 depth = reach - dist;
            if (depth > 252.0f) {
                clearance = 200.0f - (reach - 200.0f);
            } else {
                f32 room;
                if (HitsDoorLock_l345464(query))
                    room = 200.0f;
                else if (Near_l345464(depth, 50.0f))
                    room = 270.0f;
                else if (Near_l345464(depth, 100.0f))
                    room = 230.0f;
                else if (Near_l345464(depth, 150.0f))
                    room = 270.0f;
                else if (Near_l345464(depth, 200.0f))
                    room = 270.0f;
                else if (Near_l345464(depth, 250.0f))
                    room = 230.0f;
                else
                    room = 270.0f;
                clearance = room - dist;
            }
        }
        if (clearance > 0.0f)
            return clearance;
    }
    return 0.0f;
}
