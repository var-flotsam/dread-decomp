// UnkTU1119 (tools/tu_map.py unit 1119): pushes the owner away from the colliders that overlap its circle
// shape. Each contact adds to the push at +0x12e20, weighted by how deep it reaches into the circle.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/UnkAtExit.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkBoxTransform.h"
#include "game/UnkCollisionHit48.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkHitArray_7101a6ba70.h"
#include "game/UnkHitObject_7101a23080.h"
#include "game/UnkMeshPlace_l54a3a8.h"
#include "game/UnkQueryBox.h"
#include "game/UnkSweep2D.h"
#include "game/UnkTU109.h"
#include "game/UnkTU1119.h"
#include "game/UnkTU2509.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "game/UnkUnit110Vec2.h"
#include "game/logic/collision/CCollider.h"
#include "game/logic/collision/UnkColliderRefOf.h"
#include "game/logic/collision/UnkCollider_7100700734.h"
#include "game/logic/collision/UnkPolygonShape_ee29a0.h"
#include "game/logic/collision/UnkShapeQuery_d56604.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkUnit110Segment;

struct UnkCircle_l700734 : UnkShape_ee29a0 {
    u8 pad_0x8[0xa0];
    f32 radius;  // 0xa8
};

template <typename T, s32 Type>
inline T* As_l700734(UnkShape_ee29a0* shape) {
    return shape->Kind() == Type ? static_cast<T*>(shape) : nullptr;
}

// The collider a reference names, as fn_7100d36a2c takes it.
static inline UnkShape* Target_l700734(UnkColliderRefOf<UnkCollider_7100700734>* ref) {
    return reinterpret_cast<UnkShape*>(ref ? ref->collider : nullptr);
}

static inline UnkShape_ee29a0* ShapeOf_l700734(UnkShape* collider) {
    return reinterpret_cast<UnkCollider_7100700734*>(collider)->shape;
}

struct UnkOwner_l700734 {
    u8 pad_0x0[0x38];
    UnkBoxTransform transform;  // 0x38
    u8 pad_0x68[0x2a0 - 0x68];
    UnkCollisionContainer* collision;  // 0x2a0
};

struct UnkSelf_l700734 {
    u8 pad_0x0[0x30];
    UnkOwner_l700734* owner;  // 0x30
    u8 pad_0x38[0x12e20 - 0x38];
    CVector2D push;  // 0x12e20
};
static_assert(__builtin_offsetof(UnkSelf_l700734, push) == 0x12e20, "UnkSelf_l700734 layout");

// The circle shape's name: the table's entry at +0x21f0.
static inline const base::global::CStrId& ShapeId_l700734() {
    return (&GameManagerIdTable().field_0x21e0)[2];
}

static inline UnkShapeTester_A5_b68* Tester_l700734() {
    UnkShapeTester_A5_b68* t = g_unk_71726a47a0;
    if (!t) {
        t = static_cast<UnkShapeTester_A5_b68*>(AllocateObject(8, 0x3f));
        fn_7100d5134c(t);
        g_unk_71726a47a0 = t;
    }
    return t;
}

// The query takes the transform as fn_7100d56604 declares it.
static inline const UnkMtx34* AsMtx34_l700734(const base::math::Matrix44& m) {
    return reinterpret_cast<const UnkMtx34*>(&m);
}

static inline f32 Length_l700734(f32 x, f32 y) {
    return sqrtf(x * x + y * y);
}

static inline UnkPoint_l54a3a8 Flat_l700734(const CVector3D& v) {
    UnkPoint_l54a3a8 flat;
    fn_710007b430(reinterpret_cast<CVector2D*>(&flat), &v);
    return flat;
}

static inline UnkSweep2D SweepOf_l700734(const UnkPoint_l54a3a8& from, const UnkPoint_l54a3a8& to) {
    return {{from.x, from.y}, {to.x, to.y}, {to.x - from.x, to.y - from.y}};
}

static inline void Normalize_l700734(UnkPoint_l54a3a8& v) {
    f32 length = Length_l700734(v.x, v.y);
    if (length != 0.0f) {
        v.x = v.x / length;
        v.y = v.y / length;
    }
}

// From a contact's point to the owner.
static inline CVector3D AwayFrom_l700734(const UnkCollisionHit48* contact, const UnkSelf_l700734* self) {
    CVector3D owner = TranslationOf_7100700734(self->owner->transform);
    return CVector3D{owner.x - contact->point.x, owner.y - contact->point.y, owner.z - contact->point.z};
}

static inline void Accumulate_l700734(CVector2D& push, const UnkPoint_l54a3a8& dir, f32 depth, f32 scale) {
    UnkPoint_l54a3a8 step(depth * dir.x * scale, depth * dir.y * scale);
    push.x = push.x + step.x;
    push.y = push.y + step.y;
}

void fn_7100700734(UnkSelf_l700734* self, const CVector2D* pos, u32 mask, f32 scale, f32 strength) {
    UnkCollisionContainer* collision = self->owner->collision;
    if (!collision)
        return;
    UnkCollisionObject* object = fn_71008640a4(collision, &ShapeId_l700734());
    if (!object)
        return;
    UnkGameManagerSub_0x608* sub = g_unk_7101d47310->field_0x608;
    UnkTree* tree = sub ? static_cast<UnkTree*>(sub->field_0x820) : nullptr;
    UnkHitArray_7101a6ba70 contacts;
    if (!fn_7100d5bfbc(tree, mask, reinterpret_cast<UnkBvhCollider*>(object), &contacts, 0))
        return;
    UnkCircle_l700734* circle =
        As_l700734<UnkCircle_l700734, 2>(reinterpret_cast<UnkCollider_7100700734*>(object)->shape);
    if (!circle)
        return;
    f32 radius = circle->radius;
    for (UnkCollisionHit48* contact = contacts.hits.items(); contact != contacts.hits.items() + contacts.hits.count;
         ++contact) {
        UnkPolygonShape_ee29a0* polygons =
            As_l700734<UnkPolygonShape_ee29a0, 0x10>(ColliderRefOf_7100700734(contact)->collider->shape);
        if (polygons) {
            if (!ResolveHandleToPoolSlot(reinterpret_cast<UnkPool_0x48*>(&polygons->field_0xa8), contact->id))
                continue;
            UnkSegment2D edge = fn_710012436c(
                reinterpret_cast<const UnkPolygonCollection2D*>(&polygons->field_0xa8), contact->id);
            UnkUnit110Vec2 nearest = fn_71001261e8(reinterpret_cast<const UnkUnit110Segment*>(&edge),
                                                   reinterpret_cast<const UnkUnit110Vec2*>(pos));
            f32 distance = Length_l700734(nearest.x - pos->x, nearest.y - pos->y);
            // The contact's own normal when it has one, or else the way from its point to the owner.
            UnkPoint_l54a3a8 dir;
            if (contact->flags & 0x10) {
                dir = Flat_l700734(contact->normal);
            } else {
                dir = Flat_l700734(AwayFrom_l700734(contact, self));
                Normalize_l700734(dir);
            }
            f32 depth = (radius - distance) * strength / radius;
            Accumulate_l700734(self->push, dir, depth, scale);
        } else if (ColliderRefOf_7100700734(contact)->collider->field_0x10 != collision) {
            // The contact's own normal when it has one, or else the way from its point to the owner.
            UnkPoint_l54a3a8 dir;
            if (contact->flags & 0x10) {
                dir = Flat_l700734(contact->normal);
            } else {
                dir = Flat_l700734(AwayFrom_l700734(contact, self));
                Normalize_l700734(dir);
            }
            const UnkSweep2D ray = SweepOf_l700734(
                *reinterpret_cast<const UnkPoint_l54a3a8*>(pos),
                Flat_l700734(TranslationOf_7100700734(*ColliderRefOf_7100700734(contact)->collider->vf_0x70())));
            UnkHitObject_7101a23080 query(TranslationOf_7100700734(self->owner->transform));
            UnkShapeTester_A5_b68* tester = Tester_l700734();
            UnkShape* collider = Target_l700734(ColliderRefOf_7100700734(contact));
            fn_7100d56604(reinterpret_cast<UnkWorld*>(tester), reinterpret_cast<const UnkQueryBox*>(&ray),
                          reinterpret_cast<UnkShape_7100d56604*>(ShapeOf_l700734(collider)),
                          AsMtx34_l700734(fn_7100d36a2c(collider)), &query, 2);
            f32 distance = 10.0f;
            if (query.field_0x38) {
                UnkPoint_l54a3a8 hit = Flat_l700734(reinterpret_cast<const CVector3D&>(query.hit.point));
                distance = Length_l700734(hit.x - pos->x, hit.y - pos->y);
            }
            f32 depth = (radius - distance) * strength / radius;
            Accumulate_l700734(self->push, dir, depth, scale);
        }
    }
}
