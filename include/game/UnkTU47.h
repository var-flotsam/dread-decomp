#pragma once

// UnkTU47: functions of this translation unit that other files call (tools/tu_map.py unit 47,
// 0x710006f390-0x7100070740). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkRumbleManager;
struct UnkRumbleEffect_l073f48;
void fn_7100070548(UnkRumbleManager* self, UnkRumbleEffect_l073f48* effect);
