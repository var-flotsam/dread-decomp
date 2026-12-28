// Unit 395 (0x71002c717c-0x71002ceb78): Begin of a reflected array of 16-byte plain elements, an
// iterator at index 0; its End is fn_71002cc5dc.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "UnkClone.h"
#include "base/UnkCollectionIter.h"
#include "base/global/CRntVector.h"

struct UnkUnit395BlockTag_b49a1;
using UnkUnit395Block_b49a1 = UnkCloneBlock<UnkUnit395BlockTag_b49a1, 0x10>;

// CLEANUP(steering): barrier: keeps the stack adjustment apart from the store of the index
void fn_71002cc534(const base::global::CRntVector<UnkUnit395Block_b49a1>* v,
                   base::UnkCollectionIter<UnkUnit395Block_b49a1>* out) {
    UnkUnit395Block_b49a1* first = v->data;
    // Barrier: the index's store must not be folded into the stack adjustment.
    asm("" ::: "sp");
    *out = base::UnkCollectionIter<UnkUnit395Block_b49a1>(0, first);
}
