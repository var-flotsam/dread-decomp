// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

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
