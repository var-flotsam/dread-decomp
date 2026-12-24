#pragma once

// UnkTU135: functions of this translation unit that other files call (tools/tu_map.py unit 135,
// 0x71001478bc-0x7100147b0c). One declaration per function: include this instead of declaring one.
// Inferred names, layouts and comments are unchecked unless marked.
#include "types.h"

struct UnkTaggedObject;

u32 fn_71001479dc(void* font, u32 c);
void fn_7100147900(UnkTaggedObject* self);
