// CPlatformTrapGrapplePointComponent's unit: on grab, requests a state of the owner's (+0x30) state machine
// and tells the game manager; on release, asks the owner's animation (+0x220) for a follow-up action.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/ActionInsertRequest.h"
#include "game/CAnimationComponent.h"
#include "game/CPlatformTrapGrapplePointComponent.h"
#include "game/CPullableGrapplePointComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2553.h"
#include "game/UnkActionSend.h"
#include "types.h"

template <int N>
struct UnkSmOwner_b61;

bool fn_7100aca444(char* p0);
void fn_7100aca484(UnkSmOwner_b61<0x130>* self);

struct UnkTrapEvent_l82bfd0;
__attribute__((visibility("hidden"))) extern UnkTrapEvent_l82bfd0 g_unk_7172724cb0;

struct UnkTrapGrabVec_l82bfd0 {
    f32 x, y, z;
};

struct UnkTrapGrabOwner_l82bfd0 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkTrapGrab_l82bfd0 {
    u8 pad_0x0[0x30];
    UnkTrapGrabOwner_l82bfd0* owner;  // 0x30
};

void fn_710082bfd0(UnkTrapGrab_l82bfd0* self, void* arg, bool grabbed) {
    fn_710082ccec(reinterpret_cast<UnkDoorGrapplePoint_A5_b66*>(self), arg, grabbed);
    if (grabbed) {
        void* state = fn_710082bd74(self->owner);
        if (fn_7100aca444(static_cast<char*>(state))) {
            fn_7100aca484(static_cast<UnkSmOwner_b61<0x130>*>(state));
            UnkGameManager* manager = g_unk_7101d47310;
            UnkTrapGrabVec_l82bfd0 v;
            v.x = -1.0f;
            v.y = 0.0f;
            v.z = 0.0f;
            fn_7100e038b0(manager, &g_unk_7172724cb0, reinterpret_cast<UnkVec*>(&v), 0);
        }
    } else {
        UnkAnimationComponent* animation = self->owner->animation;
        const u64 id = 0x6909d27d2c787fba;
        if (fn_710117ae38(animation, 0x4e11536af9ada8fc, false)) {
            ActionInsertRequest request(id, g_action_blend_time_default, g_anim_time_ref_to_end_fraction,
                                               0x400, base::global::timeline::AllLayers().bits);
            CAnimationComponent_SendActionRequestRecordToTrack(
                reinterpret_cast<UnkStruct_7101176ea8*>(animation),
                reinterpret_cast<const UnkRequest_7101176ea8*>(&request), 0xf4061ff25a2163d6);
        } else if (!fn_710117ae38(animation, id, false)) {
            UnkSendAction(animation, id, 0xf4061ff25a2163d6, 0, base::global::timeline::AllLayers().bits);
        }
    }
}
