// Dropped-item manager's unit (2562): moves every active slot with its flag (bit 1) set that is farther
// than `step` from the target position by `step` towards it. Names and layouts are placeholders.
#include <math.h>

#include "base/math/CVectorOps.h"
#include "game/UnkTU2562.h"
#include "types.h"

using base::math::CVector3D;

// A slot is a pickable (fn_7100f06034 moves it); only what this function touches is spelled out.
struct UnkPickable {
    u8 pad_0x0[0x75];
    u8 active;  // 0x75
    u8 pad_0x76[6];
    CVector3D pos;  // 0x7c
    u8 pad_0x88[0xa9 - 0x88];
    u8 flags;  // 0xa9
    u8 pad_0xaa[0xf0 - 0xaa];
};
static_assert(sizeof(UnkPickable) == 0xf0, "size");

void fn_7100f06034(UnkPickable* self, const f32* pos);

struct UnkSlotManager_le2eef8 {
    u8 pad_0x0[8];
    UnkPickable slots[128];  // 0x8
};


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
