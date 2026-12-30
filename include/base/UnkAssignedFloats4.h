#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// Four floats assigned one by one. UnkVec4 (game/UnkVec4.h) has the same layout and a default assignment.
struct UnkAssignedFloats4 {
    f32 field_0x0;
    f32 field_0x4;
    f32 field_0x8;
    f32 field_0xc;

    UnkAssignedFloats4& operator=(const UnkAssignedFloats4& other) {
        field_0x0 = other.field_0x0;
        field_0x4 = other.field_0x4;
        field_0x8 = other.field_0x8;
        field_0xc = other.field_0xc;
        return *this;
    }
};
