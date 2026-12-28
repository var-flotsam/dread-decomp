// CMeleeComponent's unit: a failed melee hit: plays the owner's melee-fail action, then turns the owner towards
// the other actor or clears the player's horizontal velocity, and tells the other actor's AI.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkCountedArray.h"
#include "base/global/timeline/TLayers.h"
#include "game/ActionInsertRequest.h"
#include "game/CAnimationComponent.h"
#include "game/CMovementComponent.h"
#include "game/CSamusMagnetGloveMovementState/CParams.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkMovementVec_71010d08d4.h"
#include "game/UnkSluggerPos.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2702.h"
#include "game/UnkXformNode.h"
#include "reflected/CCharClassIgnoreAirMovementTrack.h"
#include "reflected/CCharClassMeleeFailActionTrack.h"
#include "types.h"

struct UnkMeleeHit_ovb0041;
struct UnkGrappleMoveState_B71a6;
void fn_7100931d54(void* self, const UnkMeleeHit_ovb0041* hit);

// The two melee-fail actions of the id table.
struct UnkIdTable_l92fff4 {
    u8 pad_0x0[0x1798];
    base::global::CStrId field_0x1798;
    u8 pad_0x17a0[0x17b0 - 0x17a0];
    base::global::CStrId field_0x17b0;
};

struct UnkMeleeState_l92fff4 {
    u8 pad_0x0[0x10];
    u32 id;  // 0x10
};

struct UnkVec_l92fff4 {
    f32 x, y, z;

    UnkVec_l92fff4(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

struct UnkMeleePlayer_l92fff4 {
    u8 pad_0x0[0xf9];
    bool active;  // 0xf9
    u8 pad_0xfa[0x1d8 - 0xfa];
    UnkVec_l92fff4 velocity;  // 0x1d8
    u8 pad_0x1e4[0x2d18 - 0x1e4];
    base::UnkCountedArray<UnkMeleeState_l92fff4*, 15> states;  // 0x2d18
};

struct UnkMeleeActor_l92fff4;

struct UnkMeleeAI_l92fff4 {
    void** vtable;

    void vf_0x388(UnkMeleeActor_l92fff4* actor, const UnkMeleeHit_ovb0041* hit) {
        reinterpret_cast<void (*)(UnkMeleeAI_l92fff4*, UnkMeleeActor_l92fff4*, const UnkMeleeHit_ovb0041*)>(
            vtable[0x388 / 8])(this, actor, hit);
    }
    void vf_0x6e0(const UnkMeleeHit_ovb0041* hit, UnkSluggerPos* pos) {
        reinterpret_cast<void (*)(UnkMeleeAI_l92fff4*, const UnkMeleeHit_ovb0041*, UnkSluggerPos*)>(
            vtable[0x6e0 / 8])(this, hit, pos);
    }
};

struct UnkMeleeActor_l92fff4 {
    void** vtable;
    u8 pad_0x8[0x30];
    Transform transform;  // 0x38
    u8 pad_0x94[0x208 - 0x94];
    UnkMeleePlayer_l92fff4* player;  // 0x208
    u8 pad_0x210[0x220 - 0x210];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x240 - 0x228];
    UnkMeleeAI_l92fff4* ai;  // 0x240

    void vf_0xd8(base::math::Vector3* angle, bool flag) {
        reinterpret_cast<void (*)(UnkMeleeActor_l92fff4*, base::math::Vector3*, bool)>(vtable[0xd8 / 8])(this, angle,
                                                                                                        flag);
    }
};
static_assert(__builtin_offsetof(UnkMeleeActor_l92fff4, ai) == 0x240, "layout");

struct UnkMeleeComponent_l92fff4 {
    u8 pad_0x0[0x30];
    UnkMeleeActor_l92fff4* actor;  // 0x30
};

static inline UnkGrappleMoveState_B71a6* CurrentState(UnkMeleePlayer_l92fff4* player) {
    u32 id = fn_71009a60fc();
    UnkMeleeState_l92fff4* state = nullptr;
    if (id < 15) {
        state = base::FindState(player->states, static_cast<s32>(id));
    }
    return reinterpret_cast<UnkGrappleMoveState_B71a6*>(state);
}

bool fn_710092fff4(UnkMeleeComponent_l92fff4* self, UnkMeleeActor_l92fff4* other, const UnkMeleeHit_ovb0041* hit) {
    UnkAnimationComponent* animation = self->actor->animation;
    if (animation) {
        UnkTrackQuery query = {CCharClassMeleeFailActionTrack::refl_GetClass(), nullptr, -1.0f};
        fn_710117b08c(animation, &query);

        ActionInsertRequest request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                    base::global::timeline::AllLayers().bits);
        if (auto* track = static_cast<CCharClassMeleeFailActionTrack*>(query.result)) {
            request.action = track->sAction.data->Key();
            AnimTimeRef& start = request.start;
            start = {kAnimTimeAbsolute, kAnimTimeFrames, static_cast<f32>(track->iFrame)};
            if (track->bMaintainFrame)
                start = g_anim_time_ref_from_playing_frames;
        } else if (fn_71009e12d0(self->actor->player)) {
            request.action = reinterpret_cast<UnkIdTable_l92fff4&>(GameManagerIdTable()).field_0x17b0.data->Key();
        } else if (self->actor->player->active) {
            request.action = 0x57249d1686113904;
        } else {
            request.action = reinterpret_cast<UnkIdTable_l92fff4&>(GameManagerIdTable()).field_0x1798.data->Key();
        }
        request.insertFlags.bits |= 1;

        if (CAnimationComponent_SendActionRequestRecordToTrack(
                reinterpret_cast<UnkStruct_7101176ea8*>(animation),
                reinterpret_cast<const UnkRequest_7101176ea8*>(&request), 0xf4061ff25a2163d6)) {
            UnkMeleePlayer_l92fff4* player = self->actor->player;
            if (player && player->active && !fn_71009e12d0(player)) {
                UnkTrackQuery air = {CCharClassIgnoreAirMovementTrack::refl_GetClass(), nullptr, -1.0f};
                if (fn_710117b08c(animation, &air) &&
                    static_cast<CCharClassIgnoreAirMovementTrack*>(air.result)->bResetPhysicsVelocityX) {
                    UnkVec_l92fff4 velocity(0.0f, player->velocity.y, player->velocity.z);
                    fn_71010d08d4(reinterpret_cast<UnkMovement_71010d08d4*>(player),
                                  reinterpret_cast<const UnkMovementVec_71010d08d4*>(&velocity), true);
                }
            } else if (!fn_71009e12d0(player) ||
                       (fn_71009e6434(reinterpret_cast<UnkHelper*>(player)) && !fn_71009ad430(CurrentState(player)))) {
                    // Turn the owner to face the other actor (or where its AI aims).
                    base::math::Vector3 angle = self->actor->transform.GetAngle();
                    alignas(4) u8 storage[sizeof(UnkSluggerPos)];
                    if (other->ai) {
                        UnkSluggerPos* pos = new (storage) UnkSluggerPos(fn_71011008a8(other->ai, 0));
                        if (other->ai)
                            other->ai->vf_0x6e0(hit, pos);
                    } else {
                        new (storage) base::math::Vector3(other->transform.GetTranslation());
                    }
                    UnkMeleeActor_l92fff4* actor = self->actor;
                    f32 dx = reinterpret_cast<UnkSluggerPos*>(storage)->x - actor->transform.m[0][3];
                    angle.y = __builtin_fabsf(angle.y) * static_cast<f32>((dx > 0.0f) - (dx < 0.0f));
                    actor->vf_0xd8(&angle, true);
                }
            fn_7100931d54(self, hit);
        }
    }
    if (other->ai)
        other->ai->vf_0x388(self->actor, hit);
    return false;
}
