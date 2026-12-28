// CSamusFloorSlideMovementState (unit 1459): once the slide is past its start, asks fn_7100995690 how it
// ends; for the end-wall kind it sends the end-wall request (filled in by the wall track when it is due),
// then moves to state 3 and grows the body back.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../game_s2/UnkSpitSend.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/ActionInsertRequest.h"
#include "game/CAnimationComponent.h"
#include "game/CMovementComponent.h"
#include "game/CSamusFloorSlideMovementState/CParams.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1730.h"
#include "types.h"

// The default request: no action, the default time and start, no insert flags and the mask of all timeline
// layers.
static inline ActionInsertRequest DefaultRequest_l994150() {
    return ActionInsertRequest(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                               base::global::timeline::AllLayers().bits);
}

// The end-wall track: fills the request in once its time has come.
struct UnkWallTrack_l994150 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18(ActionInsertRequest* request);
    u8 pad_0x8[0x2c];
    f32 time;  // 0x34
};

struct UnkSlideOwner_l994150 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkFloorSlide_l994150 {
    u8 pad_0x0[0x30];
    UnkSlideOwner_l994150* owner;   // 0x30
    UnkGroundPlayer_b52* movement;  // 0x38
    u8 pad_0x40[0x198 - 0x40];
    u32 state;  // 0x198
};

s32 fn_7100995690(UnkFloorSlide_l994150* self, f32* threshold, s32 arg);

struct UnkFloorSlide_l9931f4;

bool fn_7100994150(UnkFloorSlide_l9931f4* slide) {
    UnkFloorSlide_l994150* self = reinterpret_cast<UnkFloorSlide_l994150*>(slide);
    if (self->state < 2)
        return false;
    f32 threshold = 0.0f;
    s32 kind = fn_7100995690(self, &threshold, 0);
    if (kind == 0)
        return false;
    bool grounded = fn_71010d1598(self->movement);
    if (kind != 4 && grounded)
        return false;

    if (kind == 2) {
        UnkTrackQuery wallQuery;
        wallQuery.cls = fn_7100c5843c();
        wallQuery.result = nullptr;
        wallQuery.value = -1.0f;
        fn_710117b08c(self->owner->animation, &wallQuery);
        bool due;
        if (!wallQuery.result)
            due = false;
        else if (reinterpret_cast<UnkWallTrack_l994150*>(wallQuery.result)->time < 0.0f)
            due = true;
        else
            due = reinterpret_cast<UnkWallTrack_l994150*>(wallQuery.result)->time > threshold;

        ActionInsertRequest request = DefaultRequest_l994150();
        if (due) {
            reinterpret_cast<UnkWallTrack_l994150*>(wallQuery.result)->vf_0x18(&request);
        } else {
            request.action = 0x770c958aac787788;
            if (self->state == 3)
                request.start = g_anim_time_ref_from_playing_frames;
        }
        CAnimationComponent_SendActionRequestRecordToTrack(
            reinterpret_cast<UnkStruct_7101176ea8*>(self->owner->animation),
            reinterpret_cast<const UnkRequest_7101176ea8*>(&request), 0xf4061ff25a2163d6);
    }

    self->state = 3;
    fn_7100992724(reinterpret_cast<UnkSlideState_ovb0004*>(self));
    return true;
}
