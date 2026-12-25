#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "types.h"

// A string id's data as the name read sees it: the text at +0x10 and a use count at +0x44 (a union
// member: the original reloads the id after the increment).
struct UnkStrIdText_b40a3 {
    u8 pad_0x0[0x10];
    base::global::CRntString str;
    u8 pad_0x10[0x34 - sizeof(base::global::CRntString)];
    union {
        s32 field_0x44;
    };
};
