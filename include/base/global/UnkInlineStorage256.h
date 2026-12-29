#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// The 0x100 bytes of inline storage that follow a string (base::global::CRntString), with the allocator that
// hands them out. The owner's constructor stores the vtable.
struct UnkInlineStorage256 {
    void* vtable;
    u8 pad_0x8[0x100];
    void* field_0x108;
    u32 field_0x110;
};
static_assert(sizeof(UnkInlineStorage256) == 0x118, "UnkInlineStorage256 layout");
