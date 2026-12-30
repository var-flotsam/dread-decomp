// behaviortree::CSetAnimDependsOnDirAction unit. fn_710036f800: the action's start; while the owner's
// CEnemyMovement is in state 4 or a CCharClassTurnTrack plays it waits, else it picks the animation
// (fn_710036f938).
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
    bool field_0x88;
    u8 pad_0x89;
    bool bCheckInSmartlink;  // 0x8a
    u8 pad_0x8b;
    bool bCheckInTurn;  // 0x8c
    u8 pad_0x8d[0x1e2 - 0x8d];
    bool field_0x1e2;
    bool field_0x1e3;
};

struct UnkEnemyMovement_l36f800;

struct UnkSetAnimDependsOnDir_l36f938;
void fn_710036f938(UnkSetAnimDependsOnDir_l36f938* self);

// The object as the enemy movement it is, or null.
static inline UnkEnemyMovement_l36f800* ToEnemyMovement(ReflectedObject* object) {
    return object && fn_710009d50c(object->refl_GetDynamicClass(), fn_71010c74e0())
               ? reinterpret_cast<UnkEnemyMovement_l36f800*>(object)
               : nullptr;
}

// Whether a part is to be looked at: the owner has it and the action asks for it.
static inline bool Checks(bool has_part, bool wanted) {
    return has_part && wanted;
}

void fn_710036f800(UnkSelf_l36f800* self) {
    fn_7100394bd0(reinterpret_cast<UnkStruct_0x68*>(self));
    self->field_0x88 = false;
    UnkOwner_l36f800* owner = self->owner;
    UnkAnimationComponent* animation = owner ? owner->animation : nullptr;
    UnkEnemyMovement_l36f800* movement = ToEnemyMovement(owner->movement);

    if ((Checks(movement, self->bCheckInSmartlink) && fn_71010cc3a4(movement) == 4) ||
        (Checks(animation, self->bCheckInTurn) && fn_710117b348(animation, fn_7100d2b3a8()))) {
        if (Checks(movement, self->bCheckInSmartlink) && fn_71010cc3a4(movement) == 4)
            self->field_0x1e2 = true;
        else
            self->field_0x1e3 = true;
    } else {
        self->field_0x1e2 = false;
        self->field_0x1e3 = false;
    }
    if (!self->field_0x1e2 && !self->field_0x1e3)
        fn_710036f938(reinterpret_cast<UnkSetAnimDependsOnDir_l36f938*>(self));
}

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
