// CChozoWarriorXUltimateGrabAttack's constructor: the base attack's part (fn_7100493608), the class's vtable,
// the two listeners, the state machine, four floats, the machine's twelve states (ids 1 to 12) and the points
// after them. The twin of CChozoCommanderUltimateGrabAttack's (fn_710043de14).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCallbackStateFields.h"
#include "base/UnkStateMachineFields.h"
#include "game/CAbilityGhostAura.h"
#include "game/CChozoWarriorXUltimateGrabAttack.h"
#include "types.h"

extern void* g_unk_7101a3b560[];  // the states' vtable

void* fn_7100493608(void* attack);  // the base attack's constructor

struct UnkUltimateGrabListener_4869b4 {
    void** vtable;
    void* field_0x8;
    void* field_0x10;
    void* owner;

    UnkUltimateGrabListener_4869b4()
        : vtable(g_unk_7101a22d48 + 2), field_0x8(nullptr), field_0x10(nullptr), owner(nullptr) {}
};

struct UnkUltimateGrabPoint_4869b4 {
    f32 x;
    f32 y;

    UnkUltimateGrabPoint_4869b4() : x(0.0f), y(0.0f) {}
};

struct UnkUltimateGrabPoints_4869b4 {
    u16 field_0x0;
    UnkUltimateGrabPoint_4869b4 points[12];  // 0x4
    u32 point_count;                         // 0x64
    f32 scale;                               // 0x68
    UnkUltimateGrabPoint_4869b4 extra[3];    // 0x6c
    u32 extra_count;                         // 0x84

    UnkUltimateGrabPoints_4869b4() : field_0x0(0), point_count(0), scale(1.0f), extra_count(0) {}
};

struct UnkUltimateGrab_4869b4 {
    void** vtable;
    u8 pad_0x8[0x38];
    UnkUltimateGrabListener_4869b4 listener_a;  // 0x40
    UnkUltimateGrabListener_4869b4 listener_b;  // 0x60
    UnkStateMachineFields machine;              // 0x80
    u8 pad_0x130[0x8];
    f32 field_0x138;
    f32 field_0x13c;
    f32 field_0x140;
    f32 field_0x144;
    UnkCallbackStateFields states[12];       // 0x148
    UnkUltimateGrabPoints_4869b4 tail;       // 0x688
};
static_assert(__builtin_offsetof(UnkUltimateGrab_4869b4, field_0x138) == 0x138, "layout");
static_assert(__builtin_offsetof(UnkUltimateGrab_4869b4, tail) == 0x688, "layout");
static_assert(sizeof(UnkUltimateGrab_4869b4) == 0x710, "layout");

static inline void InitState(UnkCallbackStateFields* state, u32 id) {
    state->owner = nullptr;
    state->id = id;
    state->field_0x18 = 0;
    state->field_0x20 = 0;
    state->field_0x28 = 2;
    state->field_0x2c = 1;
    state->vtable = g_unk_7101a3b560 + 2;
    state->field_0x30 = {nullptr, nullptr};
    state->field_0x40 = {nullptr, nullptr};
    state->field_0x50 = {nullptr, nullptr};
    state->field_0x60 = 0;
    state->field_0x68 = 0;
}

void fn_71004869b4(UnkUltimateGrab_4869b4* self) {
    fn_7100493608(self);
    self->vtable = g_unk_7101a3b438 + 2;
    new (&self->listener_a) UnkUltimateGrabListener_4869b4();
    new (&self->listener_b) UnkUltimateGrabListener_4869b4();

    UnkStateMachineFields& machine = self->machine;
    machine.vtable = g_unk_7101a3b610 + 2;
    machine.field_0x8 = nullptr;
    machine.field_0x10 = nullptr;
    machine.field_0x18 = nullptr;
    machine.field_0x20 = 0;
    machine.field_0xa4 = 0x7fffffff;
    machine.field_0xa8 = false;
    machine.field_0xa9 = false;

    self->field_0x138 = 0.0f;
    self->field_0x13c = -1.0f;
    self->field_0x140 = -1.0f;
    self->field_0x144 = -1.0f;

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
    new (&self->tail) UnkUltimateGrabPoints_4869b4();
}
