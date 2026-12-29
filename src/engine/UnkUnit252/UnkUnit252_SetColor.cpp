// Unit 252 of tools/tu_map.py (0x71001bdeac-0x71001c071c): setting one of an object's colours
// (+0x74, 16 bytes each) from a CColor4F, mirroring it into its shared state (+0xe8, colours at
// +0x14c) and into the bound target's vector (+0x1f0 per index, its +0x30) when there is one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/color/CColor4F.h"
#include "base/math/CVector4D.h"
#include "base/math/CVectorOps.h"
#include "game/UnkSlotRecord252.h"
#include "game/UnkTU252.h"
#include "types.h"

using base::math::CVector4D;

struct UnkColorOwner252 {
    u8 pad_0x0[0x74];
    CVector4D colors[7];  // 0x74
    u8 pad_0xe4[0x4];
    UnkSlotRecord252* state;  // 0xe8
};
static_assert(__builtin_offsetof(UnkColorOwner252, state) == 0xe8, "UnkColorOwner252 layout");

void fn_71001bfea4(UnkColorOwner252* self, u32 index, const base::color::CColor4F* color) {
    base::math::UnkVector4D v = fn_7100030878(color);
    CVector4D* own = &self->colors[index];
    Assign(*own, v);
    UnkSlotRecord252* state = self->state;
    Assign(state->field_0x14c[index], *own);
    UnkColorTarget252* target = state->field_0x1f0[index];
    if (target)
        *target->color = *own;
}
