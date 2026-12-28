#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/global/CStrId.h"

struct UnkLuaDoorObj {
    virtual void vf_0x0();
    u8 pad_0x8[0xc8];
};

struct UnkLuaDoorTarget {
    u8 pad_0x0[0x30];
    u8 (*items)[0x80];  // 0x30
    u32 item_count;     // 0x38
    u8 pad_0x3c[0x16a8 - 0x3c];
    UnkLuaDoorObj* objects;  // 0x16a8
    base::global::CStrId* ids;             // 0x16b0
    u32 count;               // 0x16b8
};
