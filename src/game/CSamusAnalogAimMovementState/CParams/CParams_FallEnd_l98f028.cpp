// CSamusAnalogAimMovementState::CParams unit: in state 15 plays the fall-end transition, swapped for a
// variant when two probes find something near.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../game_s2/UnkSpitSend.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/ActionInsertRequest.h"
#include "game/CAnimationComponent.h"
#include "game/CMovementComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU363.h"
#include "types.h"

struct UnkStruct_7101176ea8;
struct UnkRequest_7101176ea8;
struct UnkGroundPlayer_b52;

// A probe result, constructed by fn_71002878dc and destroyed by fn_7100287954.
struct UnkAimProbe_l98f028 {
    s16 cell;
    u8 side;
    u8 pad_0x3[9];
    f32 distance;  // 0xc

    UnkAimProbe_l98f028() { fn_71002878dc(reinterpret_cast<UnkMsg_b152*>(this)); }
    ~UnkAimProbe_l98f028() { fn_7100287954(reinterpret_cast<UnkMsg_b152*>(this)); }
    bool IsValid() const { return cell != -1 && side != 0xff; }
};

// The track that fills the request in.
struct UnkFallEndTrack_l98f028 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18(ActionInsertRequest* request);
};

struct UnkAimMovement_l98f028 {
    void** vtable;

    void Probe(UnkAimProbe_l98f028* first, bool* first_flag, UnkAimProbe_l98f028* second, bool* second_flag) {
        reinterpret_cast<void (*)(UnkAimMovement_l98f028*, UnkAimProbe_l98f028*, bool*, UnkAimProbe_l98f028*, bool*)>(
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
            reinterpret_cast<UnkFallEndTrack_l98f028*>(query.result)->vf_0x18(&request);
    }

    if (request.action == 0x182a3d12989fdcbf) {
        UnkAimProbe_l98f028 first;
        UnkAimProbe_l98f028 second;
        self->movement->Probe(&first, nullptr, &second, nullptr);
        if (second.IsValid() && first.IsValid() && second.distance < 100.0f && first.distance < 100.0f) {
            // Both are near: the transition stays as it is.
        } else if (second.IsValid() && second.distance < 60.0f) {
            request.action = 0xb3ee8895256ad4a1;
        } else if (first.IsValid() && first.distance < 40.0f) {
            request.action = 0x9771f0ad6931a22d;
        }
    }

    CAnimationComponent_SendActionRequestRecordToTrack(reinterpret_cast<UnkStruct_7101176ea8*>(self->owner->animation),
                                                       reinterpret_cast<const UnkRequest_7101176ea8*>(&request),
                                                       0xf4061ff25a2163d6);
}
