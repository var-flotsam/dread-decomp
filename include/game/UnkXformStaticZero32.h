#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// A zero whose constructor isn't constexpr, so the static is guarded.
struct UnkXformStaticZero32 {
    u32 value;
    UnkXformStaticZero32() : value(0) {}
};
