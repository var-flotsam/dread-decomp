#pragma once

// CPowerBombMovement: functions and globals of this translation unit that other files use (tools/tu_map.py unit
// 1612, 0x7100aadc6c-0x7100ab25e8). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "types.h"

// The twelve points around the bomb (offsets before its rotation).
__attribute__((visibility("hidden"))) extern const base::math::Vector3 g_unk_710164b6f8[12];
