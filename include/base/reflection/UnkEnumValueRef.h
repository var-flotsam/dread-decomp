#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// A reflected value: the value's storage at +0x8.
struct UnkEnumValueRef {
    void* field_0x0;
    s32* value;
};
