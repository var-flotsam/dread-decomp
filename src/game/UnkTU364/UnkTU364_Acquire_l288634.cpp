// UnkTU364 (tools/tu_map.py unit 364). fn_7100288634: adds one count of (id, kind) to the per-id byte
// counters (saturating at 0xff) and, when it was zero, passes the (id, kind) key to the set at +0xa8.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkEmptyDtorElem.h"
#include "base/UnkIdKindKey.h"
#include "base/global/CRntVector.h"
#include "game/UnkTU364.h"
#include "game_s2/UnkOwnedList.h"
#include "types.h"


struct UnkKindCounters_l288634 {
    base::global::CRntVector<UnkOwnedList> counters;  // per id, a byte counter per kind
    u8 pad_0x28[0x80];
    u8 keys[1];  // 0xa8

    base::global::CRntVector<u8>* CountersOf(u16 id) {
        return reinterpret_cast<base::global::CRntVector<u8>*>(GetOrGrowOwnedListAt(&counters, id));
    }
};
static_assert(__builtin_offsetof(UnkKindCounters_l288634, keys) == 0xa8, "keys");

void fn_7100288634(void* counters, u16 id, u8 kind) {
    UnkKindCounters_l288634* self = static_cast<UnkKindCounters_l288634*>(counters);
    u8 count = self->CountersOf(id)->GrowAt(kind);
    if (count == 0xff)
        return;
    self->CountersOf(id)->GrowAt(kind) = count + 1;
    if (count == 0) {
        UnkIdKindKey key(id, kind);
        fn_7100288a0c(self->keys, &key);
    }
}
