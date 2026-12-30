#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkMeshPlace_l54a3a8.h"

// `point` with both components negated.
inline UnkPoint_l54a3a8 NegatePoint(const UnkPoint_l54a3a8& point) {
    return UnkPoint_l54a3a8(-point.x, -point.y);
}
