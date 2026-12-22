// CSamusStandMovementState::CParams unit: while standing, either marks crouching as blocked (field_0x18c) or,
// when the crouch conditions hold, asks the state machine for the to-crouch state of the current animation
// track. Names and layouts are placeholders.
#include "base/UnkCountedArray.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/ActionInsertRequest.h"
#include "game/AnimTime.h"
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

using base::reflection::CClass;
using base::reflection::CType;

struct UnkTrackMovement_ovb0021;
bool CCharacterMovement_BuildRequestParamsFromRecordOfClass(UnkTrackMovement_ovb0021* self, const base::reflection::CClass* cls,
                                                            ActionInsertRequest* params, bool forced);

// CSamusMovementState::CParams (vtable g_unk_7101a22cb8), given the vtable of the state it asks for.
struct UnkParamsMessage_l9b3f40 {
    void** vtable;
    ActionInsertRequest request;  // 0x8
    u32 mode;                     // 0x38
    u32 field_0x3c;
    u32 field_0x40;
    u32 field_0x44;

    UnkParamsMessage_l9b3f40()
        : vtable(reinterpret_cast<void**>(reinterpret_cast<char*>(g_unk_7101a22cb8) + 0x10)),
          request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                  base::global::timeline::AllLayers().bits),
          mode(3), field_0x3c(0), field_0x40(0), field_0x44(0) {
        vtable = reinterpret_cast<void**>(g_unk_7101a23cd8 + 0x10);
    }
    const CType* vf_0x0() { return reinterpret_cast<const CType* (*)(UnkParamsMessage_l9b3f40*)>(vtable[0])(this); }
    u32 vf_0x18() { return reinterpret_cast<u32 (*)(UnkParamsMessage_l9b3f40*)>(vtable[3])(this); }
};

struct UnkState_l9b3f40 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30(UnkParamsMessage_l9b3f40* msg);
    u64 field_0x8;
    s32 id;  // 0x10
};

// The movement's own states.
struct UnkSamusState_l9b3f40 : UnkState_l9b3f40 {};

struct UnkMachine_l9b3f40 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkState_l9b3f40* previous, UnkState_l9b3f40* next);
    virtual void vf_0x28(UnkState_l9b3f40* current, UnkState_l9b3f40* next);

    u64 field_0x8;
    UnkState_l9b3f40* current;                               // 0x10
    UnkState_l9b3f40* previous;                              // 0x18
    base::UnkCountedArray<UnkSamusState_l9b3f40*, 16> states;  // 0x20
    u32 pending;                                             // 0xa4
    bool busy;                                               // 0xa8

    void ChangeState(u32 id) {
        if (!current || current->id != static_cast<s32>(id)) {
            UnkSamusState_l9b3f40* found = base::FindState(states, id);
            UnkState_l9b3f40* next;
            u32 enter;
            if (found) {
                next = found;
                enter = true;
            } else {
                if (id != 0)
                    goto done;
                enter = false;
                // Keeps the flag apart from the pointer test.
                asm("" : "+r"(enter));
                next = nullptr;
            }
            if (current) {
                current->vf_0x18(id);
                vf_0x28(current, next);
            }
            previous = current;
            current = found;
            if (enter) {
                typedef void (*EnteredFn)(UnkState_l9b3f40*, s32);
                s32 previous_id = previous ? previous->id : 15;
                EnteredFn entered = (*reinterpret_cast<EnteredFn**>(found))[2];
                entered(next, previous_id);
                vf_0x20(previous, next);
            }
        }
    done:
        pending = 15;
    }
};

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
    f32 field_0x6e8;
    f32 field_0x6ec;
    f32 field_0x6f0;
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

// CLEANUP(steering): barrier: keeps the has-next flag apart from the found state
void fn_71009b3f40(UnkCrouchState_l9b3f40* self) {
    if (fn_710117b348(self->owner->animation, fn_7100d089f8()) || OwnerHasTrack<fn_7100cf2ae8>(self) ||
        fn_7100df5874(reinterpret_cast<UnkPlayer*>(g_unk_7101d47310)) || OwnerHasTrack<fn_7100c0fe98>(self)) {
        self->field_0x18c = true;
        return;
    }
    UnkCrouchMovement_l9b3f40* movement = self->movement;
    if (!(movement->field_0x6f0 > 0.9238795f))
        return;
    if (!(movement->speed <= 0.0f))
        return;
    if (!(movement->field_0x6ec < 0.0f))
        return;
    if (self->field_0x18c)
        return;
    f32 angle;
    if (!(movement->field_0x6f0 + 0.001f >= 0.0f) || !(movement->field_0x6f0 - 0.001f <= 0.0f))
        angle = atan2f(movement->field_0x6ec, fabsf(movement->field_0x6e8));
    else
        angle = -3.1415927f;
    if (!(angle <= g_unk_71726b1438.field_0xb8))
        return;
    UnkMode_l9b3f40* mode = self->owner->mode;
    if (!mode || !mode->state || mode->state->mode != 1) {
        self->field_0x18c = true;
        return;
    }
    UnkParamsMessage_l9b3f40 message;
    ActionInsertRequest request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                base::global::timeline::AllLayers().bits);
    if (CCharacterMovement_BuildRequestParamsFromRecordOfClass(
            reinterpret_cast<UnkTrackMovement_ovb0021*>(self->movement), fn_7100d28728(), &request, false))
        CSamusMovementState_CopyBlockUnlessIdUnset(reinterpret_cast<UnkParamHolder_b42*>(&message),
                                                   reinterpret_cast<const UnkParamBlock_b42*>(&request));
    else {
        // The id table's string id at +0x1d80, which UnkGameManagerIdTable does not name yet.
        const base::global::CStrId& id =
            *reinterpret_cast<const base::global::CStrId*>(GameManagerIdTable().pad_0x0 + 0x1d80);
        message.request.action = id.data->Key();
    }
    UnkMachine_l9b3f40* machine = self->machine;
    if (fn_710009d50c(message.vf_0x0(), fn_71009b0304())) {
        u32 id = message.vf_0x18();
        if (id <= 14) {
            if (UnkSamusState_l9b3f40* state = base::FindState(machine->states, id))
                state->vf_0x30(&message);
        }
        u32* pending = &machine->pending;
        *pending = id;
        if (!machine->busy && *pending <= 14)
            machine->ChangeState(*pending);
    }
    self->field_0x159 = false;
}
