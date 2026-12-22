// CSpecialEnergyComponent unit (tools/tu_map.py unit 1535): spends an amount of the energy at +0x44 while some
// is left and spending is not blocked (+0x48); with none left, +0x4c is cleared. Names and layouts are placeholders.
#include "types.h"

struct UnkTarget429;
struct UnkLifeComponent;
void fn_7100a1fa98(UnkLifeComponent* life, bool a, bool b, f32 value);

struct UnkSpecialEnergy_la1feac {
    u8 pad_0x0[0x44];
    f32 energy;
    bool blocked;
    u8 pad_0x49[0x3];
    u32 field_0x4c;
};

bool fn_7100a1feac(UnkTarget429* target, f32 amount) {
    UnkSpecialEnergy_la1feac* self = reinterpret_cast<UnkSpecialEnergy_la1feac*>(target);
    bool changed = false;
    if (amount > 0.0f && !self->blocked && self->energy > 0.0f) {
        fn_7100a1fa98(reinterpret_cast<UnkLifeComponent*>(self), false, true, self->energy - amount);
        changed = true;
    } else if (self->energy == 0.0f) {
        self->field_0x4c = 0;
    }
    return changed;
}
