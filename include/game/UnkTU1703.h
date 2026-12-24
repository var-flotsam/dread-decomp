#pragma once

// UnkTU1703: functions of this translation unit that other files call (tools/tu_map.py unit 1703,
// 0x7100b52434-0x7100b5462c). One declaration per symbol: include this instead of declaring one.
// Inferred names, layouts and comments are unchecked unless marked.
#include "types.h"

struct UnkTitleScreenA;
struct UnkTitleTarget;
void fn_7100b538b0(UnkTitleScreenA* screen, UnkTitleTarget* target);
void fn_7100b53fa0(UnkTitleScreenA* self);
