#pragma once

// UnkFreedVectorRecord: one definition for the 2 sources that each wrote it out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkFreedVectorPair.h"
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkFreedVectorRecord {
    UnkFreedVector<u32> array;
    u64 unk_0x28[4];
};
