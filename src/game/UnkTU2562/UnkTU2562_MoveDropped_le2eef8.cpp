// build-flags: debug-info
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

// `v` scaled by `s`.
static inline CVector3D Scaled(const CVector3D& v, f32 s) {
    CVector3D result;
    result.x = v.x * s;
    result.y = v.y * s;
    result.z = v.z * s;
    return result;
}

void fn_7100e2eef8(UnkSlotManager_le2eef8* self, f32 step, const CVector3D* target) {
    for (UnkPickable& slot : self->slots) {
        if (!slot.active || !(slot.flags & 2))
            continue;
        CVector3D pos = slot.pos;
        CVector3D delta = pos - *target;
        if (LengthSq(delta) > step * step) {
            CVector3D moved = *target + Scaled(Scaled(delta, base::math::InvLengthEps(delta)), step);
            fn_7100f06034(&slot, reinterpret_cast<const f32*>(&moved));
        }
    }
}
