#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"

struct UnkStrIdTriple {
    base::UnkStrIdMember id_0x0;
    base::UnkStrIdMember id_0x8;
    base::UnkStrIdMember id_0x10;

    __attribute__((always_inline)) ~UnkStrIdTriple() {}
};
