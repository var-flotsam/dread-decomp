// The base::snd::CSoundSystemATK unit's copy of the block pool's creation (base/UnkBlockArrayPool.h),
// with blocks of 0x128 bytes: the sound system's pool at +0x388, over its heap's sub-allocator
// (src/base/snd/CSoundSystemATK.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkBlockArrayPool.h"
#include "base/UnkDefaultAllocator.h"

void CSoundSystemATK_CreateBlockPool0x128(void* list, u64 count, u32 flags, base::UnkSubAllocator* allocator) {
    UnkBlockArrayPoolCreate<0x128>(static_cast<UnkBlockArrayPool*>(list), count, flags,
                                   reinterpret_cast<base::IAllocator*>(allocator));
}
