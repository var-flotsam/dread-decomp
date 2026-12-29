#pragma once

// The marks CAbilityMultiLockon draws over its targets: its list at +0x700 holds {fade time, mark} entries.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkLockonModel_ovb0092;

struct UnkLockonMark {
    u8 pad_0x0[0x8];
    u8 item[0x1b0];                 // 0x8: what the render manager draws
    UnkLockonModel_ovb0092* model;  // 0x1b8
};

struct UnkLockonEntry_ovb0092 {
    f32 time;
    UnkLockonMark* mark;

    UnkLockonEntry_ovb0092() : time(0.0f), mark(nullptr) {}
};
