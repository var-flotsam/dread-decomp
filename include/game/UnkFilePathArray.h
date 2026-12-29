#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../src/game/UnkUnit2601/UnkUnit2601_VecCopy_b56.h"

// An array of 0x18-byte entries that each start with a file path id, copied out of line; a move takes the
// other's array.
struct UnkFilePathArray {
    UnkPathRecordVec_b56 vec;

    UnkFilePathArray(const UnkFilePathArray& other) { fn_7100f85f00(&vec, &other.vec); }
    UnkFilePathArray(UnkFilePathArray&& other) {
        vec.data = other.vec.data;
        vec.count = other.vec.count;
        vec.capacity = other.vec.capacity;
        vec.step = other.vec.step;
        vec.field_0x14 = other.vec.field_0x14;
        vec.flags = other.vec.flags;
        vec.allocator = other.vec.allocator;
        other.vec.data = nullptr;
        other.vec.count = 0;
        other.vec.capacity = 0;
    }
    ~UnkFilePathArray() { vec.Free(); }
};
