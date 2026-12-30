#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// An element of `Size` bytes whose move constructor calls `Move` (for base::refl_IterValueMove,
// base/UnkCollectionIter.h).
template <void (*Move)(void*, void*), u64 Size>
struct UnkMovedElem {
    u64 words[Size / 8];

    inline UnkMovedElem(UnkMovedElem&& other) { Move(this, &other); }
};
