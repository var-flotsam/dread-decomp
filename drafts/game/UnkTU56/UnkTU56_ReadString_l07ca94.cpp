// Unit 56 (base::global::CRntFile): reads bytes from the file into a buffer up to the terminating
// zero or 0x200 bytes, returning the count.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/global/CRntFile.h"
#include "types.h"

using base::global::CRntFile;

namespace {

// fn_710007c714 (src/base/global/CRntFile.cpp), which the original inlines here: reads `bytes`
// bytes at the position, or what is left of the contents when that is less.
inline void Read(CRntFile* file, void* dest, u64 bytes) {
    u8* data = file->data;
    if (data) {
        u64 position = file->position;
        u64 end = file->size;
        u64 left = end - position;
        if (end > position) {
            if (position + bytes + (u64)data > (u64)(data + end)) {
                memcpy(dest, data + position, left);
                file->position += left;
                return;
            }
            u8* out = static_cast<u8*>(dest);
            for (u64 i = 0; i < bytes; ++i)
                out[i] = data[position + i];
            file->position += bytes;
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
