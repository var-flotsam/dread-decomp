#pragma once

// UnkPairRef: one definition for the 2 sources that each wrote it out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "game/UnkArray_untyped.h"
#include "types.h"

using UnkMovedId = base::UnkStrIdMember;

struct UnkPairRef {
    UnkMovedId* id;
    UnkArray* array;
};
