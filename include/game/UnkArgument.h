#pragma once

// UnkArgument: one definition for the 5 sources that each wrote it out. Name and layout are placeholders.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

template <class T>
struct UnkArgument {
    u8 unk_0x0[8];
    T* field_0x8;
};
