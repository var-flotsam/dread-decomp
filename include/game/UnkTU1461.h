#pragma once

// UnkTU1461: functions of this translation unit that other files call (tools/tu_map.py unit 1461,
// 0x7100997c80-0x710099d0f0). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkParams_l983e00;
struct UnkTurnTarget_l983970;
void fn_710099c364(void* object, UnkTurnTarget_l983970* target, const UnkParams_l983e00& params, bool flag);
