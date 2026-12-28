// behaviortree::CChaseTargetAction's unit: whether the chaser has reached its target. Writes the answer to
// *reached and returns false only when there is no owner, AI component or target.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkActor.h"
#include "game/UnkTU108.h"
#include "reflected/CCharacterMovement.h"
#include "types.h"

struct UnkChaseAction_ovb0132;

struct UnkBounds_l37b5c4 {
    f32 min[3];
    f32 max[3];

    f32 Width() const { return max[0] - min[0]; }
};

struct UnkShape_l37b5c4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual UnkBounds_l37b5c4 GetBounds(void* data);
    u8 field_0x8[1];
};

struct UnkCollider_l37b5c4 {
    u8 pad_0x0[0x158];
    UnkShape_l37b5c4* shape;  // 0x158
};

struct UnkMovement_l37b5c4 {
    u8 pad_0x0[0x3b8];
    UnkCollider_l37b5c4* field_0x3b8;
    UnkCollider_l37b5c4* field_0x3c0;

    UnkCollider_l37b5c4* Collider() const {
        return field_0x3c0 ? field_0x3c0 : field_0x3b8;
    }
    UnkShape_l37b5c4* Shape() const {
        UnkCollider_l37b5c4* collider = Collider();
        return collider ? collider->shape : nullptr;
    }
};

struct UnkTargetState_l37b5c4 {
    u8 pad_0x0[0xf9];
    u8 field_0xf9;
};

struct UnkAI_l37b5c4 {
    u8 pad_0x0[0x3f];
    bool field_0x3f;
    u8 pad_0x40[0x28];
    u8 area[1];  // 0x68
};

struct UnkChaseAction_l37b5c4 {
    u8 pad_0x0[0x18];
    UnkActor* owner;  // 0x18
    u8 pad_0x20[0x29];
    u8 field_0x49;
    u8 field_0x4a;
    u8 pad_0x4b;
    f32 field_0x4c;
    u8 field_0x50;
    u8 pad_0x51[0x7f];
    base::math::CVector3D field_0xd0;
};
static_assert(__builtin_offsetof(UnkChaseAction_l37b5c4, field_0xd0) == 0xd0, "layout");

bool fn_710037b5c4(UnkChaseAction_ovb0132* action, void* out) {
    UnkChaseAction_l37b5c4* self = reinterpret_cast<UnkChaseAction_l37b5c4*>(action);
    bool* reached = static_cast<bool*>(out);
    *reached = false;
    UnkActor* owner = self->owner;
    if (!owner)
        return false;
    UnkAI_l37b5c4* ai = static_cast<UnkAI_l37b5c4*>(owner->field_0x240);
    UnkActor* target = fn_7100d7c990(owner);
    if (!ai || !target)
        return false;

    if (self->field_0x49) {
        *reached = true;
        return true;
    }
    if (self->field_0x4a)
        *reached = ai->field_0x3f;
    if (*reached)
        return true;
    if (!self->field_0x50) {
        UnkTargetState_l37b5c4* state = static_cast<UnkTargetState_l37b5c4*>(target->field_0x1f0);
        if (!state || !state->field_0xf9)
            return true;
    }

    UnkShape_l37b5c4* shape = nullptr;
    UnkMovement_l37b5c4* movement = static_cast<UnkMovement_l37b5c4*>(self->owner->field_0x1f0);
    if (movement &&
        fn_710009d50c(reinterpret_cast<base::reflection::ReflectedObject*>(movement)->refl_GetDynamicClass(),
                      CCharacterMovement::refl_GetClass())) {
        shape = movement->Shape();
    }

    f32 radius = 0.0f;
    UnkMovement_l37b5c4* targetMovement = reinterpret_cast<UnkMovement_l37b5c4*>(target->field_0x200);
    UnkShape_l37b5c4* targetShape = targetMovement ? targetMovement->Shape() : nullptr;
    if (shape && targetShape) {
        UnkBounds_l37b5c4 own = shape->GetBounds(shape->field_0x8);
        f32 ownWidth = own.Width();
        UnkBounds_l37b5c4 other = targetShape->GetBounds(targetShape->field_0x8);
        f32 otherWidth = other.Width();
        radius = ownWidth * 0.5f + otherWidth * 0.5f;
    }

    f32 distance = 3.40282347e+38f;
    base::math::CVector2D pos;
    UnkShakernautArea_b65a4* area = reinterpret_cast<UnkShakernautArea_b65a4*>(ai->area);
    fn_710007b430(&pos, &self->field_0xd0);
    if (fn_71001176e8(area, &pos, reinterpret_cast<u32*>(&distance), nullptr, 0, radius)) {
        if (self->field_0x4c < 0.0f || distance < self->field_0x4c)
            *reached = true;
    }
    return true;
}
