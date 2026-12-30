// Unit 1176 (near CCentralUnitComponent): on the first pass takes the handle built from +0x500 into the slot
// at +0x530; then, depending on the mode at +0x3f0, either listens to the door lock's list and opens the lock
// when the player is outside its bounds, or listens to the other list and asks for state 4.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/StateMachine.h"
#include "game/UnkGameManager.h"
#include "base/UnkCountedArray.h"
#include "game/UnkObject_7100774b24.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU367.h"
#include "game/UnkTU437.h"
#include "game/navmesh/SNavMeshPath.h"
#include "types.h"

#include <atomic>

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

static inline void RequestState_l774d84(base::StateMachine* self, s32 id) {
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

struct UnkUnit_l774d84;

void fn_7100774d84(UnkUnit_l774d84* self_) {
    auto* self = reinterpret_cast<UnkObject_7100774b24*>(self_);
    if (self->field_0x528 == 1) {
        {
            base::UnkRefPtrMember handle = fn_7100353be8(self->field_0x500);
            fn_710031d208(&self->field_0x530, reinterpret_cast<base::CountedRef*>(&handle));
        }
        self->field_0x528 = 2;
    }
    auto* target = static_cast<UnkUnitTarget_l774d84*>(self->field_0x530.ptr);
    if (!target || !target->Get())
        return;
    auto* lock = reinterpret_cast<UnkUnitLock_l774d84*>(fn_71002af860(target->Get()));
    if (!lock)
        return;
    if (self->field_0x3f0 == 2) {
        if (self->field_0x738) {
            fn_71002aeb9c(self->field_0x738, &self->field_0x738);
            self->field_0x738 = nullptr;
        }
        self->field_0x738 = reinterpret_cast<UnkLinkList*>(lock->doorListeners);
        fn_71002af070(self->field_0x738, &self->field_0x738);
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
    if (self->field_0x720) {
        fn_71002aeb9c(self->field_0x720, &self->field_0x720);
        self->field_0x720 = nullptr;
    }
    self->field_0x720 = reinterpret_cast<UnkLinkList*>(lock->listeners);
    fn_71002af070(self->field_0x720, &self->field_0x720);
}
