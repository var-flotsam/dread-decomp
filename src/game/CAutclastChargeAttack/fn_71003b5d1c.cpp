// CAutclastChargeAttack (tools/tu_map.py): picks one of three Autclast tunable values (+0x30, +0x34, +0x38)
// from a 2D direction: mostly sideways, mostly downwards, or anything else.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/ReflectedAttributes.h"
#include "game/CCharClassAutclastAIComponent.h"
#include "types.h"

struct UnkAutclastTunable_l3b5d1c {
    u8 pad_0x0[0x30];
    f32 field_0x30;
    f32 field_0x34;
    f32 field_0x38;
};

enum ChargeDirection_l3b5d1c {
    kChargeDirectionOther = 0,
    kChargeDirectionSideways = 1,
    kChargeDirectionDownwards = 2,
};

f32 fn_71003b5d1c(const f32* dir, base::reflection::ReflectedObject*) {
    const UnkAutclastTunable_l3b5d1c* tunable =
        reinterpret_cast<const UnkAutclastTunable_l3b5d1c*>(&g_tunable_char_class_autclast_ai_component);

    ChargeDirection_l3b5d1c direction;
    if (__builtin_fabsf(dir[0]) > 0.9f)
        direction = kChargeDirectionSideways;
    else if (dir[1] < -0.9f)
        direction = kChargeDirectionDownwards;
    else
        direction = kChargeDirectionOther;

    switch (direction) {
    case kChargeDirectionSideways:
        return tunable->field_0x34;
    case kChargeDirectionOther:
        return tunable->field_0x30;
    default:
        return tunable->field_0x38;
    }
}
