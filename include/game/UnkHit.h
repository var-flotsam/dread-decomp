#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkRef_aaac80.h"
#include "types.h"

struct UnkQueryObj;

struct UnkHit {
    UnkQueryObj* obj;
    UnkRef_aaac80 field_0x8;
    UnkRef_aaac80 field_0x10;
    s32 field_0x18 = -1;
    f32 field_0x1c[12] = {};
};
