#pragma once

// UnkTU2508: functions of this translation unit that other files call (tools/tu_map.py unit 2508,
// 0x7100d4c17c-0x7100d5134c). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "types.h"

struct UnkMoveTracker_ovb0021;
void fn_7100d4c17c(UnkMoveTracker_ovb0021* self);
base::math::Vector3 fn_7100d4dce4(const base::math::Vector3& v, const base::math::Vector3& axis, f32 limit);
