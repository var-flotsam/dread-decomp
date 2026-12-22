// CAutoolGoToRepairPointAction's unit: advances the action's state machine, sending the owner's animation
// component the pending action on the way from state 1. Names and layouts are placeholders.
#include "../../../../src/game_s2/UnkSpitSend.h"
#include "../../../../src/game/UnkSmRequest_A5_b73.h"
#include "types.h"

struct UnkAutoolOwner_l3c133c {
    u8 pad_0x0[0x220];
    void* animation;
};

struct UnkAutoolGoToRepairPoint_l3c133c {
    u8 pad_0x0[0x18];
    UnkAutoolOwner_l3c133c* owner;
    u8 pad_0x20[0x2d0 - 0x20];
    UnkSmMachine_A5_b73 machine;  // 0x2d0
    u8 pad_0x380[0x3a0 - 0x380];
    u64 action_hash;
};
static_assert(__builtin_offsetof(UnkAutoolGoToRepairPoint_l3c133c, action_hash) == 0x3a0, "layout");

void fn_71003c133c(UnkAutoolGoToRepairPoint_l3c133c* self) {
    UnkSmState_A5_b73* current = self->machine.current;
    if (!current)
        return;
    switch (current->id) {
    case 1:
        if (self->action_hash != static_cast<u64>(-1)) {
            void* animation = self->owner->animation;
            base::reflection::UnkReflTypeIdArg mode;
            mode.id = 0;
            base::reflection::UnkReflTypeIdArg mask;
            mask.id = base::global::timeline::AllLayers().bits;
            CAnimationComponent_SendActionToTrack(animation, self->action_hash, 0xf4061ff25a2163d6, &mode,
                                                  &g_action_blend_time_default, &g_anim_time_ref_start, &mask);
        }
        RequestState_A5_b73<15, 7>(&self->machine, 2);
        break;
    case 4:
        RequestState_A5_b73<15, 7>(&self->machine, 5);
        break;
    }
}
