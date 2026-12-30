// CSamusAnalogAimMovementState::CParams unit: in state 15 plays the fall-end transition, swapped for a
// variant when two probes find something near.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../game_s2/UnkSpitSend.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/ActionInsertRequest.h"
#include "game/CAnimationComponent.h"
#include "game/CMovementComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkBlock_71002878dc.h"
#include "game/UnkTU1501.h"
#include "game/UnkTrackRecord_ovb0082.h"
#include "types.h"

struct UnkStruct_7101176ea8;
struct UnkRequest_7101176ea8;
struct UnkGroundPlayer_b52;

struct UnkAimMovement_l98f028 {
    void** vtable;

    void Probe(UnkBlock_71002878dc* first, bool* first_flag, UnkBlock_71002878dc* second, bool* second_flag) {
        reinterpret_cast<void (*)(UnkAimMovement_l98f028*, UnkBlock_71002878dc*, bool*, UnkBlock_71002878dc*, bool*)>(
            vtable[0x2e8 / 8])(this, first, first_flag, second, second_flag);
    }
};

struct UnkAimOwner_l98f028 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkAimTarget_l98f028 {
    u8 pad_0x0[0xa4];
    s32 state;  // 0xa4
};

struct UnkAimState_l98f028 {
    void* vtable;
    UnkAimTarget_l98f028* target;  // 0x8
    u8 pad_0x10[0x20];
    UnkAimOwner_l98f028* owner;        // 0x30
    UnkAimMovement_l98f028* movement;  // 0x38
};

// CLEANUP(steering): empty-block: the both-near case stays its own branch, in the original's test order
void fn_710098f028(UnkAimState_l98f028* self) {
    if (self->target->state != 15)
        return;
    if (fn_71010d1598(reinterpret_cast<UnkGroundPlayer_b52*>(self->movement)) &&
        fn_71009e1fd4(reinterpret_cast<UnkGroundPlayer_b52*>(self->movement)))
        return;

    ActionInsertRequest request(0x182a3d12989fdcbf, ActionInsertRequest::DefaultTime(),
                                g_anim_time_ref_from_playing_fraction, 0, base::global::timeline::AllLayers().bits);
    UnkTrackQuery query = {fn_7100d2ffa8(), nullptr, -1.0f};
    if (UnkAnimationComponent* animation = self->owner->animation) {
        fn_710117b08c(animation, &query);
        if (query.result)
            reinterpret_cast<UnkTrackRecord_ovb0082*>(query.result)->vf_0x18(&request);
    }

    if (request.action == 0x182a3d12989fdcbf) {
        // Two probe results; field_0xc is the distance.
        UnkBlock_71002878dc first;
        UnkBlock_71002878dc second;
        self->movement->Probe(&first, nullptr, &second, nullptr);
        if (second.IsSet() && first.IsSet() && second.field_0xc < 100.0f && first.field_0xc < 100.0f) {
            // Both are near: the transition stays as it is.
        } else if (second.IsSet() && second.field_0xc < 60.0f) {
            request.action = 0xb3ee8895256ad4a1;
        } else if (first.IsSet() && first.field_0xc < 40.0f) {
            request.action = 0x9771f0ad6931a22d;
        }
    }

    CAnimationComponent_SendActionRequestRecordToTrack(reinterpret_cast<UnkStruct_7101176ea8*>(self->owner->animation),
                                                       reinterpret_cast<const UnkRequest_7101176ea8*>(&request),
                                                       0xf4061ff25a2163d6);
}
