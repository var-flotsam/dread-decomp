#pragma once

// One effect CCharClassFXComponent has loaded ahead (the name is inferred: no RTTI, reflected type or string names
// it): the read (fn_710078f9a8) takes the path, a count and a kind from the file and hands the three to the model
// manager (fn_71011aa0d4); the destructor (fn_710078f700) gives them back.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "types.h"

struct FXPreload {
    base::global::CFilePathStrId path;
    u32 count;
    u32 kind;
};
static_assert(sizeof(FXPreload) == 0x10, "FXPreload layout");
