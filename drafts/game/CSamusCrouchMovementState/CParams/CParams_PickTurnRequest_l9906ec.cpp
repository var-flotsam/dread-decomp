// CSamusCrouchMovementState::CParams unit: fn_71009906ec picks the request to send to the target at +0x8
// while crouched: the turn-around ones from the movement's speed and angle, else the ground ones from
// the track requests.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNoArg.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CAbilityGhostAura.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkSamusSettings.h"
#include "game/UnkTU1455.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU363.h"
#include "game/UnkXformNode.h"
#include "reflected/CCharClassConvertingToMorphBallTrack.h"
#include "reflected/CCharClassIgnoreCrouchEndTrack.h"
#include "reflected/CCharClassTurnEndTrack.h"
#include "reflected/CCharClassTurnTrack.h"
#include "types.h"

struct UnkAirTarget_B71a6;
struct UnkAirRequest_B71a6;

struct UnkTrackTime_ovb0021 {
    u64 key;
    u64 time;
};
struct UnkTrackBlend_ovb0021 {
    u32 a, b, c;
};

struct UnkTrackParams_ovb0021 {
    s64 id;
    UnkTrackTime_ovb0021 time;
    UnkTrackBlend_ovb0021 blend;
    u32 flags;
    u32 mask;

    UnkTrackParams_ovb0021(UnkTrackTime_ovb0021 time_, UnkTrackBlend_ovb0021 blend_, u32 mask_)
        : id(-1), time(time_), blend(blend_), flags(0), mask(mask_) {}
    inline UnkTrackParams_ovb0021()
        : UnkTrackParams_ovb0021(reinterpret_cast<const UnkTrackTime_ovb0021&>(g_action_blend_time_default),
                                 reinterpret_cast<const UnkTrackBlend_ovb0021&>(g_anim_time_ref_start),
                                 base::global::timeline::AllLayers().bits) {}
};

struct UnkTrackMovement_ovb0021;
UnkTrackParams_ovb0021 fn_71009767f4(UnkTrackMovement_ovb0021* self, bool forced);
UnkTrackParams_ovb0021 fn_7100976944(UnkTrackMovement_ovb0021* self, bool forced);
UnkTrackParams_ovb0021 fn_71009ed9bc(UnkTrackMovement_ovb0021* self, bool forced);

struct UnkSamusMove_b50a5;
bool fn_71009ea3e4(UnkSamusMove_b50a5* self, UnkNoArg);

struct UnkParamHead_b42 {
    u32 id[2];
    u32 words[7];
};
struct UnkParamBlock_b42 {
    UnkParamHead_b42 head;
    u32 field_0x24;
    u32 field_0x28;
};
struct UnkParamHolder_b42 {
    u8 pad_0x0[0x8];
    UnkParamBlock_b42 block;
};
void CSamusMovementState_CopyBlockUnlessIdUnset(UnkParamHolder_b42* self, const UnkParamBlock_b42* block);

struct UnkMsg_b152 {
    s16 id;
    u8 field_0x2;
    u8 pad_0x3[9];
    f32 field_0xc;
};

typedef u64 UnkU64Align4_l9906ec __attribute__((aligned(4)));

struct UnkCrouchParamsBase_l9906ec {
    void* vtable;
    UnkCrouchParamsBase_l9906ec() { vtable = g_unk_7101a22cb8 + 2; }
};

struct UnkCrouchRequest_l9906ec : UnkCrouchParamsBase_l9906ec {
    UnkTrackParams_ovb0021 params;  // 0x8
    u32 field_0x38;
    UnkU64Align4_l9906ec field_0x3c;
    u32 field_0x44;

    UnkCrouchRequest_l9906ec() {
        field_0x38 = 3;
        field_0x3c = 0;
        field_0x44 = 0;
        vtable = g_unk_7101a22d18 + 2;
    }
};

struct UnkIdTable_l9906ec {
    u8 pad_0x0[0xc98];
    base::global::CStrId field_0xc98;
};

struct UnkCrouchOwner_l9906ec {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x220 - 0x94];
    UnkAnimationComponent* animation;  // 0x220
};
static_assert(__builtin_offsetof(UnkCrouchOwner_l9906ec, animation) == 0x220, "");

struct UnkCrouchMovement_l9906ec {
    void** vtable;
    u8 pad_0x8[0x50];
    f32 field_0x58;
    u8 pad_0x5c[0x20];
    f32 field_0x7c;
    u8 pad_0x80[0x66c];
    f32 field_0x6ec;

    void vf_0x2e8(UnkMsg_b152* msg, u64 a, u64 b, u64 c) {
        reinterpret_cast<void (*)(UnkCrouchMovement_l9906ec*, UnkMsg_b152*, u64, u64, u64)>(vtable[0x2e8 / 8])(
            this, msg, a, b, c);
    }
};
static_assert(__builtin_offsetof(UnkCrouchMovement_l9906ec, field_0x6ec) == 0x6ec, "");

struct UnkCrouchState_l9906ec {
    u8 pad_0x0[0x8];
    UnkAirTarget_B71a6* target;  // 0x8
    u8 pad_0x10[0x20];
    UnkCrouchOwner_l9906ec* owner;  // 0x30
    UnkCrouchMovement_l9906ec* movement;  // 0x38
    u8 pad_0x40[0x119];
    bool field_0x159;
    u8 pad_0x15a[0x3f];
    u8 field_0x199;
};
static_assert(__builtin_offsetof(UnkCrouchState_l9906ec, field_0x199) == 0x199, "");

static inline UnkTrackMovement_ovb0021* Track(UnkCrouchMovement_l9906ec* m) {
    return reinterpret_cast<UnkTrackMovement_ovb0021*>(m);
}

static inline void Take(UnkCrouchRequest_l9906ec* req, const UnkTrackParams_ovb0021* p) {
    CSamusMovementState_CopyBlockUnlessIdUnset(reinterpret_cast<UnkParamHolder_b42*>(req),
                                               reinterpret_cast<const UnkParamBlock_b42*>(p));
}

void fn_71009906ec(UnkCrouchState_l9906ec* self) {
    UnkCrouchMovement_l9906ec* movement = self->movement;
    f32 vertical = movement->field_0x7c;
    f32 turn = movement->field_0x58;
    f32 stand = movement->field_0x6ec;
    UnkCrouchRequest_l9906ec req;

    if (!self->owner)
        return;
    if (!self->owner->animation)
        return;
    if (fn_710117b348(self->owner->animation, CCharClassConvertingToMorphBallTrack::refl_GetClass()))
        return;

    if (vertical > 0.0f) {
        if (fn_710117b348(self->owner->animation, CCharClassTurnEndTrack::refl_GetClass())) {
            f32 angle = self->owner->xform.GetAngle().y;
            if (!((turn > 0.0f && angle > 0.0f) || (turn < 0.0f && angle < 0.0f)))
                return;
            req.params.id = GameManagerIdTable().field_0x1e50.data->Key();
            fn_710098ae04(self->target, reinterpret_cast<UnkAirRequest_B71a6*>(&req));
            self->field_0x159 = false;
            return;
        }
        if (fn_710117b348(self->owner->animation, CCharClassTurnTrack::refl_GetClass()))
            return;
        if (fn_710117b348(self->owner->animation, CCharClassIgnoreCrouchEndTrack::refl_GetClass()))
            return;
        UnkTrackParams_ovb0021 first = fn_71009ed9bc(Track(self->movement), false);
        UnkTrackParams_ovb0021 second = fn_7100976944(Track(self->movement), false);
        if (fn_71009ea3e4(reinterpret_cast<UnkSamusMove_b50a5*>(self->movement), UnkNoArg()) && first.id != -1) {
            Take(&req, &first);
        } else if (second.id == -1) {
            req.params.id = 0x93c0fb74bf1f5e37;
            if (g_tunable_samus_movement.field_0x74 > 0.0f) {
                UnkMsg_b152 msg;
                fn_71002878dc(&msg);
                self->movement->vf_0x2e8(&msg, 0, 0, 0);
                if (msg.id != -1 && msg.field_0x2 != 0xff && msg.field_0xc < g_tunable_samus_movement.field_0x74)
                    req.params.id = 0x7817b903293b3ace;
                fn_7100287954(&msg);
            }
        } else {
            Take(&req, &second);
        }
    } else {
        u8 armed = self->field_0x199;
        if (stand <= 0.0f && !armed) {
            armed = 1;
            self->field_0x199 = 1;
        }
        if (stand <= 0.0f)
            return;
        if (!armed)
            return;
        UnkTrackParams_ovb0021 ground = fn_71009767f4(Track(self->movement), false);
        if (ground.id == -1) {
            req.params.id = reinterpret_cast<UnkIdTable_l9906ec&>(GameManagerIdTable()).field_0xc98.data->Key();
            req.params.time.key = -1;
            req.params.time.time = 0x13df5c28f;
        } else {
            Take(&req, &ground);
        }
    }
    fn_710098ae04(self->target, reinterpret_cast<UnkAirRequest_B71a6*>(&req));
    self->field_0x159 = false;
}
