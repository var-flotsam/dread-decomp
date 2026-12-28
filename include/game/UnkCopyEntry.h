#pragma once

// UnkCopyEntry: one definition for the 2 sources that each wrote it out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "types.h"

struct UnkCopyEntry {
    base::UnkStrIdMember id;
    u8 unk_0x8[0x10];
};
