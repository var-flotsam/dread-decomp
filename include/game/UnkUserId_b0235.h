#pragma once

// The 16-byte user id fn_71001329f0 returns (unit 110), as the save code and the play report use it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "types.h"

struct UnkUserId_b0235 {
    u64 words[2];
};
UnkUserId_b0235 fn_71001329f0();
