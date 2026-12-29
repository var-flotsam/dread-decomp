// Unit 2566 (minimap manager): equality of two arrays of keyed positions: the same keys, positions within a
// tolerance.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkKeyedPos.h"

struct UnkKeyedPos_leaf72c;

bool fn_7100eaf72c(const base::global::CRntVector<UnkKeyedPos_leaf72c>* a,
                   const base::global::CRntVector<UnkKeyedPos_leaf72c>* b) {
    using List = base::global::CRntVector<UnkKeyedPos>;
    return *reinterpret_cast<const List*>(a) == *reinterpret_cast<const List*>(b);
}
