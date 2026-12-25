#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// A 0x48-byte pool slot: an array of 12-byte entries, then bytes no source names yet.
struct UnkStruct_0xc {
    u32 field_0x0;
    u32 field_0x4;
    u32 field_0x8;
};

struct UnkStruct_0x48 {
    UnkStruct_0xc* entries;
    u8 pad_0x8[0x40];
};

struct UnkPool_0x48 {
    UnkStruct_0x48* slots;
    u32 count;
};
