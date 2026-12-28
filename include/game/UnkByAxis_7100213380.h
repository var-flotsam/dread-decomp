#pragma once

// The order that a range of a box tree's entries is sorted in (fn_7100213380): by the centre's coordinate on one
// axis. src/game_s7/fn_7100213380.cpp has the sort and the comparison.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkBoxQ_7100213380;
struct UnkByAxis_7100213380 {
    u32 axis;
    bool operator()(const UnkBoxQ_7100213380& a, const UnkBoxQ_7100213380& b) const;
};
