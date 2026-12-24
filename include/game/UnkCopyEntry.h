#pragma once

// UnkCopyEntry: one definition for the 2 sources that each wrote it out.
// Inferred names, layouts and comments are unchecked unless marked.
#include "base/UnkDestructors.h"
#include "types.h"

struct UnkCopyEntry {
    base::UnkStrIdMember id;
    u8 unk_0x8[0x10];
};
