#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "types.h"

// A file-path id built from a string; returned in memory.
struct UnkPathId_lfa6ad0 {
    base::global::FilePathStrIdBase id;
    explicit UnkPathId_lfa6ad0(const base::global::CRntString& str) { fn_710001a270(&id, str, true); }
    UnkPathId_lfa6ad0(const UnkPathId_lfa6ad0& other);
};
