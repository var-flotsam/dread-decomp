// CBreakableTileGroupComponent's unit: Begin of a reflected array of 16-byte plain records, an iterator at
// index 0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCollectionIter.h"
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkRecord_710075f590 {
    u64 field_0x0[2];
};

// CLEANUP(steering): barrier: keeps the stack adjustment apart from the store of the index
void fn_710075f590(const base::global::CRntVector<UnkRecord_710075f590>* v,
                   base::UnkCollectionIter<UnkRecord_710075f590>* out) {
    UnkRecord_710075f590* first = v->data;
    // Barrier: the index's store must not be folded into the stack adjustment.
    asm("" ::: "sp");
    *out = base::UnkCollectionIter<UnkRecord_710075f590>(0, first);
}
