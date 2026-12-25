#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkCentralUnitEntry;

struct UnkCentralUnitList {
    UnkCentralUnitEntry** data;
    u32 count;
};
