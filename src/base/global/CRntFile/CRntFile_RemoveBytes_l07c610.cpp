// Unit 56 (base::global::CRntFile): removes up to `count` bytes at the position from the contents,
// moving the rest down into a smaller block (or freeing the block when nothing is left).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/global/CRntFile.h"
#include "types.h"

using base::global::CRntFile;

namespace {

inline u8* AllocateBlock(CRntFile* file, u64 size) {
    if (!file->allocator) {
        file->allocator = GetDefaultAllocator();
        if (!file->allocator)
            return nullptr;
    }
    return static_cast<u8*>(file->allocator->Allocate(size, file->alloc_align, file->alloc_flags));
}

inline void FreeBlock(CRntFile* file) {
    if (file->allocator)
        file->allocator->Free(file->data);
}

}  // namespace

void fn_710007c610(CRntFile* file, u64 count) {
    u64 position = file->position;
    u64 left = file->size - position;
    u64 removed = left < count ? left : count;
    if (removed == 0)
        return;
    u64 remaining = file->size - removed;
    if (remaining != 0) {
        // What stays of the contents moves into a block of its own size.
        u8*& data = file->data;
        u8* block = AllocateBlock(file, remaining);
        if (position)
            memcpy(block, data, position);
        u64 tail = removed + position;
        u64 tail_size = file->size - tail;
        if (tail_size)
            memcpy(block + position, data + tail, tail_size);
        FreeBlock(file);
        data = block;
    } else {
        FreeBlock(file);
        file->data = nullptr;
    }
    file->size = remaining;
}
