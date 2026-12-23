#pragma once

// Unit 1094 (behaviortree::CXParasiteChooseWanderPositionAction): globals that other files use. One declaration per
// symbol: include this instead of declaring one. Names and layouts are placeholders.
#include "types.h"

// Four diagonal angles in degrees; the unit's static initialiser (src/game/UnkDiagonalAngles.cpp) fills them.
struct UnkAngles4 {
    f32 v[4];
};

extern UnkAngles4 g_unk_717270ae88;
