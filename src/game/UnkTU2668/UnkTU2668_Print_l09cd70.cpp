// Unit 2668: formats a message and prints it to the console unless it starts with a newline.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <cstdarg>

#include "base/UnkFormat.h"
#include "game/UnkTU2668.h"
#include "types.h"

// One text for fn_710109cd70 and its exact copy fn_710109ce10, the same code at other addresses:
#define COPIES_OF_FN_710109CD70(addr, ref1)             \
    void fn_##addr(const char* format, ...) {           \
        char buffer[0x200];                             \
        if (format[0] != '\n') {                        \
            va_list args;                               \
            va_start(args, format);                     \
            fn_710007ba20(buffer, 0x200, format, args); \
            va_end(args);                               \
            fn_##ref1(buffer);                          \
        }                                               \
    }
COPIES_OF_FN_710109CD70(710109cd70, 710109d450)
COPIES_OF_FN_710109CD70(710109ce10, 710109d4f0)
