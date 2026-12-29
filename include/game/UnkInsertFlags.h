#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// A word of an insert request (its insert flags or its layers) with an assignment of its own, so that the request's
// assignment copies the two one by one after the block of plain members. TActionInsertFlagset
// (game/TActionInsertFlagset.h) is the reflected flag set.
struct UnkInsertFlags {
    u32 bits;

    explicit UnkInsertFlags(u32 bits_) : bits(bits_) {}
    UnkInsertFlags(const UnkInsertFlags& other) = default;
    UnkInsertFlags& operator=(const UnkInsertFlags& other) {
        bits = other.bits;
        return *this;
    }
};
