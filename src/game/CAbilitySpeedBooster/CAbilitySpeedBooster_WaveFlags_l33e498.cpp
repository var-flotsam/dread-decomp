// CAbilitySpeedBooster's unit (tools/tu_map.py): the speed booster's flags for the energy wave, set while boost state 2
// or 3 is active and the queried object's state is 1 or 9.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbilityLayout.h"
#include "game/CBreakableTileGroup.h"
#include "game/UnkActor.h"
#include "game/UnkEnergyWaveFlags_ovb22.h"
#include "types.h"

inline const UnkEnergyWaveFlags_ovb22& NoFlags() {
    static UnkEnergyWaveFlags_ovb22 s_none;
    return s_none;
}

struct UnkBoostMovement_l33e498;

struct UnkBoostMovementVtable_l33e498 {
    void* pad_0x0[0x290 / 8];
    f32 (*speed)(UnkBoostMovement_l33e498* self);  // 0x290
};

struct UnkBoostMovement_l33e498 {
    const UnkBoostMovementVtable_l33e498* vtable;
    u8 pad_0x8[0x3a8 - 0x8];
    bool field_0x3a8;
};
static_assert(__builtin_offsetof(UnkBoostMovement_l33e498, field_0x3a8) == 0x3a8, "layout");

struct UnkBoostState_l33e498 {
    u8 pad_0x0[0x10];
    s32 id;
};

struct UnkSpeedBooster_l33e498 : CAbility {
    u8 pad_0x390[0x3b8 - 0x390];
    UnkBoostState_l33e498* boost;  // 0x3b8

    bool IsIn(s32 id) const { return boost && boost->id == id; }
};
static_assert(__builtin_offsetof(UnkSpeedBooster_l33e498, boost) == 0x3b8, "layout");

struct UnkWaveDirection_l33e498 {
    u8 pad_0x0[0x20];
    f32 x, y, z;
};

UnkEnergyWaveFlags_ovb22 fn_710033e498(CAbility* entry, void* a, void* b) {
    UnkSpeedBooster_l33e498* self = static_cast<UnkSpeedBooster_l33e498*>(entry);
    const UnkWaveDirection_l33e498* direction = static_cast<const UnkWaveDirection_l33e498*>(b);
    if (!self->IsIn(2) && !self->IsIn(3))
        return NoFlags();
    switch (fn_7100c9e960(static_cast<UnkQueryObj*>(a))) {
    case 1:
    case 9:
        break;
    default:
        return NoFlags();
    }

    UnkActor* actor = static_cast<UnkActor*>(self->component->field_0x30);
    UnkBoostMovement_l33e498* movement = reinterpret_cast<UnkBoostMovement_l33e498*>(actor->field_0x200);
    f32 speed = movement->vtable->speed(movement);
    f32 climb = -(direction->x * 0.0f) + direction->y - direction->z * 0.0f;
    bool above = !(climb <= speed);
    if (!above && self->IsIn(3))
        return NoFlags();

    u32 bits = NoFlags().bits | 1;
    if (self->IsIn(2)) {
        if (!above && movement->field_0x3a8)
            bits |= 4;
        else
            bits |= 2;
    }
    UnkEnergyWaveFlags_ovb22 flags;
    flags.bits = bits;
    return flags;
}
