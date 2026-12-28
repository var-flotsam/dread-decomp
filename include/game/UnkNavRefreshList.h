#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkNavRefreshEntry.h"
#include "types.h"

struct UnkNavRefreshList {
    UnkNavRefreshEntry** data;
    u32 count;
    UnkNavRefreshEntry** begin() const { return data; }
    UnkNavRefreshEntry** end() const { return data + count; }
};
