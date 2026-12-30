// Unit 1454 (tools/tu_map.py): fn_7100982e34 sets up the object's two state machines, registering each state
// once by id and binding its three callbacks to the object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/StateMachine.h"
#include "base/UnkAddState.h"
#include "types.h"

void fn_7100987fd0();
void fn_7100987fd4();
void fn_7100987fd8();
void fn_7100987fdc();
void fn_7100987fe0();
void fn_7100987fe4();
void fn_710098829c();
void fn_71009882a0();
void fn_71009882a4();
void fn_71009882a8();
void fn_71009882ac();
void fn_71009882b0();

struct Unk_l982e34 {
    u8 pad_0x0[0x30];
    base::StateMachine machine;           // 0x30
    base::StateMachine other_machine;     // 0xe0
    base::CallbackState states[3];        // 0x190
    base::CallbackState other_states[2];  // 0x2e0
};
static_assert(__builtin_offsetof(Unk_l982e34, states) == 0x190, "layout");
static_assert(__builtin_offsetof(Unk_l982e34, other_states) == 0x2e0, "layout");

static inline void Bind(Unk_l982e34* self, base::StateMachine* machine, base::CallbackState* state, void (*a)(),
                        void (*b)(), void (*c)()) {
    UnkAddState(machine, state);
    state->on_enter = {self, a};
    state->on_leave = {self, b};
    state->on_update = {self, c};
}

void fn_7100982e34(Unk_l982e34* self) {
    self->machine.owner = self;
    UnkAddState(&self->machine, &self->states[0]);
    Bind(self, &self->machine, &self->states[1], fn_7100987fd0, fn_7100987fd4, fn_7100987fd8);
    Bind(self, &self->machine, &self->states[2], fn_7100987fdc, fn_7100987fe0, fn_7100987fe4);

    self->other_machine.owner = self;
    Bind(self, &self->other_machine, &self->other_states[0], fn_710098829c, fn_71009882a0, fn_71009882a4);
    Bind(self, &self->other_machine, &self->other_states[1], fn_71009882a8, fn_71009882ac, fn_71009882b0);
}
