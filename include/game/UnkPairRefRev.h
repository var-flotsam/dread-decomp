// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

#include "base/UnkDestructors.h"
#include "game/UnkArray_untyped.h"
#include "types.h"

using UnkMovedId = base::UnkStrIdMember;

// The same reference in the other order (array first).
struct UnkPairRefRev {
    UnkArray* array;
    UnkMovedId* id;
};
