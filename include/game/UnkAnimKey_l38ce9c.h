#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

// An animation key: the hash of a name.
struct UnkAnimKey_l38ce9c {
    u64 hash;
    explicit UnkAnimKey_l38ce9c(const base::global::CStrId& name) : hash(name.data->Key()) {}
};
