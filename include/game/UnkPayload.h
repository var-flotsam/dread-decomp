#pragma once

// UnkPayload: one definition for the 2 sources that each wrote it out. Name and layout are placeholders.
#include "base/global/CStrId.h"
#include "types.h"

struct UnkPayload {
    u8 pad_0x0[0x10];
    UnkPayload* field_0x10;
    u8 pad_0x18[0x20];
    base::global::CStrId field_0x38;
};
