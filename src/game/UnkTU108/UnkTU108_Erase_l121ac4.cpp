// Unit 108: erases the 8-byte entry (two words) an index iterator names from an array, moving the later
// entries down one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkPair108 {
    u32 field_0x0;
    u32 field_0x4;

    UnkPair108& operator=(const UnkPair108& other) {
        field_0x0 = other.field_0x0;
        field_0x4 = other.field_0x4;
        return *this;
    }
};

struct UnkPairArray108 {
    UnkPair108* data;
    u32 count;  // 0x8
};

// `entries` is the array's data as the caller read it; it is read again after each move, as the count is.
static inline void EraseAt(UnkPairArray108* self, UnkPair108* entries, u32 index) {
    if (index >= self->count)
        return;
    u64 i = index;
    bool more = i < self->count - 1;
    while (more) {
        UnkPair108* entry = &entries[i];
        ++i;
        *entry = entry[1];
        more = i < self->count - 1;
        entries = self->data;
    }
    self->count = self->count - 1;
}

void fn_7100121ac4(UnkPairArray108* self, const u32* it) {
    UnkPair108* base = reinterpret_cast<UnkPair108*>(self);
    u64 offset = (u64)*it * sizeof(UnkPair108);
    UnkPair108* p = reinterpret_cast<UnkPair108*>(reinterpret_cast<char*>(base) + offset);
    EraseAt(self, self->data, (u32)(p - base));
}
