#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

struct UnkEntry_u207 {
    void* target;
    base::global::CStrId id;
    UnkEntry_u207(const UnkEntry_u207& other) : target(other.target), id(other.id) {}
};
