// build-flags: debug-info
// base::global::CRntFile, translation unit 56: formatted writes to a CRntFile, the counterpart of the
// formatted read ("b" bool, "c" char, "f" float, "i" 32-bit, "s" string, "v" three floats, "o" 64-bit).
// Returns the bytes written.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdarg.h>
#include <string.h>

#include "base/global/CRntFile.h"
#include "game/UnkTU56.h"
#include "types.h"

using base::global::CRntFile;

// Writes `size` bytes at the position and moves it on; returns `size` (CRntFile_Write, inlined).
static inline u64 UnkWriteBytes(CRntFile* file, const void* data, u64 size) {
    CRntFile_Reserve(file, size, 1);
    memcpy(file->data + file->position, data, size);
    file->position += size;
    return size;
}

// Writes one value; returns its size.
template <class T>
static inline u64 UnkWrite(CRntFile* file, T value) {
    return UnkWriteBytes(file, &value, sizeof(T));
}

s64 CRntFile_WriteFormat(void* stream, const char* format, ...) {
    CRntFile* file = static_cast<CRntFile*>(stream);
    va_list args;
    va_start(args, format);
    s64 total = 0;
    for (; *format; ++format) {
        switch (*format) {
        case 'b':
            total += UnkWrite<u8>(file, va_arg(args, int) != 0);
            break;
        case 'c':
            total += UnkWrite<u8>(file, va_arg(args, int));
            break;
        case 'f':
            total += UnkWrite<f32>(file, va_arg(args, f64));
            break;
        case 'i':
            total += UnkWrite<s32>(file, va_arg(args, s32));
            break;
        case 's': {
            const char* text = va_arg(args, const char*);
            total += UnkWriteBytes(file, text, strlen(text) + 1);
            break;
        }
        case 'v':
            total += UnkWriteBytes(file, va_arg(args, const f32*), 3 * sizeof(f32));
            break;
        case 'o':
            total += UnkWrite<u64>(file, va_arg(args, u64));
            break;
        }
    }
    va_end(args);
    return total;
}
