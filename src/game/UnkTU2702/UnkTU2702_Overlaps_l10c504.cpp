// Unit 2702 (CAIComponent): whether the AI's owner overlaps an actor. Each of the owner's colliders either holds
// a list of areas (kind 0x10) tested against the actor's position, or is tested as a shape against the actor's
// movement collider.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CLifeComponent.h"
#include "game/UnkTU108.h"
#include "game/UnkTU2509.h"
#include "game/UnkTU365.h"
#include "game/logic/collision/CCollider.h"
#include "game/logic/collision/UnkColliderResult.h"
#include "types.h"

static inline UnkShapeTester_A5_b68* Tester() {
    UnkShapeTester_A5_b68* tester = g_unk_71726a47a0;
    if (!tester) {
        tester = static_cast<UnkShapeTester_A5_b68*>(AllocateObject(8, 0x3f));
        fn_7100d5134c(tester);
        g_unk_71726a47a0 = tester;
    }
    return tester;
}

struct UnkArea_10c504 {
    u8 pad_0x0[0x48];
};

// The shape a collider carries; kind 0x10 is a set of areas.
struct UnkColliderShape_10c504 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 GetKind();  // vf_0x18
    u8 pad_0x8[0xa0];
    UnkArea_10c504* areas;  // 0xa8
    u32 areaCount;          // 0xb0
};

struct UnkCollider_10c504 {
    u8 pad_0x0[0x158];
    UnkColliderShape_10c504* shape;  // 0x158
};

struct UnkColliderSlot_10c504 {
    u8 pad_0x0[0x10];
    UnkCollider_10c504* collider;  // 0x10
};

struct UnkColliderList_10c504 {
    u8 pad_0x0[0x8];
    UnkColliderSlot_10c504** slots;  // 0x8
    u32 count;                       // 0x10
};

struct UnkBody_10c504 {
    u8 pad_0x0[0x160];
    UnkColliderList_10c504* colliders;  // 0x160
};

struct UnkBodyHandle_10c504 {
    u8 pad_0x0[0x10];
    UnkBody_10c504* body;  // 0x10
};

struct UnkLifeHolderView_10c504 {
    u8 pad_0x0[0x48];
    UnkBodyHandle_10c504* handle;  // 0x48
};

struct UnkAIOwner_10c504 {
    u8 pad_0x0[0x1b8];
    UnkLifeHolderView_10c504* holder;  // 0x1b8
};

struct UnkAI_10c504 {
    u8 pad_0x0[0x30];
    UnkAIOwner_10c504* owner;  // 0x30
};

// The actor's movement component: a reflected object whose vf_0x2a8 gives its collider.
struct UnkMovement_10c504 {
    void** vtable;

    const base::reflection::CClass* GetClass() {
        return reinterpret_cast<const base::reflection::CClass* (*)(UnkMovement_10c504*)>(vtable[0])(this);
    }
    UnkCollider_10c504* GetCollider() {
        return reinterpret_cast<UnkCollider_10c504* (*)(UnkMovement_10c504*)>(vtable[0x2a8 / 8])(this);
    }
};

struct UnkActor_10c504 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x188];
    UnkMovement_10c504* movement;  // 0x1f0
};

static inline UnkColliderShape_10c504* AsAreaSet(UnkColliderShape_10c504* shape) {
    return shape->GetKind() == 0x10 ? shape : nullptr;
}

// The actor's movement collider, when it has one.
static inline UnkCollider_10c504* MovementCollider(UnkActor_10c504* actor) {
    UnkMovement_10c504* movement = actor->movement;
    if (!movement || !fn_710009d50c(movement->GetClass(), fn_7100975b3c()))
        return nullptr;
    return movement->GetCollider();
}

static inline base::math::Matrix44 Transform(UnkCollider_10c504* collider) {
    return fn_7100d36a2c(reinterpret_cast<UnkShape*>(collider));
}

static inline base::math::CVector3D Position(const UnkActor_10c504* actor) {
    f32 x = actor->x;
    f32 y = actor->y;
    f32 z = actor->z;
    return {x, y, z};
}

static inline bool IsHit(const UnkColliderResult& result) {
    return result.bits & 1;
}

// Whether one of the areas holds the actor's position, seen from above.
static inline bool AnyAreaHolds(UnkColliderShape_10c504* areas, UnkActor_10c504* actor) {
    for (UnkArea_10c504* area = areas->areas; area != areas->areas + areas->areaCount; ++area) {
        base::math::CVector3D pos = Position(actor);
        base::math::CVector2D flat;
        fn_710007b430(&flat, &pos);
        if (fn_7100116de0(reinterpret_cast<UnkEntry*>(area), &flat, 1, 1, 1.0f))
            return true;
    }
    return false;
}

bool fn_710110c504(UnkAI_10c504* self, UnkActor_10c504* actor, u32 needContact) {
    UnkLifeHolderView_10c504* holder = self->owner->holder;
    if (!holder)
        return true;
    if (!holder->handle || !holder->handle->body) {
        fn_710115fe20(reinterpret_cast<UnkLifeHolder*>(holder));
        if (!holder->handle || !holder->handle->body)
            return true;
    }
    UnkColliderList_10c504* list = holder->handle->body->colliders;
    if (!list)
        return true;
    for (UnkColliderSlot_10c504** it = list->slots; it != list->slots + list->count; ++it) {
        UnkColliderSlot_10c504* slot = *it;
        if (slot && slot->collider) {
            UnkCollider_10c504* collider = slot->collider;
            if (UnkColliderShape_10c504* areas = AsAreaSet(collider->shape)) {
                if (AnyAreaHolds(areas, actor)) {
                    if (!needContact)
                        return true;
                    if (UnkCollider_10c504* other = MovementCollider(actor)) {
                        UnkShapeTester_A5_b68* tester = Tester();
                        void* shape = collider->shape;
                        base::math::Matrix44 transform = Transform(collider);
                        void* otherShape = other->shape;
                        base::math::Matrix44 otherTransform = Transform(other);
                        UnkColliderResult result =
                            fn_7100d51368(tester, shape, &transform, otherShape, otherTransform, nullptr, 1);
                        return !IsHit(result);
                    }
                    return false;
                }
            } else if (UnkCollider_10c504* other = MovementCollider(actor)) {
                UnkShapeTester_A5_b68* tester = Tester();
                void* shape = collider->shape;
                base::math::Matrix44 transform = Transform(collider);
                void* otherShape = other->shape;
                base::math::Matrix44 otherTransform = Transform(other);
                UnkColliderResult result =
                    fn_7100d51368(tester, shape, &transform, otherShape, otherTransform, nullptr, 0);
                if (IsHit(result))
                    return IsHit(result);
            }
        }
    }
    return false;
}
