// From unit 55 of tools/tu_map.py (0x710007b430-0x710007bb30): sets a heap copy of a C string held
// in one pointer. The same text keeps the copy; otherwise the old copy is freed and the new one
// taken from the default allocator (flags 0x11), null when empty. A null string frees the old
// copy but leaves the pointer as it was (fn_710007b8f0).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/global/CRntVector.h"
#include "types.h"

void fn_710007b8f0(char** self, const char* str) {
    base::IAllocator* allocator = GetDefaultAllocator();
    char* old = *self;
    if (!str) {
        if (old)
            allocator->Free(old);
        return;
    }
    if (old == str)
        return;
    if (old) {
        if (strcmp(str, old) == 0)
            return;
        allocator->Free(old);
    }
    u32 length = strlen(str);
    if (length == 0) {
        *self = nullptr;
        return;
    }
    char* copy = static_cast<char*>(allocator->Allocate(length + 1, 8, 0x11));
    *self = copy;
    memcpy(copy, str, length);
    (*self)[length] = '\0';
}
