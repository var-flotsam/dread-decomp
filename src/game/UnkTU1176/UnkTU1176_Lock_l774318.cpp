// Unit 1176 (near CCentralUnitComponent): on the first pass takes the handle built from +0x500 into the
// slot at +0x530; when that handle's target is `entity` and its door lock is in state 2, listens to the
// lock's list and asks the state machine at +0x30 for state 4 (none is 8).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/StateMachine.h"
#include "base/UnkCountedArray.h"
#include "game/UnkTU367.h"
#include "game/UnkTU437.h"
#include "game/navmesh/SNavMeshPath.h"
#include "types.h"

#include <atomic>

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
    base::StateMachine machine;
    u8 pad_0xe0[0x500 - 0xe0];
    u8 field_0x500[0x28];
    u32 state;
    u8 pad_0x52c[4];
    base::CountedRef target;
    u8 pad_0x538[0x720 - 0x538];
    UnkLinkList* listening;
};
static_assert(__builtin_offsetof(UnkUnit_l774318, machine) == 0x30, "layout");
static_assert(__builtin_offsetof(UnkUnit_l774318, state) == 0x528, "layout");
static_assert(__builtin_offsetof(UnkUnit_l774318, listening) == 0x720, "layout");
static_assert(__builtin_offsetof(UnkUnitLock_l774318, listeners) == 0x7c8, "layout");

static inline void RequestState_l774318(base::StateMachine* self, s32 id) {
    self->pending = id;
    if (self->updating)
        return;
    base::State* current = self->current;
    if (!current || current->id != id) {
        base::State** slot;
        if (base::State* next = base::FindStateSlot(self->states, self->count, id, slot) ? *slot : nullptr) {
            if (current) {
                current->OnLeave(id);
                self->OnLeft(self->current, next);
            }
            self->previous = self->current;
            self->current = next;
            next->OnEnter(self->previous ? self->previous->id : 8);
            self->OnEntered(self->previous, next);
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
