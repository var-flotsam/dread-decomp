#pragma once

// UnkTU1382: functions of this translation unit that other files call (tools/tu_map.py unit 1382,
// 0x71008e568c-0x71008e63bc). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkVec3_b42.h"
#include "base/math/Vector3.h"
#include "types.h"
UnkVec3_b42 fn_71008e62b8(const UnkVec3_b42* value, s32 mode);
base::math::Vector3 fn_71008e6254(const base::math::Vector3* v, s32 kind);
