#pragma once

// UnkNamedElem38: one definition for the 3 sources that each wrote it out. Name and layout are placeholders.
#include "base/global/CRntString.h"
#include "types.h"

struct UnkNamedElem38 {
    u64 field_0x0;
    base::global::CRntString name;
    u8 unk_end[0x38 - 0x8 - sizeof(base::global::CRntString)];
};
