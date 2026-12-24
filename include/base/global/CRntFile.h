#pragma once

// base::global::CRntFile: a file held in memory (0x38 bytes). The name comes from reflection: the unit
// tools/tu_map.py puts fn_710007bb30 in registers it (initialiser fn_710007e600; its class function
// "DumpBinary" is fn_710007e4e8, described by fn_710007bdd8). include/base/UnkHashStream.h has an alias of
// this type and declares its constructor, size getter and destructor. The members' names are inferred from
// the code that reads and writes them.
//
// The file is open once `data` is set: a block from the allocator at +0x0, of which the first
// `size` bytes are the contents. `position` is the read/write offset into it. A file opened by path
// for reading only (fn_710007c1ac) reads a device's buffer in place instead (`buffer`, `in_place`);
// one made over a buffer someone else keeps (fn_710007c080) does not release it (`borrowed`). The
// names of the members from `buffer` on are inferred from the code that reads and writes them.
//
// Names, layouts and comments in this file: (checked #1411)

#include "base/global/CRntVector.h"
#include "types.h"

namespace base {
struct HeapBuffer;  // base/HeapBuffer.h
}

namespace base::global {

struct CRntFile {
    // +0x0: the one the constructor was given; when that is null, the default one from the first allocation on
    base::IAllocator* allocator;
    u64 position;                   // +0x8
    u32 alloc_flags;                // +0x10: the allocation flags (0x3d for the property bag's)
    u8* data;  // +0x18: null while no block is allocated
    u64 size;  // +0x20
    // +0x28: the buffer whose contents `data` points into, when the file reads one in place: the
    // device's read of a path (fn_710007c1ac, through the file registry) or the caller's buffer
    // (fn_710007c080). The destructor (fn_710007c0e4) and the copy assignment (fn_710007e258) delete it
    // instead of freeing `data` through the allocator; the constructors (fn_710007be8c, fn_710007beac)
    // clear it.
    base::HeapBuffer* buffer;
    u8 alloc_align;  // +0x30: the alignment byte passed to the allocator
    bool swap;       // +0x31: reads swap the bytes of each element (2, 4 and 8 byte ones)
    // +0x32: the file was opened to read `buffer`'s contents in place: set by fn_710007c1ac when the mode has
    // neither "w" nor "a", and by fn_710007c080; cleared once fn_710007c1ac has copied the contents. The copy
    // constructor (fn_710007beac) copies the flag although the copy has a block of its own and no `buffer`.
    bool in_place;
    // +0x33: the mode has "b" (fn_710007c1ac, which passes it on to the registry's open); set by
    // fn_710007c080, copied by fn_710007beac.
    bool binary;
    // +0x34: the contents belong to someone else: the destructor and the copy assignment release
    // nothing, and fn_710007c1ac will not open such a file. Set only by fn_710007c080.
    bool borrowed;
};
static_assert(sizeof(CRntFile) == 0x38, "CRntFile layout");
static_assert(__builtin_offsetof(CRntFile, buffer) == 0x28, "CRntFile::buffer");
static_assert(__builtin_offsetof(CRntFile, borrowed) == 0x34, "CRntFile::borrowed");

}  // namespace base::global

// Moves the position: `whence` 0 sets it to `offset`, 1 adds `offset` to the current position,
// 2 puts it on the last byte (`offset` is ignored). Returns false when the target is not inside
// the contents (the position goes to their end) and when no block is allocated or `whence` is
// another value (the position stays). Defined in src/base/global/CRntFile.cpp.
bool CRntFile_Seek(base::global::CRntFile* file, u64 offset, s32 whence);

// Allocates the block (`size` bytes, the position 0), which Clang puts in the first call of the
// write below as well; false when none can be had or the allocation fails. A block already there is
// replaced without being freed (it leaks).
bool CRntFile_Allocate(base::global::CRntFile* file, s64 size);
// Makes room for `count` elements of `size` bytes at the position, allocating the block when there
// is none (and growing it, copying the contents over, when they don't fit).
void CRntFile_Reserve(base::global::CRntFile* file, s64 size, s64 count);
// Writes `size` bytes at the position (growing the file), moves the position on; returns `size`.
u64 CRntFile_Write(base::global::CRntFile* file, const void* data, u64 size);
// Writes `count` elements of `size` bytes at the position (growing the file), moves the position on;
// returns the bytes written.
u64 CRntFile_WriteElements(base::global::CRntFile* file, const void* data, u64 size, u64 count);
// Writes `size` bytes of `value` at the position (growing the file); returns `size`.
u64 CRntFile_Fill(base::global::CRntFile* file, s32 value, u64 size);
// Reads `count` elements of `size` bytes from the position into `dest`, or what is left of the
// contents when that is less, swapping each element's bytes when `swap` is set (sizes 2, 4, 8);
// moves the position on and returns the bytes read (0 at the end or when there is no block).
u64 CRntFile_Read(base::global::CRntFile* file, void* dest, u64 size, u64 count);
