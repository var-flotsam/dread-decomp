// Makes sure the array of the pool entry with the given 16-bit id (when it is not 0xffff) has
// room for `count` elements.
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkPool;
base::global::CRntVector<u64>* GrowOwnedListArrayAndGetListAt(UnkPool* pool, u32 id);

// NON_MATCHING(functional): Operations differ from the original (the id test is `mvn` + `tst #0xffff` in the original, `add #1` here); behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
void fn_71002b199c(UnkPool* pool, u32 id, u32 count) {
    if (((id + 1) & 0xffff) == 0)
        return;
    GrowOwnedListArrayAndGetListAt(pool, (u16)id)->Reserve(count);
}
