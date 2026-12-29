// base::global::CRntFile (include/base/global/CRntFile.h): the file held in memory. Only the
// position change is defined here so far.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntFile.h"

using base::global::CRntFile;

// Sets the position, relative to the start (0), the current position (1) or the end (2); see the
// header. The upper bound is checked twice, once on the offset and once on pointers into the block.
bool CRntFile_Seek(CRntFile* file, u64 offset, s32 whence) {
    u8* data = file->data;
    if (!data)
        return false;
    if (whence != 0) {
        u64* base = &file->position;
        if (whence != 1) {
            if (whence != 2)
                return false;
            base = &file->size;
            offset = -1;
        }
        offset = *base + offset;
    }
    u64 size = file->size;
    if (offset >= size) {
        file->position = size;
        return false;
    }
    if ((u64)data + offset > (u64)data + size)
        file->position = size;
    else
        file->position = offset;
    return true;
}

#include <string.h>

// Allocates `size` bytes from the file's allocator, taking the default one on first use. Null when
// there is no allocator at all.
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

bool CRntFile_Allocate(CRntFile* file, s64 size) {
    u8* block = static_cast<u8*>(AllocateBlock(file, size));
    file->data = block;
    if (block) {
        file->size = size;
        file->position = 0;
    }
    return block != nullptr;
}

void CRntFile_Reserve(CRntFile* file, s64 size, s64 count) {
    if (!file->data)
        CRntFile_Allocate(file, count * size);
    s64 bytes = count * size;
    if ((u64)file->data + file->position + bytes > (u64)file->data + file->size) {
        s64 grown = file->size + bytes;
        u8* bigger = static_cast<u8*>(AllocateBlock(file, grown));
        memcpy(bigger, file->data, file->size);
        if (file->allocator)
            file->allocator->Free(file->data);
        file->data = bigger;
        file->size = grown;
    }
}

u64 CRntFile_Write(CRntFile* file, const void* data, u64 size) {
    CRntFile_Reserve(file, size, 1);
    memcpy(file->data + file->position, data, size);
    file->position += size;
    return size;
}

// left / size, where a zero size gives 0 as AArch64's udiv does (x86-64 would trap; SwapElements
// ignores the count for sizes other than 2, 4 and 8 anyway).
static inline u64 ElementCount(u64 left, u64 size) {
#if defined(__aarch64__)
    return left / size;
#else
    return size ? left / size : 0;
#endif
}

static inline void SwapBytes(u8& a, u8& b) {
    u8 t = a;
    a = b;
    b = t;
}

// Swaps the bytes of each of `count` elements of `size` bytes (2, 4 or 8; others are left).
static inline void SwapElements(u8* p, u64 size, u64 count) {
    if (size == 2) {
        while (count--) {
            SwapBytes(p[0], p[1]);
            p += 2;
        }
    } else if (size == 8) {
        while (count--) {
            SwapBytes(p[0], p[7]);
            SwapBytes(p[1], p[6]);
            SwapBytes(p[2], p[5]);
            SwapBytes(p[3], p[4]);
            p += 8;
        }
    } else if (size == 4) {
        while (count--) {
            SwapBytes(p[0], p[3]);
            SwapBytes(p[1], p[2]);
            p += 4;
        }
    }
}

// Copies `count` elements to `dest`, swapping their bytes when the file asks for it, and moves the position on.
static inline u64 Take(CRntFile* file, void* dest, u64 size, u64 count, u64 bytes) {
    memcpy(dest, file->data + file->position, bytes);
    if (file->swap)
        SwapElements(static_cast<u8*>(dest), size, count);
    file->position += bytes;
    return bytes;
}

u64 CRntFile_Read(CRntFile* file, void* dest, u64 size, u64 count) {
    if (file->data) {
        if (file->position < file->size) {
            u64 bytes = size * count;
            if (file->position + bytes + (u64)file->data > (u64)(file->data + file->size)) {
                return Take(file, dest, size, ElementCount(file->size - file->position, size), file->size - file->position);
            }
            return Take(file, dest, size, count, bytes);
        }
    }
    return 0;
}

// Writes `count` elements of `size` bytes at the position (growing the file), moves the position
// on; returns the bytes written.
u64 CRntFile_WriteElements(CRntFile* file, const void* data, u64 size, u64 count) {
    CRntFile_Reserve(file, size, count);
    u64 bytes = count * size;
    __builtin_memcpy(file->data + file->position, data, bytes);
    file->position += bytes;
    return bytes;
}

// Writes `size` bytes of `value` at the position (growing the file), moves the position on; returns
// `size`.
u64 CRntFile_Fill(CRntFile* file, s32 value, u64 size) {
    CRntFile_Reserve(file, 1, size);
    __builtin_memset(file->data + file->position, value, size);
    file->position += size;
    return size;
}

// Reads a string in place: points `out` at the position and moves the position past the string's
// terminator, or on by 0x200 bytes when none comes first; returns the bytes passed.
s64 CRntFile_ReadCString(void* stream, const char** out) {
    CRntFile* file = static_cast<CRntFile*>(stream);
    *out = reinterpret_cast<const char*>(file->data + file->position);
    s32 count = 0;
    while (count != 0x200) {
        char c = file->data[file->position++];
        ++count;
        if (c == '\0')
            break;
    }
    return count;
}
