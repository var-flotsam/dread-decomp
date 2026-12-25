// In unit 437 (CAimComponent's neighbourhood): the aim component's constructor. Builds the state
// machine at +0x40 with four states (ids 1 to 4, each with its callbacks), the "AIM_INPUT" input
// listener, two listeners, the string ids and the reference list, then requests state 1.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include "base/UnkCountedArray.h"
#include "base/UnkNamedRegistry.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAbilityLayout.h"
#include "game/CAbilityOpticCamouflage.h"
#include "game/CAimComponent.h"
#include "game/CComponent.h"
#include "game/UnkComponent.h"
#include "game/UnkTU39.h"
#include "types.h"

using base::global::CStrId;

extern void* g_unk_7101a23ab0[];
extern void* g_unk_7101a23d08[];
extern void* g_unk_7101a23db8[];

struct UnkStateObject;
struct UnkMoveSlot_0xb0;

bool fn_7100354634(void* self, u32 kind);  // the first listener's callback

// The state callbacks (this unit's thunks into the component).
void fn_7100354754(void* self);
void fn_7100354778(void* self);
void fn_710035477c(void* self);
void fn_7100354788(void* self);
void fn_71003547f0(void* self);
void fn_71003547f4(void* self);
void fn_71003547f8(void* self);
void fn_71003547fc(void* self);
void fn_7100354800(void* self);
void fn_7100354804(void* self);
void fn_7100354808(void* self);

struct UnkAimDelegate_l343054 {
    void* object;
    void (*function)(void* object);
};

struct UnkAimMachine_l343054;
struct UnkAimState_l343054;

struct UnkAimStateVtable_l343054 {
    void (*vf_0x0)();
    void (*vf_0x8)();
    void (*entered)(UnkAimState_l343054* self, u32 previous);
    void (*left)(UnkAimState_l343054* self, u32 next);
};

// A state of the machine (0x70 bytes): its id and four callbacks.
struct UnkAimState_l343054 {
    const UnkAimStateVtable_l343054* vtable;
    UnkAimMachine_l343054* machine;  // 0x8
    u32 id;                          // 0x10
    u64 field_0x18;
    u64 field_0x20;
    u32 field_0x28;
    u32 field_0x2c;
    UnkAimDelegate_l343054 on_enter;   // 0x30
    UnkAimDelegate_l343054 on_leave;   // 0x40
    UnkAimDelegate_l343054 on_update;  // 0x50
    UnkAimDelegate_l343054 on_event;   // 0x60
};
static_assert(sizeof(UnkAimState_l343054) == 0x70, "layout");

static inline void InitState(UnkAimState_l343054* state, u32 id) {
    state->machine = nullptr;
    state->id = id;
    state->field_0x18 = 0;
    state->field_0x20 = 0;
    state->field_0x28 = 2;
    state->field_0x2c = 1;
    state->vtable = reinterpret_cast<const UnkAimStateVtable_l343054*>(g_unk_7101a23d08 + 2);
    state->on_enter = {nullptr, nullptr};
    state->on_leave = {nullptr, nullptr};
    state->on_update = {nullptr, nullptr};
    state->on_event = {nullptr, nullptr};
}

struct UnkAimMachineVtable_l343054 {
    void (*vf_0x0)();
    void (*vf_0x8)();
    void (*vf_0x10)();
    void (*vf_0x18)();
    void (*entered)(UnkAimMachine_l343054* self, UnkAimState_l343054* previous, UnkAimState_l343054* next);
    void (*leaving)(UnkAimMachine_l343054* self, UnkAimState_l343054* current, UnkAimState_l343054* next);
};

struct UnkAimMachine_l343054 {
    const UnkAimMachineVtable_l343054* vtable;
    void* owner;                     // 0x8
    UnkAimState_l343054* current;    // 0x10
    UnkAimState_l343054* previous;   // 0x18
    base::UnkCountedArray<UnkAimState_l343054*, 16> states;  // 0x20
    u32 pending;  // 0xa4
    bool busy;    // 0xa8
    bool field_0xa9;

    // Registers `state` unless one with its id is registered already.
    void Add(UnkAimState_l343054* state) {
        UnkAimState_l343054** end = states.end();
        for (UnkAimState_l343054** p = states.begin(); p != end; ++p)
            if ((*p)->id == state->id)
                return;
        state->machine = this;
        *end = state;
        ++states.count;
    }

    void ChangeState(u32 state_id) {
        if (current && current->id == state_id)
            return;
        UnkAimState_l343054* next = base::FindState(states, state_id);
        if (!next)
            return;
        if (current) {
            current->vtable->left(current, state_id);
            vtable->leaving(this, current, next);
        }
        previous = current;
        current = next;
        u32 previous_id = previous ? previous->id : 5;
        next->vtable->entered(next, previous_id);
        vtable->entered(this, previous, next);
    }
};
static_assert(sizeof(UnkAimMachine_l343054) == 0xb0, "layout");

// A listener with a bound callback and the counted link it registers through (+0x18).
template <class Object, class Arg>
struct UnkAimListener_l343054 {
    struct Delegate {
        Object* object;
        bool (*function)(Object* object, Arg arg);
    };
    void** vtable;
    Delegate callback;  // 0x8
    void* link;         // 0x18
};

struct UnkAimTarget_l343054;
struct UnkAimRef_l343054;
struct UnkAimRefPtr_l343054 {
    UnkAimRef_l343054* ptr;
};

// The input listener and what the component keeps with it.
struct UnkAimInput_l343054 {
    UnkAbilityInputListener listener;
    UnkAimTarget_l343054* target;  // 0x48
    u64 field_0x50;
    u64 field_0x58;
    u32 field_0x60;
    bool field_0x64;
    bool field_0x65;
};

// Eleven values and a count, all zero at first.
struct UnkAimValues_l343054 {
    u64 values[11] = {};
    u32 count = 0;

    UnkAimValues_l343054() {}
};
static_assert(sizeof(UnkAimValues_l343054) == 0x60, "layout");

struct UnkAimSlots_l343054 {
    u32 slots[16] = {};

    UnkAimSlots_l343054() {}
};

struct UnkAim_l343054 : UnkBaseComponent {
    UnkAimMachine_l343054 machine;  // 0x40
    UnkAimState_l343054 state_1;    // 0xf0
    UnkAimState_l343054 state_2;    // 0x160
    UnkAimState_l343054 state_3;    // 0x1d0
    UnkAimState_l343054 state_4;    // 0x240
    u64 field_0x2b0;
    u64 field_0x2b8;
    f32 field_0x2c0;
    f32 field_0x2c4;
    bool field_0x2c8;
    f32 field_0x2cc;
    u32 field_0x2d0;
    bool field_0x2d4;
    u32 field_0x2d8;
    UnkAimInput_l343054 input;      // 0x2e0
    u64 field_0x348;
    u64 field_0x350;
    u32 field_0x358;
    u32 field_0x35c;
    bool field_0x360;
    bool field_0x361;
    bool field_0x362;
    u8 pad_0x363[5];
    u8 field_0x368[0xb0];
    u8 field_0x418[0xb0];
    bool field_0x4c8;
    f32 field_0x4cc;
    f32 field_0x4d0;
    u32 field_0x4d4;
    bool field_0x4d8;
    CStrId field_0x4e0;
    CStrId field_0x4e8;
    u64 field_0x4f0[7];
    bool field_0x528;
    UnkAimListener_l343054<void, u32> listener_a;                              // 0x530
    UnkAimListener_l343054<UnkAimComponent, const UnkAimMessage*> listener_b;  // 0x550
    bool field_0x570;
    u32 field_0x574;
    u32 field_0x578;
    u8 pad_0x57c[4];
    u32 field_0x580[15];
    CStrId field_0x5c0;
    UnkAimValues_l343054 field_0x5c8;
    u32 field_0x628;
    bool field_0x62c;
    void* field_0x630;
    void* field_0x638;
    bool field_0x640;
    bool field_0x641;
    base::global::CRntVector<UnkAimRefPtr_l343054> refs;  // 0x648
    u64 field_0x670;
    bool field_0x678;
    u32 field_0x67c;
    u64 field_0x680;
    u32 field_0x688;
    u32 field_0x68c;
    bool field_0x690;
    bool field_0x691;
    bool field_0x692;
    u32 field_0x694;
    u64 field_0x698;
    bool field_0x6a0;
    bool field_0x6a1;
    bool field_0x6a2;
    UnkAimSlots_l343054 field_0x6a4;
    u8 pad_0x6e4[4];
    u8 field_0x6e8[0xb0];
    u8 field_0x798[0xb0];
    u32 field_0x848;
    u8 pad_0x84c[0x950 - 0x84c];
    u64 field_0x950;
    f32 field_0x958[4];
    bool field_0x968;
    bool field_0x969;
    UnkAimRef_l343054* field_0x970;
    u64 name;  // 0x978
    u64 field_0x980;
    u64 field_0x988;
    bool field_0x990;
};
static_assert(__builtin_offsetof(UnkAim_l343054, state_1) == 0xf0, "layout");
static_assert(__builtin_offsetof(UnkAim_l343054, input) == 0x2e0, "layout");
static_assert(__builtin_offsetof(UnkAim_l343054, field_0x368) == 0x368, "layout");
static_assert(__builtin_offsetof(UnkAim_l343054, field_0x4e0) == 0x4e0, "layout");
static_assert(__builtin_offsetof(UnkAim_l343054, listener_a) == 0x530, "layout");
static_assert(__builtin_offsetof(UnkAim_l343054, field_0x574) == 0x574, "layout");
static_assert(__builtin_offsetof(UnkAim_l343054, field_0x5c0) == 0x5c0, "layout");
static_assert(__builtin_offsetof(UnkAim_l343054, refs) == 0x648, "layout");
static_assert(__builtin_offsetof(UnkAim_l343054, field_0x694) == 0x694, "layout");
static_assert(__builtin_offsetof(UnkAim_l343054, field_0x6a4) == 0x6a4, "layout");
static_assert(__builtin_offsetof(UnkAim_l343054, field_0x6e8) == 0x6e8, "layout");
static_assert(__builtin_offsetof(UnkAim_l343054, field_0x950) == 0x950, "layout");
static_assert(__builtin_offsetof(UnkAim_l343054, field_0x990) == 0x990, "layout");

template <class Object, class Arg>
static inline void InitListener(UnkAimListener_l343054<Object, Arg>* listener, void** vtable) {
    listener->vtable = vtable;
    listener->callback = {nullptr, nullptr};
    listener->link = nullptr;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100343054(UnkAim_l343054* self) {
    fn_71010c4148(reinterpret_cast<UnkStateObject*>(self));
    self->vtable = g_unk_7101a23ab0 + 2;

    UnkAimMachine_l343054* machine = &self->machine;
    machine->vtable = reinterpret_cast<const UnkAimMachineVtable_l343054*>(g_unk_7101a23db8 + 2);
    machine->owner = nullptr;
    machine->current = nullptr;
    machine->previous = nullptr;
    machine->states.count = 0;
    machine->pending = 5;
    machine->busy = false;
    machine->field_0xa9 = false;
    InitState(&self->state_1, 1);
    InitState(&self->state_2, 2);
    InitState(&self->state_3, 3);
    InitState(&self->state_4, 4);
    self->field_0x2b0 = 0;
    self->field_0x2b8 = 0;
    self->field_0x2c0 = -1.0f;
    self->field_0x2c4 = -1.0f;
    self->field_0x2c8 = false;
    self->field_0x2cc = 1.5707964f;
    self->field_0x2d0 = 0;
    self->field_0x2d4 = false;
    self->field_0x2d8 = 0;

    UnkAimInput_l343054& input = self->input;
    input.listener.vtable = g_unk_7101a22878 + 2;
    CRntString_ConstructFromCString(&input.listener.name, "AIM_INPUT");
    input.listener.capacity = 20;
    // An array of 20 0x1c-byte entries, after its element count.
    u64* block = static_cast<u64*>(AllocateArray(0x238, 5));
    *block = 20;
    input.listener.entries = block + 1;
    input.listener.vtable = g_unk_7101a22858 + 2;
    input.target = nullptr;
    input.field_0x50 = 0;
    input.field_0x58 = 0;
    input.field_0x60 = 0;
    input.field_0x64 = false;
    input.field_0x65 = false;
    self->field_0x348 = 0;
    self->field_0x350 = 0;
    self->field_0x358 = 0;
    self->field_0x35c = 0;
    self->field_0x360 = false;
    self->field_0x361 = false;
    self->field_0x362 = false;
    fn_71000309ac(reinterpret_cast<UnkMoveSlot_0xb0*>(self->field_0x368));
    fn_71000309ac(reinterpret_cast<UnkMoveSlot_0xb0*>(self->field_0x418));
    self->field_0x4c8 = false;
    self->field_0x4cc = -1.0f;
    self->field_0x4d0 = -1.0f;
    self->field_0x4d4 = 0;
    self->field_0x4d8 = false;
    new (&self->field_0x4e0) CStrId();
    new (&self->field_0x4e8) CStrId();
    for (u64& v : self->field_0x4f0)
        v = 0;
    self->field_0x528 = false;
    InitListener(&self->listener_a, g_unk_7101a23280 + 2);
    InitListener(&self->listener_b, g_unk_7101a22d48 + 2);
    self->field_0x570 = false;
    self->field_0x574 = 0;
    self->field_0x578 = 0;
    for (u32& v : self->field_0x580)
        v = 0;
    new (&self->field_0x5c0) CStrId(g_empty_text, true);
    new (&self->field_0x5c8) UnkAimValues_l343054();
    self->field_0x628 = 0;
    self->field_0x62c = false;
    self->field_0x630 = nullptr;
    self->field_0x638 = nullptr;
    self->field_0x640 = false;
    self->field_0x641 = false;
    new (&self->refs) base::global::CRntVector<UnkAimRefPtr_l343054>(0xf);
    self->field_0x670 = 0;
    self->field_0x678 = false;
    self->field_0x67c = 0;
    self->field_0x680 = 0;
    self->field_0x688 = 0;
    self->field_0x68c = 0;
    self->field_0x690 = false;
    self->field_0x691 = false;
    self->field_0x692 = true;
    self->field_0x694 = 0;
    self->field_0x698 = 0;
    self->field_0x6a0 = false;
    self->field_0x6a1 = false;
    self->field_0x6a2 = false;
    new (&self->field_0x6a4) UnkAimSlots_l343054();
    fn_710002f4e4(self->field_0x6e8);
    fn_710002f4e4(self->field_0x798);
    self->field_0x848 = 0;
    self->field_0x950 = 0;
    self->field_0x958[0] = 1.0f;
    self->field_0x958[1] = 1.0f;
    self->field_0x958[2] = 1.0f;
    self->field_0x958[3] = 1.0f;
    self->field_0x968 = false;
    self->field_0x969 = false;
    self->field_0x970 = nullptr;
    self->name = StringCrc64(g_empty_text, 0);
    self->field_0x980 = 0;
    self->field_0x988 = 0;
    self->field_0x990 = false;

    self->listener_a.callback = {self, fn_7100354634};
    self->listener_b.callback = {reinterpret_cast<UnkAimComponent*>(self), fn_71003546d8};
    machine->owner = self;
    machine->Add(&self->state_1);
    self->state_1.on_update = {self, fn_7100354754};
    self->state_1.on_event = {self, fn_7100354778};
    machine->Add(&self->state_2);
    self->state_2.on_enter = {self, fn_710035477c};
    self->state_2.on_leave = {self, fn_7100354788};
    self->state_2.on_update = {self, fn_71003547f0};
    self->state_2.on_event = {self, fn_71003547f4};
    machine->Add(&self->state_3);
    self->state_3.on_enter = {self, fn_71003547f8};
    self->state_3.on_leave = {self, fn_71003547fc};
    self->state_3.on_update = {self, fn_7100354800};
    self->state_3.on_event = {self, fn_7100354804};
    machine->Add(&self->state_4);
    self->state_4.on_update = {self, fn_7100354808};
    machine->pending = 1;
    if (!machine->busy) {
        machine->ChangeState(1);
        machine->pending = 5;
    }
}
