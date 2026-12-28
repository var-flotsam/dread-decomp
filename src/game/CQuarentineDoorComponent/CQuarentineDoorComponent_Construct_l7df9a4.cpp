// CQuarentineDoorComponent: its constructor. The component base, the string-id list at +0x40, its own vtable,
// default flags and values, its state machine with three numbered states, then the class-entry pass of
// CBaseObject.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CBaseObject.h"
#include "base/math/CVector.h"
#include "base/math/UnkZeroVector3.h"
#include "game/CComponent.h"
#include "game/CEmmyWakeUpComponent.h"
#include "game/CQuarentineDoorComponent.h"
#include "types.h"

struct UnkNode;
extern void* g_unk_7101a73318[];  // its states' vtable

struct UnkDoorDelegate_l7df9a4 {
    void* object;
    void (*function)();
};

struct UnkDoorState_l7df9a4 {
    void** vtable;
    void* machine;
    u32 id;
    u64 field_0x18;
    u64 field_0x20;
    u32 field_0x28;
    u32 field_0x2c;
    UnkDoorDelegate_l7df9a4 field_0x30;
    UnkDoorDelegate_l7df9a4 field_0x40;
    UnkDoorDelegate_l7df9a4 field_0x50;
    u64 field_0x60;
    u64 field_0x68;
};
static_assert(sizeof(UnkDoorState_l7df9a4) == 0x70, "state size");

// A state machine up to its registered states; what follows them is in the component.
struct UnkDoorMachine_l7df9a4 {
    void** vtable;
    void* owner;
    UnkDoorState_l7df9a4* current;
    UnkDoorState_l7df9a4* previous;
    u32 count;
};

struct UnkQuarentineDoor_l7df9a4 {
    void** vtable;
    u8 pad_0x8[0x38];
    u8 field_0x40[0x38];
    bool field_0x78;
    bool field_0x79;
    bool field_0x7a;
    base::math::CVector2D points[4];   // 0x7c
    UnkDoorMachine_l7df9a4 machine;    // 0xa0
    u8 pad_0xc8[0x7c];
    u32 pending;  // 0x144
    bool busy;    // 0x148
    bool field_0x149;
    UnkDoorState_l7df9a4 states[3];    // 0x150
    bool field_0x2a0;
    bool field_0x2a1;
};
static_assert(__builtin_offsetof(UnkQuarentineDoor_l7df9a4, points) == 0x7c, "layout");
static_assert(__builtin_offsetof(UnkQuarentineDoor_l7df9a4, machine) == 0xa0, "layout");
static_assert(__builtin_offsetof(UnkQuarentineDoor_l7df9a4, states) == 0x150, "layout");
static_assert(__builtin_offsetof(UnkQuarentineDoor_l7df9a4, field_0x2a0) == 0x2a0, "layout");

static inline void SetPoint(base::math::CVector2D& to, const base::math::CVector2D& from) {
    to.x = from.x;
    to.y = from.y;
}

static inline void InitState(UnkDoorState_l7df9a4* state, u32 id) {
    state->machine = nullptr;
    state->id = id;
    state->field_0x18 = 0;
    state->field_0x20 = 0;
    state->field_0x28 = 2;
    state->field_0x2c = 1;
    state->vtable = g_unk_7101a73318 + 2;
    state->field_0x30 = {nullptr, nullptr};
    state->field_0x40 = {nullptr, nullptr};
    state->field_0x50 = {nullptr, nullptr};
    state->field_0x60 = 0;
    state->field_0x68 = 0;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71007df9a4(UnkStateObject* object) {
    fn_71010c4148(object);
    UnkQuarentineDoor_l7df9a4* self = reinterpret_cast<UnkQuarentineDoor_l7df9a4*>(object);
    self->vtable = g_unk_7101a72d70 + 2;
    fn_71007d762c(reinterpret_cast<char*>(self->field_0x40));
    self->vtable = reinterpret_cast<void**>(g_unk_7101a73188 + 0x10);
    self->field_0x78 = false;
    self->field_0x79 = false;
    self->field_0x7a = false;
    SetPoint(self->points[0], g_unk_7101647778);
    SetPoint(self->points[1], g_unk_7101647778);
    SetPoint(self->points[2], g_unk_7101647778);
    SetPoint(self->points[3], g_unk_7101647778);
    self->machine.count = 0;
    self->machine.current = nullptr;
    self->machine.previous = nullptr;
    self->machine.vtable = reinterpret_cast<void**>(g_unk_7101a733c8 + 0x10);
    self->machine.owner = nullptr;
    self->pending = 0x7fffffff;
    self->busy = false;
    self->field_0x149 = false;
    InitState(&self->states[0], 1);
    InitState(&self->states[1], 2);
    InitState(&self->states[2], 3);
    self->field_0x2a0 = false;
    self->field_0x2a1 = false;
    CBaseObject_ApplyDefaultValues(reinterpret_cast<UnkNode*>(self));
}
