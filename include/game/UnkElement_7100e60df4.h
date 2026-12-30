#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkFreedVectorPair.h"
#include "base/global/CStrId.h"
#include "types.h"

// An element (0x80 bytes) of the array fn_7100e60df4 grows: an id and an array pair.
struct UnkElement_7100e60df4 {
    u32 field_0x0;
    u32 field_0x4;
    u32 field_0x8;
    u32 field_0xc;
    base::global::CStrId id;
    UnkFreedVectorPair pair;
    u32 field_0x78;
};
static_assert(sizeof(UnkElement_7100e60df4) == 0x80, "UnkElement_7100e60df4 layout");
