#pragma once

// UnkFreedVectorRecord: one definition for the 2 sources that each wrote it out. Name and layout are placeholders.
#include "base/UnkFreedVectorPair.h"
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkFreedVectorRecord {
    UnkFreedVector<u32> array;
    u64 unk_0x28[4];
};
