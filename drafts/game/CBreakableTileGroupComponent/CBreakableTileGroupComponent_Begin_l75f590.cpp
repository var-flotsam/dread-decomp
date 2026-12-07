// CBreakableTileGroupComponent: Begin of a reflected array of 16-byte plain elements (as base::refl_Begin).
// Names and layouts are placeholders.
#include "base/UnkCollectionIter.h"
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkElem16 {
    u64 words[2];
};

void fn_710075f590(const base::global::CRntVector<UnkElem16>* v, base::UnkCollectionIter<UnkElem16>* out) {
    base::UnkCollectionIter<UnkElem16> it(0, v->data);
    *out = it;
}
