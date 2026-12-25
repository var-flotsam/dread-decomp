// CCharClassRodotukAIComponent's unit: Begin of a reflected array of 0x30-byte records, an iterator at
// index 0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCollectionIter.h"
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkRecord_71006717bc {
    u64 field_0x0[6];
};

// CLEANUP(steering): barrier: keeps the stack adjustment apart from the store of the index
void fn_71006717bc(const base::global::CRntVector<UnkRecord_71006717bc>* v,
                   base::UnkCollectionIter<UnkRecord_71006717bc>* out) {
    UnkRecord_71006717bc* first = v->data;
    // Barrier: the index's store must not be folded into the stack adjustment.
    asm("" ::: "sp");
    *out = base::UnkCollectionIter<UnkRecord_71006717bc>(0, first);
}
