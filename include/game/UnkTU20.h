#pragma once

// UnkTU20: functions of this translation unit that other files call (tools/tu_map.py unit 20,
// 0x7100012b60-0x7100013150). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkAnimTrack_b67a1;
namespace base::math { struct Matrix44; }
void EvaluateAnimTrackMatrixAtTime(base::math::Matrix44* out, const UnkAnimTrack_b67a1* track, f32 t);
