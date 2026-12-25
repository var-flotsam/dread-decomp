#pragma once

// GetHighestCentralUnitValueAndId: functions of this translation unit that other files call (tools/tu_map.py unit 2547,
// 0x7100ddb4f0-0x7100ddbcec). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkUnit2547;
struct UnkDoorLifeA5_b61;
struct UnkDoorRegistry_b61;
void fn_7100ddb6f8(UnkDoorRegistry_b61* self, UnkDoorLifeA5_b61* door);
void fn_7100ddbabc(UnkUnit2547* self, u32 state, f32 value);
