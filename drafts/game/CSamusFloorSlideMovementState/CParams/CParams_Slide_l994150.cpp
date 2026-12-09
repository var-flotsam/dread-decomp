// The CSamusFloorSlideMovementState::CParams unit: once the slide is past its start, asks fn_7100995690 how it
// ends; for the end-wall kind it plays the end-wall request (filled in by the wall track when it is due), then
// sets the state to 3 and grows the body back. Names and layouts are placeholders.
// Best graded version (53.8%). Remaining difference: the state-3 branch copies the "from player" AnimTimeRef
// as a whole 12-byte struct into the request at +0x18 (add x8, sp, #0x18; add x8, x8, #0x18); making that
// member an AnimTimeRef fixed the copy but put the start ref through a stack local and grew the frame to 0xa0.
#include "../../../../src/game_s2/UnkSpitSend.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAnimationComponent.h"
#include "game/CMovementComponent.h"
#include "game/CSamusFloorSlideMovementState/CParams.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1730.h"
#include "types.h"

struct UnkSlideDesc_l994150 {
    u64 words[2];
};

struct UnkSlideBlend_l994150 {
    u64 kind;
    u32 value;
};

struct UnkSlideRequest_l994150 {
    s64 id;
    u64 desc[2];      // 0x8
    u64 blend_kind;   // 0x18
    u32 blend_value;  // 0x20
    u32 flags;        // 0x24
    u32 mask;         // 0x28
};

// The end-wall track: fills the request in once its time has come.
struct UnkWallTrack_l994150 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18(UnkSlideRequest_l994150* request);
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

bool fn_7100994150(UnkFloorSlide_l994150* self) {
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

        const UnkSlideDesc_l994150* desc = reinterpret_cast<const UnkSlideDesc_l994150*>(&g_action_blend_time_default);
        u64 desc0 = desc->words[0];
        u64 desc1 = desc->words[1];
        const UnkSlideBlend_l994150* blend = reinterpret_cast<const UnkSlideBlend_l994150*>(&g_anim_time_ref_start);
        u64 blendKind = blend->kind;
        u32 blendValue = blend->value;
        u32 mask = base::global::timeline::AllLayers().bits;

        UnkSlideRequest_l994150 request;
        request.id = -1;
        request.desc[0] = desc0;
        request.desc[1] = desc1;
        request.blend_kind = blendKind;
        request.blend_value = blendValue;
        request.flags = 0;
        request.mask = mask;
        if (due) {
            reinterpret_cast<UnkWallTrack_l994150*>(wallQuery.result)->vf_0x18(&request);
        } else {
            request.id = 0x770c958aac787788;
            if (self->state == 3) {
                const UnkSlideBlend_l994150* fromPlayer =
                    reinterpret_cast<const UnkSlideBlend_l994150*>(&g_anim_time_ref_from_player_frames);
                request.blend_kind = fromPlayer->kind;
                request.blend_value = fromPlayer->value;
            }
        }
        CAnimationComponent_SendActionRequestRecordToTrack(
            reinterpret_cast<UnkStruct_7101176ea8*>(self->owner->animation),
            reinterpret_cast<const UnkRequest_7101176ea8*>(&request), 0xf4061ff25a2163d6);
    }

    self->state = 3;
    fn_7100992724(reinterpret_cast<UnkSlideState_ovb0004*>(self));
    return true;
}
