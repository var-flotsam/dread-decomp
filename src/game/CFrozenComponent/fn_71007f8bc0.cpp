// CFrozenComponent's unit (tools/tu_map.py unit 1260): the frozen component's constructor. After the
// component base constructor it sets the vtable, a listener, four numbered states, the state machine,
// three engine arrays (flags 0xf) and a callback link back to itself.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkCallbackStateFields.h"
#include "base/UnkStateMachineFields.h"
#include "base/global/CRntVector.h"
#include "game/CAbilityGhostAura.h"
#include "game/CComponent.h"
#include "game/CFrozenComponent.h"
#include "types.h"

extern void* g_unk_7101a74318[];
void fn_71007fb5f8(void* owner);

struct UnkFrozenCtor_l7f8bc0 {
    void** vtable;
    u8 pad_0x8[0x38];
    u64 field_0x40;
    void** listener_vtable;  // 0x48
    u64 field_0x50;
    u64 field_0x58;
    u64 field_0x60;
    UnkCallbackStateFields states[4];  // 0x68
    UnkStateMachineFields machine;     // 0x228
    u64 field_0x2d8;
    base::global::CRntVector<void*> lists[3];  // 0x2e0
    bool field_0x358;
    u8 pad_0x359[0x7];
    u64 field_0x360;
    UnkFrozenCtor_l7f8bc0* owner;  // 0x368
    void (*callback)(void*);      // 0x370
    u64 field_0x378;
    u64 field_0x380;
    u64 field_0x388;
    u64 field_0x390;
    u8 pad_0x398[0x4];
    u32 field_0x39c[5];
};
static_assert(__builtin_offsetof(UnkFrozenCtor_l7f8bc0, machine) == 0x228, "layout");
static_assert(__builtin_offsetof(UnkFrozenCtor_l7f8bc0, lists) == 0x2e0, "layout");
static_assert(__builtin_offsetof(UnkFrozenCtor_l7f8bc0, field_0x39c) == 0x39c, "layout");

static inline void InitState(UnkCallbackStateFields* state, u32 id) {
    state->id = id;
    state->owner = nullptr;
    state->field_0x18 = 0;
    state->field_0x20 = 0;
    state->field_0x28 = 2;
    state->field_0x2c = 1;
    state->vtable = g_unk_7101a74318 + 2;
    state->field_0x30 = {nullptr, nullptr};
    state->field_0x40 = {nullptr, nullptr};
    state->field_0x50 = {nullptr, nullptr};
    state->field_0x60 = 0;
    state->field_0x68 = 0;
}

void fn_71007f8bc0(UnkFrozenCtor_l7f8bc0* self) {
    fn_71010c4148(reinterpret_cast<UnkStateObject*>(self));
    self->vtable = g_unk_7101a740d0 + 2;
    self->field_0x40 = 0;
    self->listener_vtable = g_unk_7101a22d48 + 2;
    self->field_0x50 = 0;
    self->field_0x58 = 0;
    self->field_0x60 = 0;
    InitState(&self->states[0], 1);
    InitState(&self->states[1], 2);
    InitState(&self->states[2], 3);
    InitState(&self->states[3], 4);
    self->machine.vtable = g_unk_7101a743c8 + 2;
    self->machine.field_0x8 = nullptr;
    self->machine.field_0x10 = nullptr;
    self->machine.field_0x18 = nullptr;
    self->machine.field_0x20 = 0;
    self->machine.field_0xa4 = 5;
    self->machine.field_0xa8 = false;
    self->machine.field_0xa9 = false;
    self->field_0x2d8 = 0;
    for (u32 i = 0; i < 3; ++i)
        new (&self->lists[i]) base::global::CRntVector<void*>(0xf);
    self->field_0x358 = false;
    self->field_0x360 = 0;
    self->owner = self;
    self->callback = &fn_71007fb5f8;
    self->field_0x378 = 0;
    self->field_0x380 = 0;
    self->field_0x388 = 0;
    self->field_0x390 = 0;
    for (u32 i = 0; i < 5; ++i)
        self->field_0x39c[i] = 0;
}
