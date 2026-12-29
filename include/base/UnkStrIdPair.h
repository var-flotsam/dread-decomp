#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"

// Two string ids, copied and destroyed as a pair.
struct UnkStrIdPair {
    base::global::CStrId first;
    base::global::CStrId second;
};
