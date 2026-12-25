// CWeightActivatedPlatformSmartObjectComponent unit (tools/tu_map.py, unit 1516): the component's constructor.
// Sets the timer and colours, the empty track name, the state machine and its seven states, the delegate,
// the registry and the key.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/color/CColor4F.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/CEvent.h"
#include "game/CSmartObjectComponent.h"
#include "game/CWeightActivatedPlatformSmartObjectComponent.h"
#include "types.h"

using base::color::CColor4F;
using base::global::CStrId;

extern void* g_unk_7101a8b5d8[];  // the states' vtable

void fn_7100a0cfe8(char* self);  // base::refl_StrIdListCtor<..>, instantiated in src/clones
bool CWeightActivatedPlatformSmartObjectComponent_SetDisabledByEmmyNearby(UnkWeightPlatform_b49a4* self, bool on);

struct UnkWapMachine_la08d5c;

struct UnkWapStateDelegate_la08d5c {
    void* object;
    void (*function)();
};

struct UnkWapState_la08d5c {
    void** vtable;
    UnkWapMachine_la08d5c* machine;
    u32 id;
    u64 field_0x18;
    u64 field_0x20;
    u32 field_0x28;
    u32 field_0x2c;
    UnkWapStateDelegate_la08d5c field_0x30;
    UnkWapStateDelegate_la08d5c field_0x40;
    UnkWapStateDelegate_la08d5c field_0x50;
    u64 field_0x60;
    u64 field_0x68;
};
static_assert(sizeof(UnkWapState_la08d5c) == 0x70, "layout");

struct UnkWapMachine_la08d5c {
    void** vtable;
    void* owner;
    UnkWapState_la08d5c* current;
    UnkWapState_la08d5c* previous;
    u32 count;
    u32 states[0x20];  // UnkWapState_la08d5c* entries, 4-byte aligned
    u32 pending;
    bool busy;
    bool field_0xa9;
};
static_assert(sizeof(UnkWapMachine_la08d5c) == 0xb0, "layout");

struct UnkWapDelegate_la08d5c {
    UnkWeightPlatform_b49a4* object;
    bool (*function)(UnkWeightPlatform_b49a4* self, bool on);
};

struct UnkWeightPlatform_la08d5c {
    void** vtable;
    u8 pad_0x8[0x148 - 0x8];
    f32 limit;                        // 0x148
    f32 timer;                        // 0x14c
    CColor4F to;                      // 0x150
    CColor4F from;                    // 0x160
    u32 slot;                         // 0x170
    u32 linkedSlot;                   // 0x174
    CStrId track;                     // 0x178
    UnkWapMachine_la08d5c machine;    // 0x180
    UnkWapState_la08d5c states[7];    // 0x230
    u64 watch;                        // 0x540
    UnkWapDelegate_la08d5c delegate;  // 0x548
    bool bDisableWhenEmmyNearby;      // 0x558
    u8 pad_0x559[0x560 - 0x559];
    u8 registry[0x40];  // 0x560
    u64 key;            // 0x5a0
    bool field_0x5a8;
};
static_assert(__builtin_offsetof(UnkWeightPlatform_la08d5c, states) == 0x230, "layout");
static_assert(__builtin_offsetof(UnkWeightPlatform_la08d5c, registry) == 0x560, "layout");
static_assert(__builtin_offsetof(UnkWeightPlatform_la08d5c, key) == 0x5a0, "layout");

static inline void InitState(UnkWapState_la08d5c* state, u32 id) {
    state->machine = nullptr;
    state->id = id;
    state->field_0x18 = 0;
    state->field_0x20 = 0;
    state->field_0x28 = 2;
    state->field_0x2c = 1;
    state->vtable = g_unk_7101a8b5d8 + 2;
    state->field_0x30 = {nullptr, nullptr};
    state->field_0x40 = {nullptr, nullptr};
    state->field_0x50 = {nullptr, nullptr};
    state->field_0x60 = 0;
    state->field_0x68 = 0;
}

void fn_7100a08d5c(UnkWeightPlatform_la08d5c* self) {
    fn_7100a028c4(self);
    self->vtable = g_unk_7101a8b3a8 + 2;
    self->limit = 0.3f;
    self->timer = 0.0f;
    self->to.Set(0.0f, 0.0f, 0.0f, 1.0f);
    self->from.Set(1.0f, 1.0f, 0.0f, 1.0f);
    self->slot = 0;
    self->linkedSlot = 0;

    self->track.data = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    self->track.data = &g_string_pool->empty;

    UnkWapMachine_la08d5c& machine = self->machine;
    machine.owner = nullptr;
    machine.vtable = g_unk_7101a8b688 + 2;
    machine.current = nullptr;
    machine.previous = nullptr;
    machine.count = 0;
    machine.pending = 6;
    machine.busy = false;
    machine.field_0xa9 = false;

    InitState(&self->states[0], 1);
    InitState(&self->states[1], 2);
    InitState(&self->states[2], 3);
    InitState(&self->states[3], 4);
    InitState(&self->states[4], 5);
    InitState(&self->states[5], 7);
    InitState(&self->states[6], 6);

    self->watch = 0;
    self->delegate = {reinterpret_cast<UnkWeightPlatform_b49a4*>(self),
                      CWeightActivatedPlatformSmartObjectComponent_SetDisabledByEmmyNearby};
    self->bDisableWhenEmmyNearby = false;
    fn_7100a0cfe8(reinterpret_cast<char*>(self->registry));
    fn_7100066630(&self->key, &g_empty_rnt_string);
    self->field_0x5a8 = false;
}
