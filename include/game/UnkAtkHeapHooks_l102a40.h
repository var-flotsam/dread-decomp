#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDefaultAllocator.h"
#include "types.h"

struct UnkAtkHeapHooks_l102a40 {
    u64 field_0x0;
    base::UnkSubAllocator allocator;  // 0x8
    u8 heap[8];                       // 0x40
    void* last;                       // 0x48
    void (*on_alloc)(void* arg, UnkAtkHeapHooks_l102a40* heap);  // 0x50
    void* on_alloc_arg;                                          // 0x58
    void (*on_free)(void* arg, UnkAtkHeapHooks_l102a40* heap);   // 0x60
    void* on_free_arg;                                           // 0x68
};
