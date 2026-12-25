#pragma once

// UnkValuesIdArrays: one definition for the 4 sources that each wrote it out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkIdPolyRecord.h"
#include "types.h"

struct UnkValuesIdArrays {
    u32 field_0x0;
    u32 field_0x4;
    u32 field_0x8;
    u32 field_0xc;
    base::global::CStrId id;
    UnkArraysRecord arrays;
    u32 field_0x78;

    UnkValuesIdArrays& operator=(const UnkValuesIdArrays& other) {
        field_0x0 = other.field_0x0;
        field_0x4 = other.field_0x4;
        field_0x8 = other.field_0x8;
        field_0xc = other.field_0xc;
        id = other.id;
        fn_7100e4f444(&arrays, &other.arrays);
        field_0x78 = other.field_0x78;
        return *this;
    }
};
