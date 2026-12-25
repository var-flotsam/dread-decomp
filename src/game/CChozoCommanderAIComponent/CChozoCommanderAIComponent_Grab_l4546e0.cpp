// CChozoCommanderAIComponent unit: unless the owner's running attack already targets this component's
// slot, hands the owner's actor to the grab component and starts the matching animation request.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAttackComponent.h"
#include "game/UnkActor.h"
#include "game/UnkChozoCommanderAI.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU437.h"
#include "types.h"

struct UnkGrabComponent_ovb0057;
struct UnkGrabActor_ovb0057;
struct UnkGrabRequest_ovb0057;
struct UnkWeakTarget;
UnkGrabRequest_ovb0057* CGrabComponent_FindRequestAcceptingActor(UnkGrabComponent_ovb0057* self, UnkGrabActor_ovb0057* other);
void CGrabComponent_SetTarget(UnkGrabComponent_ovb0057* self, UnkWeakTarget* target);

struct UnkCommanderAttack_l4546e0 {
    u8 pad_0x0[0x1a0];
    void* field_0x1a0;
};

// The component's owner, as read here.
struct UnkCommanderOwner_l4546e0 {
    u8 pad_0x0[0x220];
    void* animation;  // 0x220
    u8 pad_0x228[0x38];
    UnkGrabComponent_ovb0057* grab;  // 0x260
    u8 pad_0x268[0x10];
    UnkCommanderAttack_l4546e0* attack;  // 0x278
};

struct UnkCommanderBody_l4546e0 {
    u8 pad_0x0[0x691];
    bool field_0x691;
};

struct UnkCommanderActor_l4546e0 {
    u8 pad_0x0[0x220];
    void* animation;  // 0x220
    u8 pad_0x228[0x88];
    UnkCommanderBody_l4546e0* body;  // 0x2b0
};

struct UnkCommanderParts_l4546e0 {
    void* animation;
    UnkCommanderBody_l4546e0* body;
};

static inline UnkCommanderParts_l4546e0 GetParts(UnkCommanderActor_l4546e0* actor) {
    if (actor)
        return {actor->animation, actor->body};
    return {nullptr, nullptr};
}

// The owner's members as this unit reads them.
static inline UnkCommanderOwner_l4546e0* Owner(UnkCommanderAI_A2_b71* self) {
    return reinterpret_cast<UnkCommanderOwner_l4546e0*>(self->owner);
}

// CLEANUP(steering): barrier: keeps the animation test on the path where there is no actor
void fn_71004546e0(UnkCommanderAI_A2_b71* self) {
    if (!Owner(self)->grab || !Owner(self)->attack)
        return;
    if (fn_7101136308(Owner(self)->attack) && Owner(self)->attack->field_0x1a0 == self->field_0x150d0)
        return;
    if (!Owner(self)->animation)
        return;
    UnkCommanderActor_l4546e0* actor =
        reinterpret_cast<UnkCommanderActor_l4546e0*>(fn_7100d7c990(self->owner));
    UnkCommanderParts_l4546e0 parts = GetParts(actor);
    UnkCommanderBody_l4546e0* actor_body = parts.body;
    bool no_animation = !parts.animation;
    // Barrier: the original tests the animation pointer again on the path with no actor.
    asm("" : "+r"(parts.animation));
    bool no_body = !actor_body;
    UnkGrabComponent_ovb0057* grab = Owner(self)->grab;
    if (no_animation || no_body)
        return;
    if (!grab)
        return;
    if (CGrabComponent_FindRequestAcceptingActor(grab, reinterpret_cast<UnkGrabActor_ovb0057*>(actor)))
        CGrabComponent_SetTarget(grab, reinterpret_cast<UnkWeakTarget*>(actor));
    base::reflection::refl_SendActionToTrack(parts.animation, 0xffffffffffffffff, 0xf4061ff25a2163d6, 2,
                                   &g_action_blend_time_default, &g_anim_time_ref_start);
    parts.body->field_0x691 = true;
    fn_7100352b14(parts.body, self->owner, 1);
}
