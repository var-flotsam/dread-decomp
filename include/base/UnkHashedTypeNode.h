#pragma once

// UnkHashedTypeNode: one definition for the 3 sources that each wrote it out. Name and layout are placeholders.
#include "base/UnkInner.h"
#include "types.h"

struct UnkHashedTypeNode {
    u8 pad_0x0[8];
    UnkInner* inner_0x8;
};
