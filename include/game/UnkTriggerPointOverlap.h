#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"

struct UnkTriggerPointOverlap {
    void* entity;
    base::math::Vector3 point;

    UnkTriggerPointOverlap() : point(0.0f, 0.0f, 0.0f) {}
};
