#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "game/UnkArray_untyped.h"
#include "types.h"

using UnkMovedId = base::UnkStrIdMember;

// An element of parallel arrays of arrays and ids.
struct UnkPairCursor {
    UnkArray* arrays;
    UnkMovedId* ids;
    u32 index;
};
