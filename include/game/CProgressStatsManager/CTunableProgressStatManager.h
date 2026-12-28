#pragma once

// CTunableProgressStatManager: functions of this translation unit that other files call (tools/tu_map.py unit 2571,
// 0x7100ec65fc-0x7100eca4ec). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

struct UnkCounters_b0166;
void fn_7100ec78e8(UnkCounters_b0166* self, const base::global::CStrId* name);
