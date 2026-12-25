#pragma once

// UnkTU2771: functions of this translation unit that other files call (tools/tu_map.py unit 2771,
// 0x71012046c0-0x71012063dc; nn::atk). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/UnkSimd.h"
#include "types.h"

struct UnkAtkPlayer98;
// nn::atk: a 3D position (in a 4-lane vector with w = 0) for the player.
void fn_71012053d4(UnkAtkPlayer98* player, const base::math::simd::Vec4& position);
