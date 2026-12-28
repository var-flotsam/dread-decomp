#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkArgs_b257a.h"

// The arguments' flag at 0xc sits in the tail padding of the base.
struct UnkActionArgs : UnkArgs_b257a {
    bool finished;  // 0xc
};
