#pragma once

// UnkReflObj: one definition for the 2 sources that each wrote it out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflCast.h"
#include "types.h"

struct UnkReflObj {
    virtual const base::reflection::CClass* vf_0x0();
};
