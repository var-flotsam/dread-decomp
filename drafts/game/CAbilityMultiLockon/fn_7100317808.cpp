// CAbilityMultiLockon's unit (tools/tu_map.py unit 431): the multi-lockon ability's constructor. Runs the
// CAbility part, clears its members, registers three states on its state machine and binds their callbacks.
// Names and layouts are placeholders.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkStateMachineFind.h"
#include "types.h"
#include <new>

struct UnkGhostAuraBase_b0040;
void fn_71002f8414(UnkGhostAuraBase_b0040* self);

extern void* g_unk_7101a22db8[];  // CAbilityMultiLockon's vtable
extern void* g_unk_7101a23040[];  // the vtable of the machine at +0x3f0
extern void* g_unk_7101a22f90[];  // the vtable of the states

void fn_710031deac();
void fn_710031debc();
void fn_710031dec0();
void fn_710031dec4();
void fn_710031dedc();
void fn_710031dee0();
void fn_710031def8();
void fn_710031df0c();
void fn_710031df10();

struct UnkLockonMachine_l317808;

struct UnkLockonDelegate_l317808 {
    void* object;
    void (*function)();
};

struct UnkLockonState_l317808;

// The virtual calls on a state and on the machine (the objects below are laid out by hand).
struct UnkLockonStateCalls_l317808 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void Enter(u32 previous_id);
    virtual void Exit(u32 next_id);
};

struct UnkLockonMachineCalls_l317808 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void OnEntered(UnkLockonState_l317808* previous, UnkLockonState_l317808* next);
    virtual void OnLeaving(UnkLockonState_l317808* current, UnkLockonState_l317808* next);
};

struct UnkLockonState_l317808 {
    void** vtable;
    UnkLockonMachine_l317808* machine;
    u32 id;
    u32 pad_0x14;
    u64 field_0x18;
    u64 field_0x20;
    u32 field_0x28;
    u32 field_0x2c;
    UnkLockonDelegate_l317808 field_0x30;
    UnkLockonDelegate_l317808 field_0x40;
    UnkLockonDelegate_l317808 field_0x50;
    u64 field_0x60;
    u64 field_0x68;
};
static_assert(sizeof(UnkLockonState_l317808) == 0x70, "layout");

struct UnkLockonMachine_l317808 {
    void** vtable;
    void* owner;
    UnkLockonState_l317808* current;
    UnkLockonState_l317808* previous;
    u32 count;
    u32 states[0x20];  // UnkLockonState_l317808* entries, 4-byte aligned
    u32 field_0xa4;

    UnkLockonState_l317808** States() { return reinterpret_cast<UnkLockonState_l317808**>(states); }

    // Registers `state` unless one with its id is registered already.
    void Add(UnkLockonState_l317808* state) {
        UnkLockonState_l317808** begin = States();
        UnkLockonState_l317808** end = begin + count;
        for (UnkLockonState_l317808** p = begin; p != end; ++p)
            if ((*p)->id == state->id)
                return;
        state->machine = this;
        *end = state;
        ++count;
    }

    void ChangeState(u32 state_id) {
        if (current && current->id == state_id)
            return;
        UnkLockonState_l317808* next = FindStateById(States(), count, state_id);
        if (!next)
            return;
        if (current) {
            reinterpret_cast<UnkLockonStateCalls_l317808*>(current)->Exit(state_id);
            reinterpret_cast<UnkLockonMachineCalls_l317808*>(this)->OnLeaving(current, next);
        }
        previous = current;
        current = next;
        reinterpret_cast<UnkLockonStateCalls_l317808*>(next)->Enter(previous ? previous->id : 0x7fffffff);
        reinterpret_cast<UnkLockonMachineCalls_l317808*>(this)->OnEntered(previous, next);
    }
};
static_assert(sizeof(UnkLockonMachine_l317808) == 0xa8, "layout");

struct UnkLockonTableB_l317808 {
    u64 slots[2];
    u32 size;
    bool flag;
    u8 pad_0x15[3];
    u32 step;
    u32 pad_0x1c;
    base::IAllocator* allocator;  // 0x20
    f32 field_0x28;

    UnkLockonTableB_l317808() {
        slots[0] = 0;
        slots[1] = 0;
        size = 10;
        flag = true;
        step = 15;
        allocator = GetDefaultAllocator();
        field_0x28 = -1.0f;
    }
};

struct UnkLockon_l317808 {
    void** vtable;
    u8 pad_0x8[0x388];
    u32 field_0x390;
    u32 pad_0x394;
    base::global::FilePathStrIdBase path;  // 0x398
    u64 table_a[7];                        // 0x3a0
    u32 table_a_size;                      // 0x3d8
    bool table_a_flag;
    u8 pad_0x3dd[3];
    u32 table_a_step;
    u32 pad_0x3e4;
    base::IAllocator* table_a_allocator;  // 0x3e8
    UnkLockonMachine_l317808 machine;     // 0x3f0
    bool hold_state;                      // 0x498
    bool field_0x499;
    u8 pad_0x49a[6];
    UnkLockonState_l317808 states[3];  // 0x4a0
    u16 field_0x5f0;
    u8 pad_0x5f2[6];
    base::global::StrIdBase name;  // 0x5f8
    u64 field_0x600;
    u32 pad_0x608;
    u32 field_0x60c;
    u8 pad_0x610[0xf0];
    UnkLockonTableB_l317808 table_b;  // 0x700
};
static_assert(__builtin_offsetof(UnkLockon_l317808, machine) == 0x3f0, "layout");
static_assert(__builtin_offsetof(UnkLockon_l317808, states) == 0x4a0, "layout");
static_assert(__builtin_offsetof(UnkLockon_l317808, name) == 0x5f8, "layout");
static_assert(__builtin_offsetof(UnkLockon_l317808, table_b) == 0x700, "layout");
static_assert(__builtin_offsetof(UnkLockon_l317808, table_b) == 0x700, "layout");

static inline void UnkEnsureFilePathPool_l317808() {
    static base::global::StringPoolStorage s_holder asm("g_unk_7101d47208")(
        FilePathPool_Capacity(), &g_file_path_pool);
    StringPool_InitHeap();
}

static inline void InitState(UnkLockonState_l317808* state, u32 id) {
    state->machine = nullptr;
    state->id = id;
    state->field_0x18 = 0;
    state->field_0x20 = 0;
    state->field_0x28 = 2;
    state->field_0x2c = 1;
    state->vtable = g_unk_7101a22f90 + 2;
    state->field_0x30 = {nullptr, nullptr};
    state->field_0x40 = {nullptr, nullptr};
    state->field_0x50 = {nullptr, nullptr};
    state->field_0x60 = 0;
    state->field_0x68 = 0;
}

static inline void Bind(UnkLockon_l317808* self, UnkLockonState_l317808* state, void (*a)(), void (*b)(),
                        void (*c)()) {
    self->machine.Add(state);
    state->field_0x30 = {self, a};
    state->field_0x40 = {self, c};
    state->field_0x50 = {self, b};
}

void fn_7100317808(UnkLockon_l317808* self) {
    fn_71002f8414(reinterpret_cast<UnkGhostAuraBase_b0040*>(self));
    self->field_0x390 = 0;
    self->path.data = nullptr;
    self->vtable = g_unk_7101a22db8 + 2;
    if (!g_file_path_pool)
        UnkEnsureFilePathPool_l317808();
    self->path.data = &g_file_path_pool->empty;

    for (u64& slot : self->table_a)
        slot = 0;
    self->table_a_size = 10;
    self->table_a_flag = true;
    self->table_a_step = 15;
    self->table_a_allocator = GetDefaultAllocator();

    UnkLockonMachine_l317808* machine = &self->machine;
    machine->owner = nullptr;
    machine->current = nullptr;
    machine->vtable = g_unk_7101a23040 + 2;
    machine->previous = nullptr;
    machine->count = 0;
    machine->field_0xa4 = 0x7fffffff;
    self->hold_state = false;
    self->field_0x499 = false;
    InitState(&self->states[0], 1);
    InitState(&self->states[1], 2);
    InitState(&self->states[2], 3);
    self->field_0x5f0 = 0;
    new (&self->name) base::global::StrIdBase(g_empty_text, true);
    self->field_0x600 = 0;
    self->field_0x60c = 0;
    new (&self->table_b) UnkLockonTableB_l317808();

    machine->owner = self;
    Bind(self, &self->states[0], fn_710031deac, fn_710031debc, fn_710031dec0);
    Bind(self, &self->states[1], fn_710031dec4, fn_710031dedc, fn_710031dee0);
    Bind(self, &self->states[2], fn_710031def8, fn_710031df0c, fn_710031df10);

    machine->field_0xa4 = 1;
    if (!self->hold_state) {
        machine->ChangeState(1);
        machine->field_0xa4 = 0x7fffffff;
    }
}
