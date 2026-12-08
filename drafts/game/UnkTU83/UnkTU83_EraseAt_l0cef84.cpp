// Unit 83: erase the 8-byte entry an index iterator names, later entries moved down one.
// Names and layouts are placeholders.
#include "types.h"

struct UnkEntryArray83_8 {
    u64* data;
    u32 count;  // 0x8
};

static inline void EraseAt(UnkEntryArray83_8* self, u32 index) {
    if (index >= self->count)
        return;
    u64 i = index;
    while (i < self->count - 1) {
        u64* dst = &self->data[i];
        ++i;
        *dst = dst[1];
    }
    self->count = self->count - 1;
}

void fn_71000cef84(UnkEntryArray83_8* self, const u32* it) {
    u64* base = reinterpret_cast<u64*>(self);
    u64 offset = (u64)*it * sizeof(u64);
    u64* p = reinterpret_cast<u64*>(reinterpret_cast<char*>(base) + offset);
    EraseAt(self, (u32)(p - base));
}
