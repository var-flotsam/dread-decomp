// UnkTU364 (tools/tu_map.py unit 364). fn_7100288320: drops one count of (id, kind) from the per-id
// byte counters and, when it reaches zero, tells the listeners in the set at +0x28 (fn_7100288a0c).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkEmptyDtorElem.h"
#include "base/UnkIdKindKey.h"
#include "base/global/CRntVector.h"
#include "game/UnkTU364.h"
#include "game_s2/UnkOwnedList.h"
#include "types.h"


struct UnkKindCounters_l288320 {
    base::global::CRntVector<UnkOwnedList> counters;  // per id, a byte counter per kind
    u8 keys[1];                                       // 0x28

    base::global::CRntVector<u8>* CountersOf(u16 id) {
        return reinterpret_cast<base::global::CRntVector<u8>*>(GetOrGrowOwnedListAt(&counters, id));
    }
};

void fn_7100288320(void* counters, u16 id, u8 kind) {
    UnkKindCounters_l288320* self = static_cast<UnkKindCounters_l288320*>(counters);
    u8 count = self->CountersOf(id)->GrowAt(kind);
    if (count == 0)
        return;
    u8 left = count - 1;
    self->CountersOf(id)->GrowAt(kind) = left;
    if (left == 0) {
        UnkIdKindKey key(id, kind);
        fn_7100288a0c(self->keys, &key);
    }
}
