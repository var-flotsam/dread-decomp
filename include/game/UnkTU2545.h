#pragma once

// UnkTU2545: functions of this translation unit that other files call (tools/tu_map.py unit 2545,
// 0x7100dd1e34-0x7100dd9370). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkBossResultScreen;
struct UnkRushSub_b0195;
struct UnkPanel_b0277;
void fn_7100dd60fc(UnkPanel_b0277* self);
void fn_7100dd1e34(UnkBossResultScreen* self);
void fn_7100dd27ec(UnkRushSub_b0195* sub);
void fn_7100dd5ec0(UnkRushSub_b0195* sub);
