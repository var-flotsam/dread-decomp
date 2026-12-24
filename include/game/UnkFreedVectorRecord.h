#pragma once

// UnkFreedVectorRecord: one definition for the 2 sources that each wrote it out.
// Inferred names, layouts and comments are unchecked unless marked.
#include "base/UnkFreedVectorPair.h"
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkFreedVectorRecord {
    UnkFreedVector<u32> array;
    u64 unk_0x28[4];
};
