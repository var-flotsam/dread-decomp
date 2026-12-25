// Unit 324 (media instance): makes the entry of list `kind` whose name starts with a 3-character
// prefix the current one, or the list's first entry.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>

#include "../../game_s7/UnkIter.h"
#include "base/global/CRntString.h"
#include "game/UnkMutexLock.h"
#include "types.h"

bool CRntString_EqualsIgnoreCaseN(const base::global::CRntString* self, const char* str, u32 n);

struct UnkMediaEntry324 {
    u8 pad_0x0[0x38];
    base::global::CRntString name;  // 0x38
};

// Whether a name starts with a 3-character prefix.
inline bool HasPrefix(const base::global::CRntString& name, const char* prefix) {
    return name.data && *name.data && CRntString_EqualsIgnoreCaseN(&name, prefix, 3);
}

struct UnkMediaEntryList324 {
    UnkMediaEntry324** entries;  // 0x0
    u32 count;                   // 0x8
    u8 pad_0xc[0x1c];

    UnkIter<UnkMediaEntry324*> begin() { return {entries}; }
    UnkIter<UnkMediaEntry324*> end() {
        const u32 size = count;
        return {entries + size};
    }

    // The first entry whose name starts with `prefix`, or end().
    UnkIter<UnkMediaEntry324*> Find(const char* prefix) {
        return std::find_if(begin(), end(),
                            [prefix](UnkMediaEntry324* entry) { return HasPrefix(entry->name, prefix); });
    }
};

struct UnkMediaSelect324 {
    u8 pad_0x0[0x50];
    UnkMediaEntry324* current[8];  // 0x50
    u8 pad_0x90[0x640];
    UnkMediaEntryList324 lists[8];  // 0x6d0
    u8 pad_0x810[0x150];
    nn::os::MutexType lock;  // 0x960
};
static_assert(__builtin_offsetof(UnkMediaSelect324, lists) == 0x6d0, "UnkMediaSelect324 layout");
static_assert(__builtin_offsetof(UnkMediaSelect324, lock) == 0x960, "UnkMediaSelect324 layout");

inline u32 SelectFirst(UnkMediaSelect324* self, s64 index) {
    UnkMutexLock lock(&self->lock);
    if (self->lists[index].count) {
        self->current[index] = self->lists[index].entries[0];
        return 1;
    }
    return 5;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
u32 fn_710021f704(UnkMediaSelect324* self, s32 kind, const char* prefix) {
    UnkMutexLock lock(&self->lock);
    s64 index = kind;
    if (prefix) {
        UnkMediaEntryList324& list = self->lists[index];
        UnkIter<UnkMediaEntry324*> it = list.Find(prefix);
        if (list.end() != it) {
            self->current[index] = *it;
            return 1;
        }
    }
    return SelectFirst(self, index);
}
