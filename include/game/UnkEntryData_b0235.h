#pragma once

// A save slot's entry data (unit 2621, src/game/UnkTU2621/UnkTU2621_Save_ovb0235.cpp): 0x80 bytes, the
// first of which says whether the slot is used, then the profile's name.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "types.h"

struct alignas(8) UnkEntryData_b0235 {
    u8 bytes[0x80];
    base::global::CRntString name;  // 0x80
};

// Copies an entry.
void fn_7100afa4c0(UnkEntryData_b0235* self, const UnkEntryData_b0235* other);
