#pragma once

// UnkTU2579: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2579,
// 0x7100f02740-0x7100f0338c). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
extern char g_unk_7101caa278[];

struct UnkHearingStimulusDefs;
void fn_7100f02c84(UnkHearingStimulusDefs* self);  // the base class's constructor
