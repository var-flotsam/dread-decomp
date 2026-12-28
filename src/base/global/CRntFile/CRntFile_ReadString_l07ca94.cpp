// Unit 56 (base::global::CRntFile): reads bytes from the file into a buffer up to the terminating
// zero or 0x200 bytes, returning the count.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/global/CRntFile.h"
#include "types.h"

using base::global::CRntFile;

namespace {

// Copies the `bytes` bytes at the position and moves the position past them.
inline void Take(CRntFile* file, void* dest, u64 bytes) {
    memcpy(dest, file->data + file->position, bytes);
    file->position += bytes;
}

// Reads `bytes` bytes at the position, or what is left of the contents when that is less.
inline void Read(CRntFile* file, void* dest, u64 bytes) {
    if (file->data) {
        if (file->position < file->size) {
            u64 left = file->size - file->position;
            if (file->position + bytes + (u64)file->data > (u64)(file->data + file->size))
                Take(file, dest, left);
            else
                Take(file, dest, bytes);
        }
    }
}

}  // namespace

u64 fn_710007ca94(CRntFile* file, char* out) {
    u64 count = 0;
    char c = ' ';
    do {
        Read(file, &c, 1);
        out[count] = c;
        ++count;
    } while (count < 0x200 && c != 0);
    return count;
}
