// CAbilityShinespark's unit: resolves a point's movement for the owner's collider and, when the movement pushed
// it, sweeps the collider back against the collision tree.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/IsNear.h"
#include "base/math/Vector3.h"
#include "game/CAbilityShinespark.h"
#include "game/UnkGameManager.h"
#include "game/UnkMatrix44_7100078c9c.h"
#include "game/UnkTU365.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3fOps.h"
#include "game/logic/collision/UnkBvhTree.h"
#include "game/logic/collision/UnkBvhTreeSweep.h"
#include "types.h"

struct UnkHitObj_l32bd6c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    s32 ref_count;
};

struct UnkHitRef_l32bd6c {
    UnkHitObj_l32bd6c* ptr;

    UnkHitRef_l32bd6c() : ptr(nullptr) {}
    ~UnkHitRef_l32bd6c() {
        if (UnkHitObj_l32bd6c* p = ptr) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};

struct UnkHitVec_l32bd6c {
    f32 x, y, z;
    UnkHitVec_l32bd6c(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

struct UnkCollisionHit_l32bd6c {
    UnkHitRef_l32bd6c object;
    UnkHitRef_l32bd6c field_0x8;
    s32 id;
    UnkHitVec_l32bd6c point;
    UnkHitVec_l32bd6c field_0x20;
    UnkHitVec_l32bd6c normal;
    f32 fraction;  // 0x38: how far along the sweep the hit is
    u32 flags;
    u32 field_0x40;

    UnkCollisionHit_l32bd6c()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), fraction(0),
          flags(0), field_0x40(0) {}
};

// The hit query the sweep fills.
struct UnkSweepQuery_l32bd6c {
    void** vtable;
    UnkCollisionHit_l32bd6c hit;
    bool field_0x50;

    UnkSweepQuery_l32bd6c() {
        vtable = g_unk_7101a23590 + 2;
        field_0x50 = false;
    }
    ~UnkSweepQuery_l32bd6c() { vtable = g_unk_7101a20ed8 + 2; }
};

struct UnkCollider_l32bd6c {
    u8 pad_0x0[0x158];
    UnkShape* shape;  // 0x158
};

struct UnkMovement_l32bd6c;

struct UnkMovementVtbl_l32bd6c {
    u8 pad_0x0[0x200];
    bool (*vf_0x200)(UnkMovement_l32bd6c* self, const base::math::Vector3* from, base::math::Vector3* offset, u32 mask,
                     UnkShape* shape, s32 flags);
    u8 pad_0x208[0x2a8 - 0x208];
    UnkCollider_l32bd6c* (*vf_0x2a8)(UnkMovement_l32bd6c* self);  // the collider
};

struct UnkMovement_l32bd6c {
    UnkMovementVtbl_l32bd6c* vtbl;
    u8 pad_0x8[0x3cc - 0x8];
    u32 mask;  // 0x3cc
};

struct UnkActor_l32bd6c {
    u8 pad_0x0[0x1f8];
    UnkMovement_l32bd6c* movement;  // 0x1f8
};

struct UnkOwner_l32bd6c {
    u8 pad_0x0[0x30];
    UnkActor_l32bd6c* actor;
};

struct UnkShinespark_l32bd6c {
    u8 pad_0x0[0xc0];
    UnkOwner_l32bd6c* owner;
};

// s times v, the scalar first as the original multiplies it.
inline base::math::Vector3 operator*(f32 s, const base::math::Vector3& v) {
    return base::math::Vector3(s * v.x, s * v.y, s * v.z);
}

// The sweep that goes back against `offset`, 50 times its length.
static inline base::math::Vector3 SweepBack(const base::math::Vector3& offset) {
    f32 x = offset.x;
    f32 y = offset.y;
    f32 z = offset.z;
    return base::math::Vector3(x * -50.0f, y * -50.0f, z * -50.0f);
}

bool fn_710032bd6c(UnkShinespark_l32bd6c* self, const base::math::Vector3* from, base::math::Vector3* out) {
    base::math::Vector3 point = *from;
    UnkMovement_l32bd6c* movement = self->owner->actor->movement;
    UnkCollider_l32bd6c* collider = movement->vtbl->vf_0x2a8(movement);
    base::math::Vector3 offset(0.0f, 0.0f, 0.0f);
    u32 mask = movement->mask;
    UnkShape* shape = collider->shape;
    bool resolved = movement->vtbl->vf_0x200(movement, &point, &offset, mask, shape, 8);
    if (!resolved)
        return resolved;
    if (!(IsNear(offset.x, 0.0f) && IsNear(offset.y, 0.0f) && IsNear(offset.z, 0.0f))) {
        UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
        UnkSweepQuery_l32bd6c query;
        base::math::Vector3 sweep = SweepBack(offset);
        u32 sweepMask = movement->mask;
        UnkShape* sweepShape = collider->shape;
        UnkMatrix44_7100078c9c xf = BuildTranslationMatrixFromVec3(point);
        base::math::CVector2D step;
        fn_710007b430(&step, reinterpret_cast<const base::math::CVector3D*>(&sweep));
        if (SweepShapeAgainstCollisionTree(tree, sweepMask, sweepShape, reinterpret_cast<const UnkMtx44*>(&xf),
                                           reinterpret_cast<const Vec2*>(&step), &query, false)) {
            point = query.hit.fraction * sweep + point;
        }
    }
    *out = point;
    return resolved;
}
