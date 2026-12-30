// Unit 2566 (minimap): equality of two (u32, keyed position) pairs, each held in place or by reference (state 2); the
// position matches within a tolerance.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCollectionIter.h"
#include "game/UnkKeyedPos.h"
#include "types.h"

struct UnkIdKeyedPosPair_leaf1d8;

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_7100eaf1d8(UnkIdKeyedPosPair_leaf1d8* a_, UnkIdKeyedPosPair_leaf1d8* b_) {
    auto* a = reinterpret_cast<base::UnkIterValue<UnkKeyedPos>*>(a_);
    auto* b = reinterpret_cast<base::UnkIterValue<UnkKeyedPos>*>(b_);
    return a->Index() == b->Index() && a->Element() == b->Element();
}
