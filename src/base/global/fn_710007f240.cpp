// The string pool's buffer compared with a C string: true when they differ. The buffer is
// a pointer and a 32-bit length; a null or empty string equals any other null or empty one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/global/StringPoolInternals.h"

namespace base::global {

struct UnkStringBuffer {
    const char* str;
    u32 length;
};

// Orders null and empty strings after all others.
static inline s32 Compare(const char* a, const char* b) {
    if (a == b)
        return 0;
    bool a_empty = !a || !*a;
    bool b_empty = !b || !*b;
    if (a_empty && b_empty)
        return 0;
    if (a_empty)
        return 1;
    if (b_empty)
        return -1;
    return strcmp(a, b);
}

}  // namespace base::global

bool StringBuffer_Differs(char* buffer, const char* str) {
    auto* self = reinterpret_cast<base::global::UnkStringBuffer*>(buffer);
    if (self->length != (str ? (u32)strlen(str) : 0))
        return true;
    return base::global::Compare(self->str, str) != 0;
}
