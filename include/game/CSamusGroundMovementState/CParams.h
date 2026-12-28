#pragma once

// CParams: functions of this translation unit that other files call (tools/tu_map.py unit 1462,
// 0x710099d0f0-0x710099f3d8). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkStandState_A6_b70;
struct UnkSamusGroundState;
void fn_710099d6f0(UnkStandState_A6_b70* self, s32 kind);
void fn_710099db00(UnkSamusGroundState* self, bool skip);
