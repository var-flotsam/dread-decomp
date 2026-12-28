// UnkTU1119 (tools/tu_map.py unit 1119): pushes the owner away from the colliders that overlap its circle
// shape. Each contact adds to the push at +0x12e20, weighted by how deep it reaches into the circle.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/UnkAtExit.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "game/CAbilityMultiLockon.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkQueryBox.h"
#include "game/UnkTU109.h"
#include "game/UnkTU1119.h"
#include "game/UnkTU2509.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "game/logic/collision/CCollider.h"
#include "game/logic/collision/UnkShapeQuery_d56604.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// A 2D point or direction, copied component by component.
struct UnkFlatVec_l700734 {
    f32 x;
    f32 y;
    UnkFlatVec_l700734() {}
    UnkFlatVec_l700734(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkFlatVec_l700734(const UnkFlatVec_l700734& o) : x(o.x), y(o.y) {}
    UnkFlatVec_l700734& operator=(const UnkFlatVec_l700734& o) {
        x = o.x;
        y = o.y;
        return *this;
    }
};

struct UnkUnit110Vec2 {
    f32 x;
    f32 y;
    UnkUnit110Vec2() {}
    UnkUnit110Vec2(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkUnit110Vec2(const UnkUnit110Vec2& o) : x(o.x), y(o.y) {}
};

struct UnkUnit110Segment;

// A 3x4 transform; its translation is the last column.
struct UnkTransform_l700734 {
    f32 m[3][4];
    CVector3D Translation() const { return {m[0][3], m[1][3], m[2][3]}; }
};

// A collision shape: slot 0x18 says which kind it is.
struct UnkShape_l700734 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 GetType();
    u8 pad_0x8[0xa8 - 0x8];
};

struct UnkCircle_l700734 : UnkShape_l700734 {
    f32 radius;  // 0xa8
};

struct UnkPolygons_l700734 : UnkShape_l700734 {
    u8 polygons[1];  // 0xa8
};

template <typename T, s32 Type>
inline T* As_l700734(UnkShape_l700734* shape) {
    return shape->GetType() == Type ? static_cast<T*>(shape) : nullptr;
}

struct UnkCollider_l700734 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual const UnkTransform_l700734* GetTransform();
    u8 pad_0x8[0x8];
    void* container;  // 0x10
    u8 pad_0x18[0x158 - 0x18];
    UnkShape_l700734* shape;  // 0x158
};

// A reference-counted handle on a collider.
struct UnkColliderRef_l700734 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void Destroy();
    s32 ref_count;
    UnkCollider_l700734* collider;  // 0x10
};

// The collider a reference names, as fn_7100d36a2c takes it.
static inline UnkShape* Target_l700734(UnkColliderRef_l700734* ref) {
    return reinterpret_cast<UnkShape*>(ref ? ref->collider : nullptr);
}

static inline UnkShape_l700734* ShapeOf_l700734(UnkShape* collider) {
    return reinterpret_cast<UnkCollider_l700734*>(collider)->shape;
}

static inline void Release_l700734(UnkColliderRef_l700734* ref) {
    if (ref && --ref->ref_count == 0)
        ref->Destroy();
}

#pragma pack(push, 4)
// One contact the tree query reports.
struct UnkContact_l700734 {
    UnkColliderRef_l700734* ref;
    UnkColliderRef_l700734* other;
    u32 handle;       // 0x10
    CVector3D point;  // 0x14
    u8 pad_0x20[0xc];
    CVector3D normal;  // 0x2c
    u8 pad_0x38[0x4];
    u8 flags;  // 0x3c
    u8 pad_0x3d[0xb];
};
static_assert(sizeof(UnkContact_l700734) == 0x48, "UnkContact_l700734 layout");

// Up to ten contacts on the stack.
struct UnkContactList_l700734 {
    void** vtable;
    u32 count;
    u8 storage[10 * sizeof(UnkContact_l700734)];  // 0xc

    UnkContactList_l700734() : count(0) { vtable = g_unk_7101a6ba70 + 2; }
    UnkContact_l700734* items() { return reinterpret_cast<UnkContact_l700734*>(storage); }
    ~UnkContactList_l700734() {
        vtable = g_unk_7101a6ba70 + 2;
        for (u64 i = 0; i < count; i++) {
            Release_l700734(items()[i].other);
            Release_l700734(items()[i].ref);
        }
        count = 0;
    }
};
#pragma pack(pop)

struct UnkHitVec_l700734 {
    f32 x, y, z;
    UnkHitVec_l700734(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

struct UnkRayHit_l700734 {
    s32 id;
    UnkHitVec_l700734 point;
    UnkHitVec_l700734 field_0x10;
    UnkHitVec_l700734 normal;
    u32 field_0x28;
    u32 flags;

    UnkRayHit_l700734()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x10(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x28(0),
          flags(0) {}
};

// A ray query: the nearest hit along a segment.
struct UnkRayQuery_l700734 {
    void** vtable;
    UnkRayHit_l700734 hit;  // 0x8
    bool found;             // 0x38
    u32 field_0x3c;
    CVector3D origin;  // 0x40
    u64 field_0x50;

    explicit UnkRayQuery_l700734(const CVector3D& from) {
        vtable = g_unk_7101a23080 + 2;
        found = false;
        origin = from;
        field_0x50 = 0;
    }
};

struct UnkRaySegment_l700734 {
    UnkFlatVec_l700734 start;
    UnkFlatVec_l700734 end;
    UnkFlatVec_l700734 delta;

    UnkRaySegment_l700734(const UnkFlatVec_l700734& from, const UnkFlatVec_l700734& to)
        : start(from), end(to), delta(to.x - from.x, to.y - from.y) {}
};

struct UnkOwner_l700734 {
    u8 pad_0x0[0x38];
    UnkTransform_l700734 transform;  // 0x38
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

static inline UnkFlatVec_l700734 Flat_l700734(const CVector3D& v) {
    UnkFlatVec_l700734 flat;
    fn_710007b430(reinterpret_cast<CVector2D*>(&flat), &v);
    return flat;
}

static inline void Normalize_l700734(UnkFlatVec_l700734& v) {
    f32 length = Length_l700734(v.x, v.y);
    if (length != 0.0f) {
        v.x = v.x / length;
        v.y = v.y / length;
    }
}

// From a contact's point to the owner.
static inline CVector3D AwayFrom_l700734(const UnkContact_l700734* contact, const UnkSelf_l700734* self) {
    CVector3D owner = self->owner->transform.Translation();
    return CVector3D{owner.x - contact->point.x, owner.y - contact->point.y, owner.z - contact->point.z};
}

static inline void Accumulate_l700734(CVector2D& push, const UnkFlatVec_l700734& dir, f32 depth, f32 scale) {
    UnkFlatVec_l700734 step(depth * dir.x * scale, depth * dir.y * scale);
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
    UnkContactList_l700734 contacts;
    if (!fn_7100d5bfbc(tree, mask, reinterpret_cast<UnkBvhCollider*>(object), &contacts, 0))
        return;
    UnkCircle_l700734* circle =
        As_l700734<UnkCircle_l700734, 2>(reinterpret_cast<UnkCollider_l700734*>(object)->shape);
    if (!circle)
        return;
    f32 radius = circle->radius;
    for (UnkContact_l700734* contact = contacts.items(); contact != contacts.items() + contacts.count; ++contact) {
        UnkPolygons_l700734* polygons = As_l700734<UnkPolygons_l700734, 0x10>(contact->ref->collider->shape);
        if (polygons) {
            if (!ResolveHandleToPoolSlot(reinterpret_cast<UnkPool_0x48*>(polygons->polygons), contact->handle))
                continue;
            UnkSegment2D edge = fn_710012436c(
                reinterpret_cast<const UnkPolygonCollection2D*>(polygons->polygons), contact->handle);
            UnkUnit110Vec2 nearest = fn_71001261e8(reinterpret_cast<const UnkUnit110Segment*>(&edge),
                                                   reinterpret_cast<const UnkUnit110Vec2*>(pos));
            f32 distance = Length_l700734(nearest.x - pos->x, nearest.y - pos->y);
            // The contact's own normal when it has one, or else the way from its point to the owner.
            UnkFlatVec_l700734 dir;
            if (contact->flags & 0x10) {
                dir = Flat_l700734(contact->normal);
            } else {
                dir = Flat_l700734(AwayFrom_l700734(contact, self));
                Normalize_l700734(dir);
            }
            f32 depth = (radius - distance) * strength / radius;
            Accumulate_l700734(self->push, dir, depth, scale);
        } else if (contact->ref->collider->container != collision) {
            // The contact's own normal when it has one, or else the way from its point to the owner.
            UnkFlatVec_l700734 dir;
            if (contact->flags & 0x10) {
                dir = Flat_l700734(contact->normal);
            } else {
                dir = Flat_l700734(AwayFrom_l700734(contact, self));
                Normalize_l700734(dir);
            }
            UnkRaySegment_l700734 ray(*reinterpret_cast<const UnkFlatVec_l700734*>(pos),
                                      Flat_l700734(contact->ref->collider->GetTransform()->Translation()));
            UnkRayQuery_l700734 query(self->owner->transform.Translation());
            UnkShapeTester_A5_b68* tester = Tester_l700734();
            UnkShape* collider = Target_l700734(contact->ref);
            fn_7100d56604(reinterpret_cast<UnkWorld*>(tester), reinterpret_cast<const UnkQueryBox*>(&ray),
                          reinterpret_cast<UnkShape_7100d56604*>(ShapeOf_l700734(collider)),
                          AsMtx34_l700734(fn_7100d36a2c(collider)), &query, 2);
            f32 distance = 10.0f;
            if (query.found) {
                UnkFlatVec_l700734 hit = Flat_l700734(reinterpret_cast<const CVector3D&>(query.hit.point));
                distance = Length_l700734(hit.x - pos->x, hit.y - pos->y);
            }
            f32 depth = (radius - distance) * strength / radius;
            Accumulate_l700734(self->push, dir, depth, scale);
        }
    }
}
