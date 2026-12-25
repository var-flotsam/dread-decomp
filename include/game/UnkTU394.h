#pragma once

// UnkTU394: functions of this translation unit that other files call (tools/tu_map.py unit 394,
// 0x71002c6f80-0x71002c717c). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkActor;
struct UnkAttackQuery_ovb0115;
void fn_71002c6f80(UnkAttackQuery_ovb0115* self, UnkActor* actor, void* params);
