#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkRefObj_b257a.h"
#include "types.h"

struct UnkArgs_b257a {
    UnkRefObj_b257a* obj;
    s32 value;
    ~UnkArgs_b257a() {
        if (obj)
            obj->Release();
    }
};
