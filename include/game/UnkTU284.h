#pragma once

// UnkTU284: functions of this translation unit that other files call (tools/tu_map.py unit 284,
// 0x710020716c-0x710020823c). One declaration per function: include this instead of declaring one.
// Inferred names, layouts and comments are unchecked unless marked.
#include "types.h"

namespace base::math { struct Vector3; }
struct UnkXformNode;
void fn_7100207be8(UnkXformNode* self, const base::math::Vector3* v);
void fn_7100208004(void* obj, bool flag);
