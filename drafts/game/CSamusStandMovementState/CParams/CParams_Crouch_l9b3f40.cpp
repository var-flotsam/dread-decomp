// CSamusStandMovementState::CParams unit: while standing, either marks crouching as blocked (field_0x18c) or,
// when the crouch conditions hold, asks the state machine for the to-crouch state of the current animation
// track.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkUpdatedStateMachine.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/Vector3.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/ActionInsertRequest.h"
#include "game/CAbilityGhostAura.h"
#include "game/CSamusMovementState/CParams.h"
#include "game/UnkAimTunable.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU437.h"
#include "types.h"

#include <math.h>

extern char g_unk_7101a23cd8[];

using base::math::Vector3;
using base::reflection::CClass;

struct UnkTrackMovement_ovb0021;
bool CCharacterMovement_BuildRequestParamsFromRecordOfClass(UnkTrackMovement_ovb0021* self, const base::reflection::CClass* cls,
                                                            ActionInsertRequest* params, bool forced);

// CSamusMovementState::CParams (vtable g_unk_7101a22cb8), then the vtable of the class built on it.
struct UnkParams_l9b3f40 {
    void* vtable;
    ActionInsertRequest request;  // 0x8
    u32 field_0x38;
    Vector3 field_0x3c;

    explicit UnkParams_l9b3f40(void* derived_vtable)
        : vtable(&g_unk_7101a22cb8[2]),
          request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                  base::global::timeline::AllLayers().bits),
          field_0x38(3),
          field_0x3c(0.0f, 0.0f, 0.0f) {
        vtable = derived_vtable;
    }
};
static_assert(sizeof(UnkParams_l9b3f40) == 0x48, "layout");

// The params seen through their vtable.
struct UnkParamsBase_l9b3f40 {
    virtual const CClass* GetClass();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual u32 GetStateId();
};

struct UnkState_l9b3f40 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void SetParams(UnkParamsBase_l9b3f40* params);

    void* machine;
    u32 id;  // 0x10
};

typedef base::UnkUpdatedStateMachine<UnkState_l9b3f40, 14, 15> UnkMachine_l9b3f40;

// Hands the matching state its params, when they are movement params, and changes to that state unless busy.
static inline void RequestState(UnkMachine_l9b3f40* machine, UnkParamsBase_l9b3f40* params) {
    if (!fn_710009d50c(params->GetClass(), fn_71009b0304()))
        return;
    u32 id = params->GetStateId();
    if (id <= 14) {
        if (UnkState_l9b3f40* state = base::FindState(machine->states, id))
            state->SetParams(params);
    }
    machine->pending = id;
    if (machine->busy)
        return;
    if (id <= 14) {
        machine->SwitchState(id);
        machine->pending = 15;
    }
}

struct UnkModeState_l9b3f40 {
    u8 pad_0x0[0x10];
    s32 mode;
};

struct UnkMode_l9b3f40 {
    u8 pad_0x0[0x50];
    UnkModeState_l9b3f40* state;  // 0x50
};

struct UnkCrouchOwner_l9b3f40 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x2b0 - 0x228];
    UnkMode_l9b3f40* mode;  // 0x2b0
};

struct UnkCrouchMovement_l9b3f40 {
    u8 pad_0x0[0x7c];
    f32 speed;  // 0x7c
    u8 pad_0x80[0x6e8 - 0x80];
    f32 stick_x;       // 0x6e8
    f32 stick_y;       // 0x6ec
    f32 stick_length;  // 0x6f0
};

struct UnkCrouchState_l9b3f40 {
    u8 pad_0x0[0x8];
    UnkMachine_l9b3f40* machine;  // 0x8
    u8 pad_0x10[0x30 - 0x10];
    UnkCrouchOwner_l9b3f40* owner;        // 0x30
    UnkCrouchMovement_l9b3f40* movement;  // 0x38
    u8 pad_0x40[0x159 - 0x40];
    bool field_0x159;
    u8 pad_0x15a[0x18c - 0x15a];
    bool field_0x18c;
};

template <const CClass* (*GetClass)()>
static inline bool OwnerHasTrack(UnkCrouchState_l9b3f40* self) {
    if (UnkCrouchOwner_l9b3f40* owner = self->owner) {
        if (UnkAnimationComponent* animation = owner->animation)
            return fn_710117b348(animation, GetClass());
    }
    return false;
}

static inline bool NearZero(f32 value, f32 eps) {
    return value - eps <= 0.0f && value + eps >= 0.0f;
}

// The stick's elevation; straight down when the stick is let go.
static inline f32 StickAngle_l9b3f40(f32 x, f32 y, f32 length) {
    if (NearZero(length, 0.001f))
        return -3.1415927f;
    return atan2f(y, fabsf(x));
}

static inline bool IsInFirstMode(const UnkMode_l9b3f40* mode) {
    return mode && mode->state && mode->state->mode == 1;
}

void fn_71009b3f40(UnkCrouchState_l9b3f40* self) {
    if (fn_710117b348(self->owner->animation, fn_7100d089f8()) || OwnerHasTrack<fn_7100cf2ae8>(self) ||
        fn_7100df5874(reinterpret_cast<UnkPlayer*>(g_unk_7101d47310)) || OwnerHasTrack<fn_7100c0fe98>(self)) {
        self->field_0x18c = true;
        return;
    }
    UnkCrouchMovement_l9b3f40* movement = self->movement;
    const f32 stick_x = movement->stick_x;
    const f32 stick_y = movement->stick_y;
    const f32 stick_length = movement->stick_length;
    if (!(movement->speed <= 0.0f) || !(stick_length > 0.9238795f))
        return;
    if (self->field_0x18c || !(stick_y < 0.0f))
        return;
    if (!(StickAngle_l9b3f40(stick_x, stick_y, stick_length) <= g_tunable_aim.field_0xb8))
        return;
    if (!IsInFirstMode(self->owner->mode)) {
        self->field_0x18c = true;
        return;
    }

    UnkParams_l9b3f40 params(g_unk_7101a23cd8 + 0x10);
    ActionInsertRequest request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                base::global::timeline::AllLayers().bits);
    if (CCharacterMovement_BuildRequestParamsFromRecordOfClass(
            reinterpret_cast<UnkTrackMovement_ovb0021*>(self->movement), fn_7100d28728(), &request, false)) {
        CSamusMovementState_CopyBlockUnlessIdUnset(reinterpret_cast<UnkParamHolder_b42*>(&params),
                                                   reinterpret_cast<const UnkParamBlock_b42*>(&request));
    } else {
        // The table's "relax2crouch" id, which UnkGameManagerIdTable has no member for yet.
        const base::global::CStrId& id =
            *reinterpret_cast<const base::global::CStrId*>(GameManagerIdTable().pad_0x1d80);
        params.request.action = id.data->Key();
    }
    RequestState(self->machine, reinterpret_cast<UnkParamsBase_l9b3f40*>(&params));
    self->field_0x159 = false;
}
