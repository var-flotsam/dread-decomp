// Unit 23 (tools/tu_map.py): steps a cursor over a keyed table of 0x40-byte entries (entries +0x8,
// keys +0x10, count +0x18, cursor +0x30), returning the next key and entry.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkKeyedEntry.h"
#include "base/UnkKeyedTable_b48.h"
#include "types.h"

// The keys are pointer-sized handles (-1 when none): the original reloads the cursor after the
// store through the key.
bool GetNextKeyedTableKeyAndEntry(UnkKeyedTable_b48* self, void** key, UnkKeyedEntry** entry) {
    *key = reinterpret_cast<void*>(~0ull);
    *entry = nullptr;
    UnkKeyedEntry* entries = self->entries;
    UnkKeyedEntry* end = entries + self->count;
    UnkKeyedEntry* cursor = self->cursor;
    if (cursor == end)
        return false;
    u32 index = (u32)(cursor - entries);
    *key = self->keys[index];
    *entry = self->cursor;
    ++self->cursor;
    return true;
}
