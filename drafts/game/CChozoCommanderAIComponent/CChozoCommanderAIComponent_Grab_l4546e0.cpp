// CChozoCommanderAIComponent unit: unless the owner's attack (+0x278) is running and aimed at this
// component's slot at +0x150d0, has the owner's grab component take the owner's actor, sends its
// animation request 2 and marks the body at +0x2b0. Names and layouts are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAttackComponent.h"
#include "game/UnkActor.h"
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

struct UnkCommanderAI_l4546e0 {
    u8 pad_0x0[0x30];
    UnkCommanderOwner_l4546e0* owner;  // 0x30
    u8 pad_0x38[0x150d0 - 0x38];
    u8 field_0x150d0[8];
};
static_assert(__builtin_offsetof(UnkCommanderAI_l4546e0, field_0x150d0) == 0x150d0, "");

void fn_71004546e0(UnkCommanderAI_l4546e0* self) {
    if (!self->owner->grab || !self->owner->attack)
        return;
    if (fn_7101136308(self->owner->attack) && self->owner->attack->field_0x1a0 == self->field_0x150d0)
        return;
    if (!self->owner->animation)
        return;
    UnkCommanderActor_l4546e0* actor = reinterpret_cast<UnkCommanderActor_l4546e0*>(
        fn_7100d7c990(reinterpret_cast<UnkActor*>(self->owner)));
    void* animation = nullptr;
    UnkCommanderBody_l4546e0* body = nullptr;
    if (actor) {
        animation = actor->animation;
        body = actor->body;
    }
    if (animation && body) {
        if (UnkGrabComponent_ovb0057* grab = self->owner->grab) {
            if (CGrabComponent_FindRequestAcceptingActor(grab, reinterpret_cast<UnkGrabActor_ovb0057*>(actor)))
                CGrabComponent_SetTarget(grab, reinterpret_cast<UnkWeakTarget*>(actor));
            base::reflection::refl_EmitU32(animation, 0xffffffffffffffff, 0xf4061ff25a2163d6, 2,
                                           &g_action_blend_time_default, &g_anim_time_ref_start);
            body->field_0x691 = true;
            fn_7100352b14(body, reinterpret_cast<UnkActor*>(self->owner), 1);
        }
    }
}
