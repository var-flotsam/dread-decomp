#pragma once

// UnkTU1648: functions of this translation unit that other files call (tools/tu_map.py unit 1648,
// 0x7100aefd04-0x7100af0374). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkSectionData;
void fn_7100af0030(UnkSectionData* self, const UnkSectionData* other);
