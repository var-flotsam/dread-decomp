#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// A shared zero whose constructor is not constexpr, so the static is guarded. Names are placeholders.
struct UnkStaticZero_71726b5354 {
    u32 value;
    UnkStaticZero_71726b5354() : value(0) {}
};

inline const UnkStaticZero_71726b5354& UnkGetStaticZero_71726b5354() {
    static UnkStaticZero_71726b5354 s_value;
    return s_value;
}
