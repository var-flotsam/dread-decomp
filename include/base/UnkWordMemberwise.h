#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// A 32-bit word with an assignment of its own. UnkValues2Memberwise (base/UnkValues2Memberwise.h) is the same with two
// words.
struct UnkWordMemberwise {
    u32 field_0x0;

    UnkWordMemberwise& operator=(const UnkWordMemberwise& other) {
        field_0x0 = other.field_0x0;
        return *this;
    }
};
