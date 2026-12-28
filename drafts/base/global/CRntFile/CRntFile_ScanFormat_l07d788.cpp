// base::global::CRntFile, translation unit 56: the formatted read from the file's position (no
// seek to the start, unlike CRntFile_ReadFormat). Each format character reads one value into the pointer
// the next argument gives.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdarg.h>
#include <string.h>

#include "base/global/CRntFile.h"
#include "types.h"

using base::global::CRntFile;

namespace {

inline u64 UnkElementCount(u64 left, u64 size) {
#if defined(__aarch64__)
    return left / size;
#else
    return size ? left / size : 0;
#endif
}

// Swaps the bytes of each of `count` elements of `size` bytes (2, 4 or 8; others are left).
inline void UnkSwapElements(u8* p, u64 size, u64 count) {
    if (size == 2) {
        for (; count != 0; --count, p += 2) {
            u8 t = p[0];
            p[0] = p[1];
            p[1] = t;
        }
    } else if (size == 8) {
        for (; count != 0; --count, p += 8) {
            for (int j = 0; j < 4; ++j) {
                u8 t = p[j];
                p[j] = p[7 - j];
                p[7 - j] = t;
            }
        }
    } else if (size == 4) {
        for (; count != 0; --count, p += 4) {
            for (int j = 0; j < 2; ++j) {
                u8 t = p[j];
                p[j] = p[3 - j];
                p[3 - j] = t;
            }
        }
    }
}

// Copies the `bytes` bytes at the position, swapping those of each element of `size` bytes when the file asks for
// it, and moves the position past them.
inline u64 Take(CRntFile* file, void* dest, u64 size, u64 bytes) {
    memcpy(dest, file->data + file->position, bytes);
    u64 count = UnkElementCount(bytes, size);
    if (count != 0 && file->swap)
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

// Returns the bytes read ('c' always counts one).
u64 fn_710007d788(CRntFile* file, const char* format, ...) {
    va_list args;
    va_start(args, format);
    u64 total = 0;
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
            UnkRead(file, va_arg(args, char*), 1, 1);
            total += 1;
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
