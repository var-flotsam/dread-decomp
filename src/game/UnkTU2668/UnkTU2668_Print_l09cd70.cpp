// Unit 2668: formats a message and prints it to the console unless it starts with a newline.
// Names and layouts are placeholders.
#include <cstdarg>

#include "base/UnkFormat.h"
#include "types.h"

s32 fn_710109d450(const char* format, ...);

void fn_710109cd70(const char* format, ...) {
    char buffer[0x200];
    if (format[0] != '\n') {
        va_list args;
        va_start(args, format);
        fn_710007ba20(buffer, 0x200, format, args);
        va_end(args);
        fn_710109d450(buffer);
    }
}
