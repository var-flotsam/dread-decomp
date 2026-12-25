#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "game/UnkTU1141.h"

struct alignas(8) UnkAnimChannel {
    u8 data[0x70];
    UnkAnimChannel() { fn_71007142e8(reinterpret_cast<UnkStruct_71007142e8*>(this)); }
};

// What fn_71002d58e4 is given: a time step, a flag and three channels.
struct UnkAnimUpdate {
    f32 dt;
    bool flag;
    UnkAnimChannel channels[3];
};
