// Unit 329: the movie library's reallocate callback over the unit's two sub-allocators (blocks of
// 512 KiB and more from the first), each step under the statics' mutex.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/UnkDefaultAllocator.h"
#include "game/UnkMutexLock.h"
#include "game/UnkTU329Statics.h"
#include "game/UnkTU58.h"
#include "types.h"

using base::UnkSubAllocator;

bool fn_71000814d4(UnkSubAllocator* self, void* ptr);

static inline void* Allocate(u64 size) {
    UnkMutexLock lock(&g_unk_7172699f08.mutex);
    UnkSubAllocator* allocator = size >= 0x80000 ? &g_unk_7172699f08.allocator_a : &g_unk_7172699f08.allocator_b;
    return fn_71000813e4(allocator, size, 8, 0x54);
}

static inline void Free(void* ptr) {
    UnkMutexLock lock(&g_unk_7172699f08.mutex);
    // The sub-allocator that holds the block.
    UnkSubAllocator* owner = nullptr;
    if (fn_71000814d4(&g_unk_7172699f08.allocator_a, ptr))
        owner = &g_unk_7172699f08.allocator_a;
    if (fn_71000814d4(&g_unk_7172699f08.allocator_b, ptr))
        owner = &g_unk_7172699f08.allocator_b;
    if (owner)
        owner->vf_0x48(ptr);
}

static inline u64 SizeOf(void* ptr) {
    UnkMutexLock lock(&g_unk_7172699f08.mutex);
    // The sub-allocator that holds the block.
    UnkSubAllocator* owner = nullptr;
    if (fn_71000814d4(&g_unk_7172699f08.allocator_a, ptr))
        owner = &g_unk_7172699f08.allocator_a;
    if (fn_71000814d4(&g_unk_7172699f08.allocator_b, ptr))
        owner = &g_unk_7172699f08.allocator_b;
    return owner ? owner->vf_0x50(ptr) : 0;
}

__attribute__((visibility("hidden"))) void* fn_7100223980(void* pointer, u64 size, void* user) {
    if (!pointer)
        return Allocate(size);
    if (size == 0) {
        Free(pointer);
        return nullptr;
    }
    u64 old_size = SizeOf(pointer);
    if (old_size >= size)
        return pointer;
    void* result = Allocate(size);
    memcpy(result, pointer, old_size);
    Free(pointer);
    return result;
}
