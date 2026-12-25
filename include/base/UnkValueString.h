#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkAssignedString.h"

struct UnkValueString {
    u32 value;
    UnkAssignedString string;

    UnkValueString& operator=(const UnkValueString& other) {
        value = other.value;
        string = other.string;
        return *this;
    }
};
