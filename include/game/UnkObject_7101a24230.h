#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// An object with the vtable g_unk_7101a24230 (CBehaviorTreeAIComponent's), as its constructors set it up: the bytes
// at +0x146ac and +0x146b8 are cleared. Another view of reflected/CBehaviorTreeAIComponent.h.
struct UnkObject_7101a24230 {
    void* vtable;
    u8 pad_0x8[0x146ac - 0x8];
    u8 block_0x146ac[7];
    u8 pad_0x146b3[0x146b8 - 0x146b3];
    u8 block_0x146b8[0x10];
};
