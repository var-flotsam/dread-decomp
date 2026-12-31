// Unit 2661 (CCutscene::CTunableCutscene): the index of the entry (24-byte entries at +0x128) holding a key, or the count when there is none.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkPtrIter.h"
#include "base/global/CStrId.h"
#include "game/UnkTU2661.h"
#include "types.h"

using base::global::CStrId;

struct UnkKeyHolder_l68c80 {
    CStrId key;
};

struct UnkEntry_l68c80 {
    UnkKeyHolder_l68c80* holder;  // 0x0
    u8 pad_0x8[0x10];
};

using EntryIter = base::UnkPtrIter<UnkEntry_l68c80>;

struct UnkOwner_l68c80 {
    u8 pad_0x0[0x128];
    UnkEntry_l68c80* entries;  // 0x128
    u32 count;                 // 0x130

    EntryIter Begin() { return {entries}; }
    EntryIter End() { return {entries + count}; }
};

static inline EntryIter FindEntry_l68c80(EntryIter it, EntryIter end, const UnkEntry_l68c80& ref) {
    for (; it != end; ++it) {
        if (ref.holder->key == it->holder->key)
            break;
    }
    return it;
}

// Typed as include/game/UnkTU2661.h declares it.
u32 fn_7101068c80(UnkCutsceneObject_cs* object, void* entry) {
    UnkOwner_l68c80* self = reinterpret_cast<UnkOwner_l68c80*>(object);
    const UnkEntry_l68c80* ref = static_cast<const UnkEntry_l68c80*>(entry);
    return FindEntry_l68c80(self->Begin(), self->End(), *ref) - self->Begin();
}
