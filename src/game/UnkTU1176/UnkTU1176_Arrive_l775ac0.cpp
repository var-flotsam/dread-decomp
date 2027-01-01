// Unit 1176 (near CCentralUnitComponent): after the base step, moves the owner's actor to the first handle's
// position and angles (switching it off meanwhile if it was on), tells the owner's Emmy AI component, locks
// the doors the first list names, wakes the entities the second list names, re-registers the unit with the
// sub-area manager's deferred set and, for event 5 outside modes 1 and 2, runs the follow-up step.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/DeferredSet.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkSubAreaMgr_b190.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1176.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU341.h"
#include "game/UnkTU367.h"
#include "game/UnkTU437.h"
#include "game/UnkTU811.h"
#include "game/UnkXformNode.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkTargetNode_l775ac0 {
    u8 pad_0x0[0x38];
    Transform xform;
};

struct UnkTargetRef_l775ac0 : base::RefCounted {
    UnkTargetNode_l775ac0* field_0x10;
};

struct UnkListRef_l775ac0 : base::RefCounted {
    void* field_0x10;
};

struct UnkOwnerActor_l775ac0 {
    u8 pad_0x0[0x1b4];
    bool field_0x1b4;
    u8 pad_0x1b5[0x240 - 0x1b5];
    base::reflection::ReflectedObject* component;
};

struct UnkOwnerLink_l775ac0 {
    u8 pad_0x0[0x10];
    UnkOwnerActor_l775ac0* actor;
};

struct UnkListItem_l775ac0 {
    u8 pad_0x0[8];
    u8 field_0x8[0x28];
    u32 state;
    u8 pad_0x34[4];
    base::CountedRef ref;
};
static_assert(sizeof(UnkListItem_l775ac0) == 0x40, "layout");

struct UnkUnit_l775ac0 {
    u8 pad_0x0[0x3f0];
    s32 mode;
    u8 pad_0x3f4[0x640 - 0x3f4];
    UnkListItem_l775ac0* doors;
    u32 doorCount;
    u8 pad_0x64c[0x670 - 0x64c];
    u8 field_0x670[0x28];
    u32 state;
    u8 pad_0x69c[4];
    base::CountedRef target;
    UnkListItem_l775ac0* entities;
    u32 entityCount;
    u8 pad_0x6b4[0x6d8 - 0x6b4];
    UnkOwnerLink_l775ac0* owner;
    u8 pad_0x6e0[0x7e0 - 0x6e0];
    base::DeferredSet<void>* registered;
};
static_assert(__builtin_offsetof(UnkUnit_l775ac0, doors) == 0x640, "layout");
static_assert(__builtin_offsetof(UnkUnit_l775ac0, state) == 0x698, "layout");
static_assert(__builtin_offsetof(UnkUnit_l775ac0, target) == 0x6a0, "layout");
static_assert(__builtin_offsetof(UnkUnit_l775ac0, entities) == 0x6a8, "layout");
static_assert(__builtin_offsetof(UnkUnit_l775ac0, owner) == 0x6d8, "layout");
static_assert(__builtin_offsetof(UnkUnit_l775ac0, registered) == 0x7e0, "layout");

static inline UnkOwnerActor_l775ac0* OwnerActor_l775ac0(UnkUnit_l775ac0* self) {
    return self->owner ? self->owner->actor : nullptr;
}

static inline void TakeTarget_l775ac0(UnkUnit_l775ac0* self) {
    if (self->state == 1) {
        {
            UnkRefPtr ref = fn_710023b580(self->field_0x670);
            fn_7100234f78(&self->target, reinterpret_cast<const base::CountedRef*>(&ref));
        }
        self->state = 2;
    }
}

// Slot 0xd0 and 0xd8 of the actor's table: place it, rotate it.
static inline void ActorPlace_l775ac0(UnkOwnerActor_l775ac0* actor, base::math::Vector3* v) {
    typedef void (*Fn)(void*, base::math::Vector3*, bool);
    (*reinterpret_cast<Fn**>(actor))[0xd0 / 8](actor, v, true);
}

static inline void ActorRotate_l775ac0(UnkOwnerActor_l775ac0* actor, base::math::Vector3* v) {
    typedef void (*Fn)(void*, base::math::Vector3*, bool);
    (*reinterpret_cast<Fn**>(actor))[0xd8 / 8](actor, v, true);
}

// Requests a nonforced lock without storing NextState, taking the id by value.
static inline void LockDoor_l775ac0(UnkDoorLock* lock, base::global::CStrId id) {
    fn_71008d586c(lock, false, false, &id);
}

void fn_7100775ac0(UnkCentralUnit_b49* unit, s32 event) {
    UnkUnit_l775ac0* self = reinterpret_cast<UnkUnit_l775ac0*>(unit);
    fn_71007717c0(unit);
    if (self->owner && self->owner->actor) {
        TakeTarget_l775ac0(self);
        auto* held = static_cast<UnkTargetRef_l775ac0*>(self->target.ptr);
        if (held && held->field_0x10) {
            bool wasOn = OwnerActor_l775ac0(self)->field_0x1b4;
            fn_7100232864(reinterpret_cast<UnkEntityState*>(OwnerActor_l775ac0(self)), false);
            UnkOwnerActor_l775ac0* actor = OwnerActor_l775ac0(self);
            TakeTarget_l775ac0(self);
            held = static_cast<UnkTargetRef_l775ac0*>(self->target.ptr);
            {
            base::math::Vector3 position = held->field_0x10->xform.GetTranslation();
            ActorPlace_l775ac0(actor, &position);
            }
            actor = OwnerActor_l775ac0(self);
            TakeTarget_l775ac0(self);
            held = static_cast<UnkTargetRef_l775ac0*>(self->target.ptr);
            UnkTargetNode_l775ac0* node = held ? held->field_0x10 : nullptr;
            {
            base::math::Vector3 angle = node->xform.GetAngle();
            ActorRotate_l775ac0(actor, &angle);
            }
            if (wasOn)
                fn_7100232864(reinterpret_cast<UnkEntityState*>(OwnerActor_l775ac0(self)), true);
        }
        base::reflection::ReflectedObject* component = self->owner->actor->component;
        if (component && fn_710009d50c(component->refl_GetDynamicClass(), fn_710053b934())) {
            fn_7100541e34(reinterpret_cast<char*>(component), false);
            if (self->mode == 1) {
                fn_7100541e34(reinterpret_cast<char*>(component), false);
                fn_7100541690(reinterpret_cast<char*>(component), true);
            }
        }
    }
    if (self->mode != 1) {
        UnkListItem_l775ac0* end = self->doors + self->doorCount;
        for (UnkListItem_l775ac0* item = self->doors; item != end; ++item) {
            if (item->state == 1) {
                {
                    base::UnkRefPtrMember handle = fn_7100353be8(item->field_0x8);
                    fn_710031d208(&item->ref, reinterpret_cast<base::CountedRef*>(&handle));
                }
                item->state = 2;
            }
            auto* handle = static_cast<UnkListRef_l775ac0*>(item->ref.ptr);
            if (handle && handle->field_0x10) {
                if (UnkDoorLock* lock = fn_71002af860(reinterpret_cast<UnkWeakTarget*>(handle->field_0x10)))
                    LockDoor_l775ac0(lock, g_empty_str_id);
            }
        }
    }
    {
        UnkListItem_l775ac0* end = self->entities + self->entityCount;
        for (UnkListItem_l775ac0* item = self->entities; item != end; ++item) {
            if (item->state == 1) {
                {
                    UnkRefPtr ref = fn_710023b580(item->field_0x8);
                    fn_7100234f78(&item->ref, reinterpret_cast<const base::CountedRef*>(&ref));
                }
                item->state = 2;
            }
            auto* handle = static_cast<UnkListRef_l775ac0*>(item->ref.ptr);
            if (handle && handle->field_0x10)
                fn_7100232864(reinterpret_cast<UnkEntityState*>(handle->field_0x10), false);
        }
    }
    base::DeferredSet<void>** slot = &self->registered;
    void* manager = g_unk_7101d47360;
    if (!manager) {
        manager = AllocateObject(0xae8, 0x3f);
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = static_cast<UnkManager*>(manager);
    }
    if (*slot) {
        fn_71004f3ea4(*slot, slot);
        *slot = nullptr;
    }
    base::DeferredSet<void>* set =
        reinterpret_cast<base::DeferredSet<void>*>(&static_cast<UnkSubAreaMgr_b190*>(manager)->field_0x88);
    *slot = set;
    fn_71004f3cf0(set, slot);
    if (event == 5 && static_cast<u32>(self->mode - 1) >= 2)
        fn_71007754b8(unit);
}
