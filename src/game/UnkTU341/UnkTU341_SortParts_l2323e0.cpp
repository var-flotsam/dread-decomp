// UnkTU341 (tools/tu_map.py unit 341, CActor's): when asked, sorts the actor's keyed array of parts
// at +0xa0 (values, their string-id keys, a count) with std::sort (fn_7100248e50, src/game/CActor.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "game/UnkSortIter_7100248e50.h"
#include "types.h"

extern "C" void fn_7100248e50(UnkSortIter_7100248e50 first, UnkSortIter_7100248e50 last);

// The actor's keyed array of parts.
struct UnkSortedParts_l2323e0 {
    u8 pad_0x0[0xa0];
    UnkSortedObj_7100248e50** values;  // 0xa0
    base::UnkStrIdMember* keys;        // 0xa8
    u32 count;                         // 0xb0
};

struct UnkActor_710023259c;

static inline void SortParts(UnkSortedParts_l2323e0* parts) {
    UnkSortIter_7100248e50 first(parts->keys, parts->values);
    UnkSortIter_7100248e50 last(parts->keys + parts->count, parts->values + parts->count);
    fn_7100248e50(first, last);
}

// Signature as src/game/CEntity_2.cpp declares it.
void fn_71002323e0(UnkActor_710023259c* self, bool sort) {
    if (sort)
        SortParts(reinterpret_cast<UnkSortedParts_l2323e0*>(self));
}
