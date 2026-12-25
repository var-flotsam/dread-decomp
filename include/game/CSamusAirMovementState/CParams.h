#pragma once

// CSamusAirMovementState::CParams: functions of this translation unit that other files use (tools/tu_map.py unit
// 1455). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkAirState_l989278;
// Three steps of the air state's update; `dt` is the update context, whose first word is the frame's time.
void fn_710098996c(UnkAirState_l989278* self, const f32* dt);
void fn_7100989ba4(UnkAirState_l989278* self, const f32* dt);
void fn_710098a660(UnkAirState_l989278* self, const f32* dt);
