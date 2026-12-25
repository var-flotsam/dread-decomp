#pragma once

// A growable array of counted references (base::global::CRntVector's layout), as the four reserves of
// src/game/GUI/CCustomMarkersDialog/fn_7100afe1d0.cpp see it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game_s2/UnkRefPtr.h"
#include "types.h"

struct UnkRefPtrArray {
    UnkRefPtr* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;
};
static_assert(sizeof(UnkRefPtrArray) == 0x28, "UnkRefPtrArray layout");
