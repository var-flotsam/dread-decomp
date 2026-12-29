#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "types.h"

struct UnkBaseTriggerActor {
    u8 pad_0x0[0x30];
    base::global::CStrId name;  // 0x30
    base::math::Matrix44 transform;  // 0x38
};
