#pragma once

// GetScaledBoneChainMatrixById: functions of this translation unit that other files call (tools/tu_map.py unit 253,
// 0x71001c071c-0x71001c33cc). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/color/CColor4F.h"
#include "base/math/Matrix44.h"
#include "types.h"

struct UnkBoneOwner;
struct UnkSlots;
bool fn_71001c2a2c(UnkSlots* self, u32 kind, const base::color::CColor4F* color, u32 mode);
void fn_71001c31f0(UnkSlots* self, u32 a, f32 dt);
bool fn_71001c1c70(UnkBoneOwner* self, u32 index, base::math::Matrix44* out);
