#pragma once

// The 2D bounds of the camera's view (the CCameraComponent unit fills it, the liquid simulation reads
// it).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

class CCameraComponent;

struct UnkCameraViewBox {
    f32 minX, minY, maxX, maxY;
};

// The view's bounds (false when there is none).
bool fn_71010e53dc(CCameraComponent* self, UnkCameraViewBox* box);
