// Unit 1176 (CCentralUnitComponent): the component's constructor. Builds the state machine and its seven
// states, the callback sets, arrays and listeners, registers the states with their handlers and asks for
// state 1.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CAbilityGhostAura.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/UnkTU1176.h"
#include "game/UnkTU341.h"
#include "game/UnkTU39.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;

void fn_710024f694(void* self);
void fn_71007787c8(char* self);

extern void* g_unk_7101a6ec78[];
extern char g_unk_7101a6eed8[];
extern void* g_unk_7101a6ee28[];

void fn_710077b8f8();
void fn_710077b8c8();
void fn_710077b8e0();
void fn_710077bab4();
void fn_710077babc();
void fn_710077bad8();
void fn_710077bb10();
void fn_710077bb1c();
void fn_710077bb20();
void fn_710077bb24();
void fn_710077bb28();
void fn_710077bb2c();
void fn_710077bb30();
void fn_710077bb34();
void fn_710077bba8();
void fn_710077bbb0();
void fn_710077bbb4();
void fn_710077bbb8();
void fn_710077bbbc();
void fn_710077bbc0();
void fn_710077bbc4();

struct UnkCentralMachine_l76e964;
struct UnkCentralState_l76e964;

struct UnkCentralDelegate_l76e964 {
    void* object;
    void (*function)();
};

struct UnkCentralStateVtbl_l76e964 {
    void* pad_0x0[2];
    void (*vf_0x10)(UnkCentralState_l76e964* self, u32 previous_id);  // entered
    void (*vf_0x18)(UnkCentralState_l76e964* self, u32 next_id);      // left
};

struct UnkCentralState_l76e964 {
    const UnkCentralStateVtbl_l76e964* vtable;
    UnkCentralMachine_l76e964* machine;
    u32 id;
    u64 field_0x18;
    u64 field_0x20;
    u32 field_0x28;
    u32 field_0x2c;
    UnkCentralDelegate_l76e964 field_0x30;
    UnkCentralDelegate_l76e964 field_0x40;
    UnkCentralDelegate_l76e964 field_0x50;
    UnkCentralDelegate_l76e964 field_0x60;
};
static_assert(sizeof(UnkCentralState_l76e964) == 0x70, "layout");

struct UnkCentralMachineVtbl_l76e964 {
    void* pad_0x0[4];
    void (*vf_0x20)(UnkCentralMachine_l76e964* self, UnkCentralState_l76e964* previous, UnkCentralState_l76e964* next);
    void (*vf_0x28)(UnkCentralMachine_l76e964* self, UnkCentralState_l76e964* current, UnkCentralState_l76e964* next);
};

struct UnkCentralMachine_l76e964 {
    static const u32 kNoState = 8;

    const UnkCentralMachineVtbl_l76e964* vtable;
    void* owner;
    UnkCentralState_l76e964* current;
    UnkCentralState_l76e964* previous;
    u32 count;
    u32 states[0x20];  // UnkCentralState_l76e964* entries, 4-byte aligned
    u32 pending;       // 0xa4
    bool changing;     // 0xa8
    bool field_0xa9;

    UnkCentralState_l76e964** States() { return reinterpret_cast<UnkCentralState_l76e964**>(states); }

    // Registers `state` unless one with its id is registered already.
    void Add(UnkCentralState_l76e964* state) {
        UnkCentralState_l76e964** begin = States();
        UnkCentralState_l76e964** end = begin + count;
        for (UnkCentralState_l76e964** p = begin; p != end; ++p)
            if ((*p)->id == state->id)
                return;
        state->machine = this;
        *end = state;
        ++count;
    }

    // Leaves the current state for the registered one with `id`, unless it is current already.
    void Change(u32 id) {
        if (current && current->id == id)
            return;
        UnkCentralState_l76e964** begin = States();
        UnkCentralState_l76e964** end = begin + count;
        UnkCentralState_l76e964** p = begin;
        for (; p != end; ++p)
            if ((*p)->id == id)
                break;
        if (p == end)
            return;
        UnkCentralState_l76e964* next = *p;
        if (!next)
            return;
        if (current) {
            current->vtable->vf_0x18(current, id);
            vtable->vf_0x28(this, current, next);
        }
        previous = current;
        current = next;
        u32 previous_id = previous ? previous->id : kNoState;
        next->vtable->vf_0x10(next, previous_id);
        vtable->vf_0x20(this, previous, next);
    }

    // Asks for state `id`; it is entered now unless a change is under way.
    void Request(u32 id) {
        pending = id;
        if (!changing) {
            Change(pending);
            pending = kNoState;
        }
    }
};
static_assert(sizeof(UnkCentralMachine_l76e964) == 0xb0, "layout");

// A set of callbacks: an array under the base's vtable, a counted owner under its own.
struct UnkCentralSet_l76e964 {
    void** vtable;
    CRntVector<void*> callbacks;  // 0x8
    u32 field_0x30;
    void* owner;  // 0x38
};
static_assert(sizeof(UnkCentralSet_l76e964) == 0x40, "layout");

// A callback and the list it is registered with.
struct UnkCentralCallback_l76e964 {
    void* list;
    UnkCentralDelegate_l76e964 callback;
};

struct UnkCentralListener_l76e964 {
    void** vtable;
    void* field_0x8;
    void* field_0x10;
    void* link;
    u32 field_0x20;
    bool field_0x24;
};

struct UnkProtoCentralUnitBase {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkCentralMachine_l76e964 machine;    // 0x30
    UnkCentralState_l76e964 states[7];    // 0xe0
    u32 field_0x3f0;
    UnkCentralSet_l76e964 set_0x3f8;
    UnkCentralSet_l76e964 set_0x438;
    UnkCentralSet_l76e964 set_0x478;
    UnkCentralSet_l76e964 set_0x4b8;
    UnkCentralSet_l76e964 set_0x4f8;
    CStrId name;  // 0x538
    UnkCentralSet_l76e964 set_0x540;
    CRntVector<void*> list_0x580;
    UnkCentralSet_l76e964 set_0x5a8;
    CRntVector<void*> list_0x5e8;
    CRntVector<void*> list_0x610;
    bool field_0x638;
    CRntVector<void*> list_0x640;
    UnkCentralSet_l76e964 set_0x668;
    CRntVector<void*> list_0x6a8;
    bool field_0x6d0;
    void* ref_0x6d8;
    UnkCentralCallback_l76e964 callback_0x6e0;
    void* ref_0x6f8;
    void* ref_0x700;
    UnkCentralCallback_l76e964 callbacks_0x708[4];
    UnkCentralListener_l76e964 listener;  // 0x768
    char ids[0x38];                       // 0x790: a string id and a table of string ids
    UnkCentralCallback_l76e964 callbacks_0x7c8[2];
    u8 move_slot[0xb0];    // 0x7f8
    u8 block_0x8a8[0xb0];
    f32 field_0x958;
    f32 field_0x95c;
    f32 scale_x;  // 0x960
    f32 scale_y;
    u32 field_0x968;
    UnkCentralSet_l76e964 set_0x970;
    CStrId empty_name;  // 0x9b0
    UnkCentralSet_l76e964 set_0x9b8;
    bool field_0x9f8;
};
static_assert(__builtin_offsetof(UnkProtoCentralUnitBase, set_0x3f8) == 0x3f8, "layout");
static_assert(__builtin_offsetof(UnkProtoCentralUnitBase, list_0x580) == 0x580, "layout");
static_assert(__builtin_offsetof(UnkProtoCentralUnitBase, listener) == 0x768, "layout");
static_assert(__builtin_offsetof(UnkProtoCentralUnitBase, move_slot) == 0x7f8, "layout");
static_assert(__builtin_offsetof(UnkProtoCentralUnitBase, set_0x970) == 0x970, "layout");
static_assert(__builtin_offsetof(UnkProtoCentralUnitBase, field_0x9f8) == 0x9f8, "layout");

static inline void InitState(UnkCentralState_l76e964* state, u32 id) {
    state->machine = nullptr;
    state->id = id;
    state->field_0x18 = 0;
    state->field_0x20 = 0;
    state->field_0x28 = 2;
    state->field_0x2c = 1;
    state->vtable = reinterpret_cast<const UnkCentralStateVtbl_l76e964*>(g_unk_7101a6ee28 + 2);
    state->field_0x30 = {nullptr, nullptr};
    state->field_0x40 = {nullptr, nullptr};
    state->field_0x50 = {nullptr, nullptr};
    state->field_0x60 = {nullptr, nullptr};
}

static inline void InitSet(UnkCentralSet_l76e964* set, void** vtable) {
    set->vtable = g_unk_7101a20998 + 2;
    new (&set->callbacks) CRntVector<void*>(15);
    set->field_0x30 = 0;
    set->vtable = vtable;
    set->owner = nullptr;
}

static inline void InitCallback(UnkCentralCallback_l76e964* callback, void* object, void (*function)()) {
    callback->list = nullptr;
    callback->callback = {object, function};
}

void fn_710076e964(UnkProtoCentralUnitBase* self) {
    fn_710024f694(self);
    self->vtable = g_unk_7101a6ec78 + 2;

    UnkCentralMachine_l76e964& machine = self->machine;
    machine.vtable = reinterpret_cast<const UnkCentralMachineVtbl_l76e964*>(g_unk_7101a6eed8 + 0x10);
    machine.owner = nullptr;
    machine.current = nullptr;
    machine.previous = nullptr;
    machine.count = 0;
    machine.pending = UnkCentralMachine_l76e964::kNoState;
    machine.changing = false;
    machine.field_0xa9 = false;

    InitState(&self->states[0], 1);
    InitState(&self->states[1], 2);
    InitState(&self->states[2], 3);
    InitState(&self->states[3], 4);
    InitState(&self->states[4], 5);
    InitState(&self->states[5], 6);
    InitState(&self->states[6], 7);
    self->field_0x3f0 = 0;

    InitSet(&self->set_0x3f8, g_unk_7101a33fa0 + 2);
    InitSet(&self->set_0x438, g_unk_7101a33fa0 + 2);
    InitSet(&self->set_0x478, g_unk_7101a33fa0 + 2);
    InitSet(&self->set_0x4b8, g_unk_7101a33fa0 + 2);
    InitSet(&self->set_0x4f8, g_unk_7101a33fa0 + 2);
    new (&self->name) CStrId(CStrId::Empty());
    InitSet(&self->set_0x540, g_unk_7101a33fa0 + 2);
    new (&self->list_0x580) CRntVector<void*>(15);
    InitSet(&self->set_0x5a8, g_unk_7101a20950 + 2);
    new (&self->list_0x5e8) CRntVector<void*>(15);
    new (&self->list_0x610) CRntVector<void*>(15);
    self->field_0x638 = true;
    new (&self->list_0x640) CRntVector<void*>(15);
    InitSet(&self->set_0x668, g_unk_7101a20950 + 2);
    new (&self->list_0x6a8) CRntVector<void*>(15);
    self->field_0x6d0 = false;

    self->ref_0x6d8 = nullptr;
    InitCallback(&self->callback_0x6e0, nullptr, nullptr);
    self->ref_0x6f8 = nullptr;
    self->ref_0x700 = nullptr;
    InitCallback(&self->callbacks_0x708[0], self, fn_710077b8f8);
    InitCallback(&self->callbacks_0x708[1], self, fn_710077b8c8);
    InitCallback(&self->callbacks_0x708[2], self, fn_710077b8e0);
    InitCallback(&self->callbacks_0x708[3], self, fn_710077bab4);

    self->listener.vtable = g_unk_7101a22d48 + 2;
    self->listener.field_0x8 = nullptr;
    self->listener.field_0x10 = nullptr;
    self->listener.link = nullptr;
    self->listener.field_0x20 = 0;
    self->listener.field_0x24 = false;

    fn_71007787c8(self->ids);
    InitCallback(&self->callbacks_0x7c8[0], self, fn_710077babc);
    InitCallback(&self->callbacks_0x7c8[1], self, fn_710077bad8);
    fn_71000309ac(reinterpret_cast<UnkMoveSlot_0xb0*>(self->move_slot));
    fn_710002f4e4(self->block_0x8a8);
    self->field_0x958 = 0.0f;
    self->field_0x95c = 0.0f;
    self->scale_x = 1.0f;
    self->scale_y = 1.0f;
    self->field_0x968 = 0;
    InitSet(&self->set_0x970, g_unk_7101a20950 + 2);

    self->empty_name.data = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    self->empty_name.data = &g_string_pool->empty;
    InitSet(&self->set_0x9b8, g_unk_7101a20950 + 2);
    self->field_0x9f8 = true;

    machine.owner = self;
    machine.Add(&self->states[0]);
    self->states[0].field_0x40 = {self, fn_710077bb10};
    machine.Add(&self->states[1]);
    self->states[1].field_0x30 = {self, fn_710077bb1c};
    self->states[1].field_0x50 = {self, fn_710077bb20};
    machine.Add(&self->states[2]);
    self->states[2].field_0x30 = {self, fn_710077bb24};
    self->states[2].field_0x50 = {self, fn_710077bb28};
    self->states[2].field_0x40 = {self, fn_710077bb2c};
    machine.Add(&self->states[3]);
    self->states[3].field_0x30 = {self, fn_710077bb30};
    self->states[3].field_0x50 = {self, fn_710077bb34};
    self->states[3].field_0x40 = {self, fn_710077bba8};
    machine.Add(&self->states[4]);
    self->states[4].field_0x30 = {self, fn_710077bbb0};
    self->states[4].field_0x50 = {self, fn_710077bbb4};
    machine.Add(&self->states[5]);
    self->states[5].field_0x30 = {self, fn_710077bbb8};
    self->states[5].field_0x50 = {self, fn_710077bbbc};
    self->states[5].field_0x40 = {self, fn_710077bbc0};
    machine.Add(&self->states[6]);
    self->states[6].field_0x30 = {self, fn_710077bbc4};
    machine.Request(1);
}
