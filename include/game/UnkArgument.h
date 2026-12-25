#pragma once

// UnkArgument: one definition for the 5 sources that each wrote it out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

template <class T>
struct UnkArgument {
    u8 unk_0x0[8];
    T* field_0x8;
};
