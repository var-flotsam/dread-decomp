// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

#include "types.h"

// A position returned in memory (x8): 16 bytes, not trivially copyable.
struct UnkActorPosition {
    f32 x, y, z, w;
    UnkActorPosition(const UnkActorPosition& other);
};
