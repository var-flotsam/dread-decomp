// Unit 1176 (near CCentralUnitComponent): runs the base step, then on the first pass takes the handle built from
// +0x500 into the slot at +0x530; depending on the mode flags it either listens to the door lock's list and
// opens the lock when the player is outside its bounds, or listens to the other list and asks for state 4.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/StateMachine.h"
#include "game/CBossAIComponent.h"
#include "game/UnkGameManager.h"
#include "base/UnkCountedArray.h"
#include "game/UnkObject_7100774b24.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1176.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU367.h"
#include "game/UnkTU437.h"
#include "game/navmesh/SNavMeshPath.h"
#include "types.h"

#include <atomic>

struct UnkUnitTarget_l774b24 : base::RefCounted {
    std::atomic<UnkWeakTarget*> entity;
    UnkWeakTarget* Get() const { return entity.load(std::memory_order_relaxed); }
};

struct UnkUnitLock_l774b24 {
    u8 pad_0x0[0x7c8];
    u8 listeners[0x80];
    u8 doorListeners[8];
};

struct UnkPlayerInfo_l774b24 {
    u8 pad_0x0[0x7b9];
    u8 flag;
};

struct UnkPlayerView_l774b24 {
    u8 pad_0x0[0x200];
    UnkPlayerInfo_l774b24* info;
};

struct UnkModeFlagsView_l774b24 {
    u8 pad_0x0[0xb8];
    u8 flag;
};

static inline void RequestState_l774b24(base::StateMachine* self, s32 id) {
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

struct UnkUnit_l774b24;

void fn_7100774b24(UnkUnit_l774b24* self_) {
    auto* self = reinterpret_cast<UnkObject_7100774b24*>(self_);
    fn_71007717c0(reinterpret_cast<UnkCentralUnit_b49*>(self));
    if (self->field_0x528 == 1) {
        {
            base::UnkRefPtrMember handle = fn_7100353be8(self->field_0x500);
            fn_710031d208(&self->field_0x530, reinterpret_cast<base::CountedRef*>(&handle));
        }
        self->field_0x528 = 2;
    }
    auto* target = static_cast<UnkUnitTarget_l774b24*>(self->field_0x530.ptr);
    if (!target || !target->Get())
        return;
    auto* lock = reinterpret_cast<UnkUnitLock_l774b24*>(fn_71002af860(target->Get()));
    if (!lock)
        return;
    if (!reinterpret_cast<UnkModeFlagsView_l774b24*>(g_unk_71726bc570)->flag && (u32)(self->field_0x3f0 - 1) <= 1) {
        UnkLinkList** slot = &self->field_0x738;
        if (*slot) {
            fn_71002aeb9c(*slot, slot);
            *slot = nullptr;
        }
        UnkLinkList* list = reinterpret_cast<UnkLinkList*>(lock->doorListeners);
        *slot = list;
        fn_71002af070(list, slot);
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
    UnkPlayerView_l774b24* player = reinterpret_cast<UnkPlayerView_l774b24*>(fn_7100dec788(g_unk_7101d47310));
    if (!player || !player->info || player->info->flag)
        return;
    RequestState_l774b24(&self->machine, 4);
    UnkLinkList** slot = &self->field_0x720;
    if (*slot) {
        fn_71002aeb9c(*slot, slot);
        *slot = nullptr;
    }
    UnkLinkList* list = reinterpret_cast<UnkLinkList*>(lock->listeners);
    *slot = list;
    fn_71002af070(list, slot);
}
