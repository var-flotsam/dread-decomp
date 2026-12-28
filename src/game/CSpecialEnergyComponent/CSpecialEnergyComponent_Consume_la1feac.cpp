// CSpecialEnergyComponent unit (tools/tu_map.py unit 1535): spends an amount of the energy at +0x44 while some
// is left and spending is not blocked (+0x48); with none left, +0x4c is cleared.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CSpecialEnergyComponent.h"
#include "types.h"

struct UnkTarget429;

struct UnkSpecialEnergy_la1feac {
    u8 pad_0x0[0x40];
    f32 max_energy;
    f32 energy;    // 0x44
    bool blocked;  // 0x48
    u8 pad_0x49[0x3];
    f32 delay;  // 0x4c
};

// The energy as the rest of the unit reads it: the maximum and what is left.
struct UnkEnergyValues_la1feac {
    u8 pad_0x0[0x40];
    f32 values[2];
};

static inline f32 EnergyLeft(const UnkTarget429* target) {
    return reinterpret_cast<const UnkEnergyValues_la1feac*>(target)->values[1];
}

bool fn_7100a1feac(UnkTarget429* target, f32 amount) {
    UnkSpecialEnergy_la1feac* self = reinterpret_cast<UnkSpecialEnergy_la1feac*>(target);
    f32 energy = EnergyLeft(target);
    bool changed = false;
    if (amount > 0.0f && !self->blocked && self->energy > 0.0f) {
        fn_7100a1fa98(reinterpret_cast<UnkLifeComponent*>(self), false, true, self->energy - amount);
        changed = true;
    } else if (energy == 0.0f) {
        self->delay = 0.0f;
    }
    return changed;
}
