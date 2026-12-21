// Unit 1176 (near CCentralUnitComponent): runs the base step, then on the first pass takes the handle built from
// +0x500 into the slot at +0x530; depending on the mode flags it either listens to the door lock's list and
// opens the lock when the player is outside its bounds, or listens to the other list and asks for state 4.
// Names and layouts are placeholders.
#include "base/CountedRef.h"
#include "game/CBossAIComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkStateMachineFind.h"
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

struct UnkUnitState_l774b24 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    s32 id;
};
typedef UnkUnitState_l774b24* __attribute__((aligned(4))) UnkUnitStatePtr_l774b24;

struct UnkUnitMachine_l774b24 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkUnitState_l774b24* previous, UnkUnitState_l774b24* next);
    virtual void vf_0x28(UnkUnitState_l774b24* current, UnkUnitState_l774b24* next);
    u64 field_0x8;
    UnkUnitState_l774b24* current;
    UnkUnitState_l774b24* previous;
    u32 count;
    UnkUnitStatePtr_l774b24 states[16];
    s32 pending;
    bool busy;
};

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

struct UnkUnit_l774b24 {
    u8 pad_0x0[0x30];
    UnkUnitMachine_l774b24 machine;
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
static_assert(__builtin_offsetof(UnkUnit_l774b24, machine) == 0x30, "layout");
static_assert(__builtin_offsetof(UnkUnit_l774b24, state) == 0x528, "layout");
static_assert(__builtin_offsetof(UnkUnit_l774b24, listening) == 0x720, "layout");
static_assert(__builtin_offsetof(UnkUnit_l774b24, doorListening) == 0x738, "layout");

static inline void RequestState_l774b24(UnkUnitMachine_l774b24* self, s32 id) {
    self->pending = id;
    if (self->busy)
        return;
    UnkUnitState_l774b24* current = self->current;
    if (!current || current->id != id) {
        if (UnkUnitState_l774b24* next = FindStateById(self->states, self->count, id)) {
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

void fn_7100774b24(UnkUnit_l774b24* self) {
    fn_71007717c0(reinterpret_cast<UnkCentralUnit_b49*>(self));
    if (self->state == 1) {
        {
            base::UnkRefPtrMember handle = fn_7100353be8(self->field_0x500);
            fn_710031d208(&self->target, reinterpret_cast<base::CountedRef*>(&handle));
        }
        self->state = 2;
    }
    auto* target = static_cast<UnkUnitTarget_l774b24*>(self->target.ptr);
    if (!target || !target->Get())
        return;
    auto* lock = reinterpret_cast<UnkUnitLock_l774b24*>(fn_71002af860(target->Get()));
    if (!lock)
        return;
    if (!reinterpret_cast<UnkModeFlagsView_l774b24*>(g_unk_71726bc570)->flag && (u32)(self->mode - 1) <= 1) {
        UnkLinkList** slot = &self->doorListening;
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
    UnkLinkList** slot = &self->listening;
    if (*slot) {
        fn_71002aeb9c(*slot, slot);
        *slot = nullptr;
    }
    UnkLinkList* list = reinterpret_cast<UnkLinkList*>(lock->listeners);
    *slot = list;
    fn_71002af070(list, slot);
}
