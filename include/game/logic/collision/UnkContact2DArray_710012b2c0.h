#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkContact2D.h"
#include "types.h"

// The contacts the edge test finds: the pair tests' UnkContactBuffer<2> (game/malloc.h declares it).
struct UnkContact2DArray_710012b2c0 {
    u32 count;
    u8 storage[2 * sizeof(UnkContact2D)];

    const UnkContact2D* begin() const { return reinterpret_cast<const UnkContact2D*>(storage); }
    const UnkContact2D* end() const { return begin() + count; }
};
