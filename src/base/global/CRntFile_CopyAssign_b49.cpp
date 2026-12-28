// base::global::CRntFile (include/base/global/CRntFile.h), unit 56: the copy assignment
// (fn_710007e258). The block is released unless it is borrowed: by deleting the buffer it is read from
// in place when there is one, else back to the allocator. A block of the other's size is then
// allocated (fn_710007bf9c, inline), the contents copied, and the position moved to the start
// (fn_710007c00c, inline).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/HeapBuffer.h"
#include "base/global/CRntFile.h"
#include "types.h"

using base::global::CRntFile;

namespace {

// As src/base/global/CRntFile.cpp.
inline void* AllocateBlock(CRntFile* file, s64 size) {
    base::IAllocator* allocator = file->allocator;
    if (!allocator) {
        allocator = GetDefaultAllocator();
        file->allocator = allocator;
        if (!allocator)
            return nullptr;
    }
    return allocator->Allocate(size, file->alloc_align, file->alloc_flags);
}

inline bool Allocate(CRntFile* file, s64 size) {
    u8* block = static_cast<u8*>(AllocateBlock(file, size));
    file->data = block;
    if (block) {
        file->size = size;
        file->position = 0;
    }
    return block != nullptr;
}

inline void Rewind(CRntFile* file) {
    u8* data = file->data;
    if (!data)
        return;
    u64 offset = 0;
    u64 size = file->size;
    if (offset >= size) {
        file->position = size;
        return;
    }
    if ((u64)data + offset > (u64)data + size)
        file->position = size;
    else
        file->position = offset;
}

}  // namespace

CRntFile* CRntFile_CopyAssign(CRntFile* self, const CRntFile* other) {
    if (self != other) {
        if (!self->borrowed && self->data) {
            if (self->buffer) {
                delete self->buffer;
                self->buffer = nullptr;
            } else if (self->allocator) {
                self->allocator->Free(self->data);
            }
            self->data = nullptr;
        }
        Allocate(self, other->size);
        memcpy(self->data, other->data, other->size);
        self->size = other->size;
        Rewind(self);
    }
    return self;
}
