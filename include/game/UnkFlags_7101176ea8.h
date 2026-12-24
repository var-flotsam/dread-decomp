#pragma once

#include "types.h"

// A set of bits passed by value, through memory: an action request's insert flags and a mask of timeline
// layers (fn_7101177044), or a set of sound groups (fn_7100108c58).
struct UnkFlags_7101176ea8 {
    u32 value;
    UnkFlags_7101176ea8(u32 v) : value(v) {}
    UnkFlags_7101176ea8(const UnkFlags_7101176ea8& o) : value(o.value) {}
    UnkFlags_7101176ea8& operator=(const UnkFlags_7101176ea8& o) {
        value = o.value;
        return *this;
    }
};
