// CCentralUnitCannonAIComponent's constructor: the base AI component, its own fields, the six states, the state
// machine and the listener; then its slot 0x18 is called.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkCallbackStateFields.h"
#include "game/CAbilityGhostAura.h"
#include "game/UnkTU2702.h"
#include "types.h"

extern void* g_unk_7101a326c0[];  // CCentralUnitCannonAIComponent's vtable
extern char g_unk_7101a32f38[];   // the state machine's vtable
extern char g_unk_7101a32e88[];   // the states' vtable

struct UnkCannonListener_l3fe2bc {
    void** vtable;
    void* field_0x8;
    void* field_0x10;
    void* owner;

    UnkCannonListener_l3fe2bc()
        : vtable(g_unk_7101a22d48 + 2), field_0x8(nullptr), field_0x10(nullptr), owner(nullptr) {}
};

struct UnkCannonMachine_l3fe2bc {
    void** vtable;
    void* owner;
    UnkCallbackStateFields* current;
    UnkCallbackStateFields* previous;
    u32 count;
    u32 states[0x20];  // UnkCallbackStateFields* entries, 4-byte aligned
    u32 pending;       // 0xa4
    bool busy;         // 0xa8
    bool field_0xa9;
};
static_assert(sizeof(UnkCannonMachine_l3fe2bc) == 0xb0, "layout");

struct UnkCannonAI_l3fe2bc {
    void** vtable;
    u8 pad_0x8[0x146b0];
    f32 field_0x146b8;
    u32 field_0x146bc;
    u32 field_0x146c0;
    f32 field_0x146c4;
    f32 field_0x146c8;
    s32 field_0x146cc;
    u8 pad_0x146d0[8];
    UnkCallbackStateFields states[6];       // 0x146d8
    UnkCannonMachine_l3fe2bc machine;       // 0x14978
    UnkCannonListener_l3fe2bc listener;     // 0x14a28

    void vf_0x18() { reinterpret_cast<void (*)(UnkCannonAI_l3fe2bc*)>(vtable[3])(this); }
};
static_assert(__builtin_offsetof(UnkCannonAI_l3fe2bc, states) == 0x146d8, "layout");
static_assert(__builtin_offsetof(UnkCannonAI_l3fe2bc, machine) == 0x14978, "layout");
static_assert(__builtin_offsetof(UnkCannonAI_l3fe2bc, listener) == 0x14a28, "layout");

static inline void InitState(UnkCallbackStateFields* state, u32 id) {
    state->owner = nullptr;
    state->id = id;
    state->field_0x18 = 0;
    state->field_0x20 = 0;
    state->field_0x28 = 2;
    state->field_0x2c = 1;
    state->vtable = reinterpret_cast<void**>(g_unk_7101a32e88 + 0x10);
    state->field_0x30.context = nullptr;
    state->field_0x30.function = nullptr;
    state->field_0x40.context = nullptr;
    state->field_0x40.function = nullptr;
    state->field_0x50.context = nullptr;
    state->field_0x50.function = nullptr;
    state->field_0x60 = 0;
    state->field_0x68 = 0;
}

void fn_71003fe2bc(void* object) {
    UnkCannonAI_l3fe2bc* self = static_cast<UnkCannonAI_l3fe2bc*>(object);
    fn_71010f813c(reinterpret_cast<UnkBtAI_A2_b76*>(self));
    self->vtable = g_unk_7101a326c0 + 2;
    self->field_0x146b8 = -1.0f;
    self->field_0x146bc = 0;
    self->field_0x146c0 = 0;
    self->field_0x146c4 = -1.0f;
    self->field_0x146c8 = -1.0f;
    self->field_0x146cc = 0x7fffffff;
    InitState(&self->states[0], 1);
    InitState(&self->states[1], 2);
    InitState(&self->states[2], 3);
    InitState(&self->states[3], 4);
    InitState(&self->states[4], 5);
    InitState(&self->states[5], 6);
    UnkCannonMachine_l3fe2bc& machine = self->machine;
    machine.vtable = reinterpret_cast<void**>(g_unk_7101a32f38 + 0x10);
    machine.owner = nullptr;
    machine.current = nullptr;
    machine.previous = nullptr;
    machine.count = 0;
    machine.pending = 0x7fffffff;
    machine.busy = false;
    machine.field_0xa9 = false;
    new (&self->listener) UnkCannonListener_l3fe2bc();
    self->vf_0x18();
}
