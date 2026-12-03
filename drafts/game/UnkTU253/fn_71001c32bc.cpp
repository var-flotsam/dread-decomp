// UnkTU253: copies count 32-bit words from a looked-up source into a caller buffer.
// Names and layouts are placeholders.
#include "types.h"

void* fn_710019964c(void* self);

struct UnkWordSource {
    u8 pad_0x0[0x78];
    void* owner;
};

u32 fn_71001c32bc(UnkWordSource* self, s64* id, s32 count, void* out) {
    u32 ok = 0;
    if (out && *id != -1) {
        void* src = fn_710019964c(self->owner);
        if (src) {
            __builtin_memcpy(out, src, (s64)count * 4);
            ok = 1;
        }
    }
    return ok;
}
