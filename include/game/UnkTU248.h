#pragma once

// UnkTU248: functions of this translation unit that other files call (tools/tu_map.py unit 248,
// 0x71001bc2dc-0x71001bcb3c). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

namespace base::math { struct Vector3; }
struct UnkXformHolder_0x84;
void SetXformTranslationFacingNewPosition(UnkXformHolder_0x84* self, const base::math::Vector3* v);
void fn_71001bc69c(UnkXformHolder_0x84* self);
