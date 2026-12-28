#pragma once

// UnkTU285: functions of this translation unit that other files call (tools/tu_map.py unit 285,
// 0x710020823c-0x71002094dc). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

namespace base::math { struct Vector3; }
struct UnkXformNode;
struct UnkUnit285_b46a1;
bool fn_71002084b4(UnkUnit285_b46a1* self);
void fn_7100208a40(void* part);
void fn_7100208bb4(void* obj, bool flag);
void fn_71002093c8(void* p, bool value);
void fn_7100208fa4(UnkXformNode* self, const base::math::Vector3* v);
