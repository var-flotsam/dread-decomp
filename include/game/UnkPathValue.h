#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/ChainedHashSet.h"
#include "types.h"

struct UnkPathValue {
    u8 unk_0x0[0x10];
    base::global::CFilePathStrId id;
};
