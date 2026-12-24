// CCharClassRodomithonXAIComponent's unit: Begin of a reflected array of 16-byte plain records, an
// iterator at index 0. Inferred names, layouts and comments are unchecked unless marked.
#include "base/UnkCollectionIter.h"
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkRecord_7100668504 {
    u64 field_0x0[2];
};

// CLEANUP(steering): barrier: keeps the stack adjustment apart from the store of the index
void fn_7100668504(const base::global::CRntVector<UnkRecord_7100668504>* v,
                   base::UnkCollectionIter<UnkRecord_7100668504>* out) {
    UnkRecord_7100668504* first = v->data;
    // Barrier: the index's store must not be folded into the stack adjustment.
    asm("" ::: "sp");
    *out = base::UnkCollectionIter<UnkRecord_7100668504>(0, first);
}
