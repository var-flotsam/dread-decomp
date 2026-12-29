// CLifeComponent unit: taking and adding life by a fraction of the maximum (+0x50), as
// CLifeComponent_HealDamage.cpp's fn_71011601b8 and fn_7101160348 do by an amount. The life at +0x54 moves
// through vtable slot 0x168 with the new value and the old one (the maximum when healing); the result says whether it did.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CLifeComponent.h"
#include "game/UnkLifeValues.h"
#include "types.h"

bool CLifeComponent_RemoveLifePct(UnkLifeValues_b49* component, f32 fraction) {
    auto* self = reinterpret_cast<UnkLifeValues*>(component);
    bool changed = false;
    f32 amount = self->max_life * fraction;
    if (amount > 0.0f) {
        f32 life = self->life;
        if (life > 0.0f) {
            self->vf_0x168(true, life - amount, life);
            changed = true;
        }
    }
    return changed;
}

bool fn_71011603a4(UnkLifeValues_b49* component, f32 fraction) {
    auto* self = reinterpret_cast<UnkLifeValues*>(component);
    bool changed = false;
    f32 max_life = self->max_life;
    f32 amount = max_life * fraction;
    if (amount > 0.0f) {
        f32 life = self->life;
        if (life < max_life) {
            self->vf_0x168(true, life + amount, max_life);
            changed = true;
        }
    }
    return changed;
}
