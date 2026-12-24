#pragma once

// UnkPairRef: one definition for the 2 sources that each wrote it out.
// Inferred names, layouts and comments are unchecked unless marked.
#include "base/UnkDestructors.h"
#include "game/UnkArray_untyped.h"
#include "types.h"

using UnkMovedId = base::UnkStrIdMember;

struct UnkPairRef {
    UnkMovedId* id;
    UnkArray* array;
};
