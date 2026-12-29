// UnkTU2702 (CAIComponent unit): the destructor of a table of ten (string id, value) pairs, which releases
// the ids from the last to the first.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU2702.h"

struct UnkIdValueTable_l0f48b0 {
    UnkIdValue_l0f41a0 entries[10];

    ~UnkIdValueTable_l0f48b0();  // fn_71010f48b0
};

UnkIdValueTable_l0f48b0::~UnkIdValueTable_l0f48b0() {}
