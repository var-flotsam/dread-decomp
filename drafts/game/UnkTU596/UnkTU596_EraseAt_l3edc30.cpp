// Unit 596: erase the 12-byte entry an index iterator names from an array, moving later entries down one.
// Names and layouts are placeholders.
#include "base/UnkEntry108.h"
#include "types.h"

struct UnkEntryArray596 {
    UnkEntry108* data;
    u32 count;  // 0x8
};

static inline void EraseAt(UnkEntryArray596* self, u32 index) {
    if (index < self->count) {
        for (u64 i = index; i < self->count - 1; ++i) {
            UnkEntry108* src = &self->data[i] + 1;
            *(src - 1) = *src;
        }
        self->count = self->count - 1;
    }
}

void fn_71003edc30(UnkEntryArray596* self, const u32* it) {
    UnkEntry108* base = reinterpret_cast<UnkEntry108*>(self);
    u64 offset = (u64)*it * sizeof(UnkEntry108);
    UnkEntry108* p = reinterpret_cast<UnkEntry108*>(reinterpret_cast<char*>(base) + offset);
    EraseAt(self, (u32)(p - base));
}
