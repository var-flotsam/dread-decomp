// CShelmitPlasmaRayAttack's unit: sweeps the owner's collision shape from the owner towards its target
// through the game manager's collision tree and tells whether the first thing hit is the target itself.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/RefCounted.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityShinespark.h"
#include "game/CCharacterMovement.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkShape.h"
#include "game/UnkTU365.h"
#include "game/logic/collision/UnkBvhTreeSweep.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::reflection::ReflectedObject;

// The component a hit belongs to; +0x30 is the actor that owns it.
struct UnkPlasmaHitComponent_l6b5c00 {
    virtual const base::reflection::CType* GetClass();
    u8 pad_0x8[0x28];
    UnkActor* actor;  // 0x30
};

struct UnkPlasmaHitEntity_l6b5c00 {
    u8 pad_0x0[0x10];
    UnkPlasmaHitComponent_l6b5c00* component;  // 0x10
};

struct UnkPlasmaHitObject_l6b5c00 : base::RefCounted {
    UnkPlasmaHitEntity_l6b5c00* entity;  // 0x10
};

// A counted reference, released when the count drops to zero.
template <class T>
struct UnkPlasmaRef_l6b5c00 {
    T* ptr;

    UnkPlasmaRef_l6b5c00() : ptr(nullptr) {}
    ~UnkPlasmaRef_l6b5c00() {
        if (T* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkPlasmaVec_l6b5c00 {
    f32 x, y, z;
    UnkPlasmaVec_l6b5c00() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct UnkPlasmaHit_l6b5c00 {
    UnkPlasmaRef_l6b5c00<UnkPlasmaHitObject_l6b5c00> object;
    UnkPlasmaRef_l6b5c00<base::RefCounted> field_0x8;
    s32 id;
    UnkPlasmaVec_l6b5c00 point;
    UnkPlasmaVec_l6b5c00 field_0x20;
    UnkPlasmaVec_l6b5c00 normal;
    f32 fraction;
    u32 flags;
    u32 field_0x40;

    UnkPlasmaHit_l6b5c00() : id(-1), fraction(0), flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkPlasmaHit_l6b5c00) == 0x48, "UnkPlasmaHit_l6b5c00 layout");

struct UnkPlasmaQuery_l6b5c00 {
    void** vtable;
    UnkPlasmaHit_l6b5c00 hit;
    bool field_0x50;

    UnkPlasmaQuery_l6b5c00() {
        vtable = g_unk_7101a23590 + 2;
        field_0x50 = false;
    }
    ~UnkPlasmaQuery_l6b5c00() { vtable = g_unk_7101a20ed8 + 2; }
};

struct UnkPlasmaCollider_l6b5c00 {
    u8 pad_0x0[0x3cc];
    u32 mask;  // 0x3cc
};

struct UnkPlasmaRayOwner_ovb0126 {
    u8 pad_0x0[0x240];
    ReflectedObject* ai;
};

struct UnkPlasmaRayTarget_ovb0126 {
    u8 pad_0x0[0x100];
    u32 field_0x100;
};

struct UnkPlasmaRayAttack_ovb0126 {
    u8 pad_0x0[0x8];
    UnkPlasmaRayOwner_ovb0126* owner;
    u8 pad_0x10[0x18];
    UnkPlasmaRayTarget_ovb0126* target;  // 0x28
    u32 state;  // 0x30
    u8 pad_0x34[0xa8 - 0x34];
    u32 field_0xa8;
};

// The owner as the actor it is.
inline UnkActor* Owner_l6b5c00(const UnkPlasmaRayAttack_ovb0126* self) {
    return reinterpret_cast<UnkActor*>(self->owner);
}

// The actor's position: the translation of its transform.
inline CVector3D Pos_l6b5c00(const UnkActor* actor) {
    return CVector3D{actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

// Whether the hit belongs to an entity; `actor` gets the owner of its collision component, if it has one.
inline bool FindHitActor_l6b5c00(const UnkPlasmaHit_l6b5c00& hit, UnkActor*& actor) {
    UnkPlasmaHitObject_l6b5c00* object = hit.object.ptr;
    if (!object || !object->entity)
        return false;
    UnkPlasmaHitComponent_l6b5c00* component = object->entity->component;
    if (component && fn_710009d50c(component->GetClass(), fn_710085fc44()))
        actor = component->actor;
    return true;
}

bool fn_71006b5c00(UnkPlasmaRayAttack_ovb0126* self) {
    UnkPlasmaCollider_l6b5c00* collider = static_cast<UnkPlasmaCollider_l6b5c00*>(Owner_l6b5c00(self)->field_0x218);
    UnkShape* shape = nullptr;
    if (collider) {
        if (UnkShape* body = fn_7100976588(reinterpret_cast<UnkFlagged*>(collider)))
            shape = reinterpret_cast<UnkShape*>(body->field_0x158);
    }
    UnkGameManagerSub_0x608* collision = g_unk_7101d47310->field_0x608;
    UnkTree* tree = collision ? static_cast<UnkTree*>(collision->field_0x820) : nullptr;
    UnkActor* target = fn_7100d7c990(Owner_l6b5c00(self));

    bool result = false;
    if (shape && tree && target) {
        u32 mask = collider->mask;
        CVector2D delta;
        {
            CVector3D offset = Pos_l6b5c00(target) - Pos_l6b5c00(Owner_l6b5c00(self));
            fn_710007b430(&delta, &offset);
        }

        UnkPlasmaQuery_l6b5c00 query;
        const base::math::Matrix44& xf =
            fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(Owner_l6b5c00(self)->field_0x38));
        if (SweepShapeAgainstCollisionTree(tree, mask, shape, reinterpret_cast<const UnkMtx44*>(&xf),
                                           reinterpret_cast<const Vec2*>(&delta), &query, false)) {
            UnkActor* actor = nullptr;
            const bool has_entity = FindHitActor_l6b5c00(query.hit, actor);
            result = has_entity & (actor == target);
        }
    }
    return result;
}
