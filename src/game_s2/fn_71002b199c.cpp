// Makes sure the array of the pool entry with the given 16-bit id (when it is not 0xffff) has
// room for `count` elements.
#include "game/UnkObjectTracker.h"
#include "types.h"

struct UnkPool;

// NON_MATCHING(functional): Operations differ from the original (the id test is `mvn` + `tst #0xffff` in the original, `add #1` here); behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
void fn_71002b199c(UnkPool* pool, u32 id, u32 count) {
    if (((id + 1) & 0xffff) == 0)
        return;
    auto* lists = reinterpret_cast<base::global::CRntVector<UnkOwnedList>*>(pool);
    reinterpret_cast<UnkTrackedObjectList*>(GrowOwnedListArrayAndGetListAt(lists, (u16)id))->Reserve(count);
}
