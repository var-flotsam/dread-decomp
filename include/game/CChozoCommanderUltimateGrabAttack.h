#pragma once

// CChozoCommanderUltimateGrabAttack: functions of this translation unit that other files call (tools/tu_map.py unit 658,
// 0x710043cef8-0x710044383c). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkEffect;
template <u32 Shift>
struct UnkGrabAttack_b64a2;
bool fn_710043fd04(UnkEffect* self, u32 id, f32 time);
void fn_7100443508(UnkGrabAttack_b64a2<0>* self);
