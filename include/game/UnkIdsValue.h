#pragma once

// UnkIdsValue: one definition for the 2 sources that each wrote it out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkHandleCallbackSet.h"
#include "types.h"

struct UnkIdsValue {
    base::global::CStrId first;
    base::global::CStrId second;
    u32 field_0x10;

    __attribute__((always_inline)) UnkIdsValue& operator=(const UnkIdsValue& other) {
        first = other.first;
        second = other.second;
        field_0x10 = other.field_0x10;
        return *this;
    }
};
