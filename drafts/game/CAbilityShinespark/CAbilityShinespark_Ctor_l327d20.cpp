// CAbilityShinespark unit: the shinespark's constructor. After CAbility's it clears its fields, builds its two
// listeners, buffers, target id, five states and the state machine, then binds the listeners' callbacks to
// the ability. Names and layouts are placeholders.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CAbility.h"
#include "game/CAbilityGhostAura.h"
#include "types.h"

using base::global::CStrId;

struct UnkGhostAuraBase_b0040;

extern char g_unk_7101a232a0[];  // CAbilityShinespark's vtable
extern char g_unk_7101a23550[];  // its state machine's vtable
extern char g_unk_7101a234a0[];  // its states' vtable
u32 fn_7100332224(char* p0, char* p1);
u32 fn_71003322bc(char* p0, char* p1);

// A mask that starts empty.
struct UnkShinesparkMask_l327d20 {
    u32 bits;
    UnkShinesparkMask_l327d20() : bits(0) {}
};

inline const UnkShinesparkMask_l327d20& UnkShinesparkMaskA_l327d20() {
    static UnkShinesparkMask_l327d20 s_value asm("g_unk_71726b0940");
    return s_value;
}

inline const UnkShinesparkMask_l327d20& UnkShinesparkMaskB_l327d20() {
    static UnkShinesparkMask_l327d20 s_value asm("g_unk_71726b0950");
    return s_value;
}

struct UnkShinesparkDelegate_l327d20 {
    void* object;
    u32 (*function)(char*, char*);
};

struct UnkShinesparkListener_l327d20 {
    void** vtable;
    UnkShinesparkDelegate_l327d20 callback;
    void* handle;

    void Init() {
        vtable = &g_unk_7101a22d48[2];
        callback = {nullptr, nullptr};
        handle = nullptr;
    }
};

struct UnkShinesparkBuffers_l327d20 {
    void* keys;
    void* values;
    u32 count;
    u32 field_0x14;
    u32 field_0x18;
    u32 field_0x1c;
    base::IAllocator* allocator;
    u64 field_0x28;
    u64 field_0x30;
};

struct UnkShinesparkMachine_l327d20;

struct UnkShinesparkState_l327d20 {
    void** vtable;
    UnkShinesparkMachine_l327d20* machine;
    u32 id;
    u64 field_0x18;
    u64 field_0x20;
    u32 field_0x28;
    u32 field_0x2c;
    UnkShinesparkDelegate_l327d20 field_0x30;
    UnkShinesparkDelegate_l327d20 field_0x40;
    UnkShinesparkDelegate_l327d20 field_0x50;
    u64 field_0x60;
    u64 field_0x68;
};
static_assert(sizeof(UnkShinesparkState_l327d20) == 0x70, "layout");

struct UnkShinesparkMachine_l327d20 {
    void** vtable;
    void* owner;
    UnkShinesparkState_l327d20* current;
    UnkShinesparkState_l327d20* previous;
    u32 count;
    u32 states[0x20];  // UnkShinesparkState_l327d20* entries, 4-byte aligned
    u32 pending;
    bool busy;
    bool field_0xa9;
    u32 field_0xac;
    u32 field_0xb0;
};
static_assert(sizeof(UnkShinesparkMachine_l327d20) == 0xb8, "layout");

static inline void InitState(UnkShinesparkState_l327d20* state, u32 id) {
    state->machine = nullptr;
    state->id = id;
    state->field_0x18 = 0;
    state->field_0x20 = 0;
    state->field_0x28 = 2;
    state->field_0x2c = 1;
    state->vtable = reinterpret_cast<void**>(g_unk_7101a234a0) + 2;
    state->field_0x30 = {nullptr, nullptr};
    state->field_0x40 = {nullptr, nullptr};
    state->field_0x50 = {nullptr, nullptr};
    state->field_0x60 = 0;
    state->field_0x68 = 0;
}

struct UnkAbilityShinespark_l327d20 {
    void** vtable;
    u8 pad_0x8[0x390 - 0x8];
    u64 field_0x390;
    f32 field_0x398;
    bool field_0x39c;
    u64 field_0x3a0;
    u64 field_0x3a8;
    u64 field_0x3b0;
    UnkShinesparkListener_l327d20 listener_0x3b8;
    UnkShinesparkListener_l327d20 listener_0x3d8;
    u64 field_0x3f8;
    UnkShinesparkBuffers_l327d20 buffers;  // 0x400
    u64 key;                               // 0x438
    u16 field_0x440;
    CStrId name;  // 0x448
    u32 mask_a;   // 0x450
    u32 mask_b;   // 0x454
    u64 field_0x458;
    u32 field_0x460;
    void* ref;                                // 0x468
    UnkShinesparkState_l327d20 states[5];     // 0x470
    UnkShinesparkMachine_l327d20 machine;     // 0x6a0
};
static_assert(__builtin_offsetof(UnkAbilityShinespark_l327d20, listener_0x3b8) == 0x3b8, "layout");
static_assert(__builtin_offsetof(UnkAbilityShinespark_l327d20, buffers) == 0x400, "layout");
static_assert(__builtin_offsetof(UnkAbilityShinespark_l327d20, name) == 0x448, "layout");
static_assert(__builtin_offsetof(UnkAbilityShinespark_l327d20, states) == 0x470, "layout");
static_assert(__builtin_offsetof(UnkAbilityShinespark_l327d20, machine) == 0x6a0, "layout");

void fn_7100327d20(UnkAbilityShinespark_l327d20* self) {
    fn_71002f8414(reinterpret_cast<UnkGhostAuraBase_b0040*>(self));
    self->vtable = reinterpret_cast<void**>(g_unk_7101a232a0) + 2;
    self->field_0x390 = 0;
    self->field_0x398 = -1.0f;
    self->field_0x39c = false;
    self->field_0x3a0 = 0;
    self->field_0x3a8 = 0;
    self->field_0x3b0 = 0;
    self->listener_0x3b8.Init();
    self->listener_0x3d8.Init();
    self->field_0x3f8 = 0;

    UnkShinesparkBuffers_l327d20& buffers = self->buffers;
    buffers.keys = nullptr;
    buffers.values = nullptr;
    buffers.count = 0;
    buffers.field_0x14 = 0;
    buffers.field_0x18 = 10;
    buffers.field_0x1c = 14;
    buffers.allocator = GetDefaultAllocator();
    buffers.field_0x28 = 0;
    buffers.field_0x30 = 0;

    const CStrId& empty = CStrId::Empty();
    self->key = empty.data->Key();
    self->field_0x440 = 0;
    new (&self->name) CStrId(empty);
    self->mask_a = UnkShinesparkMaskA_l327d20().bits;
    self->mask_b = UnkShinesparkMaskB_l327d20().bits;
    self->field_0x458 = 0;
    self->field_0x460 = 0;
    self->ref = nullptr;

    InitState(&self->states[0], 1);
    InitState(&self->states[1], 2);
    InitState(&self->states[2], 3);
    InitState(&self->states[3], 4);
    InitState(&self->states[4], 5);

    UnkShinesparkMachine_l327d20& machine = self->machine;
    machine.vtable = reinterpret_cast<void**>(g_unk_7101a23550) + 2;
    machine.owner = nullptr;
    machine.current = nullptr;
    machine.previous = nullptr;
    machine.count = 0;
    machine.pending = 6;
    machine.busy = false;
    machine.field_0xa9 = false;
    machine.field_0xb0 = 0;

    self->listener_0x3b8.callback = {self, fn_7100332224};
    self->listener_0x3d8.callback = {self, fn_71003322bc};
}
