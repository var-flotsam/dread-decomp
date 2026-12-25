#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

template <u64 Size>
struct UnkUnassignedElem {
    u64 words[Size / 8];
    UnkUnassignedElem& operator=(const UnkUnassignedElem&) { return *this; }
};
