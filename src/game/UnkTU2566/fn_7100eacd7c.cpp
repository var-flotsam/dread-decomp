// Unit 2566 (minimap manager): equality of two records with the same owner and a position within a tolerance.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkApproxVec2.h"
#include "types.h"


struct UnkMapPoint {
    u64 owner;
    UnkApproxVec2 pos;
};

// NON_MATCHING(functional): Control flow differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
bool fn_7100eacd7c(UnkMapPoint* a, UnkMapPoint* b) {
    if (a->owner == b->owner) {
        return a->pos == b->pos;
    }
    return false;
}
