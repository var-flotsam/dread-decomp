#pragma once

// UnkTU19: functions of this translation unit that other files call (tools/tu_map.py unit 19,
// 0x71000121b0-0x7100012b60). One declaration per symbol: include this instead of declaring one.
// Names and layouts are placeholders.
#include "base/math/Matrix44.h"
#include "types.h"

struct UnkAimBlendSpace_ovb0115;
void fn_71000121b0(UnkAimBlendSpace_ovb0115* blend, void* a, const base::math::Matrix44* m, void* b, void* c, void* d, bool flag);
