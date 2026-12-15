#pragma once

// Unit 329's statics (tools/tu_map.py; next to media::CMovieStreamNx): the "in use" flag of the movie
// pool, the unit's two header ids, the pool's mutex and its two sub-allocators. Set up by the unit's
// static initialiser (src/game/UnkTU329/UnkTU329_Init_l224c70.cpp) and used by the pool
// (src/game/UnkTU329/UnkTU329_Pool_ovb0224.cpp). Names are placeholders.
#include <nn/os.h>

#include "base/UnkDefaultAllocator.h"
#include "base/global/CStrId.h"
#include "types.h"

struct UnkTU329Statics {
    u8 in_use;                          // 0x0
    u8 pad_0x1[3];
    u32 field_0x4;                      // 0x4
    base::global::CStrId binaries;      // 0x8
    base::global::CStrId sources;       // 0x10
    nn::os::MutexType mutex;            // 0x18
    base::UnkSubAllocator allocator_a;  // 0x38, "VideoNX_Big"
    base::UnkSubAllocator allocator_b;  // 0x70, "VideoNX_Small"
};
static_assert(__builtin_offsetof(UnkTU329Statics, mutex) == 0x18, "UnkTU329Statics layout");
static_assert(__builtin_offsetof(UnkTU329Statics, allocator_b) == 0x70, "UnkTU329Statics layout");

extern UnkTU329Statics g_unk_7172699f08 __attribute__((visibility("hidden")));
