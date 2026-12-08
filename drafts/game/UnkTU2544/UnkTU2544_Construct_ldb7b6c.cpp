// CBossRushSurvivalConfiguration's unit (no reliable name): the boss-rush survival object's constructor.
// It builds the state machine at +0x8, the 13 levels, the score rows and records, the three states (ids
// 1 to 3, bound to the object), then enters state 1 unless the machine is busy. Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "game/CAbilityGhostAura.h"
#include "game/UnkStateMachineFind.h"
#include "types.h"

struct UnkRush_b0195;
struct UnkRushSub_b0195;
struct UnkRushLevel_db8700;

void fn_7100db8700(UnkRushLevel_db8700* self);
void fn_7100dcf890(void* self, u32 a, u32 flags);
void fn_7100dd1e34(UnkRushSub_b0195* sub);
void fn_7100dd11a0();
void fn_7100dd11a4();
void fn_7100dd11a8();
void fn_7100dd11ac();
char* fn_7100dd11b0(char* p0, f64 f0);
void fn_7100dd11b4();
char* fn_7100dd11b8(char* p0);
char* fn_7100dd11bc(char* p0, f64 f0);
void fn_7100dd11c0(UnkRush_b0195* self, s32 mode);

extern void* g_unk_7101aa94b8[];
extern void* g_unk_7101aa9660[];
extern void* g_unk_7101aa95b0[];  // the states' vtable

struct UnkSurvivalArray_b42a3 {
    void* data;
    u32 count;
    u32 capacity;
    u32 field_0x10;
    u32 field_0x14;
    u32 step;
    u32 flags;
    base::IAllocator* allocator;

    void Init() {
        data = nullptr;
        count = 0;
        capacity = 0;
        field_0x10 = 0;
        field_0x14 = 0;
        step = 10;
        flags = 0xe;
        allocator = GetDefaultAllocator();
    }
};

struct UnkSurvivalConfiguration_b42a3 {
    UnkSurvivalArray_b42a3 a;
    UnkSurvivalArray_b42a3 b;  // built out of line (fn_7100dcf890)
    UnkSurvivalArray_b42a3 c;
    UnkSurvivalArray_b42a3 d;
    u64 field_0xa0;
};

struct UnkRushMachine_ldb7b6c;
struct UnkRushState_ldb7b6c;

struct UnkRushDelegate_ldb7b6c {
    void* object;
    void* function;
};

struct UnkRushStateVtable_ldb7b6c {
    void (*vf_0x0)();
    void (*vf_0x8)();
    void (*entered)(UnkRushState_ldb7b6c* self, u32 previous);
    void (*left)(UnkRushState_ldb7b6c* self, u32 next);
};

struct UnkRushState_ldb7b6c {
    const UnkRushStateVtable_ldb7b6c* vtable;
    UnkRushMachine_ldb7b6c* machine;
    u32 id;
    u64 field_0x18;
    u64 field_0x20;
    u32 field_0x28;
    u32 field_0x2c;
    UnkRushDelegate_ldb7b6c field_0x30;
    UnkRushDelegate_ldb7b6c field_0x40;
    UnkRushDelegate_ldb7b6c field_0x50;
    UnkRushDelegate_ldb7b6c field_0x60;

    void Init(u32 state_id) {
        machine = nullptr;
        id = state_id;
        field_0x18 = 0;
        field_0x20 = 0;
        field_0x28 = 2;
        field_0x2c = 1;
        vtable = reinterpret_cast<const UnkRushStateVtable_ldb7b6c*>(&g_unk_7101aa95b0[2]);
        field_0x30 = {nullptr, nullptr};
        field_0x40 = {nullptr, nullptr};
        field_0x50 = {nullptr, nullptr};
        field_0x60 = {nullptr, nullptr};
    }
};
static_assert(sizeof(UnkRushState_ldb7b6c) == 0x70, "layout");

typedef UnkRushState_ldb7b6c* __attribute__((aligned(4))) UnkRushStatePtr_ldb7b6c;

struct UnkRushMachineVtable_ldb7b6c {
    void (*vf_0x0)();
    void (*vf_0x8)();
    void (*vf_0x10)();
    void (*vf_0x18)();
    void (*entered)(UnkRushMachine_ldb7b6c* self, UnkRushState_ldb7b6c* previous, UnkRushState_ldb7b6c* next);
    void (*leaving)(UnkRushMachine_ldb7b6c* self, UnkRushState_ldb7b6c* current, UnkRushState_ldb7b6c* next);
};

struct UnkRushMachine_ldb7b6c {
    const UnkRushMachineVtable_ldb7b6c* vtable;
    void* owner;
    UnkRushState_ldb7b6c* current;
    UnkRushState_ldb7b6c* previous;
    u32 count;
    UnkRushStatePtr_ldb7b6c states[16];
    u32 pending;
    bool busy;
    bool field_0xa9;

    // Registers `state` unless one with its id is registered already.
    void Add(UnkRushState_ldb7b6c* state) {
        UnkRushStatePtr_ldb7b6c* end = states + count;
        for (UnkRushStatePtr_ldb7b6c* p = states; p != end; ++p)
            if ((*p)->id == state->id)
                return;
        state->machine = this;
        *end = state;
        ++count;
    }

    void ChangeState(u32 state_id) {
        if (current && current->id == state_id)
            return;
        UnkRushState_ldb7b6c* next = FindStateById(states, count, state_id);
        if (!next)
            return;
        if (current) {
            current->vtable->left(current, state_id);
            vtable->leaving(this, current, next);
        }
        previous = current;
        current = next;
        u32 previous_id = previous ? previous->id : 4;
        next->vtable->entered(next, previous_id);
        vtable->entered(this, previous, next);
    }

    void Request(u32 state_id) {
        pending = state_id;
        if (!busy) {
            ChangeState(state_id);
            pending = 4;
        }
    }
};
static_assert(sizeof(UnkRushMachine_ldb7b6c) == 0xb0, "layout");

struct UnkRushRow_ldb7b6c {
    f32 first;
    f32 second;
    f32 third;
};

struct UnkRushLink_ldb7b6c {
    void** vtable;
    u64 field_0x8;
    u64 field_0x10;
};

struct UnkRushSurvival_ldb7b6c {
    void** vtable;
    UnkRushMachine_ldb7b6c machine;  // 0x8
    bool flag_0xb8;
    bool flag_0xb9;
    bool flag_0xba;
    bool flag_0xbb;
    f32 field_0xbc;
    s32 field_0xc0;
    f32 field_0xc4;
    f32 field_0xc8;
    f32 field_0xcc;
    s32 field_0xd0;
    void* items_data;  // 0xd8
    u32 items_count;
    u32 items_capacity;
    u32 items_step;  // 0xe8
    bool items_flag;
    u32 items_flags;  // 0xf0
    base::IAllocator* items_allocator;  // 0xf8
    s32 level;  // 0x100
    void* ref_0x108;
    u8 levels[13][0xa8];  // 0x110
    UnkRushRow_ldb7b6c rows[13];  // 0x998
    f64 field_0xa38;
    s32 field_0xa40;
    u16 field_0xa44;
    bool flag_0xa46;
    void* field_0xa48;
    s32 field_0xa50;
    f32 field_0xa54;
    f32 field_0xa58;
    f32 field_0xa5c;
    u32 field_0xa60;
    UnkSurvivalConfiguration_b42a3 records[3];  // 0xa68
    s32 survival_record;  // 0xc60
    f32 survival_time;
    bool new_record;  // 0xc68
    s32 best;  // 0xc6c
    f32 field_0xc70;
    s32 field_0xc74;
    bool flag_0xc78;
    UnkRushLink_ldb7b6c link;  // 0xc80
    void* handle;  // 0xc98
    UnkRushState_ldb7b6c states[3];  // 0xca0
    f32 timer;  // 0xdf0
    bool flag_0xdf4;
    u8 pad_0xdf5[3];
    u8 sub[0x13e8 - 0xdf8];  // 0xdf8
    f32 field_0x13e8;
    f32 field_0x13ec;
};
static_assert(__builtin_offsetof(UnkRushSurvival_ldb7b6c, level) == 0x100, "layout");
static_assert(__builtin_offsetof(UnkRushSurvival_ldb7b6c, rows) == 0x998, "layout");
static_assert(__builtin_offsetof(UnkRushSurvival_ldb7b6c, field_0xa38) == 0xa38, "layout");
static_assert(__builtin_offsetof(UnkRushSurvival_ldb7b6c, records) == 0xa68, "layout");
static_assert(__builtin_offsetof(UnkRushSurvival_ldb7b6c, survival_record) == 0xc60, "layout");
static_assert(__builtin_offsetof(UnkRushSurvival_ldb7b6c, link) == 0xc80, "layout");
static_assert(__builtin_offsetof(UnkRushSurvival_ldb7b6c, states) == 0xca0, "layout");
static_assert(__builtin_offsetof(UnkRushSurvival_ldb7b6c, sub) == 0xdf8, "layout");
static_assert(__builtin_offsetof(UnkRushSurvival_ldb7b6c, field_0x13e8) == 0x13e8, "layout");

static inline void InitRecord(UnkSurvivalConfiguration_b42a3* record) {
    record->a.Init();
    fn_7100dcf890(&record->b, 5, 0xe);
    record->c.Init();
    record->d.Init();
    record->field_0xa0 = 0;
}

// Registers `state` and binds its three callbacks to the object.
static inline void Bind(UnkRushSurvival_ldb7b6c* self, UnkRushState_ldb7b6c* state, void* a, void* b, void* c) {
    self->machine.Add(state);
    state->field_0x30 = {self, a};
    state->field_0x50 = {self, b};
    state->field_0x40 = {self, c};
}

void fn_7100db7b6c(UnkRushSurvival_ldb7b6c* self) {
    self->vtable = &g_unk_7101aa94b8[2];
    UnkRushMachine_ldb7b6c* machine = &self->machine;
    machine->vtable = reinterpret_cast<const UnkRushMachineVtable_ldb7b6c*>(&g_unk_7101aa9660[2]);
    machine->owner = nullptr;
    machine->current = nullptr;
    machine->previous = nullptr;
    machine->count = 0;
    machine->pending = 4;
    machine->busy = false;
    machine->field_0xa9 = false;

    self->items_data = nullptr;
    self->items_count = 0;
    self->items_capacity = 0;
    self->flag_0xb8 = false;
    self->flag_0xb9 = false;
    self->flag_0xba = false;
    self->flag_0xbb = false;
    self->field_0xbc = 0;
    self->field_0xc0 = 0;
    self->field_0xc4 = 0;
    self->field_0xc8 = 0;
    self->field_0xcc = 0;
    self->field_0xd0 = 0;
    self->items_step = 10;
    self->items_flag = true;
    self->items_flags = 0xf;
    self->items_allocator = GetDefaultAllocator();
    self->level = -1;
    self->ref_0x108 = nullptr;

#pragma clang loop unroll(full)
    for (int i = 0; i < 13; ++i)
        fn_7100db8700(reinterpret_cast<UnkRushLevel_db8700*>(self->levels[i]));
#pragma clang loop unroll(full)
    for (int i = 0; i < 13; ++i) {
        self->rows[i].first = -1.0f;
        self->rows[i].second = -1.0f;
        self->rows[i].third = -1.0f;
    }

    self->field_0xa38 = 0;
    self->field_0xa40 = 0;
    self->field_0xa44 = 0;
    self->flag_0xa46 = false;
    self->field_0xa48 = nullptr;
    self->field_0xa50 = 0;
    self->field_0xa54 = 0;
    self->field_0xa58 = 0;
    self->field_0xa5c = 0;
    self->field_0xa60 = 0;
    InitRecord(&self->records[0]);
    InitRecord(&self->records[1]);
    InitRecord(&self->records[2]);

    self->survival_record = -1;
    self->survival_time = 0;
    self->new_record = false;
    self->best = -1;
    self->field_0xc70 = -1.0f;
    self->field_0xc74 = 0;
    self->flag_0xc78 = false;
    self->link.vtable = &g_unk_7101a22d48[2];
    self->link.field_0x8 = 0;
    self->link.field_0x10 = 0;
    self->handle = nullptr;

    self->states[0].Init(1);
    self->states[1].Init(2);
    self->states[2].Init(3);
    self->timer = 0;
    self->flag_0xdf4 = false;
    fn_7100dd1e34(reinterpret_cast<UnkRushSub_b0195*>(self->sub));
    self->field_0x13e8 = 0;
    self->field_0x13ec = -1.0f;

    machine->owner = self;
    Bind(self, &self->states[0], reinterpret_cast<void*>(fn_7100dd11a0), reinterpret_cast<void*>(fn_7100dd11a4),
         reinterpret_cast<void*>(fn_7100dd11a8));
    Bind(self, &self->states[1], reinterpret_cast<void*>(fn_7100dd11ac), reinterpret_cast<void*>(fn_7100dd11b0),
         reinterpret_cast<void*>(fn_7100dd11b4));
    Bind(self, &self->states[2], reinterpret_cast<void*>(fn_7100dd11b8), reinterpret_cast<void*>(fn_7100dd11bc),
         reinterpret_cast<void*>(fn_7100dd11c0));
    machine->Request(1);
}
