#pragma once

// UnkTU1246: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1246,
// 0x71007d78b0-0x71007db81c). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkCountDownTunables_ovb0259;

extern void* g_unk_7101a72ba8[];
// The tunable block: the curves and ranges of the camera and screen effects, the total time, the three stage
// thresholds and the remaining-time marks.
extern UnkCountDownTunables_ovb0259 g_tunable_evacuation_count_down;
