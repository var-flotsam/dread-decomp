// Copy of fn_71002cc5dc (src/game/UnkUnit395/UnkUnit395_BlockArrayEnd_b49.cpp) in
// CCharClassRodomithonXAIComponent's unit: End (slot 0x168) of a reflected array of 16-byte plain
// elements, as base::refl_End.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "UnkClone.h"
#include "base/UnkCollectionIter.h"
#include "base/global/CRntVector.h"

struct UnkRodomithonBlockTag_b52;
using UnkRodomithonBlock_b52 = UnkCloneBlock<UnkRodomithonBlockTag_b52, 0x10>;

void fn_71006685ac(const base::global::CRntVector<UnkRodomithonBlock_b52>* v,
                   base::UnkCollectionIter<UnkRodomithonBlock_b52>* out) {
    base::refl_End(v, out);
}
