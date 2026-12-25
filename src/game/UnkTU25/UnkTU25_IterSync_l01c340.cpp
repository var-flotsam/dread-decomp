// Unit 25: sync of the iterator of src/base/UnkUnit25/UnkIdPathIterBeginEnd_b49.cpp, the same code as
// fn_710001c86c at another address. A file of its own: with two users in one file the sync is not inlined.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkPathIter_01c86c.h"

struct UnkUnit25PairIter_b49;

void fn_710001c340(UnkUnit25PairIter_b49* it) {
    reinterpret_cast<UnkPathIter_01c86c*>(it)->Sync();
}
