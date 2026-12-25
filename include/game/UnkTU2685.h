#pragma once

// UnkTU2685: functions of this translation unit that other files call (tools/tu_map.py unit 2685,
// 0x71010c7284-0x71010c74dc). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct ComponentMessage;
void fn_71010c7328(ComponentMessage* self);
