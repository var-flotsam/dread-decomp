// Unit 596: erases the 12-byte entry an index iterator names, later entries moved down one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkEntry108.h"
#include "types.h"

struct UnkEntryArray596;

// `entries` is the array's data as the caller read it; it is read again after each move, as the count is.
static inline void EraseAt(UnkEntryArray108* self, UnkEntry108* entries, u32 index) {
    if (index >= self->count)
        return;
    u64 i = index;
    bool more = i < self->count - 1;
    while (more) {
        UnkEntry108* entry = &entries[i];
        ++i;
        *entry = entry[1];
        more = i < self->count - 1;
        entries = self->data;
    }
    self->count = self->count - 1;
}

void fn_71003edc30(UnkEntryArray596* self, const u32* it) {
    UnkEntry108* base = reinterpret_cast<UnkEntry108*>(self);
    u64 offset = (u64)*it * sizeof(UnkEntry108);
    UnkEntry108* p = reinterpret_cast<UnkEntry108*>(reinterpret_cast<char*>(base) + offset);
    UnkEntryArray108* array = reinterpret_cast<UnkEntryArray108*>(self);
    EraseAt(array, array->data, (u32)(p - base));
}
