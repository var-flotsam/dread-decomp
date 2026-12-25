#pragma once

// UnkTU220: functions of this translation unit that other files call (tools/tu_map.py unit 220,
// 0x710019a16c-0x710019a4e8). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

namespace base::math {
struct CVector4D;
}
// A material as the marker pools of unit 2550 read it (layout in src/game/UnkTU2550/UnkTU2550_Fade_ldde21c.cpp).
struct UnkMaterial_dde21c;
// The material's colour `index` (0 or 1): read it, and set it.
const base::math::CVector4D* fn_710019a404(UnkMaterial_dde21c* self, u32 index);
void fn_710019a3d8(UnkMaterial_dde21c* self, u32 index, const base::math::CVector4D* value);
