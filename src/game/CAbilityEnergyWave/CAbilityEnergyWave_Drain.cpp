// CAbilityEnergyWave's unit (tools/tu_map.py unit 429): takes the amount, or what is left if that is
// less (+0x44), from the special energy component the handle at +0xe8 points to, when the result is above
// FLT_EPSILON (fn_7100a1feac).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbilityLayout.h"
#include "game/CSpecialEnergyComponent.h"
#include "types.h"

struct UnkTarget429 {
    u8 pad_0x0[0x44];
    f32 field_0x44;
};

void fn_710030171c(CAbilityComponent* self, f32 amount) {
    WeakHandle* handle = self->special_energy;
    if (handle == nullptr) {
        return;
    }
    UnkTarget429* target = reinterpret_cast<UnkTarget429*>(handle->target);
    if (target == nullptr) {
        return;
    }
    f32 cap = target->field_0x44;
    f32 value = cap > amount ? amount : cap;
    if (value > 1.1920929e-07f) {
        fn_7100a1feac(target, value);
    }
}
