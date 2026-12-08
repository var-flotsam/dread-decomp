// Unit SCameraRailNode: erases the 8-byte entry an index iterator names from an array, moving the later
// entries down one. Names and layouts are placeholders.
#include "types.h"

struct UnkEntry8 {
    u32 field_0x0;
    u32 field_0x4;
    UnkEntry8& operator=(const UnkEntry8& o) {
        field_0x0 = o.field_0x0;
        field_0x4 = o.field_0x4;
        return *this;
    }
};

struct UnkEntryArray8 {
    UnkEntry8* data;
    u32 count;  // 0x8
};

static inline void EraseAt(UnkEntryArray8* self, u32 index) {
    if (index >= self->count)
        return;
    for (u32 i = index; i < self->count - 1; ++i) {
        UnkEntry8* src = &self->data[i] + 1;
        src[-1] = *src;
    }
    self->count = self->count - 1;
}

void fn_7100c0b2f0(UnkEntryArray8* self, const u32* it) {
    UnkEntry8* base = reinterpret_cast<UnkEntry8*>(self);
    u64 offset = (u64)*it * sizeof(UnkEntry8);
    UnkEntry8* p = reinterpret_cast<UnkEntry8*>(reinterpret_cast<char*>(base) + offset);
    EraseAt(self, (u32)(p - base));
}
