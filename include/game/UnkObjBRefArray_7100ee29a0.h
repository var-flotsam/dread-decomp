#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkObjB_b189;

// What the entries of the sub-area manager's list at +0x930 point to.
struct UnkObjBRef_7100ee29a0 {
    u8 pad_0x0[0x10];
    UnkObjB_b189* object;  // 0x10
};

// The sub-area manager's list at +0x930.
struct UnkObjBRefArray_7100ee29a0 {
    u8 pad_0x0[0x8];
    UnkObjBRef_7100ee29a0** data;  // 0x8
    u32 count;                     // 0x10

    UnkObjBRef_7100ee29a0** begin() const { return data; }
    UnkObjBRef_7100ee29a0** end() const { return data + count; }
};
