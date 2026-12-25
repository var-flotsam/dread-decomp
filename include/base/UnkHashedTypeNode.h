#pragma once

// UnkHashedTypeNode: one definition for the 3 sources that each wrote it out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkInner.h"
#include "types.h"

struct UnkHashedTypeNode {
    u8 pad_0x0[8];
    UnkInner* inner_0x8;
};
