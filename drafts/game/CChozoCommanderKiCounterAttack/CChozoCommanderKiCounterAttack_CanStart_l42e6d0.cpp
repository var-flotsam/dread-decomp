// CChozoCommanderKiCounterAttack's unit: whether the attack may start (commander ready, healthy enough,
// target neither attacking nor too close, and no sentence sphere out). Names and layouts are placeholders.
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
    f32 field_0xf4;  // the reach the target must keep
};

struct UnkKiCounter_l42e6d0 {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x40];
    UnkKiCounterTunables_l42e6d0* field_0x50;
};

struct UnkCommanderClass_l42e6d0 : ReflectedObject {
    u8 pad_0x8[0x15a8];
    f32 field_0x15b0;  // the health threshold
    u8 pad_0x15b4[0x8];
    f32 field_0x15bc;  // the height margin
};
static_assert(__builtin_offsetof(UnkCommanderClass_l42e6d0, field_0x15bc) == 0x15bc, "layout");

struct UnkCommanderAI_l42e6d0 : ReflectedObject {
    u8 pad_0x8[0x8];
    ReflectedObject* field_0x10;  // the character class component
    u8 pad_0x18[0x15cee];
    bool field_0x15d06;  // ready
    u8 pad_0x15d07;
    f32 field_0x15d08;
    f32 field_0x15d0c;
    u8 pad_0x15d10[0x1c0];
    bool field_0x15ed0;
};
static_assert(__builtin_offsetof(UnkCommanderAI_l42e6d0, field_0x15d08) == 0x15d08, "layout");
static_assert(__builtin_offsetof(UnkCommanderAI_l42e6d0, field_0x15ed0) == 0x15ed0, "layout");

inline UnkCommanderAI_l42e6d0* AsCommander(ReflectedObject* component) {
    if (component && !fn_710009d50c(component->refl_GetDynamicClass(), fn_710044e708()))
        component = nullptr;
    return static_cast<UnkCommanderAI_l42e6d0*>(component);
}

inline UnkCommanderClass_l42e6d0* AsCommanderClass(ReflectedObject* charClass) {
    if (charClass && !fn_710009d50c(charClass->refl_GetDynamicClass(), fn_710044d0c0()))
        charClass = nullptr;
    return static_cast<UnkCommanderClass_l42e6d0*>(charClass);
}

// Whether the target leaves room for the counter: it is not attacking, and it is out of reach or
// below the commander.
inline bool TargetAllows(UnkKiCounter_l42e6d0* self, UnkCommanderAI_l42e6d0* commander,
                         UnkCommanderAI_l42e6d0* state, UnkCommanderClass_l42e6d0* cls, UnkActor* target) {
    UnkMeleeComponent* melee = static_cast<UnkMeleeComponent*>(target->field_0x2f8);
    bool allowed = !(melee && fn_710092b604(melee));
    if (allowed && !state->field_0x15ed0 && self->field_0x50->field_0xf4 > 0.0f) {
        f32 vertical = 0.0f;
        f32 horizontal = 0.0f;
        fn_71010fc778(commander, &vertical);
        fn_71010fc39c(commander, &horizontal);
        if (vertical < self->field_0x50->field_0xf4 &&
            (__builtin_fabsf(horizontal - target->field_0x44) < self->field_0x50->field_0xf4 ||
             target->field_0x54 >= self->owner->field_0x54 + cls->field_0x15bc))
            allowed = false;
    }
    return allowed;
}

bool fn_710042e6d0(UnkKiCounter_l42e6d0* self) {
    if (!fn_710042bb38(reinterpret_cast<UnkHypersparkAttack3_ovb0023*>(self)))
        return false;

    UnkCommanderAI_l42e6d0* commander =
        AsCommander(static_cast<ReflectedObject*>(self->owner->field_0x240));
    UnkCommanderAI_l42e6d0* state = nullptr;
    UnkCommanderClass_l42e6d0* cls = nullptr;
    bool isCommander = false;
    if (commander) {
        cls = AsCommanderClass(commander->field_0x10);
        state = commander;
        isCommander = true;
    }
    UnkActor* target = fn_7100d7c990(self->owner);
    if (isCommander && cls && target) {
        if (!state->field_0x15d06)
            return false;
        f32 threshold = cls->field_0x15b0;
        if (threshold > 0.0f &&
            (state->field_0x15d08 < threshold * 0.5f || state->field_0x15d0c < threshold))
            return false;
        if (!TargetAllows(self, commander, state, cls, target))
            return false;
    }
    return fn_710045bc94()->count == 0;
}
