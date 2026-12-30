#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

// An element (0x10 bytes) of the ring buffer of 64 at +0x430 of the object fn_7100eea334 takes.
struct UnkElement_7100eea334 {
    base::global::CStrId id;
    u8 field_0x8;
    u8 field_0x9;
    u8 field_0xa;
    u8 pad_0xb[5];
};
static_assert(sizeof(UnkElement_7100eea334) == 0x10, "UnkElement_7100eea334 layout");

struct UnkObject_7100eea334 {
    u8 pad_0x0[0x110];
    u32 field_0x110;
    u8 pad_0x114[0x30c];
    UnkElement_7100eea334* write;       // 0x420
    u64 count;                          // 0x428
    UnkElement_7100eea334 storage[64];  // 0x430
};
static_assert(__builtin_offsetof(UnkObject_7100eea334, write) == 0x420, "UnkObject_7100eea334 layout");
static_assert(__builtin_offsetof(UnkObject_7100eea334, storage) == 0x430, "UnkObject_7100eea334 layout");
