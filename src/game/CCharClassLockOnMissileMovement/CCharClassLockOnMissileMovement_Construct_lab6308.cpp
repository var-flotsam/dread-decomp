// CCharClassLockOnMissileMovement's unit: the lock-on missile movement's constructor (two states, their
// machine, a list of 20 positions and the path).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkCountedArray.h"
#include "base/global/CRntVector.h"
#include "game/CMissileMovement.h"
#include "game/UnkStateMachineFind.h"
#include "game/UnkXformNode.h"
#include "game/navmesh/SNavMeshPath.h"
#include "types.h"

using base::global::CRntVector;

extern char g_unk_7101a95ac0[];  // the movement's vtable
extern char g_unk_7101a95ed0[];  // its states' vtable
extern char g_unk_7101a95f80[];  // its state machine's vtable

struct UnkLockOnMissileMovement;
void fn_7100ab9218(UnkLockOnMissileMovement* self);
void fn_7100ab929c(char* p0);
void fn_7100ab9348();

struct UnkLockOnMachine_lab6308;
struct UnkLockOnState_lab6308;

struct UnkLockOnDelegate_lab6308 {
    void* object;
    void (*function)();
};

struct UnkLockOnStateCalls_lab6308 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void Enter(u32 previous_id);
    virtual void Exit(u32 next_id);
};

struct UnkLockOnMachineCalls_lab6308 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void OnEntered(UnkLockOnState_lab6308* previous, UnkLockOnState_lab6308* next);
    virtual void OnLeaving(UnkLockOnState_lab6308* current, UnkLockOnState_lab6308* next);
};

struct UnkLockOnState_lab6308 {
    void* vtable;
    UnkLockOnMachine_lab6308* machine;
    u32 id;
    u64 field_0x18;
    u64 field_0x20;
    u32 field_0x28;
    u32 field_0x2c;
    UnkLockOnDelegate_lab6308 field_0x30;
    UnkLockOnDelegate_lab6308 field_0x40;
    UnkLockOnDelegate_lab6308 field_0x50;
    u64 field_0x60;
    u64 field_0x68;
};
static_assert(sizeof(UnkLockOnState_lab6308) == 0x70, "layout");

struct UnkLockOnMachine_lab6308 {
    static const u32 kNoState = 0x7fffffff;

    void* vtable;
    void* owner;
    UnkLockOnState_lab6308* current;
    UnkLockOnState_lab6308* previous;
    base::UnkCountedArray<UnkLockOnState_lab6308*, 0x10> states;  // 0x20
    u32 pending;       // 0xa4
    bool changing;      // 0xa8
    bool field_0xa9;

    UnkLockOnMachine_lab6308() {
        vtable = g_unk_7101a95f80 + 0x10;
        owner = nullptr;
        current = nullptr;
        previous = nullptr;
        states.count = 0;
        pending = kNoState;
        changing = false;
        field_0xa9 = false;
    }

    // Registers `state` unless one with its id is registered already.
    void Add(UnkLockOnState_lab6308* state) {
        UnkLockOnState_lab6308** begin = states.begin();
        UnkLockOnState_lab6308** end = states.end();
        for (UnkLockOnState_lab6308** p = begin; p != end; ++p)
            if ((*p)->id == state->id)
                return;
        state->machine = this;
        *end = state;
        ++states.count;
    }

    // Leaves the current state for the registered one with `id`, unless it is current already.
    void ChangeState(u32 id) {
        if (current && current->id == id)
            return;
        UnkLockOnState_lab6308* next = FindStateById(states.begin(), states.count, id);
        if (!next)
            return;
        if (current) {
            reinterpret_cast<UnkLockOnStateCalls_lab6308*>(current)->Exit(id);
            reinterpret_cast<UnkLockOnMachineCalls_lab6308*>(this)->OnLeaving(current, next);
        }
        previous = current;
        current = next;
        reinterpret_cast<UnkLockOnStateCalls_lab6308*>(next)->Enter(previous ? previous->id : kNoState);
        reinterpret_cast<UnkLockOnMachineCalls_lab6308*>(this)->OnEntered(previous, next);
    }

    // Asks for state `id`; it is entered now unless a change is under way.
    void Request(u32 id) {
        pending = id;
        if (!changing) {
            ChangeState(pending);
            pending = kNoState;
        }
    }
};
static_assert(sizeof(UnkLockOnMachine_lab6308) == 0xb0, "layout");

struct UnkLockOnTarget_lab6308 {
    void* field_0x0;
    void* field_0x8;
    u32 field_0x10;
    bool field_0x14;
    bool field_0x15;

    UnkLockOnTarget_lab6308() : field_0x10(0), field_0x8(nullptr), field_0x0(nullptr), field_0x14(true),
                                field_0x15(false) {}
};

struct UnkLockOnMissile_lab6308 {
    void* vtable;
    u8 pad_0x8[0x448 - 0x8];
    u32 field_0x448;
    u8 pad_0x44c[0x620 - 0x44c];
    void* field_0x620;
    u8 pad_0x628[0x62c - 0x628];
    base::math::Vector3 field_0x62c;
    base::math::Vector3 field_0x638;
    base::math::Vector3 field_0x644;
    base::math::Vector3 field_0x650;
    u8 pad_0x65c[0x680 - 0x65c];
    UnkLockOnState_lab6308 states[2];  // 0x680
    UnkLockOnMachine_lab6308 machine;  // 0x760
    UnkLockOnTarget_lab6308 field_0x810;
    u8 pad_0x828[0x830 - 0x828];
    CRntVector<base::math::Vector3> positions;  // 0x830
    void* field_0x858;
    void* field_0x860;
    bool field_0x868;
    u8 pad_0x869[0x870 - 0x869];
    u8 path[0x132f8 - 0x870];  // built by fn_71002acfe4
    bool field_0x132f8;
};
static_assert(__builtin_offsetof(UnkLockOnMissile_lab6308, machine) == 0x760, "layout");
static_assert(__builtin_offsetof(UnkLockOnMissile_lab6308, positions) == 0x830, "layout");
static_assert(__builtin_offsetof(UnkLockOnMissile_lab6308, field_0x132f8) == 0x132f8, "layout");

static inline void SetZero(base::math::Vector3& v) {
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
}

static inline void InitState(UnkLockOnState_lab6308* state, u32 id) {
    state->machine = nullptr;
    state->id = id;
    state->field_0x18 = 0;
    state->field_0x20 = 0;
    state->field_0x28 = 2;
    state->field_0x2c = 1;
    state->vtable = g_unk_7101a95ed0 + 0x10;
    state->field_0x30 = {nullptr, nullptr};
    state->field_0x40 = {nullptr, nullptr};
    state->field_0x50 = {nullptr, nullptr};
    state->field_0x60 = 0;
    state->field_0x68 = 0;
}

static inline void Bind(UnkLockOnMissile_lab6308* self, UnkLockOnState_lab6308* state, void (*a)(), void (*b)(),
                        void (*c)()) {
    state->field_0x30 = {self, a};
    state->field_0x50 = {self, b};
    state->field_0x40 = {self, c};
}

void fn_7100ab6308(UnkMissileMovement* movement) {
    auto* self = reinterpret_cast<UnkLockOnMissile_lab6308*>(movement);
    fn_7100aba0c0(movement);
    self->vtable = g_unk_7101a95ac0 + 0x10;
    self->field_0x620 = nullptr;
    SetZero(self->field_0x62c);
    SetZero(self->field_0x638);
    SetZero(self->field_0x644);
    SetZero(self->field_0x650);
    InitState(&self->states[0], 1);
    InitState(&self->states[1], 2);
    new (&self->machine) UnkLockOnMachine_lab6308();
    new (&self->field_0x810) UnkLockOnTarget_lab6308();
    new (&self->positions) CRntVector<base::math::Vector3>(0xf);
    self->positions.Reserve(20);
    self->field_0x858 = nullptr;
    self->field_0x860 = nullptr;
    self->field_0x868 = false;
    fn_71002acfe4(self->path);
    self->field_0x132f8 = true;

    self->field_0x448 = 0x18;
    UnkLockOnMachine_lab6308* machine = &self->machine;
    machine->owner = self;
    machine->Add(&self->states[0]);
    machine->Add(&self->states[1]);
    Bind(self, &self->states[1], reinterpret_cast<void (*)()>(fn_7100ab9218),
         reinterpret_cast<void (*)()>(fn_7100ab929c), fn_7100ab9348);
    machine->Request(1);
}
