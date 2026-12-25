#pragma once

// CAIAimAction: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1732,
// 0x7100b8f490-0x7100b902c0). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "types.h"

struct UnkAimAction_b8fb48;
struct UnkAimSamples_b8fb48;
struct UnkTrackAction;
struct UnkPosition;

using UnkAimAction = UnkTrackAction;

// Poses the action's 1D blend space with the arguments passed on; always true
// (src/game/CAIAimAction/CAIAimAction_Pose_lb8fa7c.cpp).
bool fn_7100b8fa7c(UnkAimAction* action, f32* angle, const base::math::Matrix44* matrix, u64* hash, UnkPosition* position,
                   bool flag, bool flag2);
void fn_7100b8fb48(UnkAimAction_b8fb48* self, const base::math::Matrix44* parent, const u64* bone, UnkAimSamples_b8fb48* out, f32 start, f32 end, f32 step);
