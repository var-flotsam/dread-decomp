// Unit 83: erase a 12-byte entry from an array by index iterator, later entries moved down one.
// Names and layouts are placeholders.
#include "base/UnkEntry108.h"
#include "types.h"

struct UnkEntryArray83 {
    UnkEntry108* data;
    u32 count;  // 0x8
};

static inline void EraseAt(UnkEntryArray83* self, u32 index) {
    if (index < self->count) {
        for (u64 i = index; i < self->count - 1; ++i)
            self->data[i] = self->data[i + 1];
        --self->count;
    }
}

void fn_71000cb7ac(UnkEntryArray83* self, const u32* it) {
    UnkEntry108* base = reinterpret_cast<UnkEntry108*>(self);
    u64 offset = (u64)*it * sizeof(UnkEntry108);
    UnkEntry108* p = reinterpret_cast<UnkEntry108*>(reinterpret_cast<char*>(base) + offset);
    u32 index = (u32)(p - base);
    if (index >= self->count)
        return;
    for (u32 i = index; i < self->count - 1; ++i) {
        UnkEntry108* src = &self->data[i] + 1;
        *(src - 1) = *src;
    }
    self->count = self->count - 1;
}
