// Dropped-item manager's unit (2562): moves every active slot with its flag (bit 1) set that is farther
// than `step` from the target position by `step` towards it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVectorOps.h"
#include "game/CPickable.h"
#include "game/UnkTU2562.h"
#include "types.h"

using base::math::CVector3D;

struct UnkSlotManager_le2eef8 {
    u8 pad_0x0[8];
    UnkPickable slots[128];  // 0x8
};


// NON_MATCHING(minor): registers only: two instructions use other registers
void fn_7100e2eef8(UnkSlotManager_le2eef8* self, f32 step, const CVector3D* target) {
    for (UnkPickable& slot : self->slots) {
        if (!slot.active || !(slot.flags & 2))
            continue;
        CVector3D pos = slot.pos;
        CVector3D delta = pos - *target;
        if (LengthSq(delta) > step * step) {
            CVector3D moved = *target + Normalized(delta) * step;
            fn_7100f06034(&slot, reinterpret_cast<const f32*>(&moved));
        }
    }
}
