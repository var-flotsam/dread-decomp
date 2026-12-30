#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkPartArray_b218.h"
#include "game/UnkU16Array_b0228.h"
#include "types.h"

struct UnkArrayPair_7100e52f60 {
    UnkPartArray_b218 field_0x0;
    UnkU16Array_b0228 field_0x28;  // base::global::CRntVector<u16>'s layout
    u32 field_0x50;
    u32 field_0x54;
    u32 field_0x58;
    u32 field_0x5c;

    UnkArrayPair_7100e52f60(const UnkArrayPair_7100e52f60& other)
        : field_0x0(other.field_0x0), field_0x28(other.field_0x28), field_0x50(other.field_0x50),
          field_0x54(other.field_0x54), field_0x58(other.field_0x58), field_0x5c(other.field_0x5c) {}
};
static_assert(sizeof(UnkArrayPair_7100e52f60) == 0x60, "UnkArrayPair_7100e52f60 layout");
