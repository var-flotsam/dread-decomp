// behaviortree::CSetAnimDependsOnDirAction unit. fn_710036f800: the action's start; while the owner's
// CEnemyMovement is in state 4 or a CCharClassTurnTrack plays it waits, else it picks the animation
// (fn_710036f938).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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
    bool anim_started;  // 0x88
    u8 pad_0x89;
    bool bCheckInSmartlink;  // 0x8a
    u8 pad_0x8b;
    bool bCheckInTurn;  // 0x8c
    u8 pad_0x8d[0x1e2 - 0x8d];
    bool in_smart_link;  // 0x1e2
    bool turning;        // 0x1e3
};

void fn_710036f938(UnkSelf_l36f800* self);

// Whether the smart link is to be looked at: the movement is an enemy's and the action asks for it.
static inline bool ChecksSmartLink(bool is_enemy, bool wanted) {
    return is_enemy && wanted;
}

static inline bool IsInSmartLink(bool is_enemy, const bool& wanted, ReflectedObject* movement) {
    return ChecksSmartLink(is_enemy, wanted) && fn_71010cc3a4(movement) == 4;
}

void fn_710036f800(UnkSelf_l36f800* self) {
    fn_7100394bd0(reinterpret_cast<UnkStruct_0x68*>(self));
    self->anim_started = false;
    UnkOwner_l36f800* owner = self->owner;
    UnkAnimationComponent* animation = owner ? owner->animation : nullptr;
    bool is_enemy = false;
    ReflectedObject* movement = nullptr;
    if (ReflectedObject* object = owner->movement) {
        is_enemy = fn_710009d50c(object->refl_GetDynamicClass(), fn_71010c74e0());
        movement = is_enemy ? object : nullptr;
    }

    if (IsInSmartLink(is_enemy, self->bCheckInSmartlink, movement) ||
        (animation && self->bCheckInTurn && fn_710117b348(animation, fn_7100d2b3a8()))) {
        if (IsInSmartLink(is_enemy, self->bCheckInSmartlink, movement))
            self->in_smart_link = true;
        else
            self->turning = true;
    } else {
        self->in_smart_link = false;
        self->turning = false;
    }
    if (!self->in_smart_link && !self->turning)
        fn_710036f938(self);
}
