#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkPathId;

struct UnkPathKey {
    u8 data[0x10];
    UnkPathKey(const UnkPathId* path);  // fn_710008d2ec
    ~UnkPathKey();                      // fn_710008d8e8
};
