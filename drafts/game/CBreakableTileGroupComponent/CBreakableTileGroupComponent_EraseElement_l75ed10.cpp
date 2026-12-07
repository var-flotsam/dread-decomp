// CBreakableTileGroupComponent: Erase of a reflected array of 16-byte plain elements (as base::refl_Erase).
// Names and layouts are placeholders.
#include "base/UnkCollectionIter.h"
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkElem16 {
    u64 words[2];
};

void fn_710075ed10(base::global::CRntVector<UnkElem16>* v, const base::UnkCollectionIter<UnkElem16>* it) {
    base::refl_Erase(v, it);
}
