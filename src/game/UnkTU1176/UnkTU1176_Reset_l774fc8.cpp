// Unit 1176 (near CCentralUnitComponent): after the base step clears the counter at +0x788, turns the first
// target's part on, takes the second target's weak handle into +0x700, hands the third target's door lock to the
// owner's component when that is a CEmmyAIComponent, refreshes the owner's state and the map, and asks the state
// machine for state 5 when the mode is 1. Names and layouts are placeholders.
#include "base/CountedRef.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAISmartObjectComponent.h"
#include "game/CActorComponent.h"
#include "game/UnkStateMachineFind.h"
#include "game/UnkTU1176.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU2704.h"
#include "game/UnkTU341.h"
#include "game/UnkTU367.h"
#include "game/UnkTU437.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

#include <atomic>

struct UnkMinimapOwner;
void fn_7100e9d4d0(UnkMinimapOwner* self);

struct UnkUnitState_l774fc8 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    s32 id;
};
typedef UnkUnitState_l774fc8* __attribute__((aligned(4))) UnkUnitStatePtr_l774fc8;

struct UnkUnitMachine_l774fc8 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkUnitState_l774fc8* previous, UnkUnitState_l774fc8* next);
    virtual void vf_0x28(UnkUnitState_l774fc8* current, UnkUnitState_l774fc8* next);
    u64 field_0x8;
    UnkUnitState_l774fc8* current;
    UnkUnitState_l774fc8* previous;
    u32 count;
    UnkUnitStatePtr_l774fc8 states[16];
    s32 pending;
    bool busy;
};

// The part is cleared from elsewhere, so each read loads it again.
struct UnkEntity_l774fc8 {
    u8 pad_0x0[0x240];
    std::atomic<UnkStruct_710024fa0c*> part;
};

struct UnkUnitTarget_l774fc8 : base::RefCounted {
    std::atomic<UnkEntity_l774fc8*> entity;
    UnkEntity_l774fc8* Get() const { return entity.load(std::memory_order_relaxed); }
};

struct UnkOwnerActor_l774fc8 {
    u8 pad_0x0[0x1b4];
    bool field_0x1b4;
    u8 pad_0x1b5[0x240 - 0x1b5];
    base::reflection::ReflectedObject* component;
};

struct UnkOwnerLink_l774fc8 {
    u8 pad_0x0[0x10];
    UnkOwnerActor_l774fc8* actor;
};

struct UnkNamed_l774fc8 {
    u8 pad_0x0[0x30];
    base::global::CStrId name;
};

struct UnkUnit_l774fc8 {
    u8 pad_0x0[0x18];
    UnkNamed_l774fc8* named;
    u8 pad_0x20[0x30 - 0x20];
    UnkUnitMachine_l774fc8 machine;
    u8 pad_0xe0[0x3f0 - 0xe0];
    s32 mode;
    u8 pad_0x3f4[0x400 - 0x3f4];
    u8 field_0x400[0x28];
    u32 state2;
    u8 pad_0x42c[4];
    base::CountedRef target2;
    u8 pad_0x438[0x440 - 0x438];
    u8 field_0x440[0x28];
    u32 state3;
    u8 pad_0x46c[4];
    base::CountedRef target3;
    u8 pad_0x478[0x500 - 0x478];
    u8 field_0x500[0x28];
    u32 state;
    u8 pad_0x52c[4];
    base::CountedRef target;
    u8 pad_0x538[0x6d8 - 0x538];
    UnkOwnerLink_l774fc8* owner;
    u8 pad_0x6e0[0x700 - 0x6e0];
    WeakHandle* handle;
    u8 pad_0x708[0x788 - 0x708];
    u32 counter;
};
static_assert(__builtin_offsetof(UnkUnit_l774fc8, machine) == 0x30, "layout");
static_assert(__builtin_offsetof(UnkUnit_l774fc8, state2) == 0x428, "layout");
static_assert(__builtin_offsetof(UnkUnit_l774fc8, target2) == 0x430, "layout");
static_assert(__builtin_offsetof(UnkUnit_l774fc8, state3) == 0x468, "layout");
static_assert(__builtin_offsetof(UnkUnit_l774fc8, target3) == 0x470, "layout");
static_assert(__builtin_offsetof(UnkUnit_l774fc8, state) == 0x528, "layout");
static_assert(__builtin_offsetof(UnkUnit_l774fc8, target) == 0x530, "layout");
static_assert(__builtin_offsetof(UnkUnit_l774fc8, owner) == 0x6d8, "layout");
static_assert(__builtin_offsetof(UnkUnit_l774fc8, handle) == 0x700, "layout");
static_assert(__builtin_offsetof(UnkUnit_l774fc8, counter) == 0x788, "layout");

static inline void RequestState_l774fc8(UnkUnitMachine_l774fc8* self, s32 id) {
    self->pending = id;
    if (self->busy)
        return;
    UnkUnitState_l774fc8* current = self->current;
    if (!current || current->id != id) {
        if (UnkUnitState_l774fc8* next = FindStateById(self->states, self->count, id)) {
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


static inline void TakeFirst_l774fc8(UnkUnit_l774fc8* self) {
    if (self->state3 == 1) {
        {
            base::UnkRefPtrMember handle = fn_7100353be8(self->field_0x440);
            fn_710031d208(&self->target3, reinterpret_cast<base::CountedRef*>(&handle));
        }
        self->state3 = 2;
    }
}

static inline void TakeSecond_l774fc8(UnkUnit_l774fc8* self) {
    if (self->state2 == 1) {
        {
            base::UnkRefPtrMember handle = fn_7100353be8(self->field_0x400);
            fn_710031d208(&self->target2, reinterpret_cast<base::CountedRef*>(&handle));
        }
        self->state2 = 2;
    }
}

static inline void TakeThird_l774fc8(UnkUnit_l774fc8* self) {
    if (self->state == 1) {
        {
            base::UnkRefPtrMember handle = fn_7100353be8(self->field_0x500);
            fn_710031d208(&self->target, reinterpret_cast<base::CountedRef*>(&handle));
        }
        self->state = 2;
    }
}

// Slot 0x100 of the component's table (0x800 bytes in).
static inline void Notify_l774fc8(base::reflection::ReflectedObject* component, void* lock) {
    typedef void (*Fn)(void*, void*);
    (*reinterpret_cast<Fn**>(component))[0x800 / 8](component, lock);
}

void fn_7100774fc8(UnkUnit_l774fc8* self) {
    fn_71007717c0(reinterpret_cast<UnkCentralUnit_b49*>(self));
    self->counter = 0;
    TakeFirst_l774fc8(self);
    if (auto* target3 = static_cast<UnkUnitTarget_l774fc8*>(self->target3.ptr)) {
        if (UnkEntity_l774fc8* entity = target3->Get()) {
            if (entity->part.load(std::memory_order_relaxed))
                fn_710024fa0c(entity->part.load(std::memory_order_relaxed), true);
        }
    }
    TakeSecond_l774fc8(self);
    auto* target2 = static_cast<UnkUnitTarget_l774fc8*>(self->target2.ptr);
    if (target2 && target2->Get()) {
        if (auto* spawn = fn_7100360044(target2->Get())) {
            fn_71011269c0(reinterpret_cast<CSpawnPointComponent*>(spawn));
            typedef UnkWeakTarget* (*Fn)(UnkObj_7101129240*, bool);
            if (UnkWeakTarget* object = reinterpret_cast<Fn>(fn_7101129b08)(reinterpret_cast<UnkObj_7101129240*>(spawn), false))
                AssignRef(&self->handle, fn_7100d78378(object));
        }
    }
    TakeThird_l774fc8(self);
    auto* target = static_cast<UnkUnitTarget_l774fc8*>(self->target.ptr);
    if (target && target->Get()) {
        void* lock = fn_71002af860(reinterpret_cast<UnkWeakTarget*>(target->Get()));
        if (lock && self->owner && self->owner->actor) {
            base::reflection::ReflectedObject* component = self->owner->actor->component;
            if (component && fn_710009d50c(component->refl_GetDynamicClass(), fn_710053b934()))
                Notify_l774fc8(component, lock);
        }
    }
    if (self->owner && self->owner->actor && self->owner->actor->field_0x1b4) {
        if (!fn_7100d7bea0(reinterpret_cast<UnkActor*>(self->owner->actor), true))
            fn_7100232864(reinterpret_cast<UnkEntityState*>(self->owner ? self->owner->actor : nullptr), false);
    }
    fn_7100e8f9a0(reinterpret_cast<char*>(fn_7100e8d8b0()), false, &self->named->name);
    if (self->mode != 1)
        fn_7100e9d4d0(reinterpret_cast<UnkMinimapOwner*>(fn_7100e8d8b0()));
    if (self->mode == 1)
        RequestState_l774fc8(&self->machine, 5);
}
