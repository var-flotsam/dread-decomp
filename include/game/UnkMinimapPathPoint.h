#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "types.h"

// A point of the marker's path, handed back in memory (a user-provided destructor makes it so).
// A point of the path, handed back in memory (as src/game/CMinimapData.cpp declares it).
struct UnkMinimapPathPoint {
    base::math::CVector3D v;
    ~UnkMinimapPathPoint() {}
};
