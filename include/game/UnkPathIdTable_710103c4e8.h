#pragma once

// UnkPathIdTable_710103c4e8: one definition for the 2 sources that each wrote it out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkPathIdListPair_710103a240 {
    base::global::CRntVector<base::global::CFilePathStrId> first{0xf};
    base::global::CRntVector<base::global::CFilePathStrId> second{0xf};
};

struct UnkPathIdTable_710103c4e8 {
    UnkPathIdListPair_710103a240 slots[16];
};
