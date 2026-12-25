// Unit 2635: asks a state machine (+0x30) for state `id` once `delay` has run out; with no delay the machine
// switches at once.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkUpdatedStateMachine.h"
#include "types.h"

struct UnkSmDelayed_b61;

using UnkDelayedMachine_lfd0d40 = base::UnkUpdatedStateMachine<base::UnkUpdatedState, 7, 0x7fffffff>;

// The machine and the request that waits, as this function sees them.
struct UnkDelayedView_lfd0d40 {
    u8 pad_0x0[0x30];
    UnkDelayedMachine_lfd0d40 machine;
    u8 pad_0xe0[0xb68 - 0xe0];
    u32 delayed_id;
    f32 delay;
    f32 elapsed;
};
static_assert(__builtin_offsetof(UnkDelayedView_lfd0d40, delayed_id) == 0xb68, "UnkDelayedView_lfd0d40 layout");

// Asks for state `id` and switches now unless the machine is busy.
static inline void RequestState(UnkDelayedMachine_lfd0d40& machine, u32 id) {
    machine.pending = id;
    if (machine.busy || id > 7)
        return;
    machine.SwitchState(id);
    machine.pending = 0x7fffffff;
}

void fn_7100fd0d40(UnkSmDelayed_b61& owner, u32 id, f32 delay) {
    auto& self = reinterpret_cast<UnkDelayedView_lfd0d40&>(owner);
    self.elapsed = 0.0f;
    self.delay = delay;
    self.delayed_id = id;
    if (delay <= 0.0f)
        RequestState(self.machine, id);
}
