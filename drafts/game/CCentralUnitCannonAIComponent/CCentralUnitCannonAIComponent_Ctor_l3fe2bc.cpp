// CCentralUnitCannonAIComponent unit: the constructor. Builds the base AI component, its own fields, the
// six states (ids 1 to 6), the state machine and the tracking listener, then runs its slot 0x18.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbilityGhostAura.h"
#include "game/UnkTU2702.h"
#include "types.h"

extern void* g_unk_7101a326c0[];  // CCentralUnitCannonAIComponent's vtable
extern char g_unk_7101a32f38[];   // the state machine's vtable
extern char g_unk_7101a32e88[];   // the states' vtable

// The start of a state: its vtable and id.
struct UnkStateHead_l3fe2bc {
    void* vtable;
    u64 field_0x8;
    u32 id;
};

// A typed value's data and type (both empty here).
struct UnkStateValue_l3fe2bc {
    void* data;
    const void* type;
};

struct UnkStateMode_l3fe2bc {
    u32 kind;
    u32 by_reference;
};

// A callback: an object and its function (both empty here).
struct UnkStateCallback_l3fe2bc {
    void* object;
    void* function;

    void Clear() {
        object = nullptr;
        function = nullptr;
    }
};

struct UnkStateSlots_l3fe2bc {
    UnkStateCallback_l3fe2bc callbacks[4];

    void Clear() {
        for (UnkStateCallback_l3fe2bc& callback : callbacks)
            callback.Clear();
    }
};

struct UnkMachineState_l3fe2bc {
    u64 field_0x0;
    void* current;
    void* previous;
    u32 count;
};

struct UnkListenerLink_l3fe2bc {
    u64 field_0x0;
    u64 field_0x8;
    void* owner;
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
    // The six states, 0x70 bytes each.
    UnkStateHead_l3fe2bc head1;  // 0x146d8
    UnkStateValue_l3fe2bc value1;
    UnkStateMode_l3fe2bc mode1;
    UnkStateSlots_l3fe2bc slots1;
    UnkStateHead_l3fe2bc head2;  // 0x14748
    UnkStateValue_l3fe2bc value2;
    UnkStateMode_l3fe2bc mode2;
    UnkStateSlots_l3fe2bc slots2;
    UnkStateHead_l3fe2bc head3;  // 0x147b8
    UnkStateValue_l3fe2bc value3;
    UnkStateMode_l3fe2bc mode3;
    UnkStateSlots_l3fe2bc slots3;
    UnkStateHead_l3fe2bc head4;  // 0x14828
    UnkStateValue_l3fe2bc value4;
    UnkStateMode_l3fe2bc mode4;
    UnkStateSlots_l3fe2bc slots4;
    UnkStateHead_l3fe2bc head5;  // 0x14898
    UnkStateValue_l3fe2bc value5;
    UnkStateMode_l3fe2bc mode5;
    UnkStateSlots_l3fe2bc slots5;
    UnkStateHead_l3fe2bc head6;  // 0x14908
    UnkStateValue_l3fe2bc value6;
    UnkStateMode_l3fe2bc mode6;
    UnkStateSlots_l3fe2bc slots6;
    void* machine_vtable;             // 0x14978
    UnkMachineState_l3fe2bc machine;  // 0x14980
    u8 pad_0x149a0[0x7c];
    s32 field_0x14a1c;
    u16 field_0x14a20;
    u8 pad_0x14a22[6];
    void** listener_vtable;            // 0x14a28
    UnkListenerLink_l3fe2bc listener;  // 0x14a30

    void vf_0x18() { reinterpret_cast<void (*)(UnkCannonAI_l3fe2bc*)>(vtable[3])(this); }
};
static_assert(__builtin_offsetof(UnkCannonAI_l3fe2bc, head2) == 0x14748, "layout");
static_assert(__builtin_offsetof(UnkCannonAI_l3fe2bc, machine_vtable) == 0x14978, "layout");
static_assert(__builtin_offsetof(UnkCannonAI_l3fe2bc, field_0x14a1c) == 0x14a1c, "layout");
static_assert(__builtin_offsetof(UnkCannonAI_l3fe2bc, listener_vtable) == 0x14a28, "layout");

static inline void InitState(UnkStateHead_l3fe2bc* head, UnkStateValue_l3fe2bc* value, UnkStateMode_l3fe2bc* mode,
                             UnkStateSlots_l3fe2bc* slots, u32 id) {
    head->id = id;
    head->field_0x8 = 0;
    *value = UnkStateValue_l3fe2bc();
    mode->kind = 2;
    mode->by_reference = 1;
    head->vtable = g_unk_7101a32e88 + 0x10;
    slots->Clear();
}

// CLEANUP(steering): barrier: has the last call read the vtable again
void fn_71003fe2bc(UnkCannonAI_l3fe2bc* self) {
    fn_71010f813c(reinterpret_cast<UnkBtAI_A2_b76*>(self));
    self->vtable = &g_unk_7101a326c0[2];
    self->field_0x146b8 = -1.0f;
    self->field_0x146bc = 0;
    self->field_0x146c0 = 0;
    self->field_0x146c4 = -1.0f;
    self->field_0x146c8 = -1.0f;
    self->field_0x146cc = 0x7fffffff;
    InitState(&self->head1, &self->value1, &self->mode1, &self->slots1, 1);
    InitState(&self->head2, &self->value2, &self->mode2, &self->slots2, 2);
    InitState(&self->head3, &self->value3, &self->mode3, &self->slots3, 3);
    InitState(&self->head4, &self->value4, &self->mode4, &self->slots4, 4);
    InitState(&self->head5, &self->value5, &self->mode5, &self->slots5, 5);
    InitState(&self->head6, &self->value6, &self->mode6, &self->slots6, 6);
    self->machine_vtable = g_unk_7101a32f38 + 0x10;
    self->machine = UnkMachineState_l3fe2bc();
    self->field_0x14a1c = 0x7fffffff;
    self->field_0x14a20 = 0;
    self->listener_vtable = g_unk_7101a22d48 + 2;
    self->listener = UnkListenerLink_l3fe2bc();

    // Has the call read the vtable again.
    asm volatile("" ::: "memory");
    self->vf_0x18();
}
