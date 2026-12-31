// A constructor in CChozoCommanderKiGrabAttack's unit (652) for a sibling attack class: the base
// attack's constructor, the two listeners, the state machine, the timing fields, the seven states
// (numbered 1 to 7) and two zeroed arrays of 2D vectors.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkStateMachineFields.h"
#include "game/CAbilityGhostAura.h"
#include "game/CChozoCommanderKiGrabAttack.h"
#include "types.h"

extern void* g_unk_7101a35c40[];  // the states' vtable

void fn_7100426700(void* self);  // the base attack's constructor

struct UnkKiGrabListener_l430124 {
    void** vtable;
    void* field_0x8;
    void* field_0x10;
    void* owner;

    UnkKiGrabListener_l430124()
        : vtable(g_unk_7101a22d48 + 2), field_0x8(nullptr), field_0x10(nullptr), owner(nullptr) {}
};

struct UnkKiGrabPoint_l430124 {
    f32 x;
    f32 y;

    UnkKiGrabPoint_l430124() : x(0.0f), y(0.0f) {}
};

struct UnkKiGrabPoints_l430124 {
    u16 field_0x0;
    UnkKiGrabPoint_l430124 points[12];  // 0x4
    u32 point_count;                    // 0x64
    f32 scale;                          // 0x68
    UnkKiGrabPoint_l430124 extra[3];    // 0x6c
    u32 extra_count;                    // 0x84

    UnkKiGrabPoints_l430124() : field_0x0(0), point_count(0), scale(1.0f), extra_count(0) {}
};

struct UnkKiGrab_l430124 {
    void** vtable;
    u8 pad_0x8[0x40];
    UnkKiGrabListener_l430124 listener_a;  // 0x48
    UnkKiGrabListener_l430124 listener_b;  // 0x68
    UnkStateMachineFields machine;         // 0x88
    u8 pad_0x138[0x8];
    f32 field_0x140;
    f32 field_0x144;
    f32 field_0x148;
    f32 field_0x14c;
    UnkCallbackStateFields states[7];  // 0x150
    UnkKiGrabPoints_l430124 tail;      // 0x460
};
static_assert(__builtin_offsetof(UnkKiGrab_l430124, field_0x140) == 0x140, "layout");
static_assert(__builtin_offsetof(UnkKiGrab_l430124, states) == 0x150, "layout");
static_assert(__builtin_offsetof(UnkKiGrab_l430124, tail) == 0x460, "layout");

static inline void InitState(UnkCallbackStateFields* state, u32 id) {
    state->owner = nullptr;
    state->id = id;
    state->field_0x18 = 0;
    state->field_0x20 = 0;
    state->field_0x28 = 2;
    state->field_0x2c = 1;
    state->vtable = g_unk_7101a35c40 + 2;
    state->field_0x30 = {nullptr, nullptr};
    state->field_0x40 = {nullptr, nullptr};
    state->field_0x50 = {nullptr, nullptr};
    state->field_0x60 = 0;
    state->field_0x68 = 0;
}

void fn_7100430124(UnkKiGrab_l430124* self) {
    fn_7100426700(self);
    self->vtable = g_unk_7101a35b28 + 2;
    new (&self->listener_a) UnkKiGrabListener_l430124();
    new (&self->listener_b) UnkKiGrabListener_l430124();

    UnkStateMachineFields& machine = self->machine;
    machine.vtable = g_unk_7101a35cf0 + 2;
    machine.field_0x8 = nullptr;
    machine.field_0x10 = nullptr;
    machine.field_0x18 = nullptr;
    machine.field_0x20 = 0;
    machine.field_0xa4 = 0x7fffffff;
    machine.field_0xa8 = false;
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
    new (&self->tail) UnkKiGrabPoints_l430124();
}
