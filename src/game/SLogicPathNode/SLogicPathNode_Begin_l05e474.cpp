// SLogicPathNode's unit: Begin of a reflected array of 0x20-byte records, an iterator at index 0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCollectionIter.h"
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkRecord_710105e474 {
    u64 field_0x0[4];
};

// CLEANUP(steering): barrier: keeps the stack adjustment apart from the store of the index
void fn_710105e474(const base::global::CRntVector<UnkRecord_710105e474>* v,
                   base::UnkCollectionIter<UnkRecord_710105e474>* out) {
    UnkRecord_710105e474* first = v->data;
    // Barrier: the index's store must not be folded into the stack adjustment.
    asm("" ::: "sp");
    *out = base::UnkCollectionIter<UnkRecord_710105e474>(0, first);
}
