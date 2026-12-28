#pragma once

// CActionSet: functions of this translation unit that other files call (tools/tu_map.py unit 1729,
// 0x7100b8bb94-0x7100b8c7c0). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkActionSetMap;
void* fn_7100b8c61c(UnkActionSetMap* self, const u64* key1, const u64* key2);
