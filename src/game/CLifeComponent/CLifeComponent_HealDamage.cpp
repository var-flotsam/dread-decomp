// CLifeComponent unit: adding and taking life. A positive amount moves the life at +0x54 (bounded
// above by the maximum at +0x50 for healing, needing some life left for damage) through vtable slot
// 0x168 with the new and the old value; the result says whether it did.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CLifeComponent.h"
#include "game/UnkLifeValues.h"
#include "types.h"

bool CLifeComponent_SubtractLifeAmount(UnkLifeValues* self, f32 amount) {
    bool changed = false;
    if (amount > 0.0f) {
        f32 life = self->life;
        if (life > 0.0f) {
            self->vf_0x168(true, life - amount, life);
            changed = true;
        }
    }
    return changed;
}

bool fn_7101160348(UnkLifeValues* self, f32 amount) {
    bool changed = false;
    if (amount > 0.0f) {
        f32 life = self->life;
        if (life < self->max_life) {
            self->vf_0x168(true, life + amount, life);
            changed = true;
        }
    }
    return changed;
}
