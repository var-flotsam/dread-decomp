#pragma once

// UnkTU248: functions of this translation unit that other files call (tools/tu_map.py unit 248,
// 0x71001bc2dc-0x71001bcb3c). One declaration per symbol: include this instead of declaring one.
// Names and layouts are placeholders.
#include "types.h"

namespace base::math { struct CVector3D; }
struct UnkXformHolder_0x84;
void SetXformTranslationFacingNewPosition(UnkXformHolder_0x84* self, const base::math::CVector3D* v);
