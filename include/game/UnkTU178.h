#pragma once

// UnkTU178: functions of this translation unit that other files call (tools/tu_map.py unit 178,
// 0x710015bef0-0x710015c12c). One declaration per symbol: include this instead of declaring one.
// Names and layouts are placeholders.
#include "types.h"

namespace base::math { struct Matrix44; }
void fn_710015bf40(base::math::Matrix44*, f32);
