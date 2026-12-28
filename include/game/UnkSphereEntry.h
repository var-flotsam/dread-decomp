#pragma once

// UnkSphereEntry: one definition for the 2 sources that each wrote it out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflCast.h"
#include "types.h"

struct UnkSphereEntry {
    u8 pad_0x0[0x10];
    base::reflection::ReflectedObject* object;  // 0x10
};
