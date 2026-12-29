#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkFrameSource.h"
#include "types.h"

struct UnkFrameOwner {
    u8 pad_0x0[0x18];
    UnkFrameSource source;  // 0x18
};
static_assert(__builtin_offsetof(UnkFrameOwner, source) == 0x18, "UnkFrameOwner layout");
