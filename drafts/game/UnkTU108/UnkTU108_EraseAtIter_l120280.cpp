// Unit 108: erases a 12-byte entry from an array at an index iterator, the later entries moved down
// one. The index goes through a byte offset from the array itself. Names and layouts are placeholders.
#include "base/UnkEntry108.h"
#include "types.h"

struct UnkEntryArray108 {
    UnkEntry108* data;
    u32 count;  // 0x8
};

static inline void Erase(UnkEntryArray108* self, u32 index) {
    if (index < self->count) {
        for (u64 i = index; i < self->count - 1; ++i) {
            UnkEntry108* src = &self->data[i] + 1;
            *(src - 1) = *src;
        }
        self->count = self->count - 1;
    }
}

void fn_7100120280(UnkEntryArray108* self, const u32* it) {
    UnkEntry108* base = reinterpret_cast<UnkEntry108*>(self);
    u64 offset = (u64)*it * sizeof(UnkEntry108);
    UnkEntry108* p = reinterpret_cast<UnkEntry108*>(reinterpret_cast<char*>(base) + offset);
    Erase(self, (u32)(p - base));
}
