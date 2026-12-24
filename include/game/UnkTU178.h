#pragma once

// UnkTU178: functions of this translation unit that other files call (tools/tu_map.py unit 178,
// 0x710015bef0-0x710015c12c). One declaration per symbol: include this instead of declaring one.
// Inferred names, layouts and comments are unchecked unless marked.
#include "types.h"

struct UnkFlipState_b0151;

namespace base::math { struct Matrix44; }
void fn_710015bf40(base::math::Matrix44*, f32);
void fn_710015bf00(bool keep, UnkFlipState_b0151* state);
