// CSamusStandMovementState::CParams unit: while standing, decides whether to keep the crouch request off
// (field_0x18c set) or, when the crouch conditions hold, asks the owner's tracks for a to-crouch request and
// hands it to the state machine. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkAnimationComponent.h"
#include "game/CAbilityGhostAura.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU437.h"
#include "types.h"

#include <math.h>

extern void* g_unk_7101a23cd8[];

using base::reflection::CClass;
using base::reflection::CType;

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
                                 base::reflection::refl_GetEnumNot8<0x7101d57cb8, 0x7101d57cc8>()) {}
};

struct UnkTrackMovement_ovb0021;
struct UnkParamHolder_b42;
struct UnkParamBlock_b42;
bool CCharacterMovement_BuildRequestParamsFromRecordOfClass(UnkTrackMovement_ovb0021* self, const base::reflection::CClass* cls, UnkTrackParams_ovb0021* params,
                   bool forced);
void CSamusMovementState_CopyBlockUnlessIdUnset(UnkParamHolder_b42* self, const UnkParamBlock_b42* block);

// A params message for the state machine: the request plus a mode word.
struct UnkParamsMessage_l9b3f40 {
    void** vtable;
    UnkTrackParams_ovb0021 request;  // 0x8
    u32 mode;                        // 0x38
    u32 field_0x3c;
    u32 field_0x40;
    u32 field_0x44;

    UnkParamsMessage_l9b3f40()
        : vtable(g_unk_7101a22cb8 + 2), request(), mode(3), field_0x3c(0), field_0x40(0), field_0x44(0) {
        vtable = g_unk_7101a23cd8 + 2;
    }
    const CType* vf_0x0() { return reinterpret_cast<const CType* (*)(UnkParamsMessage_l9b3f40*)>(vtable[0])(this); }
    u32 vf_0x18() { return reinterpret_cast<u32 (*)(UnkParamsMessage_l9b3f40*)>(vtable[3])(this); }
};

struct UnkMachineState_l9b3f40 {
    virtual void vf0();
    virtual void vf8();
    virtual void vf10(u32 prevId);
    virtual void vf18(u32 nextId);
    virtual void vf20();
    virtual void vf28();
    virtual void vf30(UnkParamsMessage_l9b3f40* msg);
    void* field_0x8;
    u32 field_0x10;
};

struct UnkMachineStateList_l9b3f40 {
    u32 count;
    u8 storage[16 * sizeof(void*)];
    UnkMachineState_l9b3f40** begin() { return reinterpret_cast<UnkMachineState_l9b3f40**>(storage); }
    UnkMachineState_l9b3f40** end() { return begin() + count; }
};

struct UnkMachine_l9b3f40 {
    virtual void vf0();
    virtual void vf8();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20(UnkMachineState_l9b3f40* prev, UnkMachineState_l9b3f40* next);
    virtual void vf28(UnkMachineState_l9b3f40* prev, UnkMachineState_l9b3f40* next);
    void* field_0x8;
    UnkMachineState_l9b3f40* field_0x10;
    UnkMachineState_l9b3f40* field_0x18;
    UnkMachineStateList_l9b3f40 field_0x20;
    u32 field_0xa4;
    bool field_0xa8;

    UnkMachineState_l9b3f40* Find(u32 id) {
        UnkMachineState_l9b3f40** it = field_0x20.begin();
        for (; it != field_0x20.end(); ++it) {
            if ((*it)->field_0x10 == id)
                break;
        }
        return it != field_0x20.end() ? *it : nullptr;
    }

    void ApplyPending() {
        if (field_0xa4 < 15) {
            ChangeState(field_0xa4);
            field_0xa4 = 15;
        }
    }

    void ChangeState(u32 id) {
        if (field_0x10 && field_0x10->field_0x10 == id)
            return;
        UnkMachineState_l9b3f40* next = Find(id);
        if (!next && id != 0)
            return;
        if (field_0x10)
            field_0x10->vf18(id);
        vf28(field_0x10, next);
        UnkMachineState_l9b3f40* prev = field_0x10;
        field_0x10 = next;
        field_0x18 = prev;
        if (!next)
            return;
        next->vf10(prev ? prev->field_0x10 : 15);
        vf20(field_0x18, next);
    }
};

struct UnkAiState_l9b3f40 {
    u8 pad_0x0[0x10];
    s32 id;
};

struct UnkAiOwner_l9b3f40 {
    u8 pad_0x0[0x50];
    UnkAiState_l9b3f40* field_0x50;
};

struct UnkCrouchOwner_l9b3f40 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x2b0 - 0x228];
    UnkAiOwner_l9b3f40* field_0x2b0;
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
    UnkCrouchOwner_l9b3f40* owner;  // 0x30
    UnkCrouchMovement_l9b3f40* movement;  // 0x38
    u8 pad_0x40[0x159 - 0x40];
    bool field_0x159;
    u8 pad_0x15a[0x18c - 0x15a];
    bool field_0x18c;
};

// The id table's slot at 0x1d80 (not a member of UnkGameManagerIdTable yet).
struct UnkIdTableView_l9b3f40 {
    u8 pad_0x0[0x1d80];
    base::global::CStrId field_0x1d80;
};

struct UnkAimAngle_l9b3f40 {
    u8 pad_0x0[0xb8];
    f32 field_0xb8;
};

template <const CClass* (*GetClass)()>
static inline bool OwnerHasTrack(UnkCrouchState_l9b3f40* self) {
    if (UnkCrouchOwner_l9b3f40* owner = self->owner) {
        if (UnkAnimationComponent* animation = owner->animation)
            return fn_710117b348(animation, GetClass());
    }
    return false;
}

void fn_71009b3f40(UnkCrouchState_l9b3f40* self) {
    if (fn_710117b348(self->owner->animation, fn_7100d089f8()) ||
        OwnerHasTrack<fn_7100cf2ae8>(self) || fn_7100df5874(reinterpret_cast<UnkPlayer*>(g_unk_7101d47310)) ||
        OwnerHasTrack<fn_7100c0fe98>(self)) {
        self->field_0x18c = true;
        return;
    }
    UnkCrouchMovement_l9b3f40* movement = self->movement;
    if (movement->field_0x6f0 <= 0.9238795f)
        return;
    if (!(movement->speed <= 0.0f))
        return;
    if (!(movement->field_0x6ec < 0.0f))
        return;
    if (self->field_0x18c)
        return;
    f32 angle;
    if (movement->field_0x6f0 + 0.001f < 0.0f || movement->field_0x6f0 - 0.001f > 0.0f)
        angle = atan2f(movement->field_0x6ec, fabsf(movement->field_0x6e8));
    else
        angle = -3.1415927f;
    if (angle > reinterpret_cast<UnkAimAngle_l9b3f40&>(g_unk_71726b1438).field_0xb8)
        return;
    UnkAiOwner_l9b3f40* ai = self->owner->field_0x2b0;
    if (!ai || !ai->field_0x50 || ai->field_0x50->id != 1) {
        self->field_0x18c = true;
        return;
    }
    UnkParamsMessage_l9b3f40 message;
    UnkTrackParams_ovb0021 request;
    if (CCharacterMovement_BuildRequestParamsFromRecordOfClass(
            reinterpret_cast<UnkTrackMovement_ovb0021*>(self->movement), fn_7100d28728(), &request, false))
        CSamusMovementState_CopyBlockUnlessIdUnset(reinterpret_cast<UnkParamHolder_b42*>(&message),
                                                   reinterpret_cast<const UnkParamBlock_b42*>(&request));
    else
        message.request.id = reinterpret_cast<UnkIdTableView_l9b3f40&>(GameManagerIdTable()).field_0x1d80.data->Key();
    UnkMachine_l9b3f40* machine = self->machine;
    if (fn_710009d50c(message.vf_0x0(), fn_71009b0304())) {
        u32 id = message.vf_0x18();
        if (id <= 14) {
            if (UnkMachineState_l9b3f40* s = machine->Find(id))
                s->vf30(&message);
        }
        machine->field_0xa4 = id;
        if (!machine->field_0xa8)
            machine->ApplyPending();
    }
    self->field_0x159 = false;
}
