// The heap buffer's out-of-line constructor.
#include "base/HeapBuffer.h"

using base::HeapBuffer;

void fn_71000810cc(HeapBuffer* self, u64 size, base::IAllocator* allocator, s32 align, u32 flags) {
    new (self) HeapBuffer(size, allocator, align, flags);
}
