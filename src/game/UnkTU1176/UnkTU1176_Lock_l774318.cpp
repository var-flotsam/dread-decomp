// Unit 1176 (near CCentralUnitComponent): on the first pass takes the handle built from +0x500 into the
// slot at +0x530; when that handle's target is `entity` and its door lock is in state 2, listens to the
// lock's list and asks the state machine at +0x30 for state 4 (none is 8). Names and layouts are placeholders.
#include "base/CountedRef.h"
#include "game/UnkStateMachineFind.h"
#include "game/UnkTU367.h"
#include "game/UnkTU437.h"
#include "game/navmesh/SNavMeshPath.h"
#include "types.h"

#include <atomic>

struct UnkUnitState_l774318 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    s32 id;
};
typedef UnkUnitState_l774318* __attribute__((aligned(4))) UnkUnitStatePtr_l774318;

struct UnkUnitMachine_l774318 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkUnitState_l774318* previous, UnkUnitState_l774318* next);
    virtual void vf_0x28(UnkUnitState_l774318* current, UnkUnitState_l774318* next);
    u64 field_0x8;
    UnkUnitState_l774318* current;
    UnkUnitState_l774318* previous;
    u32 count;
    UnkUnitStatePtr_l774318 states[16];
    s32 pending;
    bool busy;
};

// The slot's weak handle (base::RefCounted's layout); its entity is at +0x10, cleared from elsewhere
// when the entity goes away, so each read loads it again.
struct UnkUnitTarget_l774318 : base::RefCounted {
    std::atomic<UnkWeakTarget*> entity;
    UnkWeakTarget* Get() const { return entity.load(std::memory_order_relaxed); }
};

struct UnkLockMode_l774318 {
    u8 pad_0x0[0x10];
    s32 mode;
};

// What fn_71002af860 returns, as this function reads it.
struct UnkUnitLock_l774318 {
    u8 pad_0x0[0x430];
    UnkLockMode_l774318* field_0x430;
    u8 pad_0x438[0x7c8 - 0x438];
    u8 listeners[8];
};

struct UnkUnit_l774318 {
    u8 pad_0x0[0x30];
    UnkUnitMachine_l774318 machine;
    u8 pad_0xe0[0x500 - 0xe0];
    u8 field_0x500[0x28];
    u32 state;
    u8 pad_0x52c[4];
    base::CountedRef target;
    u8 pad_0x538[0x720 - 0x538];
    UnkLinkList* listening;
};
static_assert(__builtin_offsetof(UnkUnit_l774318, machine) == 0x30, "layout");
static_assert(__builtin_offsetof(UnkUnitMachine_l774318, pending) == 0xa4, "layout");
static_assert(__builtin_offsetof(UnkUnit_l774318, state) == 0x528, "layout");
static_assert(__builtin_offsetof(UnkUnit_l774318, listening) == 0x720, "layout");
static_assert(__builtin_offsetof(UnkUnitLock_l774318, listeners) == 0x7c8, "layout");

static inline void RequestState_l774318(UnkUnitMachine_l774318* self, s32 id) {
    self->pending = id;
    if (self->busy)
        return;
    UnkUnitState_l774318* current = self->current;
    if (!current || current->id != id) {
        if (UnkUnitState_l774318* next = FindStateById(self->states, self->count, id)) {
            if (current) {
                current->vf_0x18(id);
                self->vf_0x28(self->current, next);
            }
            self->previous = self->current;
            self->current = next;
            next->vf_0x10(self->previous ? self->previous->id : 8);
            self->vf_0x20(self->previous, next);
        }
    }
    self->pending = 8;
}

u32 fn_7100774318(UnkUnit_l774318* self, UnkWeakTarget* entity) {
    if (self->state == 1) {
        {
            base::UnkRefPtrMember handle = fn_7100353be8(self->field_0x500);
            fn_710031d208(&self->target, reinterpret_cast<base::CountedRef*>(&handle));
        }
        self->state = 2;
    }
    auto* target = static_cast<UnkUnitTarget_l774318*>(self->target.ptr);
    if (target && target->Get() && target->Get() == entity) {
        auto* lock = reinterpret_cast<UnkUnitLock_l774318*>(fn_71002af860(target->Get()));
        if (lock && lock->field_0x430 && lock->field_0x430->mode == 2) {
            if (self->listening) {
                fn_71002aeb9c(self->listening, &self->listening);
                self->listening = nullptr;
            }
            UnkLinkList* list = reinterpret_cast<UnkLinkList*>(lock->listeners);
            self->listening = list;
            fn_71002af070(list, &self->listening);
            RequestState_l774318(&self->machine, 4);
        }
    }
    return 1;
}
