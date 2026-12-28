#pragma once

// UnkTU19: functions of this translation unit that other files call (tools/tu_map.py unit 19,
// 0x71000121b0-0x7100012b60). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "types.h"

struct UnkAimBlendSpace_b8fb48;
// Finds the angle that points the bone `boneId`, posed by the blend space under `frame`, best at `target`,
// starting from the frame's own angle unless `mirror` is set. The third argument is unused (the callers pass
// an identity matrix).
void fn_71000121b0(UnkAimBlendSpace_b8fb48* blend, f32* angle, const base::math::Matrix44* unused,
                   const base::math::Matrix44* frame, const u64* boneId, const base::math::CVector3D* target,
                   bool mirror);
