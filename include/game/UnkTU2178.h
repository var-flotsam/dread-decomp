#pragma once

// UnkTU2178: functions of this translation unit that other files call (tools/tu_map.py unit 2178,
// 0x7100c77e78-0x7100c78c1c). One declaration per symbol: include this instead of declaring one.
// Inferred names, layouts and comments are unchecked unless marked.
#include "types.h"

struct UnkShapeGroup_ld47a40;
struct UnkHandleList_c782d0;
struct UnkWeakTarget;
bool fn_7100c77e78(UnkHandleList_c782d0* self, UnkWeakTarget* target);
void fn_7100c782d0(void* self, UnkWeakTarget* target);
void fn_7100c787ec(void* self, UnkWeakTarget* target);
void fn_7100c78914(UnkShapeGroup_ld47a40* group);
