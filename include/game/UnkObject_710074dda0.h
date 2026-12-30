#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkObject_710074dda0 {
    u8 pad_0x0[0x24];
    bool field_0x24;
    u8 pad_0x25[0xbb];
    u32 field_0xe0;

    // Counts field_0xe0 down unless it is zero; true when it is zero afterwards.
    bool CountDown() {
        if (field_0xe0 == 0)
            return true;
        return --field_0xe0 == 0;
    }
};
