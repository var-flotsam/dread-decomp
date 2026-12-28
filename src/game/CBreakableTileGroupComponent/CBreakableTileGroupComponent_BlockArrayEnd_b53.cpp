// Copy of fn_71006685ac (src/game/CCharClassRodomithonXAIComponent/CCharClassRodomithonXAIComponent_BlockArrayEnd_b52.cpp)
// in CBreakableTileGroupComponent's unit: End (slot 0x168) of a reflected array of 16-byte plain
// elements, as base::refl_End.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "UnkClone.h"
#include "base/UnkCollectionIter.h"
#include "base/global/CRntVector.h"

struct UnkBreakableTileBlockTag_b53;
using UnkBreakableTileBlock_b53 = UnkCloneBlock<UnkBreakableTileBlockTag_b53, 0x10>;

void fn_710075f638(const base::global::CRntVector<UnkBreakableTileBlock_b53>* v,
                   base::UnkCollectionIter<UnkBreakableTileBlock_b53>* out) {
    base::refl_End(v, out);
}
