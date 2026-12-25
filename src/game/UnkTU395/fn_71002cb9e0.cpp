// Unit 395: erases the 16-byte entry an index iterator names from an array, later entries moved down one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkEntry395 {
    u64 field_0x0;
    u64 field_0x8;

    UnkEntry395& operator=(const UnkEntry395& other) {
        field_0x0 = other.field_0x0;
        field_0x8 = other.field_0x8;
        return *this;
    }
};

struct UnkEntryArray395 {
    UnkEntry395* data;
    u32 count;  // 0x8
    u32 field_0xc;
    u64 field_0x10;
};

// `entries` is the array's data as the caller read it; it is read again after each move, as the count is.
static inline void EraseAt(UnkEntryArray395* self, UnkEntry395* entries, u32 index) {
    if (index >= self->count)
        return;
    u64 i = index;
    bool more = i < self->count - 1;
    while (more) {
        UnkEntry395* entry = &entries[i];
        ++i;
        *entry = entry[1];
        more = i < self->count - 1;
        entries = self->data;
    }
    self->count = self->count - 1;
}

void fn_71002cb9e0(UnkEntryArray395* self, const u32* it) {
    UnkEntry395* base = reinterpret_cast<UnkEntry395*>(self);
    u64 offset = (u64)*it * sizeof(UnkEntry395);
    UnkEntry395* p = reinterpret_cast<UnkEntry395*>(reinterpret_cast<char*>(base) + offset);
    EraseAt(self, self->data, (u32)(p - base));
}
