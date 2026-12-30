// Unit 108: erases the 8-byte entry (two words) an index iterator names from an array, moving the later
// entries down one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkValues2Memberwise.h"
#include "types.h"

struct UnkPairArray108 {
    UnkValues2Memberwise* data;
    u32 count;  // 0x8
};

// `entries` is the array's data as the caller read it; it is read again after each move, as the count is.
static inline void EraseAt(UnkPairArray108* self, UnkValues2Memberwise* entries, u32 index) {
    if (index >= self->count)
        return;
    u64 i = index;
    bool more = i < self->count - 1;
    while (more) {
        UnkValues2Memberwise* entry = &entries[i];
        ++i;
        *entry = entry[1];
        more = i < self->count - 1;
        entries = self->data;
    }
    self->count = self->count - 1;
}

void fn_7100121ac4(UnkPairArray108* self, const u32* it) {
    UnkValues2Memberwise* base = reinterpret_cast<UnkValues2Memberwise*>(self);
    u64 offset = (u64)*it * sizeof(UnkValues2Memberwise);
    UnkValues2Memberwise* p = reinterpret_cast<UnkValues2Memberwise*>(reinterpret_cast<char*>(base) + offset);
    EraseAt(self, self->data, (u32)(p - base));
}
