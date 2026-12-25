#pragma once

// UnkTU55: functions of this translation unit that other files call (tools/tu_map.py unit 55,
// 0x710007b430-0x710007bb30). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector4D.h"
#include "types.h"

struct UnkVec3;

void fn_710007b444(void* self, const UnkVec3* v);
