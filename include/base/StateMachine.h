#pragma once

// StateMachine and CallbackState (inferred names; no reflection type, RTTI or string names either): the engine's
// small state machine as components hold it by value (CUsableComponent's at +0x100), and a state of it whose steps
// are callbacks into its owner. base/UnkUpdatedStateMachine.h writes out the update every unit instantiates.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <array>

#include "base/reflection/CTypedValue.h"
#include "types.h"

namespace base {

struct StateMachine;

// A state, found in its machine by `id`.
struct State {
    virtual ~State();
    virtual void OnEnter(s32 previous_id);      // slot 2
    virtual void OnLeave(s32 next_id);          // slot 3
    virtual void OnUpdate(f32 step);            // slot 4
    virtual void vf_0x28();                     // slot 5: no caller known
    // Slots 6 to 8: keep a copy of the object the state is entered with, drop it, and whether one can be kept.
    virtual void SetArgument(void* argument);
    virtual void ClearArgument();
    virtual bool TakesArgument();

    StateMachine* machine;  // 0x8: the machine it was added to
    u32 id;                 // 0x10
};

// A callback into the machine's owner, called with the owner and the step's argument.
struct StateCallback {
    void* context;       // the owner, untyped by design
    void (*function)();  // cast to the step's signature where it is called; null for none
};

// A state that calls its owner back for each step (CUsableComponent's virtual table for it is 0x7101a94668; its
// slots 2 to 5 call the four callbacks when they are set).
struct CallbackState : State {
    reflection::CTypedValue argument;  // 0x18
    StateCallback on_enter;            // 0x30
    StateCallback on_leave;            // 0x40
    StateCallback on_update;           // 0x50
    StateCallback field_0x60;          // 0x60: slot 5's; no unit sets it
};
static_assert(sizeof(CallbackState) == 0x70, "base::CallbackState layout");

struct StateMachine {
    static const u32 kMaxStates = 16;

    virtual ~StateMachine();
    virtual void Update(f32 step);                         // slot 2: updates `current`, switching as it asks
    virtual void vf_0x18();                                // slot 3: updates the state it is given, when there is one
    virtual void OnEntered(State* previous, State* next);  // slot 4: after `next` was entered
    virtual void OnLeft(State* current, State* next);      // slot 5: after `current` was left

    void* owner;     // 0x8: the object that holds the machine, untyped by design
    State* current;  // 0x10
    State* previous; // 0x18
    u32 count;       // 0x20
    u8 states[kMaxStates * sizeof(State*)];  // 0x24: `count` State pointers, stored without their alignment
    u32 pending;     // 0xa4: the state asked for while the machine updates; one past the last id for none
    bool updating;   // 0xa8: whether the machine is updating, when a state asked for waits in `pending`
    bool field_0xa9; // 0xa9
};
static_assert(sizeof(StateMachine) == 0xb0, "base::StateMachine layout");

}  // namespace base
