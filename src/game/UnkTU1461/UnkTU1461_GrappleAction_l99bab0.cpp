// CSamusGrappleMovementState's unit (tools/tu_map.py, unit 1461): builds the request for the action the grapple
// state plays, with the mirrored action when the aim points back against the facing.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/ActionInsertRequest.h"
#include "game/CSamusMagnetGloveMovementState/CParams.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkXformNode.h"
#include "reflected/CCharClassRunTrack.h"
#include "reflected/CCharClassTurnEndTrack.h"
#include "reflected/CCharClassTurnTrack.h"
#include "reflected/CCharClassTweakGrappleInitActionTrack.h"
#include "types.h"

struct UnkGrappleMoveState_l99bab0 {
    u8 pad_0x0[0x10];
    u32 id;  // 0x10
};

struct UnkGrappleAnimActor_l99bab0 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkGrappleMovement_l99bab0;

struct UnkGrappleMovementTable_l99bab0 {
    u8 pad_0x0[0x3b8];
    bool (*vf_0x3b8)(UnkGrappleMovement_l99bab0* self);
};

struct UnkGrappleMovement_l99bab0 {
    UnkGrappleMovementTable_l99bab0* vtable;
    u8 pad_0x8[0x28];
    UnkGrappleAnimActor_l99bab0* actor;  // 0x30
    u8 pad_0x38[0x20];
    f32 facing;  // 0x58
    u8 pad_0x5c[0xf9 - 0x5c];
    bool field_0xf9;
    u8 pad_0xfa[0x2d18 - 0xfa];
    base::UnkCountedArray<UnkGrappleMoveState_l99bab0*, 15> states;  // 0x2d18
};

struct UnkGrappleAim_l99bab0 {
    u8 pad_0x0[0x2b8];
    f32 angle;  // 0x2b8
    u8 pad_0x2bc[0x360 - 0x2bc];
    bool active;  // 0x360
};

struct UnkGrappleOwner_l99bab0 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x2b0 - 0x94];
    UnkGrappleAim_l99bab0* aim;  // 0x2b0
};
static_assert(__builtin_offsetof(UnkGrappleOwner_l99bab0, aim) == 0x2b0, "layout");

struct UnkGrappleState_l99bab0 {
    u8 pad_0x0[0x30];
    UnkGrappleOwner_l99bab0* owner;        // 0x30
    UnkGrappleMovement_l99bab0* movement;  // 0x38
    u8 pad_0x40[0xbac - 0x40];
    bool field_0xbac;
    bool field_0xbad;
    bool field_0xbae;
    bool field_0xbaf;
    bool field_0xbb0;
    bool field_0xbb1;
};

static inline UnkGrappleMoveState_B71a6* CurrentState_l99bab0(UnkGrappleMovement_l99bab0* movement) {
    u32 id = fn_71009a60fc();
    UnkGrappleMoveState_l99bab0* state = nullptr;
    if (id < 15) {
        state = base::FindState(movement->states, static_cast<s32>(id));
    }
    return reinterpret_cast<UnkGrappleMoveState_B71a6*>(state);
}

// Aiming back over the shoulder: the aim points behind and the facing is not the side the owner turns to.
static inline bool IsAimingBack_l99bab0(UnkGrappleState_l99bab0* self) {
    UnkGrappleOwner_l99bab0* owner = self->owner;
    UnkGrappleAim_l99bab0* aim = owner->aim;
    if (!aim->active || !(aim->angle > 1.5707964f && aim->angle < 4.712389f))
        return false;
    f32 facing = self->movement->facing;
    f32 y = owner->xform.GetAngle().y;
    return facing != static_cast<f32>((y > 0.0f) - (y < 0.0f));
}

ActionInsertRequest fn_710099bab0(UnkGrappleState_l99bab0* self) {
    ActionInsertRequest request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                base::global::timeline::AllLayers().bits);
    request.insertFlags.bits |= 0x91;
    UnkGrappleAnimActor_l99bab0* actor = self->movement->actor;
    UnkTrackQuery query = {CCharClassTweakGrappleInitActionTrack::refl_GetClass(), nullptr, -1.0f};
    fn_710117b08c(actor->animation, &query);

    u64 mirrored;
    u64 action;
    auto* track = static_cast<CCharClassTweakGrappleInitActionTrack*>(query.result);
    if (track && track->sAction.data != &g_string_pool->empty && track->sAction.data->Key() != static_cast<u64>(-1)) {
        action = track->sAction.data->Key();
        mirrored = static_cast<CCharClassTweakGrappleInitActionTrack*>(query.result)->sInvertAction.data->Key();
    } else if (self->field_0xbad || self->field_0xbae) {
        bool special = fn_71009ad430(CurrentState_l99bab0(self->movement));
        action = special ? 0x7964b69ce0e76726 : 0x92ea8dfb023344fd;
        mirrored = special ? 0x9c234a72775b8845 : 0xca87256dd06096e7;
    } else if (self->field_0xbac) {
        if (!self->movement->vtable->vf_0x3b8(self->movement)) {
            action = 0x5e77f22362f4ca41;
            mirrored = 0x4a00cd44f41b7670;
        } else {
            request.time = ActionBlendTime{kNoBoneMask, {0.12f, kAnimTimeSeconds}};
            action = 0xa51fb6e11deb3101;
            mirrored = 0x57298d372d25303f;
        }
    } else if (self->field_0xbaf) {
        action = self->field_0xbb0 ? 0xd08f2832f76c457f : 0xf051cc33348493b5;
        mirrored = 0xc6e6978254cc71b2;
    } else if (fn_710117b348(actor->animation, CCharClassRunTrack::refl_GetClass()) ||
               fn_710117b348(actor->animation, CCharClassTurnTrack::refl_GetClass()) ||
               fn_710117b348(actor->animation, CCharClassTurnEndTrack::refl_GetClass()) ||
               self->movement->field_0xf9) {
        request.time = ActionBlendTime{kNoBoneMask, {0.12f, kAnimTimeSeconds}};
        action = 0xa51fb6e11deb3101;
        mirrored = 0x57298d372d25303f;
    } else {
        action = !self->field_0xbb1 ? 0x5bd175c6418d84e3 : 0xbd6f7fef3c42980a;
        mirrored = !self->field_0xbb1 ? 0xc6e6978254cc71b2 : 0x383c794781d99104;
    }

    request.action = IsAimingBack_l99bab0(self) ? mirrored : action;
    return request;
}
