#pragma once

#include "types.h"

// A shared zero whose constructor is not constexpr, so the static is guarded.
// Inferred names, layouts and comments are unchecked unless marked.
struct UnkStaticZero_71726b5354 {
    u32 value;
    UnkStaticZero_71726b5354() : value(0) {}
};

inline const UnkStaticZero_71726b5354& UnkGetStaticZero_71726b5354() {
    static UnkStaticZero_71726b5354 s_value;
    return s_value;
}
