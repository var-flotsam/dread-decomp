// Unit 2702 (CAIComponent): whether the AI's owner overlaps an actor. Each of the owner's colliders either holds
// a list of areas (kind 0x10) tested against the actor's position, or is tested as a shape against the actor's
// movement collider. Names and layouts are placeholders.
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

struct UnkShape;
struct UnkEntry;

static inline UnkShapeTester_A5_b68* Tester() {
    UnkShapeTester_A5_b68* t = g_unk_71726a47a0;
    if (!t) {
        t = static_cast<UnkShapeTester_A5_b68*>(AllocateObject(8, 0x3f));
        fn_7100d5134c(t);
        g_unk_71726a47a0 = t;
    }
    return t;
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
    u32 areaCount;  // 0xb0
};

struct UnkCollider_10c504 {
    u8 pad_0x0[0x158];
    UnkColliderShape_10c504* shape;  // 0x158
};

static inline UnkColliderShape_10c504* AsAreaSet(UnkColliderShape_10c504* shape) {
    return shape->GetKind() == 0x10 ? shape : nullptr;
}

struct UnkColliderSlot_10c504 {
    u8 pad_0x0[0x10];
    UnkCollider_10c504* collider;  // 0x10
};

struct UnkColliderList_10c504 {
    u8 pad_0x0[0x8];
    UnkColliderSlot_10c504** slots;  // 0x8
    u32 count;  // 0x10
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
struct UnkMovementVt_10c504 {
    virtual const base::reflection::CClass* GetClass();  // vf_0x0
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
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void vf_0xd0();
    virtual void vf_0xd8();
    virtual void vf_0xe0();
    virtual void vf_0xe8();
    virtual void vf_0xf0();
    virtual void vf_0xf8();
    virtual void vf_0x100();
    virtual void vf_0x108();
    virtual void vf_0x110();
    virtual void vf_0x118();
    virtual void vf_0x120();
    virtual void vf_0x128();
    virtual void vf_0x130();
    virtual void vf_0x138();
    virtual void vf_0x140();
    virtual void vf_0x148();
    virtual void vf_0x150();
    virtual void vf_0x158();
    virtual void vf_0x160();
    virtual void vf_0x168();
    virtual void vf_0x170();
    virtual void vf_0x178();
    virtual void vf_0x180();
    virtual void vf_0x188();
    virtual void vf_0x190();
    virtual void vf_0x198();
    virtual void vf_0x1a0();
    virtual void vf_0x1a8();
    virtual void vf_0x1b0();
    virtual void vf_0x1b8();
    virtual void vf_0x1c0();
    virtual void vf_0x1c8();
    virtual void vf_0x1d0();
    virtual void vf_0x1d8();
    virtual void vf_0x1e0();
    virtual void vf_0x1e8();
    virtual void vf_0x1f0();
    virtual void vf_0x1f8();
    virtual void vf_0x200();
    virtual void vf_0x208();
    virtual void vf_0x210();
    virtual void vf_0x218();
    virtual void vf_0x220();
    virtual void vf_0x228();
    virtual void vf_0x230();
    virtual void vf_0x238();
    virtual void vf_0x240();
    virtual void vf_0x248();
    virtual void vf_0x250();
    virtual void vf_0x258();
    virtual void vf_0x260();
    virtual void vf_0x268();
    virtual void vf_0x270();
    virtual void vf_0x278();
    virtual void vf_0x280();
    virtual void vf_0x288();
    virtual void vf_0x290();
    virtual void vf_0x298();
    virtual void vf_0x2a0();
    virtual UnkCollider_10c504* GetCollider();  // vf_0x2a8
};

struct UnkActor_10c504 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x188];
    UnkMovementVt_10c504* movement;  // 0x1f0
};

// The actor's movement collider, when it has one.
static inline UnkCollider_10c504* MovementCollider(UnkActor_10c504* actor) {
    UnkMovementVt_10c504* movement = actor->movement;
    if (!movement || !fn_710009d50c(movement->GetClass(), fn_7100975b3c()))
        return nullptr;
    return movement->GetCollider();
}

static inline bool Touches(UnkCollider_10c504* a, UnkCollider_10c504* b, u32 flags) {
    UnkShapeTester_A5_b68* tester = Tester();
    void* ownerA = a->shape;
    base::math::Matrix44 transformA = fn_7100d36a2c(reinterpret_cast<UnkShape*>(a));
    void* ownerB = b->shape;
    base::math::Matrix44 transformB = fn_7100d36a2c(reinterpret_cast<UnkShape*>(b));
    return fn_7100d51368(tester, ownerA, &transformA, ownerB, transformB, nullptr, flags).bits & 1;
}

// Whether one of the areas holds the actor's position, seen from above.
static inline bool AnyAreaHolds(UnkColliderShape_10c504* areas, UnkActor_10c504* actor) {
    for (UnkArea_10c504* area = areas->areas; area != areas->areas + areas->areaCount; ++area) {
        base::math::CVector3D pos = {actor->x, actor->y, actor->z};
        base::math::CVector2D flat;
        fn_710007b430(&flat, &pos);
        if (fn_7100116de0(reinterpret_cast<UnkEntry*>(area), &flat, 1, 1, 1.0f))
            return true;
    }
    return false;
}

bool fn_710110c504(UnkAI_10c504* self, UnkActor_10c504* actor, bool needContact) {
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
    bool touching = false;
    for (UnkColliderSlot_10c504** it = list->slots; it != list->slots + list->count; ++it) {
        UnkColliderSlot_10c504* slot = *it;
        if (!slot || !slot->collider)
            continue;
        UnkCollider_10c504* collider = slot->collider;
        if (UnkColliderShape_10c504* areas = AsAreaSet(collider->shape)) {
            if (!AnyAreaHolds(areas, actor))
                continue;
            if (!needContact)
                return true;
            UnkCollider_10c504* other = MovementCollider(actor);
            if (!other)
                return false;
            return !Touches(collider, other, 1);
        }
        UnkCollider_10c504* other = MovementCollider(actor);
        if (!other)
            continue;
        touching |= Touches(collider, other, 0);
        if (touching)
            break;
    }
    return touching;
}
