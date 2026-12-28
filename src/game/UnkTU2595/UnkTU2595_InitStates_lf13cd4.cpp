// Unit 2595 (tools/tu_map.py): fn_7100f13cd4 sets up the object's state machine, registering each of its
// three states once by id and binding their callbacks to the object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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

struct UnkMachine_lf13cd4;

struct UnkDelegate_lf13cd4 {
    void* object;
    void (*function)();
};

struct UnkState_lf13cd4 {
    void** vtable;
    UnkMachine_lf13cd4* machine;
    u32 id;
    u8 pad_0x14[0x30 - 0x14];
    UnkDelegate_lf13cd4 field_0x30;
    UnkDelegate_lf13cd4 field_0x40;
    UnkDelegate_lf13cd4 field_0x50;
    u8 pad_0x60[0x70 - 0x60];
};
static_assert(sizeof(UnkState_lf13cd4) == 0x70, "layout");

struct UnkMachine_lf13cd4 {
    void** vtable;
    void* owner;
    UnkState_lf13cd4* current;
    UnkState_lf13cd4* previous;
    u32 count;
    u32 states[0x20];  // UnkState_lf13cd4* entries, 4-byte aligned
    UnkState_lf13cd4** States() { return reinterpret_cast<UnkState_lf13cd4**>(states); }
    u8 pad_0xa4[0xb0 - 0xa4];

    // Registers `state` unless one with its id is registered already.
    void Add(UnkState_lf13cd4* state) {
        UnkState_lf13cd4** begin = States();
        UnkState_lf13cd4** end = begin + count;
        for (UnkState_lf13cd4** p = begin; p != end; ++p)
            if ((*p)->id == state->id)
                return;
        state->machine = this;
        *end = state;
        ++count;
    }
};
static_assert(sizeof(UnkMachine_lf13cd4) == 0xb0, "layout");

struct Unk_lf13cd4 {
    u8 pad_0x0[0x58];
    UnkMachine_lf13cd4 machine;  // 0x58
    UnkState_lf13cd4 states[3];  // 0x108
};
static_assert(__builtin_offsetof(Unk_lf13cd4, states) == 0x108, "layout");

static inline void Bind(Unk_lf13cd4* self, UnkState_lf13cd4* state, void (*a)(), void (*c)(), void (*b)()) {
    self->machine.Add(state);
    state->field_0x30 = {self, a};
    state->field_0x50 = {self, c};
    state->field_0x40 = {self, b};
}

void fn_7100f13cd4(Unk_lf13cd4* self) {
    self->machine.owner = self;
    Bind(self, &self->states[0], reinterpret_cast<void (*)()>(fn_7100f148d0), fn_7100f14978, fn_7100f1497c);
    Bind(self, &self->states[1], fn_7100f14980, fn_7100f14984, fn_7100f14988);
    Bind(self, &self->states[2], fn_7100f1498c, fn_7100f14990, fn_7100f14994);
}
