// Unit 2595 (tools/tu_map.py): fn_7100f13cd4 sets up the object's state machine, registering each of its
// three states once by id and binding their callbacks to the object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/StateMachine.h"
#include "base/UnkAddState.h"
#include "types.h"

struct UnkEffectUser2595_b49a6;
void fn_7100f148d0(UnkEffectUser2595_b49a6*);
void fn_7100f14978();
void fn_7100f1497c();
void fn_7100f14980();
void fn_7100f14984();
void fn_7100f14988();
void fn_7100f1498c();
void fn_7100f14990();
void fn_7100f14994();

struct Unk_lf13cd4 {
    u8 pad_0x0[0x58];
    base::StateMachine machine;     // 0x58
    base::CallbackState states[3];  // 0x108
};
static_assert(__builtin_offsetof(Unk_lf13cd4, states) == 0x108, "layout");

static inline void Bind(Unk_lf13cd4* self, base::CallbackState* state, void (*a)(), void (*c)(), void (*b)()) {
    UnkAddState(&self->machine, state);
    state->on_enter = {self, a};
    state->on_update = {self, c};
    state->on_leave = {self, b};
}

void fn_7100f13cd4(Unk_lf13cd4* self) {
    self->machine.owner = self;
    Bind(self, &self->states[0], reinterpret_cast<void (*)()>(fn_7100f148d0), fn_7100f14978, fn_7100f1497c);
    Bind(self, &self->states[1], fn_7100f14980, fn_7100f14984, fn_7100f14988);
    Bind(self, &self->states[2], fn_7100f1498c, fn_7100f14990, fn_7100f14994);
}
