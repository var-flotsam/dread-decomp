#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "types.h"

// What fn_7100fc7c7c returns: a string with inline storage, base::global::TRntString256
// (base/global/TRntString256.h) with its destructor written here.
struct UnkString_7100fc7c7c {
    // A union member: the destructor below clears and destroys it itself.
    union {
        base::global::CRntString str;
    };
    u8 storage[0x118];
    ~UnkString_7100fc7c7c() {
        CRntString_Clear(&str);
        CRntString_Destroy(&str);
    }
};
static_assert(sizeof(UnkString_7100fc7c7c) == 0x148, "UnkString_7100fc7c7c layout");
