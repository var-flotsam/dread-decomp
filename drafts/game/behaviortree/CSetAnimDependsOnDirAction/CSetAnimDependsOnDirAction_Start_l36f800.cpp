// behaviortree::CSetAnimDependsOnDirAction unit. fn_710036f800: the action's start; while the owner's
// CEnemyMovement is in state 4 or a CCharClassTurnTrack plays it waits, else it picks the animation
// (fn_710036f938). Names and layouts are placeholders.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CEnemyMovement.h"
#include "game/UnkAnimationComponent.h"
#include "game/behaviortree/CBehavior.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkOwner_l36f800 {
    u8 pad_0x0[0x1f0];
    ReflectedObject* movement;  // 0x1f0
    u8 pad_0x1f8[0x28];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkSelf_l36f800 {
    u8 pad_0x0[0x18];
    UnkOwner_l36f800* owner;  // 0x18
    u8 pad_0x20[0x68];
    u8 field_0x88;
    u8 pad_0x89;
    bool checkMovement;  // 0x8a
    u8 pad_0x8b;
    bool checkTurning;  // 0x8c
    u8 pad_0x8d[0x1e2 - 0x8d];
    bool done;     // 0x1e2
    bool waiting;  // 0x1e3
};

void fn_710036f938(UnkSelf_l36f800* self);

static inline bool IsMovementBusy(ReflectedObject* movement, const bool& check) {
    return movement && check && fn_71010cc3a4(movement) == 4;
}

void fn_710036f800(UnkSelf_l36f800* self) {
    fn_7100394bd0(reinterpret_cast<UnkStruct_0x68*>(self));
    self->field_0x88 = 0;
    UnkOwner_l36f800* owner = self->owner;
    UnkAnimationComponent* animation = owner ? owner->animation : nullptr;
    ReflectedObject* movement = owner->movement;
    if (movement && !fn_710009d50c(movement->refl_GetDynamicClass(), fn_71010c74e0()))
        movement = nullptr;

    if (IsMovementBusy(movement, self->checkMovement) ||
        (animation && self->checkTurning && fn_710117b348(animation, fn_7100d2b3a8()))) {
        if (IsMovementBusy(movement, self->checkMovement))
            self->done = true;
        else
            self->waiting = true;
    } else {
        self->done = false;
        self->waiting = false;
    }
    if (!self->done && !self->waiting)
        fn_710036f938(self);
}
