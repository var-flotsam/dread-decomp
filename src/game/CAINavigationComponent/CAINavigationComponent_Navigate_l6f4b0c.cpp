// CAINavigationComponent's unit (tools/tu_map.py unit 1113): takes a navigation request. A request without a
// state of its own (kind 0 or 9) goes to the current navigation state; any other is announced to the AI, handed
// to the state of its kind and makes that state the current one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkUpdatedStateMachine.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/UnkAnimationComponent.h"
#include "game_s2/UnkParams.h"
#include "reflected/CCharClassIgnoreGotoSideNavigationStateTrack.h"
#include "types.h"

// A request as every kind of parameter block starts.
struct UnkNavRequest_l6f4b0c {
    u8 pad_0x0[0x34];
    u32 kind;  // 0x34
};

struct UnkNavState_l6f4b0c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48(UnkNavRequest_l6f4b0c* request, bool flag);  // takes a request
    u64 field_0x8;
    u32 id;
};

static const u32 kLastNavState = 8;
static const u32 kNoNavState = 9;

typedef base::UnkUpdatedStateMachine<UnkNavState_l6f4b0c, kLastNavState, kNoNavState> UnkNavMachine_l6f4b0c;
static_assert(__builtin_offsetof(UnkNavMachine_l6f4b0c, pending) == 0xa4, "layout");

// The component's navigation states (+0xb0): the machine that holds them.
struct UnkNavStates_l6f4b0c {
    UnkNavMachine_l6f4b0c* machine;

    UnkNavState_l6f4b0c* Current() { return machine ? machine->current : nullptr; }
    UnkNavState_l6f4b0c* Find(u32 id) {
        return id <= kLastNavState && machine ? base::FindState(machine->states, id) : nullptr;
    }
};

struct UnkNavAI_l6f4b0c {
    void** vtable;

    void vf_0x428(u32 from, u32 to) {
        reinterpret_cast<void (*)(UnkNavAI_l6f4b0c*, u32, u32)>(vtable[0x428 / 8])(this, from, to);
    }
};

struct UnkNavOwner_l6f4b0c {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x240 - 0x228];
    UnkNavAI_l6f4b0c* ai;  // 0x240
};

struct UnkNavigation_l6f4b0c {
    u8 pad_0x0[0x30];
    UnkNavOwner_l6f4b0c* owner;  // 0x30
    u8 pad_0x38[0x4c - 0x38];
    bool requested;  // 0x4c
    u8 pad_0x4d[0xb0 - 0x4d];
    UnkNavStates_l6f4b0c* states;  // 0xb0

    u32 CurrentId() { return states && states->machine ? states->machine->current->id : kNoNavState; }
};

// Asks the machine for state `id`; a valid one is switched to now unless the machine is busy.
static inline void RequestState(UnkNavMachine_l6f4b0c* machine, u32 id) {
    machine->pending = id;
    if (id > kLastNavState || machine->busy)
        return;
    machine->SwitchState(id);
    machine->pending = kNoNavState;
}

void fn_71006f4b0c(void* target, void* params, u32 flag) {
    UnkNavigation_l6f4b0c* self = static_cast<UnkNavigation_l6f4b0c*>(target);
    UnkNavRequest_l6f4b0c* request = static_cast<UnkNavRequest_l6f4b0c*>(params);
    if (request->kind == 6) {
        UnkAnimationComponent* animation = self->owner->animation;
        if (animation && fn_710117b348(animation, CCharClassIgnoreGotoSideNavigationStateTrack::refl_GetClass()))
            return;
    }
    self->requested = true;
    u32 kind = request->kind;
    if (kind != 0 && kind != kNoNavState) {
        if (UnkNavAI_l6f4b0c* ai = self->owner->ai)
            ai->vf_0x428(self->CurrentId(), kind);
        if (!self->states)
            return;
        if (UnkNavState_l6f4b0c* state = self->states->Find(kind))
            state->vf_0x48(request, flag & 1);
        if (self->states && self->states->machine)
            RequestState(self->states->machine, kind);
    } else if (self->states) {
        if (UnkNavState_l6f4b0c* state = self->states->Current())
            state->vf_0x48(request, flag & 1);
    }
}
