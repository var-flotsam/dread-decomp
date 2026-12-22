// CAbilityGhostAura unit: given a movement state's parameters, hands them to the state they name and
// asks the movement state machine (+0x2cf8) to switch to it. Names and layouts are placeholders.
#include "base/UnkCountedArray.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityGhostAura.h"
#include "types.h"

// A movement state's parameters (a CSamusMovementState::CParams).
struct UnkMovementParams_l31433c {
    virtual const base::reflection::CClass* vf_0x0() const;
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual u32 vf_0x18() const;  // the id of the state they are for
};

struct UnkState_l31433c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(u32 previous);  // entered
    virtual void vf_0x18(u32 next);      // left
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30(UnkMovementParams_l31433c* params);  // takes its parameters
    u64 field_0x8;
    s32 kind;
};

struct UnkMovementState_l31433c : UnkState_l31433c {};

struct UnkMachine_l31433c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkState_l31433c* previous, UnkState_l31433c* next);
    virtual void vf_0x28(UnkState_l31433c* current, UnkState_l31433c* next);

    u64 field_0x8;
    UnkState_l31433c* current;
    UnkState_l31433c* previous;
    base::UnkCountedArray<UnkMovementState_l31433c*, 16> states;
    u32 pending;
    bool busy;
};

struct UnkAccessTarget_la70e48 {
    u8 pad_0x0[0x2cf8];
    UnkMachine_l31433c movement;
};
static_assert(__builtin_offsetof(UnkAccessTarget_la70e48, movement.pending) == 0x2d9c, "layout");

// The state to switch to for `id`, both as the machine stores it and as it calls it. State 0 is "none":
// there is a switch to make even though no state has that id.
static inline bool FindNext_l31433c(UnkMachine_l31433c* self, u32 id, UnkMovementState_l31433c*& found,
                                    UnkState_l31433c*& next) {
    found = base::FindState(self->states, id);
    if (found) {
        next = found;
        return true;
    }
    next = nullptr;
    return id == 0;
}

static inline void ChangeState_l31433c(UnkMachine_l31433c* self, u32 id, UnkMovementState_l31433c* found,
                                       UnkState_l31433c* next) {
    if (self->current) {
        self->current->vf_0x18(id);
        self->vf_0x28(self->current, next);
    }
    self->previous = self->current;
    self->current = found;
    if (next) {
        found->vf_0x10(self->previous ? self->previous->kind : 15);
        self->vf_0x20(self->previous, next);
    }
}

static inline void RequestState_l31433c(UnkMachine_l31433c* self, u32 id) {
    self->pending = id;
    if (self->busy)
        return;
    if (id >= 15)
        return;
    if (!self->current || self->current->kind != id) {
        UnkMovementState_l31433c* found;
        UnkState_l31433c* next;
        if (FindNext_l31433c(self, id, found, next))
            ChangeState_l31433c(self, id, found, next);
    }
    self->pending = 15;
}

void fn_710031433c(UnkAccessTarget_la70e48* target, void* params) {
    auto* request = static_cast<UnkMovementParams_l31433c*>(params);
    if (!fn_710009d50c(request->vf_0x0(), fn_71009b0304()))
        return;
    u32 id = request->vf_0x18();
    if (id < 15) {
        if (UnkMovementState_l31433c* state = base::FindState(target->movement.states, id))
            state->vf_0x30(request);
    }
    RequestState_l31433c(&target->movement, id);
}
