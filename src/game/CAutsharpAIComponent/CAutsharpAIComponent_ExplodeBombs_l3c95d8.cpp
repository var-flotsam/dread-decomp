// CAutsharpAIComponent unit (tools/tu_map.py unit 572): in states 2 and 3, sets off every bomb within the
// actor's radius in the plane and marks the component as hit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkZeroVector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CBombMovement.h"
#include "game/CMovementComponent.h"
#include "game/UnkAutsharpAI_b0117.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::reflection::ReflectedObject;

struct UnkBombExplodeMovement_ovb0078;
struct UnkBombTargetActor_ovb0078;
void fn_7100aaa7d8(UnkBombExplodeMovement_ovb0078* self, UnkBombTargetActor_ovb0078* actor, bool hit);

struct UnkAutsharpBombMovement_l3c95d8 : ReflectedObject {
    u8 pad_0x8[0x1d0];
    CVector3D velocity;  // 0x1d8
    u8 pad_0x1e4[0x24];
    CVector3D field_0x208;

    void SetVelocity(const CVector3D& v) {
        fn_71010d08d4(reinterpret_cast<UnkMovement_71010d08d4*>(this),
                      reinterpret_cast<const UnkMovementVec_71010d08d4*>(&v), true);
    }
    void AddImpulse(const CVector3D& impulse) {
        field_0x208 = field_0x208 + impulse;
        SetVelocity(impulse + velocity);
    }
};

struct UnkAutsharpActor_l3c95d8 : ReflectedObject {
    u8 pad_0x8[0x3c];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x188];
    UnkAutsharpBombMovement_l3c95d8* movement;  // 0x1f0
    u8 pad_0x1f8[0x184];
    f32 radius;  // 0x37c
};

inline CVector3D Pos(const UnkAutsharpActor_l3c95d8* a) {
    return {a->x, a->y, a->z};
}

// The actor's position projected on the plane.
inline void PlanePos(CVector2D* out, const UnkAutsharpActor_l3c95d8* a) {
    CVector3D pos = Pos(a);
    fn_710007b430(out, &pos);
}

struct UnkAutsharpBombTarget_l3c95d8 {
    u8 pad_0x0[0x18];
    UnkAutsharpActor_l3c95d8* entity;  // 0x18
};

struct UnkAutsharpBombEntry_l3c95d8 {
    u8 pad_0x0[0x10];
    UnkAutsharpBombTarget_l3c95d8* target;  // 0x10
};

struct UnkAutsharpBombList_l3c95d8 {
    UnkAutsharpBombEntry_l3c95d8** data;
    u32 count;
};

static inline UnkAutsharpBombList_l3c95d8* List() {
    return reinterpret_cast<UnkAutsharpBombList_l3c95d8*>(fn_7100aa9ecc());
}

static inline UnkAutsharpBombEntry_l3c95d8** End(UnkAutsharpBombList_l3c95d8* list) {
    return list->data + list->count;
}

static inline UnkAutsharpActor_l3c95d8* Actor(UnkAutsharpAI_b0117* self) {
    return reinterpret_cast<UnkAutsharpActor_l3c95d8*>(self->owner);
}

void fn_71003c95d8(UnkAutsharpAI_b0117* self) {
    if (self->state != 2 && self->state != 3)
        return;
    CVector2D here;
    PlanePos(&here, Actor(self));
    for (UnkAutsharpBombEntry_l3c95d8** it = List()->data; it != End(List()); ++it) {
        UnkAutsharpActor_l3c95d8* object = (*it)->target->entity;
        UnkAutsharpActor_l3c95d8* entity = nullptr;
        if (object)
            entity = fn_710009d50c(object->refl_GetDynamicClass(), fn_7100d70c20()) ? object : nullptr;
        UnkAutsharpBombMovement_l3c95d8* movement = entity->movement;
        if (!movement || !fn_710009d50c(movement->refl_GetDynamicClass(), fn_7100aa9174()))
            continue;
        CVector2D there;
        PlanePos(&there, entity);
        if (!(LengthSq(here - there) <= self->owner->radius * self->owner->radius))
            continue;
        self->field_0x1473c = true;
        fn_7100aaa7d8(reinterpret_cast<UnkBombExplodeMovement_ovb0078*>(movement),
                      reinterpret_cast<UnkBombTargetActor_ovb0078*>(self->owner), true);
        movement->AddImpulse(g_unk_7101647790);
    }
}
