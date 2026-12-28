// Unit 56 (tools/tu_map.py; base::global::CRntFile's neighbours, base/global/CRntFile.h): the line reader
// and the copy constructor.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/global/CRntVector.h"
#include "base/global/CRntFile.h"
#include "types.h"

using base::global::CRntFile;

// Reads a line of at most `size` bytes from the position into the zeroed buffer; "\r" ends it as a
// "\n" (the byte after it is skipped too). False when nothing was read.
bool ReadRntFileLine(CRntFile* file, char* buffer, u32 size) {
    u64 limit = size;
    memset(buffer, 0, limit);
    u64 n = 0;
    for (;;) {
        if (n == limit)
            break;
        u64 position = file->position;
        if (n + position >= file->size)
            break;
        u8 c = file->data[position + n];
        buffer[n] = c;
        ++n;
        if (c == '\n')
            break;
        if (c == '\r') {
            buffer[n - 1] = '\n';
            ++n;
            break;
        }
    }
    file->position += n;
    return n != 0;
}

// Sets the position to the start, as fn_710007c00c(file, 0, 0) does.
static inline void SeekToStart(CRntFile* file) {
    u8* data = file->data;
    if (!data)
        return;
    u64 size = file->size;
    if (size == 0)
        file->position = 0;
    else if ((u64)data > (u64)data + size)
        file->position = size;
    else
        file->position = 0;
}

// Allocates `size` bytes from the file's allocator, taking the default one on first use.
static inline void* AllocateBlock(CRntFile* file, s64 size) {
    base::IAllocator* allocator = file->allocator;
    if (!allocator) {
        allocator = GetDefaultAllocator();
        file->allocator = allocator;
        if (!allocator)
            return nullptr;
    }
    return allocator->Allocate(size, file->alloc_align, file->alloc_flags);
}

void fn_710007beac(CRntFile* self, const CRntFile* other, u32 flags, base::IAllocator* allocator) {
    self->alloc_flags = flags;
    self->buffer = nullptr;
    self->swap = false;
    if (!allocator)
        allocator = other->allocator;
    self->allocator = allocator;
    self->alloc_align = other->alloc_align;
    self->in_place = other->in_place;
    self->binary = other->binary;
    self->borrowed = false;
    u64 size = other->size;
    u8* block = static_cast<u8*>(AllocateBlock(self, size));
    self->data = block;
    if (block) {
        self->size = size;
        self->position = 0;
    }
    memcpy(block, other->data, other->size);
    self->size = other->size;
    SeekToStart(self);
}
