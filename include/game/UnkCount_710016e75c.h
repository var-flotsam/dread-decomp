#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// The value fn_7100154020 takes by pointer: one u32 that starts at zero. The default one is a
// function-local static (g_unk_716e34c2a0, guard g_unk_716e34c2a8).
struct UnkCount_710016e75c {
    u32 field_0x0;  // 0x0

    UnkCount_710016e75c() { field_0x0 = 0; }

    static UnkCount_710016e75c GetDefault() {
        static UnkCount_710016e75c s_default;
        return s_default;
    }
};
