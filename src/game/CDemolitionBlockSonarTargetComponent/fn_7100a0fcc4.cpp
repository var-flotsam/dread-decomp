// CDemolitionBlockSonarTargetComponent unit: appends the entries (0x20 bytes each, array at +0x48, count at
// +0x50) that pass a test to a list holding at most 0x40 pointers.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "types.h"

struct UnkSonarEntry {
    u8 pad_0x0[0x20];
};
bool fn_7100a0f37c(UnkSonarEntry* entry);

struct UnkSonarEntryList : base::UnkCountedArray<UnkSonarEntry*, 0x40> {
    void Add(UnkSonarEntry* const& entry) {
        begin()[count] = entry;
        ++count;
    }
};

struct UnkSonarEntryOwner {
    u8 pad_0x0[0x48];
    UnkSonarEntry* entries;
    u32 count;
};

void fn_7100a0fcc4(UnkSonarEntryOwner* self, u64 unused1, u64 unused2, UnkSonarEntryList* out) {
    for (UnkSonarEntry *it = self->entries, *end = it + self->count; it != end; ++it) {
        if (fn_7100a0f37c(it))
            out->Add(it);
        if (out->count == 0x40)
            break;
    }
}
