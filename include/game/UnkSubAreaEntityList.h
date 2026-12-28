#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkSubAreaEntity.h"

struct UnkSubAreaEntityList {
    UnkSubAreaEntity** data;
    u32 count;
};
