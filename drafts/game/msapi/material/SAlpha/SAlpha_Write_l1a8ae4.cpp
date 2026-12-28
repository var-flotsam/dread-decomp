// Unit msapi::material::SAlpha: finds an entry by id (own entries first, then each group's) and copies
// up to 16 bytes into its data.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>
#include <cstring>

#include "../../../../../src/game_s7/UnkIter.h"
#include "types.h"

struct UnkSAlphaEntry {
    u8 pad_0x0[8];
    u64 id;
    u8 pad_0x10[4];
    u32 words;
    u8 pad_0x18[0x18];
    void* data;
};

struct UnkSAlphaGroup {
    u8 pad_0x0[0x10];
    UnkSAlphaEntry* entries;
    u32 count;
    u8 pad_0x1c[0x44];
};

struct UnkSAlphaTable {
    u8 pad_0x0[0x330];
    UnkSAlphaEntry* entries;
    u32 count;
    u8 pad_0x33c[0x1c];
    UnkSAlphaGroup* groups;
    u32 groupCount;
};

bool fn_71001a8ae4(UnkSAlphaTable* self, const u64* id, const void* src) {
    typedef UnkIter<UnkSAlphaEntry> Iter;
    const u64& key = *id;
    auto match = [&key](const UnkSAlphaEntry& e) { return e.id == key; };
    Iter end = {self->entries + self->count};
    Iter it = std::find_if(Iter{self->entries}, end, match);
    UnkSAlphaEntry* found = it.p;
    if (it == end) {
        UnkSAlphaGroup* groupEnd = self->groups + self->groupCount;
        for (UnkSAlphaGroup* group = self->groups; group != groupEnd; ++group) {
            Iter gend = {group->entries + group->count};
            Iter git = std::find_if(Iter{group->entries}, gend, match);
            if (git != gend) {
                found = git.p;
                goto have;
            }
        }
        return false;
    }
have:
    if (!found)
        return false;
    s32 size = 0;
    if (found->data) {
        size = found->words * 4;
        if (size > 16)
            size = 16;
    }
    memcpy(found->data, src, size);
    return true;
}
