// Unit 1176 (near CCentralUnitComponent): on the first pass takes the handle built from +0x500 into the slot
// at +0x530; then, depending on the mode at +0x3f0, either listens to the door lock's list and opens the lock
// when the player is outside its bounds, or listens to the other list and asks for state 4.
// Names and layouts are placeholders.
#include "base/CountedRef.h"
#include "game/UnkGameManager.h"
#include "game/UnkStateMachineFind.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU367.h"
#include "game/UnkTU437.h"
#include "game/navmesh/SNavMeshPath.h"
#include "types.h"

#include <atomic>

struct UnkUnitState_l774d84 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    s32 id;
};
typedef UnkUnitState_l774d84* __attribute__((aligned(4))) UnkUnitStatePtr_l774d84;

struct UnkUnitMachine_l774d84 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkUnitState_l774d84* previous, UnkUnitState_l774d84* next);
    virtual void vf_0x28(UnkUnitState_l774d84* current, UnkUnitState_l774d84* next);
    u64 field_0x8;
    UnkUnitState_l774d84* current;
    UnkUnitState_l774d84* previous;
    u32 count;
    UnkUnitStatePtr_l774d84 states[16];
    s32 pending;
    bool busy;
};

struct UnkUnitTarget_l774d84 : base::RefCounted {
    std::atomic<UnkWeakTarget*> entity;
    UnkWeakTarget* Get() const { return entity.load(std::memory_order_relaxed); }
};

struct UnkUnitLock_l774d84 {
    u8 pad_0x0[0x7c8];
    u8 listeners[0x80];
    u8 doorListeners[8];
};

struct UnkPlayerInfo_l774d84 {
    u8 pad_0x0[0x7b9];
    u8 flag;
};

struct UnkPlayerView_l774d84 {
    u8 pad_0x0[0x200];
    UnkPlayerInfo_l774d84* info;
};

struct UnkUnit_l774d84 {
    u8 pad_0x0[0x30];
    UnkUnitMachine_l774d84 machine;
    u8 pad_0xe0[0x3f0 - 0xe0];
    s32 mode;
    u8 pad_0x3f4[0x500 - 0x3f4];
    u8 field_0x500[0x28];
    u32 state;
    u8 pad_0x52c[4];
    base::CountedRef target;
    u8 pad_0x538[0x720 - 0x538];
    UnkLinkList* listening;
    u8 pad_0x728[0x738 - 0x728];
    UnkLinkList* doorListening;
};
static_assert(__builtin_offsetof(UnkUnit_l774d84, machine) == 0x30, "layout");
static_assert(__builtin_offsetof(UnkUnit_l774d84, state) == 0x528, "layout");
static_assert(__builtin_offsetof(UnkUnit_l774d84, listening) == 0x720, "layout");
static_assert(__builtin_offsetof(UnkUnit_l774d84, doorListening) == 0x738, "layout");

static inline void RequestState_l774d84(UnkUnitMachine_l774d84* self, s32 id) {
    self->pending = id;
    if (self->busy)
        return;
    UnkUnitState_l774d84* current = self->current;
    if (!current || current->id != id) {
        if (UnkUnitState_l774d84* next = FindStateById(self->states, self->count, id)) {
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

void fn_7100774d84(UnkUnit_l774d84* self) {
    if (self->state == 1) {
        {
            base::UnkRefPtrMember handle = fn_7100353be8(self->field_0x500);
            fn_710031d208(&self->target, reinterpret_cast<base::CountedRef*>(&handle));
        }
        self->state = 2;
    }
    auto* target = static_cast<UnkUnitTarget_l774d84*>(self->target.ptr);
    if (!target || !target->Get())
        return;
    auto* lock = reinterpret_cast<UnkUnitLock_l774d84*>(fn_71002af860(target->Get()));
    if (!lock)
        return;
    if (self->mode == 2) {
        if (self->doorListening) {
            fn_71002aeb9c(self->doorListening, &self->doorListening);
            self->doorListening = nullptr;
        }
        self->doorListening = reinterpret_cast<UnkLinkList*>(lock->doorListeners);
        fn_71002af070(self->doorListening, &self->doorListening);
        if (!IsPlayerOutsideDoorBounds(reinterpret_cast<UnkDoorLife*>(lock)))
            return;
        UnkManager* manager = g_unk_7101d47360;
        if (!manager) {
            manager = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
            fn_7100ee1f34(manager);
            g_unk_7101d47360 = manager;
        }
        if (fn_7100eef684(reinterpret_cast<char*>(manager)))
            return;
        fn_71008d498c(reinterpret_cast<UnkDoorLife_b44a2*>(lock), 0, 1, 0);
        return;
    }
    UnkPlayerView_l774d84* player = reinterpret_cast<UnkPlayerView_l774d84*>(fn_7100dec788(g_unk_7101d47310));
    if (!player || !player->info || player->info->flag)
        return;
    RequestState_l774d84(&self->machine, 4);
    if (self->listening) {
        fn_71002aeb9c(self->listening, &self->listening);
        self->listening = nullptr;
    }
    self->listening = reinterpret_cast<UnkLinkList*>(lock->listeners);
    fn_71002af070(self->listening, &self->listening);
}
