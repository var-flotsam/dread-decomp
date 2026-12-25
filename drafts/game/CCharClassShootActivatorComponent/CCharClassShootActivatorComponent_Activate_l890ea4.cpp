// Unit of CCharClassShootActivatorComponent: after the base step, when the activator's flag is set in the
// current scenario's blackboard section, restarts the timer and activates the entities.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/CountedRef.h"
#include "base/global/CStrId.h"
#include "game/CBlackboard.h"
#include "game/CCharClassShootActivatorComponent.h"
#include "game/CItemLifeComponent.h"
#include "game/CScenario.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU437.h"
#include "game/UnkTimelineComponent.h"
#include "game/UnkTUProperty.h"
#include "types.h"
#include <atomic>

using base::global::CStrId;

struct UnkActivatableComponent;
void fn_71008910a0(UnkActivatableComponent* component, CStrId* name, u32 mode);

extern u64 g_unk_710164aed0;

struct UnkShootActivatorValue_b48 {
    CStrId id;
    u64 field_0x8;
};

// The weak handle at +0x568: the actor it names at +0x10, read anew at each use.
struct UnkShootActivatorTarget_l890ea4 : base::RefCounted {
    std::atomic<UnkActor*> actor;

    UnkActor* Get() const { return actor.load(std::memory_order_relaxed); }
};

struct UnkShootActivator_l890ea4 {
    u8 pad_0x0[0x488];
    UnkShootActivatorValue_b48* values;
    u64* keys;
    u32 count;
    u8 pad_0x49c[0x14];
    f32 duration;  // 0x4b0
    u8 pad_0x4b4[8];
    f32 timer;  // 0x4bc
    u8 pad_0x4c0[0x78];
    u8 source[0x28];  // 0x538
    u32 state;        // 0x560
    u32 pad_0x564;
    base::CountedRef handle;  // 0x568
};

// Activates the entities listed under `name` (fn_71008910a0, mode 1).
static inline void Activate(UnkShootActivator_l890ea4* self, CStrId name) {
    fn_71008910a0(reinterpret_cast<UnkActivatableComponent*>(self), &name, 1);
}

void fn_7100890ea4(UnkShootActivator_l890ea4* self, CBlackboard* blackboard) {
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
    if (self->state == 1) {
        {
            base::UnkRefPtrMember fresh = fn_7100353be8(self->source);
            fn_710031d208(&self->handle, reinterpret_cast<const base::CountedRef*>(&fresh));
        }
        self->state = 2;
    }
    auto* target = static_cast<UnkShootActivatorTarget_l890ea4*>(self->handle.ptr);
    if (target && target->Get())
        fn_7100d7c828(target->Get(), &g_unk_710164aed0, false);
}
