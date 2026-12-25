// CMeleeComponent unit: a failed melee hit: plays the owner's melee-fail action (the CCharClassMeleeFailActionTrack
// fills it in), then turns the owner towards the other actor or keeps the player's air movement, and tells the
// other actor's AI.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "game/UnkGameManagerIdTable.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/ActionInsertRequest.h"
#include "game/CAnimationComponent.h"
#include "game/CMovementComponent.h"
#include "game/CSamusMagnetGloveMovementState/CParams.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkMovementVec_71010d08d4.h"
#include "game/UnkSluggerPos.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2702.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkMeleeHit_ovb0041;
void fn_7100931d54(void* self, const UnkMeleeHit_ovb0041* hit);
bool fn_71009ad430(char* p0);
const base::reflection::CClass* fn_7100d04b78();  // CCharClassIgnoreAirMovementTrack::refl_GetClass

// The melee-fail track: its action, whether its start counts from the player and the start frame.
struct UnkMeleeFailTrack_l92fff4 : UnkTrackRecord {
    bool from_player;  // 0x20
    s32 frame;         // 0x24
};
static_assert(__builtin_offsetof(UnkMeleeFailTrack_l92fff4, frame) == 0x24, "layout");

struct UnkIgnoreAirTrack_l92fff4 : base::global::timeline::CTrack {
    bool enabled;  // 0x18
};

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

struct __attribute__((packed, aligned(4))) UnkMeleeStateSlot_l92fff4 {
    UnkMeleeState_l92fff4* state;
};

struct UnkMeleePlayer_l92fff4 {
    u8 pad_0x0[0xf9];
    bool active;  // 0xf9
    u8 pad_0xfa[0x1dc - 0xfa];
    f32 field_0x1dc;
    f32 field_0x1e0;
    u8 pad_0x1e4[0x2d18 - 0x1e4];
    u32 state_count;                       // 0x2d18
    UnkMeleeStateSlot_l92fff4 states[15];  // 0x2d1c

    UnkMeleeState_l92fff4* FindState(u32 id) {
        if (id < 15) {
            for (u64 i = 0; i < state_count; ++i)
                if (states[i].state->id == id)
                    return states[i].state;
        }
        return nullptr;
    }
};
static_assert(__builtin_offsetof(UnkMeleePlayer_l92fff4, states) == 0x2d1c, "layout");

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

bool fn_710092fff4(UnkMeleeComponent_l92fff4* self, UnkMeleeActor_l92fff4* other, const UnkMeleeHit_ovb0041* hit) {
    UnkAnimationComponent* animation = self->actor->animation;
    if (animation) {
        UnkTrackQuery query = {fn_7100c3e258(), nullptr, -1.0f};
        fn_710117b08c(animation, &query);

        ActionInsertRequest request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                    base::global::timeline::AllLayers().bits);
        if (UnkMeleeFailTrack_l92fff4* track = reinterpret_cast<UnkMeleeFailTrack_l92fff4*>(query.result)) {
            request.action = track->sAction.data->Key();
            request.start = AnimTimeRef{kAnimTimeAbsolute, kAnimTimeFrames, (f32)track->frame};
            if (track->from_player)
                request.start = g_anim_time_ref_from_playing_frames;
        } else if (fn_71009e12d0(self->actor->player)) {
            request.action = reinterpret_cast<UnkIdTable_l92fff4&>(GameManagerIdTable()).field_0x17b0.data->Key();
        } else if (self->actor->player->active) {
            request.action = 0x57249d1686113904;
        } else {
            request.action = reinterpret_cast<UnkIdTable_l92fff4&>(GameManagerIdTable()).field_0x1798.data->Key();
        }
        request.insertFlags.bits |= 1;

        if (CAnimationComponent_SendActionRequestRecordToTrack(reinterpret_cast<UnkStruct_7101176ea8*>(animation),
                                  reinterpret_cast<const UnkRequest_7101176ea8*>(&request), 0xf4061ff25a2163d6)) {
            UnkMeleePlayer_l92fff4* player = self->actor->player;
            if (!player || !player->active || fn_71009e12d0(player)) {
                if (!fn_71009e12d0(player) ||
                    (fn_71009e6434(reinterpret_cast<UnkHelper*>(player)) &&
                     !fn_71009ad430(reinterpret_cast<char*>(player->FindState(fn_71009a60fc()))))) {
                    // Turn the owner to face the other actor (or where its AI aims).
                    base::math::Vector3 angle = self->actor->transform.GetAngle();
                    f32 targetX;
                    if (other->ai) {
                        UnkSluggerPos pos = fn_71011008a8(other->ai, 0);
                        if (other->ai)
                            other->ai->vf_0x6e0(hit, &pos);
                        targetX = pos.x;
                    } else {
                        targetX = other->transform.m[0][3];
                    }
                    UnkMeleeActor_l92fff4* actor = self->actor;
                    f32 dx = targetX - actor->transform.m[0][3];
                    angle.y = __builtin_fabsf(angle.y) * (f32)((dx > 0.0f) - (dx < 0.0f));
                    actor->vf_0xd8(&angle, true);
                }
            } else {
                UnkTrackQuery air = {fn_7100d04b78(), nullptr, -1.0f};
                if (fn_710117b08c(animation, &air) &&
                    reinterpret_cast<UnkIgnoreAirTrack_l92fff4*>(air.result)->enabled) {
                    UnkMovementVec_71010d08d4 velocity = {0.0f, player->field_0x1dc, player->field_0x1e0};
                    fn_71010d08d4(reinterpret_cast<UnkMovement_71010d08d4*>(player), &velocity, true);
                }
            }
            fn_7100931d54(self, hit);
        }
    }
    if (other->ai)
        other->ai->vf_0x388(self->actor, hit);
    return false;
}
