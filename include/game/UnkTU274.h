#pragma once

// UnkTU274: functions of this translation unit that other files call (tools/tu_map.py unit 274,
// 0x71001f402c-0x71001f4dcc). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkToggle;
void fn_71001f4338(UnkToggle* self, bool on);
void fn_71001f4c94(UnkToggle* self, bool on);

namespace base::math {
struct Matrix44;
}
struct UnkXformNode;
// Sets the node's whole transform and passes it on to the target's matrix copy.
void fn_71001f4a60(UnkXformNode* self, const base::math::Matrix44* m);
