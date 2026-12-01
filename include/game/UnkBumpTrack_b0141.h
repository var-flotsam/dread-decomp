#pragma once

// UnkBumpTrack_b0141: one definition for the 3 sources that each wrote it out. Name and layout are placeholders.
#include "base/UnkCloneRecords.h"
#include "types.h"

struct UnkBumpTrack_b0141 {
    u8 pad_0x0[0x18];
    base::global::CStrId id;  // 0x18
    base::UnkStrIdVec ids;  // 0x20
};
