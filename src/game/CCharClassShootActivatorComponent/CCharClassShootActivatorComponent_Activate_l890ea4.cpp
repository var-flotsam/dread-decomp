// CCharClassShootActivatorComponent unit: the activator's step that reads its flag from the blackboard and, when it
// is set, activates everything it is linked to (0x7100890ea4), and the activation itself (0x71008910a0): of the linked
// entities an activation id names, or of all of them. Both are here because the first one's code relies on the second
// one's body (it keeps the id over the call).
// One fixed id only tells the component's own linked actor to play a timeline; any other raises the targets of
// the first list to one and drops those of the second to zero.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/UnkDestructors.h"
#include "base/global/CStrId.h"
#include "game/CBlackboard.h"
#include "game/CCharClassShootActivatorComponent.h"
#include "game/CItemLifeComponent.h"
#include "game/CPullOffGrapplePointComponent.h"
#include "game/CScenario.h"
#include "game/UnkGameManager.h"
#include "game/UnkTUProperty.h"
#include "game/UnkTU437.h"
#include "game/UnkTimelineComponent.h"
#include "types.h"

using base::global::CStrId;

extern u64 g_unk_710164aed0;
extern const u64 g_unk_710164aef0;

struct UnkLinkedActorRef_l8910a0 : base::RefCounted {
    void* actor;  // 0x10
};

// A link to an actor, its handle fetched from `source` on first use.
struct UnkActorLink_l8910a0 {
    enum State : s32 {
        kPending = 1,
        kFetched = 2,
    };

    u8 pad_0x0[0x8];
    u8 source[0x28];  // 0x8
    s32 state;        // 0x30
    u8 pad_0x34[0x4];
    base::CountedRef handle;  // 0x38

    void* Actor() {
        if (state == kPending) {
            {
                base::UnkRefPtrMember fetched = fn_7100353be8(source);
                fn_710031d208(&handle, reinterpret_cast<const base::CountedRef*>(&fetched));
            }
            state = kFetched;
        }
        if (base::RefCounted* ref = handle.ptr)
            return static_cast<UnkLinkedActorRef_l8910a0*>(ref)->actor;
        return nullptr;
    }
};

// A linked entity and the activation id it answers to.
struct UnkActivatableEntry_l8910a0 {
    UnkActorLink_l8910a0 link;
    CStrId id;  // 0x40
};
static_assert(sizeof(UnkActivatableEntry_l8910a0) == 0x48, "UnkActivatableEntry layout");

struct UnkActivatableEntries_l8910a0 {
    UnkActivatableEntry_l8910a0* data;
    u32 count;  // 0x8

    UnkActivatableEntry_l8910a0& At(u32 index) {
        return *reinterpret_cast<UnkActivatableEntry_l8910a0*>(fn_7100892528(this, index));
    }
};

// What a linked actor is activated through (fn_710082e510).
struct UnkActivationTarget_l8910a0 {
    void** vtable;

    void vf_0x168(f32 value) {
        reinterpret_cast<void (*)(UnkActivationTarget_l8910a0*, f32)>(vtable[0x168 / 8])(this, value);
    }
    void vf_0x170(f32 value) {
        reinterpret_cast<void (*)(UnkActivationTarget_l8910a0*, f32)>(vtable[0x170 / 8])(this, value);
    }
};

struct UnkShootActivatorValue_b48 {
    CStrId id;
    u64 field_0x8;
};

struct UnkActivator_l8910a0 {
    u8 pad_0x0[0x488];
    UnkShootActivatorValue_b48* values;  // 0x488
    u64* keys;                           // 0x490
    u32 count;                           // 0x498
    u8 pad_0x49c[0x4b0 - 0x49c];
    f32 duration;  // 0x4b0
    u8 pad_0x4b4[0x4bc - 0x4b4];
    f32 timer;  // 0x4bc
    u8 pad_0x4c0[0x4e0 - 0x4c0];
    UnkActivatableEntries_l8910a0 raised;  // 0x4e0
    u8 pad_0x4f0[0x508 - 0x4f0];
    UnkActivatableEntries_l8910a0 dropped;  // 0x508
    u8 pad_0x518[0x530 - 0x518];
    UnkActorLink_l8910a0 own_link;  // 0x530
};
static_assert(__builtin_offsetof(UnkActivator_l8910a0, dropped) == 0x508, "UnkActivator layout");
static_assert(__builtin_offsetof(UnkActivator_l8910a0, own_link) == 0x530, "UnkActivator layout");

static inline UnkActivationTarget_l8910a0* TargetOf(void* actor) {
    return static_cast<UnkActivationTarget_l8910a0*>(fn_710082e510(actor));
}

struct UnkActivatableComponent;
void fn_71008910a0(UnkActivatableComponent* component, CStrId* name, bool all);

static inline void Activate(UnkActivator_l8910a0* self, CStrId name) {
    fn_71008910a0(reinterpret_cast<UnkActivatableComponent*>(self), &name, true);
}

void fn_7100890ea4(UnkActivator_l8910a0* self, CBlackboard* blackboard) {
    fn_71008e0adc(reinterpret_cast<UnkPowerUpLifeBase_ovb0126*>(self), blackboard);
    CBlackboard::CSection* section = fn_71010472e0(blackboard, fn_71011a2fbc(g_unk_7101d47310->field_0x608));
    if (!section)
        return;
    bool activated = false;
    u64 index = 0;
    u32 count = self->count;
    if (count) {
        u64* keys = self->keys;
        u64 key = (u64)g_unk_717272c420.name.data;
        for (; index != count; ++index) {
            if (keys[index] == key)
                break;
        }
    }
    bool found = fn_710006d11c(section, &self->values[index].id, &activated);
    if (!activated || !found)
        return;
    self->timer = self->duration;
    Activate(self, g_empty_str_id);
    if (self->own_link.Actor())
        fn_7100d7c828(static_cast<UnkActor*>(self->own_link.Actor()), &g_unk_710164aed0, false);
}

void fn_71008910a0(UnkActivatableComponent* component, CStrId* name, bool all) {
    const u64 kOwnLinkId = 0x7c01d492f203f7ff;
    UnkActivator_l8910a0* self = reinterpret_cast<UnkActivator_l8910a0*>(component);

    if (name->data->Key() == kOwnLinkId) {
        if (self->own_link.Actor())
            fn_7100d7c828(static_cast<UnkActor*>(self->own_link.Actor()), &g_unk_710164aef0, false);
        return;
    }

    for (u32 i = 0; i < self->raised.count; ++i) {
        const CStrId& id = self->raised.At(i).id;
        if (all || id == *name) {
            if (self->raised.At(i).link.Actor()) {
                if (void* actor = self->raised.At(i).link.Actor()) {
                    if (UnkActivationTarget_l8910a0* target = TargetOf(actor))
                        target->vf_0x168(1.0f);
                }
            }
        }
    }
    for (u32 i = 0; i < self->dropped.count; ++i) {
        const CStrId& id = self->dropped.At(i).id;
        if (all || id == *name) {
            if (self->dropped.At(i).link.Actor()) {
                if (void* actor = self->dropped.At(i).link.Actor())
                    TargetOf(actor)->vf_0x170(0.0f);
            }
        }
    }
}
