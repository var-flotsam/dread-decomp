// CChozoCommanderUltimateGrabAttack's constructor: CAttack's part, the two listeners, the state
// machine, the timing fields, the machine's twelve states and the trailing points.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbilityGhostAura.h"
#include "types.h"

extern void* g_unk_7101a362b0[];  // the class's vtable
extern void* g_unk_7101a363f8[];  // the states' vtable
extern void* g_unk_7101a364a8[];  // the machine's vtable

void fn_7100426700(void* self);  // the base attack's constructor

struct UnkUltimateGrabListener_43de14 {
    void** vtable;
    void* field_0x8;
    void* field_0x10;
    void* owner;

    UnkUltimateGrabListener_43de14()
        : vtable(g_unk_7101a22d48 + 2), field_0x8(nullptr), field_0x10(nullptr), owner(nullptr) {}
};

struct UnkUltimateGrabStateDelegate_43de14 {
    void* object;
    void (*function)();
};

struct UnkUltimateGrabMachine_43de14;

struct UnkUltimateGrabState_43de14 {
    void** vtable;
    UnkUltimateGrabMachine_43de14* machine;
    u32 id;
    u64 field_0x18;
    u64 field_0x20;
    u32 field_0x28;
    u32 field_0x2c;
    UnkUltimateGrabStateDelegate_43de14 field_0x30;
    UnkUltimateGrabStateDelegate_43de14 field_0x40;
    UnkUltimateGrabStateDelegate_43de14 field_0x50;
    u64 field_0x60;
    u64 field_0x68;
};
static_assert(sizeof(UnkUltimateGrabState_43de14) == 0x70, "layout");

struct UnkUltimateGrabMachine_43de14 {
    void** vtable;
    void* owner;
    UnkUltimateGrabState_43de14* current;
    UnkUltimateGrabState_43de14* previous;
    u32 count;
    u32 states[0x20];  // UnkUltimateGrabState_43de14* entries, 4-byte aligned
    u32 pending;       // 0xa4
    bool busy;         // 0xa8
    bool field_0xa9;
};
static_assert(sizeof(UnkUltimateGrabMachine_43de14) == 0xb0, "layout");

struct UnkUltimateGrabPoint_43de14 {
    f32 x;
    f32 y;

    UnkUltimateGrabPoint_43de14() : x(0.0f), y(0.0f) {}
};

struct UnkUltimateGrabPoints_43de14 {
    u16 field_0x0;
    UnkUltimateGrabPoint_43de14 points[12];  // 0x4
    u32 point_count;                         // 0x64
    f32 scale;                               // 0x68
    UnkUltimateGrabPoint_43de14 extra[3];    // 0x6c
    u32 extra_count;                         // 0x84

    UnkUltimateGrabPoints_43de14() : field_0x0(0), point_count(0), scale(1.0f), extra_count(0) {}
};

struct UnkUltimateGrab_43de14 {
    void** vtable;
    u8 pad_0x8[0x40];
    UnkUltimateGrabListener_43de14 listener_a;  // 0x48
    UnkUltimateGrabListener_43de14 listener_b;  // 0x68
    UnkUltimateGrabMachine_43de14 machine;      // 0x88
    u8 pad_0x138[0x8];
    f32 field_0x140;
    f32 field_0x144;
    f32 field_0x148;
    f32 field_0x14c;
    UnkUltimateGrabState_43de14 states[12];  // 0x150
    UnkUltimateGrabPoints_43de14 tail;       // 0x690
};
static_assert(__builtin_offsetof(UnkUltimateGrab_43de14, field_0x140) == 0x140, "layout");
static_assert(__builtin_offsetof(UnkUltimateGrab_43de14, tail) == 0x690, "layout");
static_assert(sizeof(UnkUltimateGrab_43de14) == 0x718, "layout");

static inline void InitState(UnkUltimateGrabState_43de14* state, u32 id) {
    state->machine = nullptr;
    state->id = id;
    state->field_0x18 = 0;
    state->field_0x20 = 0;
    state->field_0x28 = 2;
    state->field_0x2c = 1;
    state->vtable = g_unk_7101a363f8 + 2;
    state->field_0x30 = {nullptr, nullptr};
    state->field_0x40 = {nullptr, nullptr};
    state->field_0x50 = {nullptr, nullptr};
    state->field_0x60 = 0;
    state->field_0x68 = 0;
}

void fn_710043de14(UnkUltimateGrab_43de14* self) {
    fn_7100426700(self);
    self->vtable = g_unk_7101a362b0 + 2;
    new (&self->listener_a) UnkUltimateGrabListener_43de14();
    new (&self->listener_b) UnkUltimateGrabListener_43de14();

    UnkUltimateGrabMachine_43de14& machine = self->machine;
    machine.vtable = g_unk_7101a364a8 + 2;
    machine.owner = nullptr;
    machine.current = nullptr;
    machine.previous = nullptr;
    machine.count = 0;
    machine.pending = 0x7fffffff;
    machine.busy = false;
    machine.field_0xa9 = false;

    self->field_0x140 = 0.0f;
    self->field_0x144 = -1.0f;
    self->field_0x148 = -1.0f;
    self->field_0x14c = -1.0f;

    InitState(&self->states[0], 1);
    InitState(&self->states[1], 2);
    InitState(&self->states[2], 3);
    InitState(&self->states[3], 4);
    InitState(&self->states[4], 5);
    InitState(&self->states[5], 6);
    InitState(&self->states[6], 7);
    InitState(&self->states[7], 8);
    InitState(&self->states[8], 9);
    InitState(&self->states[9], 10);
    InitState(&self->states[10], 11);
    InitState(&self->states[11], 12);
    new (&self->tail) UnkUltimateGrabPoints_43de14();
}
