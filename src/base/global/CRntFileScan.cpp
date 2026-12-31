// build-flags: debug-info
// base::global::CRntFile (include/base/global/CRntFile.h), translation unit 56 of data/tu_map.csv:
// the formatted read (fn_710007cf30), the counterpart of the formatted write fn_710007cb4c. Each
// format character reads one value into the pointer the next argument gives: 'I', 'U' and 'o'
// eight bytes, 'f', 'i' and 'u' four, 'b' one, 'c' and 's' a string of up to 512 chars, 'w' a wide
// string of up to 4096 two-byte chars (stored as 4-byte ones); other characters are skipped. The
// file is read from its start. Its read (fn_710007c714) and position change (fn_710007c00c) are in
// src/base/global/CRntFile.cpp; the original inlines them here (bar the 8-byte read), so this file
// has inline copies.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdarg.h>
#include <string.h>

#include "base/global/CRntFile.h"
#include "game/UnkTU56.h"
#include "types.h"

using base::global::CRntFile;

namespace {

// fn_710007c00c (src/base/global/CRntFile.cpp), inline.
inline bool UnkSeek(CRntFile* file, u64 offset, s32 whence) {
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

inline u64 UnkElementCount(u64 left, u64 size) {
#if defined(__aarch64__)
    return left / size;
#else
    return size ? left / size : 0;
#endif
}

inline void UnkSwapBytes(u8& a, u8& b) {
    u8 t = a;
    a = b;
    b = t;
}

// Swaps the bytes of each of `count` elements of `size` bytes (2, 4 or 8; others are left).
inline void UnkSwapElements(u8* p, u64 size, u64 count) {
    if (size == 2) {
        while (count--) {
            UnkSwapBytes(p[0], p[1]);
            p += 2;
        }
    } else if (size == 8) {
        while (count--) {
            UnkSwapBytes(p[0], p[7]);
            UnkSwapBytes(p[1], p[6]);
            UnkSwapBytes(p[2], p[5]);
            UnkSwapBytes(p[3], p[4]);
            p += 8;
        }
    } else if (size == 4) {
        while (count--) {
            UnkSwapBytes(p[0], p[3]);
            UnkSwapBytes(p[1], p[2]);
            p += 4;
        }
    }
}

// Copies the `bytes` bytes at the position, swapping those of each element of `size` bytes when the file asks for
// it, and moves the position past them.
inline u64 Take(CRntFile* file, void* dest, u64 size, u64 bytes) {
    memcpy(dest, file->data + file->position, bytes);
    u64 count = UnkElementCount(bytes, size);
    if (file->swap)
        UnkSwapElements(static_cast<u8*>(dest), size, count);
    file->position += bytes;
    return bytes;
}

// Reads `count` elements of `size` bytes at the position, or what is left of the contents when that is less;
// returns the bytes read (CRntFile_Read, inline).
inline u64 UnkRead(CRntFile* file, void* dest, u64 size, u64 count) {
    if (file->data) {
        if (file->position < file->size) {
            u64 bytes = size * count;
            if (file->position + bytes + (u64)file->data > (u64)(file->data + file->size))
                return Take(file, dest, size, file->size - file->position);
            return Take(file, dest, size, bytes);
        }
    }
    return 0;
}

// Reads bytes up to the terminating zero, or 0x200 of them (fn_710007ca94, inline); returns the bytes read.
inline u64 UnkReadString(CRntFile* file, char* out) {
    u64 count = 0;
    char c = ' ';
    do {
        UnkRead(file, &c, 1, 1);
        out[count] = c;
        ++count;
    } while (count < 0x200 && c != 0);
    return count;
}

// Reads two-byte chars, each stored as a four-byte one, up to the terminating zero, or 0x1000 of them;
// returns the bytes read.
inline u32 UnkReadWideString(CRntFile* file, u32* out) {
    u64 count = 0;
    u32 c = ' ';
    do {
        UnkRead(file, &c, 2, 1);
        out[count] = c;
        ++count;
    } while (count < 0x1000 && c != 0);
    return count * 2;
}

}  // namespace

// Returns the bytes read.
s64 CRntFile_ReadFormat(CRntFile* file, const char* format, ...) {
    UnkSeek(file, 0, 0);
    va_list args;
    va_start(args, format);
    s64 total = 0;
    for (; *format; ++format) {
        switch (*format) {
        case 'I':
        case 'U':
        case 'o':
            total += CRntFile_Read(file, va_arg(args, u64*), 8, 1);
            break;
        case 'b':
            total += UnkRead(file, va_arg(args, u8*), 1, 1);
            break;
        case 'c':
            total += UnkReadString(file, va_arg(args, char*));
            break;
        case 'f':
            total += UnkRead(file, va_arg(args, f32*), 4, 1);
            break;
        case 'i':
            total += UnkRead(file, va_arg(args, s32*), 4, 1);
            break;
        case 's':
            total += UnkReadString(file, va_arg(args, char*));
            break;
        case 'u':
            total += UnkRead(file, va_arg(args, u32*), 4, 1);
            break;
        case 'w':
            total += UnkReadWideString(file, va_arg(args, u32*));
            break;
        }
    }
    va_end(args);
    return total;
}
