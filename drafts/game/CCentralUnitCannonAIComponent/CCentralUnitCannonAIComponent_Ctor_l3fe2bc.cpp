// CCentralUnitCannonAIComponent unit: the constructor. Builds the base AI component, its own fields, the
// six states (ids 1 to 6), the state machine and the tracking listener, then runs its slot 0x18.
// Inferred names, layouts and comments are unchecked unless marked.
#include <new>

#include "game/CAbilityGhostAura.h"
#include "game/UnkTU2702.h"
#include "types.h"

extern void* g_unk_7101a326c0[];  // CCentralUnitCannonAIComponent's vtable
extern char g_unk_7101a32f38[];   // the state machine's vtable
extern char g_unk_7101a32e88[];   // the states' vtable

// A typed value's data and type (both empty here).
struct UnkStateValue_l3fe2bc {
    void* data;
    const void* type;
};

struct UnkStateSlots_l3fe2bc {
    u64 slots[8];
};

struct UnkCannonState_l3fe2bc {
    void* vtable;
    u64 field_0x8;
    u32 id;
    u8 pad_0x14[4];
    UnkStateValue_l3fe2bc value;  // 0x18
    u32 kind;
    u32 by_reference;
    UnkStateSlots_l3fe2bc slots;  // 0x30

    explicit UnkCannonState_l3fe2bc(u32 stateId)
        : vtable(g_unk_7101a32e88 + 0x10), field_0x8(0), id(stateId), value(), kind(2), by_reference(1), slots() {}
};
static_assert(sizeof(UnkCannonState_l3fe2bc) == 0x70, "layout");

struct UnkMachineState_l3fe2bc {
    u64 field_0x0;
    void* current;
    void* previous;
};

struct UnkCannonMachine_l3fe2bc {
    void* vtable;
    UnkMachineState_l3fe2bc state;  // 0x8
    u32 count;

    UnkCannonMachine_l3fe2bc() : vtable(g_unk_7101a32f38 + 0x10), state(), count(0) {}
};

struct UnkListenerLink_l3fe2bc {
    u64 field_0x0;
    u64 field_0x8;
    void* owner;
};

struct UnkCannonListener_l3fe2bc {
    void** vtable;
    UnkListenerLink_l3fe2bc link;  // 0x8

    UnkCannonListener_l3fe2bc() : vtable(g_unk_7101a22d48 + 2), link() {}
};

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
    UnkCannonState_l3fe2bc states[6];  // 0x146d8
    UnkCannonMachine_l3fe2bc machine;  // 0x14978
    u8 pad_0x149a0[0x7c];
    s32 field_0x14a1c;
    u16 field_0x14a20;
    u8 pad_0x14a22[6];
    UnkCannonListener_l3fe2bc listener;  // 0x14a28

    void vf_0x18() { reinterpret_cast<void (*)(UnkCannonAI_l3fe2bc*)>(vtable[3])(this); }
};
static_assert(__builtin_offsetof(UnkCannonAI_l3fe2bc, machine) == 0x14978, "layout");
static_assert(__builtin_offsetof(UnkCannonAI_l3fe2bc, field_0x14a1c) == 0x14a1c, "layout");
static_assert(__builtin_offsetof(UnkCannonAI_l3fe2bc, listener) == 0x14a28, "layout");

void fn_71003fe2bc(UnkCannonAI_l3fe2bc* self) {
    fn_71010f813c(reinterpret_cast<UnkBtAI_A2_b76*>(self));
    self->vtable = &g_unk_7101a326c0[2];
    self->field_0x146b8 = -1.0f;
    self->field_0x146bc = 0;
    self->field_0x146c0 = 0;
    self->field_0x146c4 = -1.0f;
    self->field_0x146c8 = -1.0f;
    self->field_0x146cc = 0x7fffffff;
    for (u32 i = 0; i < 6; ++i)
        new (&self->states[i]) UnkCannonState_l3fe2bc(i + 1);
    new (&self->machine) UnkCannonMachine_l3fe2bc();
    self->field_0x14a1c = 0x7fffffff;
    self->field_0x14a20 = 0;
    new (&self->listener) UnkCannonListener_l3fe2bc();

    self->vf_0x18();
}
