#pragma once

// CFleeFromTargetAction: functions of this translation unit that other files call (tools/tu_map.py unit 482,
// 0x7100383060-0x7100385060). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "types.h"

struct UnkFleeFromTarget_l3849ec;
bool fn_7100383c80(UnkFleeFromTarget_l3849ec* self, base::math::CVector3D* pos, bool* out, bool* in);
bool fn_71003845a8(UnkFleeFromTarget_l3849ec* self);
