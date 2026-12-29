#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkFXObjectVt;

struct UnkFXObject {
    const UnkFXObjectVt* vt;
    u8 pad_0x8[0xa0];
    f32 value[4];  // 0xa8
};
