// UnkTU247: copies `count` 4-byte values from the owner's buffer into a caller buffer.
// Names and layouts are placeholders.
#include "types.h"

extern "C" void* memcpy(void*, const void*, unsigned long);
void* fn_710019964c(void* self);

struct UnkCopySource {
    u8 pad_0x0[0x78];
    void* buffer;
};

s32 fn_71001bc0b4(UnkCopySource* self, s64* id, s32 count, void* out) {
    s32 result = 0;
    if (out && *id != -1) {
        void* src = fn_710019964c(self->buffer);
        if (src) {
            memcpy(out, src, (s64)count * 4);
            result = 1;
        }
    }
    return result;
}
