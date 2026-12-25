#pragma once

// A heap buffer that owns one block from an allocator (vtable via GOT 0x7101cbc2b8, the only table of its
// slot family: tools/vtables.py family 2708). The file devices read a file into one (base::file::nx's
// fn_710002ed98 builds it, fn_71000810cc), and a base::global::CRntFile can read its contents in place
// (CRntFile::buffer). The class's name is inferred from what it does; the member and method names are
// inferred too.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include <new>

#include "base/global/CRntVector.h"
#include "types.h"

namespace base {

struct HeapBuffer {
    // Allocates `size` bytes at once, from the default allocator when none is given.
    HeapBuffer(u64 size, IAllocator* allocator, s32 align, u32 flags);

    // fn_7100081150, and the deleting one fn_7100081198: frees the block through the allocator.
    virtual ~HeapBuffer();
    // fn_7100081278: whether a block is held.
    virtual bool IsAllocated() const;
    // fn_71000811e0: frees the block and empties the buffer.
    virtual void Free();
    // fn_7100081288: stores 3 through the pointer it is given; its role is not known.
    virtual void vf_0x20();
    // fn_7100081294: the contents.
    virtual void* Contents() const;
    // fn_710008129c: their size in bytes.
    virtual u64 Size() const;
    // fn_71000812a4: the contents, to write (the devices read the file into them).
    virtual void* MutableContents();
    // fn_7100081214: reallocates the block at `size` bytes, keeping what fits.
    virtual void Resize(u64 size);

    IAllocator* allocator;  // +0x8
    void* data;
    u64 size;
    s32 align;  // +0x20
    u32 flags;
};

inline HeapBuffer::HeapBuffer(u64 size, IAllocator* allocator, s32 align, u32 flags)
    : allocator(allocator), data(nullptr), size(size), align(align), flags(flags) {
    if (size) {
        if (!allocator)
            this->allocator = allocator = GetDefaultAllocator();
        data = allocator->Allocate(size, align, flags);
    }
}

}  // namespace base
