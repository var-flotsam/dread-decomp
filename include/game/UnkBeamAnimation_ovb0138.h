#pragma once

// UnkBeamAnimation_ovb0138: one definition for the 2 sources that each wrote it out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflCast.h"
#include "types.h"

struct UnkBeamAnimation_ovb0138 : base::reflection::ReflectedObject {
    u8 pad[0x530 - sizeof(base::reflection::ReflectedObject)];
    u32 field_0x530;
};
