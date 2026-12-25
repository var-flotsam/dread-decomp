// GUI::IDisplayObjectTrack unit: erases the 8-byte entry an index iterator names from an array, moving later
// entries down one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkEntryArray17dac {
    u64* data;
    u32 count;  // 0x8
};

// `entries` is the array's data as the caller read it; it is read again after each move, as the count is.
static inline void EraseAt(UnkEntryArray17dac* self, u64* entries, u32 index) {
    if (index >= self->count)
        return;
    u64 i = index;
    bool more = i < self->count - 1;
    while (more) {
        u64* entry = &entries[i];
        ++i;
        *entry = entry[1];
        more = i < self->count - 1;
        entries = self->data;
    }
    self->count = self->count - 1;
}

void fn_7100b17dac(UnkEntryArray17dac* self, const u32* it) {
    u64* base = reinterpret_cast<u64*>(self);
    u64 offset = (u64)*it * sizeof(u64);
    u64* p = reinterpret_cast<u64*>(reinterpret_cast<char*>(base) + offset);
    EraseAt(self, self->data, (u32)(p - base));
}
