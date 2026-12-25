#pragma once

// UnkTU126: functions of this translation unit that other files call (tools/tu_map.py unit 126,
// 0x71001431ec-0x710014333c). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkTaggedWidgetObject;
struct UnkWidgetArg;
struct UnkTaggedObject;
void fn_71001431ec(UnkTaggedWidgetObject* self, UnkWidgetArg* arg);
void fn_7100143244(UnkTaggedObject* self);
