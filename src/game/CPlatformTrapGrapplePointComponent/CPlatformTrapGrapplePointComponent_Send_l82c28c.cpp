// CPlatformTrapGrapplePointComponent's unit: passes its arguments to fn_710082cdb0, then for state 1 sends the
// owner's animation (+0x30 -> +0x220) an action with no flags, or for state 0 a request that follows the action
// already playing.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/ActionInsertRequest.h"
#include "game/CAnimationComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkAnimationComponent.h"
#include "types.h"

struct UnkGrappleSwitch_b56;
void fn_710082cdb0(UnkGrappleSwitch_b56* self, void* arg, s32 state);

struct UnkTrapOwner_l82c28c {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkTrapGrapple_l82c28c {
    u8 pad_0x0[0x30];
    UnkTrapOwner_l82c28c* owner;  // 0x30
};

void fn_710082c28c(UnkTrapGrapple_l82c28c* self, void* arg, s32 state) {
    fn_710082cdb0(reinterpret_cast<UnkGrappleSwitch_b56*>(self), arg, state);
    switch (state) {
    case 1:
        UnkSendAction(self->owner->animation, 0x4e11536af9ada8fc, 0xf4061ff25a2163d6, 0,
                      base::global::timeline::AllLayers().bits);
        break;
    case 0: {
        ActionInsertRequest request(0x6909d27d2c787fba, g_action_blend_time_default, g_anim_time_ref_to_end_fraction,
                                    0x400, base::global::timeline::AllLayers().bits);
        CAnimationComponent_SendActionRequestRecordToTrack(
            reinterpret_cast<UnkStruct_7101176ea8*>(self->owner->animation),
            reinterpret_cast<const UnkRequest_7101176ea8*>(&request), 0xf4061ff25a2163d6);
        break;
    }
    }
}
