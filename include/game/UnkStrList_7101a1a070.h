#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/file/nx/UnkStrList_l02e468.h"

// A list of strings filled by the argument reader's "S": UnkStrList_l02e468 (base/file/nx/UnkStrList_l02e468.h) with a
// destructor.
struct UnkStrList_7101a1a070 : UnkStrList_l02e468 {
    ~UnkStrList_7101a1a070() {
        vtable = g_unk_7101a1a070 + 2;
        ClearDestroying();
    }
};
