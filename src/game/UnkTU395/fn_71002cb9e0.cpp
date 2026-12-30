// Unit 395: erases the 16-byte entry an index iterator names from an array, later entries moved down one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkPairAssign.h"
#include "types.h"

struct UnkEntryArray395 {
    UnkPair* data;
    u32 count;  // 0x8
    u32 field_0xc;
    u64 field_0x10;
};

// `entries` is the array's data as the caller read it; it is read again after each move, as the count is.
static inline void EraseAt(UnkEntryArray395* self, UnkPair* entries, u32 index) {
    if (index >= self->count)
        return;
    u64 i = index;
    bool more = i < self->count - 1;
    while (more) {
        UnkPair* entry = &entries[i];
        ++i;
        AssignPairWords(entry, entry[1]);
        more = i < self->count - 1;
        entries = self->data;
    }
    self->count = self->count - 1;
}

void fn_71002cb9e0(UnkEntryArray395* self, const u32* it) {
    UnkPair* base = reinterpret_cast<UnkPair*>(self);
    u64 offset = (u64)*it * sizeof(UnkPair);
    UnkPair* p = reinterpret_cast<UnkPair*>(reinterpret_cast<char*>(base) + offset);
    EraseAt(self, self->data, (u32)(p - base));
}
