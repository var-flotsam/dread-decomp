#pragma once

// UnkTU126: functions of this translation unit that other files call (tools/tu_map.py unit 126,
// 0x71001431ec-0x710014333c). One declaration per symbol: include this instead of declaring one.
// Inferred names, layouts and comments are unchecked unless marked.
#include "types.h"

struct UnkTaggedWidgetObject;
struct UnkWidgetArg;
struct UnkTaggedObject;
void fn_71001431ec(UnkTaggedWidgetObject* self, UnkWidgetArg* arg);
void fn_7100143244(UnkTaggedObject* self);
