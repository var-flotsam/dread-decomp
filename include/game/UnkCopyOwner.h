#pragma once

// UnkCopyOwner: one definition for the 2 sources that each wrote it out.
// Inferred names, layouts and comments are unchecked unless marked.
#include "game/UnkCopyEntry.h"
#include "types.h"

struct UnkCopyOwner {
    u8 unk_0x0[0xd0];
    UnkCopyEntry* dst;
    base::UnkStrIdMember* src;
    u32 count;
};
