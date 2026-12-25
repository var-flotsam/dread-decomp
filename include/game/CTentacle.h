#pragma once

// CTentacle: functions of this translation unit that other files call (tools/tu_map.py unit 1133,
// 0x710070840c-0x710070d188). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkHydrogigaKey_b62a3;
struct UnkHydrogigaOwner_b62a3;
struct UnkHydrogigaTarget_b62a3;
u32 fn_7100709f20(UnkHydrogigaTarget_b62a3* target, UnkHydrogigaOwner_b62a3* owner, UnkHydrogigaKey_b62a3* key, f32 value);
