// Unit 2661 (CCutscene::CTunableCutscene): the index of the entry (24-byte entries at +0x128) holding a key, or the count when there is none.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU2661.h"
#include "types.h"

struct UnkKeyHolder_l68c80 {
    u64 key;
};

struct UnkEntry_l68c80 {
    UnkKeyHolder_l68c80* holder;  // 0x0
    u8 pad_0x8[0x10];
};

struct UnkKeyRef_l68c80 {
    UnkKeyHolder_l68c80* holder;  // 0x0
};

struct UnkOwner_l68c80 {
    u8 pad_0x0[0x128];
    UnkEntry_l68c80* entries;  // 0x128
    u32 count;                 // 0x130
};

static inline UnkEntry_l68c80* FindEntry(UnkOwner_l68c80* self, u64 key) {
    UnkEntry_l68c80* it = self->entries;
    UnkEntry_l68c80* end = &self->entries[self->count];
    if (self->count != 0 && !(key == it->holder->key)) {
        for (++it; it != end; ++it) {
            if (key == it->holder->key)
                break;
        }
    }
    return it;
}

// Typed as include/game/UnkTU2661.h declares it.
// NON_MATCHING(functional): Operations differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
u32 fn_7101068c80(UnkCutsceneObject_cs* object, void* entry) {
    UnkOwner_l68c80* self = reinterpret_cast<UnkOwner_l68c80*>(object);
    const UnkKeyRef_l68c80* ref = static_cast<const UnkKeyRef_l68c80*>(entry);
    return FindEntry(self, ref->holder->key) - self->entries;
}
