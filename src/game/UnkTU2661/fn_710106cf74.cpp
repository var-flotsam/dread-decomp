// Unit 2661 (CCutscene::CTunableCutscene): looks an entry up by key in the array at +0x128 (24-byte entries); a miss returns the last entry.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU2661.h"
#include "types.h"

struct UnkKeyHolder_l6cf74 {
    u64 key;
};

struct UnkEntry_l6cf74 {
    UnkKeyHolder_l6cf74* holder;  // 0x0
    u8 pad_0x8[0x10];
};

struct UnkOwner_l6cf74 {
    u8 pad_0x0[0x128];
    UnkEntry_l6cf74* entries;  // 0x128
    u32 count;                 // 0x130
};

// Typed as include/game/UnkTU2661.h declares it; the name's id is compared as the word it holds.
// NON_MATCHING(functional): Conditions differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
void* fn_710106cf74(UnkCutsceneObject_cs* object, const base::global::CStrId* name) {
    UnkOwner_l6cf74* self = reinterpret_cast<UnkOwner_l6cf74*>(object);
    const u64* key = reinterpret_cast<const u64*>(name);
    UnkEntry_l6cf74* it = self->entries;
    UnkEntry_l6cf74* end = &self->entries[self->count];
    if (self->count != 0 && *key != it->holder->key) {
        for (++it; it != end; ++it) {
            if (*key == it->holder->key)
                break;
        }
    }
    UnkEntry_l6cf74* last = self->count ? end - 1 : end;
    return end == it ? last : it;
}
