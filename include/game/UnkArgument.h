#pragma once

// UnkArgument: one definition for the 5 sources that each wrote it out.
// Inferred names, layouts and comments are unchecked unless marked.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

template <class T>
struct UnkArgument {
    u8 unk_0x0[8];
    T* field_0x8;
};
