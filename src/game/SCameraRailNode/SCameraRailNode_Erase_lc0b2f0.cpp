// Unit SCameraRailNode: erases the 8-byte entry an index iterator names from an array, moving the later
// entries down one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkEntry8 {
    u32 field_0x0;
    u32 field_0x4;

    UnkEntry8& operator=(const UnkEntry8& other) {
        field_0x0 = other.field_0x0;
        field_0x4 = other.field_0x4;
        return *this;
    }
};

struct UnkEntryArray8 {
    UnkEntry8* data;
    u32 count;  // 0x8
};

// `entries` is the array's data as the caller read it; it is read again after each move, as the count is.
static inline void EraseAt(UnkEntryArray8* self, UnkEntry8* entries, u32 index) {
    if (index >= self->count)
        return;
    u64 i = index;
    bool more = i < self->count - 1;
    while (more) {
        UnkEntry8* entry = &entries[i];
        ++i;
        *entry = entry[1];
        more = i < self->count - 1;
        entries = self->data;
    }
    self->count = self->count - 1;
}

void fn_7100c0b2f0(UnkEntryArray8* self, const u32* it) {
    UnkEntry8* base = reinterpret_cast<UnkEntry8*>(self);
    u64 offset = (u64)*it * sizeof(UnkEntry8);
    UnkEntry8* p = reinterpret_cast<UnkEntry8*>(reinterpret_cast<char*>(base) + offset);
    EraseAt(self, self->data, (u32)(p - base));
}
