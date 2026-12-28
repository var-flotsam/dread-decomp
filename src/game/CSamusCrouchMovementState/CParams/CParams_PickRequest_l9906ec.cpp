// CSamusCrouchMovementState::CParams unit: picks the movement request to send while crouched, a turn or
// ground one in mid-turn or else the stand-up one once armed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/ActionInsertRequest.h"
#include "game/CAbilityGhostAura.h"
#include "game/CCharacterMovement.h"
#include "game/CSamusMovementState/CParams.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkSamusSettings.h"
#include "game/UnkTU1455.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU363.h"
#include "game/UnkXformNode.h"
#include "reflected/CCharClassConvertingToMorphBallTrack.h"
#include "reflected/CCharClassIgnoreCrouchEndTrack.h"
#include "reflected/CCharClassTurnEndTrack.h"
#include "reflected/CCharClassTurnTrack.h"
#include "types.h"

// A 64-bit word at a 4-byte aligned offset.
typedef u64 UnkU64Align4_l9906ec __attribute__((aligned(4)));

// CSamusMovementState::CParams (vtable g_unk_7101a22cb8), given the vtable of the state it asks for.
struct UnkCrouchRequest_l9906ec {
    void* vtable;
    ActionInsertRequest params;  // 0x8
    u32 field_0x38;
    UnkU64Align4_l9906ec field_0x3c;
    u32 field_0x44;

    explicit UnkCrouchRequest_l9906ec(void* state_vtable)
        : vtable(reinterpret_cast<char*>(g_unk_7101a22cb8) + 0x10),
          params(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                 base::global::timeline::AllLayers().bits) {
        field_0x38 = 3;
        field_0x3c = 0;
        field_0x44 = 0;
        vtable = state_vtable;
    }
};
static_assert(sizeof(UnkCrouchRequest_l9906ec) == 0x48, "layout");

struct UnkMsg_b152 {
    s16 id;
    u8 field_0x2;
    u8 pad_0x3[9];
    f32 field_0xc;
};

struct UnkCrouchActor_l9906ec {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
};

struct UnkCrouchOwner_l9906ec {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
};
static_assert(__builtin_offsetof(UnkCrouchOwner_l9906ec, animation) == 0x220, "layout");

struct UnkCrouchMovement_l9906ec {
    void** vtable;
    u8 pad_0x8[0x50];
    f32 field_0x58;
    u8 pad_0x5c[0x20];
    f32 field_0x7c;
    u8 pad_0x80[0x6ec - 0x80];
    f32 field_0x6ec;

    void vf_0x2e8(UnkMsg_b152* msg, u64 a, u64 b, u64 c) {
        reinterpret_cast<void (*)(UnkCrouchMovement_l9906ec*, UnkMsg_b152*, u64, u64, u64)>(vtable[0x2e8 / 8])(
            this, msg, a, b, c);
    }
};
static_assert(__builtin_offsetof(UnkCrouchMovement_l9906ec, field_0x6ec) == 0x6ec, "layout");

struct UnkCrouchState_l9906ec {
    u8 pad_0x0[0x8];
    UnkAirTarget_B71a6* target;  // 0x8
    u8 pad_0x10[0x20];
    UnkCrouchOwner_l9906ec* owner;        // 0x30
    UnkCrouchMovement_l9906ec* movement;  // 0x38
    u8 pad_0x40[0x119];
    bool field_0x159;
    u8 pad_0x15a[0x3f];
    u8 field_0x199;
};
static_assert(__builtin_offsetof(UnkCrouchState_l9906ec, field_0x199) == 0x199, "layout");

// The owner seen as the actor it is, for its transform.
static inline UnkCrouchActor_l9906ec* const& Actor(UnkCrouchState_l9906ec* self) {
    return reinterpret_cast<UnkCrouchActor_l9906ec* const&>(self->owner);
}

static inline void Take(UnkCrouchRequest_l9906ec* request, const ActionInsertRequest* params) {
    CSamusMovementState_CopyBlockUnlessIdUnset(reinterpret_cast<UnkParamHolder_b42*>(request),
                                               reinterpret_cast<const UnkParamBlock_b42*>(params));
}

void fn_71009906ec(UnkCrouchState_l9906ec* self) {
    UnkCrouchMovement_l9906ec* movement = self->movement;
    f32 vertical = movement->field_0x7c;
    f32 turn = movement->field_0x58;
    f32 stand = movement->field_0x6ec;
    UnkCrouchRequest_l9906ec request(reinterpret_cast<char*>(g_unk_7101a22d18) + 0x10);

    if (!self->owner || !self->owner->animation)
        return;
    if (fn_710117b348(self->owner->animation, CCharClassConvertingToMorphBallTrack::refl_GetClass()))
        return;

    if (vertical > 0.0f) {
        if (fn_710117b348(self->owner->animation, CCharClassTurnEndTrack::refl_GetClass())) {
            const base::math::Vector3 angle = Actor(self)->xform.GetAngle();
            if (!((turn > 0.0f && angle.y > 0.0f) || (turn < 0.0f && angle.y < 0.0f)))
                return;
            const base::global::CStrId& id =
                *reinterpret_cast<const base::global::CStrId*>(&GameManagerIdTable().field_0x1e50);
            request.params.action = id.data->Key();
        } else {
            if (fn_710117b348(self->owner->animation, CCharClassTurnTrack::refl_GetClass()))
                return;
            if (fn_710117b348(self->owner->animation, CCharClassIgnoreCrouchEndTrack::refl_GetClass()))
                return;
            ActionInsertRequest first =
                fn_71009ed9bc(reinterpret_cast<UnkMovement_l9b3df0*>(self->movement), false);
            ActionInsertRequest second =
                fn_7100976944(reinterpret_cast<UnkTrackMovement_ovb0021*>(self->movement), false);
            if (fn_71009ea3e4(reinterpret_cast<UnkSamusMovement*>(self->movement)) && first.action != -1) {
                Take(&request, &first);
            } else if (second.action != -1) {
                Take(&request, &second);
            } else {
                request.params.action = 0x93c0fb74bf1f5e37;
                if (g_tunable_samus_movement.field_0x74 > 0.0f) {
                    UnkMsg_b152 msg;
                    fn_71002878dc(&msg);
                    self->movement->vf_0x2e8(&msg, 0, 0, 0);
                    if (msg.id != -1 && msg.field_0x2 != 0xff && msg.field_0xc < g_tunable_samus_movement.field_0x74)
                        request.params.action = 0x7817b903293b3ace;
                    fn_7100287954(&msg);
                }
            }
        }
    } else {
        u8 armed = self->field_0x199;
        if (stand <= 0.0f && !armed) {
            armed = 1;
            self->field_0x199 = 1;
        }
        if (!(stand > 0.0f && armed))
            return;
        ActionInsertRequest track =
            fn_71009767f4(reinterpret_cast<UnkTrackMovement_ovb0021*>(self->movement), false);
        if (track.action != -1) {
            Take(&request, &track);
        } else {
            // The id table's string id at +0xc98, which UnkGameManagerIdTable does not name yet.
            const base::global::CStrId& id =
                *reinterpret_cast<const base::global::CStrId*>(GameManagerIdTable().pad_0x0 + 0xc98);
            request.params.action = id.data->Key();
            request.params.time = ActionBlendTime{kNoBoneMask, {0.12f, kAnimTimeSeconds}};
        }
    }

    fn_710098ae04(self->target, reinterpret_cast<UnkAirRequest_B71a6*>(&request));
    self->field_0x159 = false;
}
