// CPlatformTrapGrapplePointComponent's unit: passes its arguments to fn_710082cdb0, then for state 1 sends the
// owner's animation (+0x30 -> +0x220) a track with mode 0, or for state 0 an insert request. Names and layouts
// are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "game/ActionInsertRequest.h"
#include "game/CAnimationComponent.h"
#include "types.h"

struct UnkGrappleSwitch_b56;
void fn_710082cdb0(UnkGrappleSwitch_b56* self, void* arg, s32 state);

struct UnkTrapOwner_l82c28c {
    u8 pad_0x0[0x220];
    UnkStruct_7101176ea8* animation;  // 0x220
};

struct UnkTrapGrapple_l82c28c {
    u8 pad_0x0[0x30];
    UnkTrapOwner_l82c28c* owner;  // 0x30
};

// Sends the request to the owner's animation.
static inline void SendInsert(UnkTrapGrapple_l82c28c* self, ActionInsertRequest request) {
    CAnimationComponent_SendActionRequestRecordToTrack(
        self->owner->animation, reinterpret_cast<const UnkRequest_7101176ea8*>(&request), 0xf4061ff25a2163d6);
}

void fn_710082c28c(UnkTrapGrapple_l82c28c* self, void* arg, s32 state) {
    fn_710082cdb0(reinterpret_cast<UnkGrappleSwitch_b56*>(self), arg, state);
    switch (state) {
    case 1:
        UnkSpitSend(self->owner->animation, 0x4e11536af9ada8fc, 0xf4061ff25a2163d6);
        break;
    case 0:
        SendInsert(self, ActionInsertRequest(0x6909d27d2c787fba, ActionInsertRequest::DefaultTime(),
                                             g_anim_time_ref_to_end_fraction, 0x400,
                                             base::global::timeline::AllLayers().bits));
        break;
    }
}
