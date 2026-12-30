#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU356.h"
#include "types.h"

// What fn_71002853a4 fills: three pairs of points and two bools. The first pair is the two ends of a side, moved along
// it at corners; the other two start as copies of the first, and a moved point may replace an end in either.
struct UnkPointPairs_71002853a4 {
    UnkPoint_l284cac field_0x0;
    UnkPoint_l284cac field_0x8;
    UnkPoint_l284cac field_0x10;
    UnkPoint_l284cac field_0x18;
    UnkPoint_l284cac field_0x20;
    UnkPoint_l284cac field_0x28;
    bool field_0x30;
    bool field_0x31;

    UnkPointPairs_71002853a4()
        : field_0x0(0.0f, 0.0f), field_0x8(0.0f, 0.0f), field_0x10(0.0f, 0.0f), field_0x18(0.0f, 0.0f),
          field_0x20(0.0f, 0.0f), field_0x28(0.0f, 0.0f) {}
};
