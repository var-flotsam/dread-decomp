// CChozoCommanderKiCounterAttack's unit: whether the attack may start (commander ready, its timers past the
// threshold, target neither attacking nor too close, and no sentence sphere out). Names and layouts are
// placeholders.
#include <math.h>

#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CChozoCommanderGroundAttack.h"
#include "game/CMeleeComponent.h"
#include "game/UnkActor.h"
#include "game/UnkTU2702.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkSentenceSphereEntry;

struct UnkSentenceSphereList {
    UnkSentenceSphereEntry** data;
    u32 count;
};

UnkSentenceSphereList* fn_710045bc94();

struct UnkKiCounterTunables_l42e6d0 {
    u8 pad_0x0[0xf4];
    f32 reach;  // 0xf4: how far the target has to be
};

struct UnkKiCounter_l42e6d0 {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x40];
    UnkKiCounterTunables_l42e6d0* tunables;  // 0x50
};

struct UnkCommanderClass_l42e6d0 {
    u8 pad_0x0[0x15b0];
    f32 threshold;  // 0x15b0
    u8 pad_0x15b4[0x8];
    f32 height_margin;  // 0x15bc
};
static_assert(__builtin_offsetof(UnkCommanderClass_l42e6d0, height_margin) == 0x15bc, "layout");

struct UnkCommanderAI_l42e6d0 {
    u8 pad_0x0[0x10];
    ReflectedObject* char_class;  // 0x10
    u8 pad_0x18[0x15cee];
    bool ready;  // 0x15d06
    u8 pad_0x15d07;
    f32 field_0x15d08;
    f32 field_0x15d0c;
    u8 pad_0x15d10[0x1c0];
    bool field_0x15ed0;
};
static_assert(__builtin_offsetof(UnkCommanderAI_l42e6d0, field_0x15d08) == 0x15d08, "layout");
static_assert(__builtin_offsetof(UnkCommanderAI_l42e6d0, field_0x15ed0) == 0x15ed0, "layout");

// The actor's AI when it is a commander's, or null.
static inline ReflectedObject* CommanderAI(UnkActor* actor) {
    ReflectedObject* component = static_cast<ReflectedObject*>(actor->field_0x240);
    if (component && !fn_710009d50c(component->refl_GetDynamicClass(), fn_710044e708()))
        component = nullptr;
    return component;
}

// The commander's character class, or null.
static inline UnkCommanderClass_l42e6d0* CommanderClass(UnkCommanderAI_l42e6d0* commander) {
    ReflectedObject* component = commander->char_class;
    UnkCommanderClass_l42e6d0* cls = nullptr;
    if (component && fn_710009d50c(component->refl_GetDynamicClass(), fn_710044d0c0()))
        cls = reinterpret_cast<UnkCommanderClass_l42e6d0*>(component);
    return cls;
}

bool fn_710042e6d0(UnkKiCounter_l42e6d0* self) {
    if (!fn_710042bb38(reinterpret_cast<UnkHypersparkAttack3_ovb0023*>(self)))
        return false;

    ReflectedObject* ai = CommanderAI(self->owner);
    UnkCommanderAI_l42e6d0* commander = nullptr;
    UnkCommanderClass_l42e6d0* cls = nullptr;
    if (ai) {
        commander = reinterpret_cast<UnkCommanderAI_l42e6d0*>(ai);
        cls = CommanderClass(commander);
    }
    UnkActor* target = fn_7100d7c990(self->owner);
    if (ai && cls && target) {
        if (!commander->ready)
            return false;
        f32 threshold = cls->threshold;
        if (threshold > 0.0f &&
            (commander->field_0x15d08 < threshold * 0.5f || commander->field_0x15d0c < threshold))
            return false;
        // The target must not be attacking, and must be out of reach or below the commander.
        UnkMeleeComponent* melee = static_cast<UnkMeleeComponent*>(target->field_0x2f8);
        const bool attacking = melee && fn_710092b604(melee);
        int allowed = !attacking;
        if (!attacking && !commander->field_0x15ed0 && self->tunables->reach > 0.0f) {
            f32 vertical = 0.0f;
            f32 horizontal = 0.0f;
            fn_71010fc778(ai, &vertical);
            fn_71010fc39c(ai, &horizontal);
            if (vertical < self->tunables->reach &&
                (fabsf(horizontal - target->field_0x44) < self->tunables->reach ||
                 target->field_0x54 >= self->owner->field_0x54 + cls->height_margin))
                allowed = 0;
        }
        if (!allowed)
            return false;
    }
    return fn_710045bc94()->count == 0;
}
