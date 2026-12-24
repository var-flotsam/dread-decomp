#pragma once

// UnkTU248: functions of this translation unit that other files call (tools/tu_map.py unit 248,
// 0x71001bc2dc-0x71001bcb3c). One declaration per symbol: include this instead of declaring one.
// Inferred names, layouts and comments are unchecked unless marked.
#include "types.h"

namespace base::math { struct Vector3; }
struct UnkXformHolder_0x84;
void SetXformTranslationFacingNewPosition(UnkXformHolder_0x84* self, const base::math::Vector3* v);
void fn_71001bc69c(UnkXformHolder_0x84* self);
