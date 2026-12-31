// CEnemyMovement's unit: the movement's update. After the base update it updates the state machine (+0x838) and
// applies at most ten requested state changes, keeps the moving and stopped times, and tells the listeners
// (+0x7b8) what the movement's mode (+0x6f8) asks for.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedDeferredSet.h"
#include "base/UnkUpdatedStateMachine.h"
#include "base/reflection/CClass.h"
#include "game/CMovementComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkMovementComponent.h"
#include "reflected/CCharClassIgnoreStoppedTrack.h"
#include "types.h"

struct UnkMovementStateMachine_i;
void fn_71010c9c34(UnkMovementStateMachine_i* self, f32 dt);
void fn_71010ce798(base::UnkCountedDeferredSet<void>* self, void* item);
struct UnkLockedListLock;
void fn_71010ce92c(UnkLockedListLock* self);
struct UnkCheckAI_l105a94;
bool fn_7101105a94(UnkCheckAI_l105a94* self);

struct UnkMoveState_l0c9f28 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48(f32 dt);
    virtual void vf_0x50(f32 dt);  // before the update
    virtual void vf_0x58(f32 dt);  // updated
    u64 field_0x8;
    u32 id;  // 0x10

    void Update(f32 dt) { vf_0x48(dt); }
};

// The search of this machine's states: base::FindState's, with the list read as entries that hold a state.
struct UnkMoveStateEntry_l0c9f28 {
    UnkMoveState_l0c9f28* state;
};

static inline bool FindEntry(base::UnkCountedArray<UnkMoveState_l0c9f28*, 16>& states, u32 id,
                             UnkMoveStateEntry_l0c9f28*& entry) {
    UnkMoveStateEntry_l0c9f28* it = reinterpret_cast<UnkMoveStateEntry_l0c9f28*>(states.storage);
    for (UnkMoveStateEntry_l0c9f28* end = it + states.count; it != end; ++it) {
        if (it->state->id == id) {
            entry = it;
            return true;
        }
    }
    return false;
}

static inline UnkMoveState_l0c9f28* FindState(base::UnkCountedArray<UnkMoveState_l0c9f28*, 16>& states, u32 id) {
    UnkMoveStateEntry_l0c9f28* entry;
    return FindEntry(states, id, entry) ? entry->state : nullptr;
}

static const u32 kLastState = 4;
static const u32 kNoState = 5;

struct UnkMoveStates_l0c9f28 : base::UnkUpdatedStateMachine<UnkMoveState_l0c9f28, kLastState, kNoState> {
    u32 CurrentId() const { return current ? current->id : kNoState; }

    // Changes to state `id` when it is a state, and takes the request back.
    void Apply(u32 id) {
        if (id <= kLastState) {
            SwitchState(id);
            pending = kNoState;
        }
    }

    void PreMove(f32 dt) {
        busy = true;
        if (current)
            current->vf_0x50(dt);
    }
    void Move(f32 dt) {
        busy = true;
        if (current)
            current->vf_0x58(dt);
        busy = false;
    }
};

struct UnkMoveStopper_l0c9f28 {
    void** vtable;
    void vf_0x98(f32 dt) { reinterpret_cast<void (*)(UnkMoveStopper_l0c9f28*, f32)>(vtable[0x98 / 8])(this, dt); }
};

struct UnkMoveOwner_l0c9f28 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x18];
    UnkCheckAI_l105a94* ai;  // 0x240
    u8 pad_0x248[0x50];
    UnkMoveStopper_l0c9f28* stopper;  // 0x298
};

// A listener: told of an event, it says whether it stays.
struct UnkMoveListener_l0c9f28 {
    void* field_0x0;
    void* context;                               // 0x8
    bool (*callback)(void* context, u32 event);  // 0x10

    bool Call(u32 event) const { return callback && callback(context, event); }
};

// A bound callback: called with its context first.
struct UnkStateChanged_l0c9f28 {
    void* context;
    void (*fn)(void* context, u32 from, u32 to);

    void operator()(u32 from, u32 to) const { fn(context, from, to); }
};

struct UnkEnemyMovement_l0c9f28 {
    u8 pad_0x0[0x30];
    UnkMoveOwner_l0c9f28* owner;  // 0x30
    u8 pad_0x38[0x396 - 0x38];
    bool field_0x396;
    u8 pad_0x397[0x6f8 - 0x397];
    s32 mode;  // 0x6f8
    u8 pad_0x6fc[0x7b8 - 0x6fc];
    base::UnkCountedDeferredSet<void> listeners;  // 0x7b8
    UnkMoveStates_l0c9f28 machine;                // 0x838
    u8 pad_0x8e8[0x971 - 0x8e8];
    bool facing;  // 0x971
    u8 pad_0x972[0x19e0 - 0x972];
    UnkStateChanged_l0c9f28 state_changed;  // 0x19e0
    f32 moving_time;                        // 0x19f0
    f32 stopped_time;                       // 0x19f4
    u8 pad_0x19f8[0x1be1 - 0x19f8];
    bool field_0x1be1;
    u8 pad_0x1be2[0x1c08 - 0x1be2];
    bool last_facing;  // 0x1c08

    bool AIBusy() const { return owner && owner->ai && fn_7101105a94(owner->ai); }
};
static_assert(__builtin_offsetof(UnkEnemyMovement_l0c9f28, machine) == 0x838, "layout");
static_assert(__builtin_offsetof(UnkEnemyMovement_l0c9f28, facing) == 0x971, "layout");
static_assert(__builtin_offsetof(UnkEnemyMovement_l0c9f28, last_facing) == 0x1c08, "layout");

// Tells every listener of an event and drops those that don't stay.
static inline void Notify(UnkEnemyMovement_l0c9f28* self, u32 event) {
    base::UnkCountedDeferredSet<void>* set = &self->listeners;
    base::UnkCountedDeferredWalk<void> walk(set);
    for (void* item : set->items) {
        const UnkMoveListener_l0c9f28* listener = static_cast<const UnkMoveListener_l0c9f28*>(item);
        if (!listener || !listener->Call(event))
            fn_71010ce798(set, item);
    }
    fn_71010ce92c(reinterpret_cast<UnkLockedListLock*>(&walk));
}

void fn_71010c9f28(UnkEnemyMovement_l0c9f28* self, f32 dt) {
    fn_71010d1a90(reinterpret_cast<UnkMovementComponent*>(self), dt);
    self->field_0x396 = false;
    if (!self->owner || !self->owner->animation)
        return;

    UnkMoveStates_l0c9f28* machine = &self->machine;
    machine->Move(dt);
    u32 state = machine->CurrentId();
    for (u32 changes = 0; machine->pending != kNoState && changes < 10; ++changes) {
        const u32 from = machine->CurrentId();
        machine->Apply(machine->pending);
        if (self->state_changed.fn && machine->CurrentId() != from)
            self->state_changed(from, machine->CurrentId());

        if (state == 4 && machine->CurrentId() == 1) {
            if (self->owner->stopper)
                self->owner->stopper->vf_0x98(0.0f);
            const bool busy = self->AIBusy();
            if (!(busy | (machine->CurrentId() != 1))) {
                fn_71010c9c34(reinterpret_cast<UnkMovementStateMachine_i*>(machine), 0.0f);
                machine->PreMove(0.0f);
                machine->Move(0.0f);
            }
        }
        state = machine->CurrentId();
    }

    if (fn_71010d0e38(reinterpret_cast<UnkMovement_71010d0e38*>(self))) {
        self->moving_time += dt;
        self->stopped_time = 0.0f;
    } else {
        self->stopped_time += dt;
        self->moving_time = 0.0f;
    }
    self->last_facing =
        self->machine.current && self->machine.current->id == 1 ? self->facing : self->last_facing;

    switch (self->mode) {
    case 1:
        Notify(self, 1);
        break;
    case 2:
        Notify(self, 2);
        break;
    case 3:
        Notify(self, 3);
        break;
    case 4:
        Notify(self, 3);
        break;
    case 5:
        Notify(self, 3);
        break;
    case 6:
        if (!fn_710117b348(self->owner->animation, CCharClassIgnoreStoppedTrack::refl_GetClass()))
            Notify(self, 6);
        break;
    }
    self->field_0x1be1 = false;
}
