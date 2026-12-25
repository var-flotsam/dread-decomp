// CMeleeComponent's unit: plays the melee fail animation on the owner (the action filled in by its
// CCharClassMeleeFailActionTrack), zeroes the owner's horizontal velocity while a track asks to ignore air
// movement, then tells the other entity's AI.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/ActionInsertRequest.h"
#include "game/CAnimationComponent.h"
#include "game/CMovementComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1501.h"
#include "reflected/CCharClassIgnoreAirMovementTrack.h"
#include "reflected/CCharClassMeleeFailActionTrack.h"
#include "types.h"

struct UnkMeleeFailVec_l9306cc {
    f32 x, y, z;

    UnkMeleeFailVec_l9306cc(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

struct UnkMeleeFailMovement_l9306cc {
    u8 pad_0x0[0xf9];
    bool field_0xf9;
    u8 pad_0xfa[0x1d8 - 0xfa];
    UnkMeleeFailVec_l9306cc velocity;  // 0x1d8
};

struct UnkMeleeFailOwner_l9306cc {
    u8 pad_0x0[0x1f0];
    UnkMeleeFailMovement_l9306cc* movement;  // 0x1f0
    u8 pad_0x1f8[0x208 - 0x1f8];
    void* field_0x208;
    u8 pad_0x210[0x220 - 0x210];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkMeleeFailAI_l9306cc {
    void** vtable;

    void vf_0x390(UnkMeleeFailOwner_l9306cc* owner, u64 arg) {
        reinterpret_cast<void (*)(UnkMeleeFailAI_l9306cc*, UnkMeleeFailOwner_l9306cc*, u64)>(vtable[0x390 / 8])(
            this, owner, arg);
    }
};

struct UnkMeleeFailOther_l9306cc {
    u8 pad_0x0[0x240];
    UnkMeleeFailAI_l9306cc* ai;  // 0x240
};

struct UnkMeleeFailComponent_l9306cc {
    u8 pad_0x0[0x30];
    UnkMeleeFailOwner_l9306cc* owner;  // 0x30
};

bool fn_71009306cc(UnkMeleeFailComponent_l9306cc* self, UnkMeleeFailOther_l9306cc* other, u64 arg) {
    UnkAnimationComponent* animation = self->owner->animation;
    if (animation) {
        ActionInsertRequest request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                    base::global::timeline::AllLayers().bits);
        request.action = 0xe1bfa21bbed4f4b6;
        if (self->owner->movement && self->owner->movement->field_0xf9)
            request.action = 0x2c0f6c114ab015dc;
        if (self->owner->field_0x208 && fn_71009e12d0(self->owner->field_0x208)) {
            UnkTrackQuery query = {CCharClassMeleeFailActionTrack::refl_GetClass(), nullptr, -1.0f};
            fn_710117b08c(animation, &query);
            auto* track = static_cast<CCharClassMeleeFailActionTrack*>(query.result);
            request.action = track->sAction.data->Key();
            AnimTimeRef& start = request.start;
            start = {kAnimTimeAbsolute, kAnimTimeFrames, static_cast<f32>(track->iFrame)};
            if (track->bMaintainFrame)
                start = g_anim_time_ref_from_playing_frames;
        }
        request.insertFlags.bits |= 1;
        CAnimationComponent_SendActionRequestRecordToTrack(reinterpret_cast<UnkStruct_7101176ea8*>(animation),
                                                           reinterpret_cast<const UnkRequest_7101176ea8*>(&request),
                                                           0xf4061ff25a2163d6);

        UnkTrackQuery query = {CCharClassIgnoreAirMovementTrack::refl_GetClass(), nullptr, -1.0f};
        if (fn_710117b08c(animation, &query) &&
            reinterpret_cast<CCharClassIgnoreAirMovementTrack*>(query.result)->bResetPhysicsVelocityX) {
            UnkMeleeFailMovement_l9306cc* movement = self->owner->movement;
            UnkMeleeFailVec_l9306cc velocity(0.0f, movement->velocity.y, movement->velocity.z);
            fn_71010d08d4(reinterpret_cast<UnkMovement_71010d08d4*>(movement),
                          reinterpret_cast<const UnkMovementVec_71010d08d4*>(&velocity), true);
        }
    }
    if (other->ai)
        other->ai->vf_0x390(self->owner, arg);
    return false;
}
