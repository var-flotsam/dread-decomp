#pragma once

// Unit 329's statics (tools/tu_map.py; the movie player's unit): the two header ids its static initialiser
// builds, the "in use" flag, the mutex and the two sub-allocators the movie library allocates from, set up
// by the pool's constructor and released by its destructor.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <nn/os.h>

#include "base/UnkDefaultAllocator.h"
#include "base/global/CStrId.h"
#include "types.h"

struct UnkTU329Statics {
    u8 in_use;  // set once the sub-allocators are set up
    u8 unk_0x1[3];
    u32 field_0x4;
    base::global::CStrId binaries;  // 0x8
    base::global::CStrId sources;   // 0x10
    nn::os::MutexType mutex;        // 0x18
    base::UnkSubAllocator allocator_a;  // 0x38, "VideoNX_Big"
    base::UnkSubAllocator allocator_b;  // 0x70, "VideoNX_Small"
};
static_assert(__builtin_offsetof(UnkTU329Statics, mutex) == 0x18, "statics layout");
static_assert(__builtin_offsetof(UnkTU329Statics, allocator_b) == 0x70, "statics layout");

extern UnkTU329Statics g_unk_7172699f08 __attribute__((visibility("hidden")));
