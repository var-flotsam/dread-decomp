// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

#include "game/UnkTU2553.h"
#include "types.h"

// fn_71005077f8's id type (src/game/CEmmyGrabSamusAttack/fn_71005077f8.cpp): a data pointer with a
// user copy constructor, returned through x8.
struct UnkStrId_71005077f8 {
    base::global::StringPoolEntry* data;
    UnkStrId_71005077f8(const base::global::StrIdBase& other) : data(other.data) {
        if (&g_string_pool->empty != data)
            ++data->ref_count;
    }
    UnkStrId_71005077f8(const UnkStrId_71005077f8& other);
};
