#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU1176NamedList.h"
#include "types.h"

struct UnkEmmyForestHolder_ovb0120 {
    u8 pad_0x0[0x10];
    UnkNamedList_7100772cb0* list;
};

struct UnkEmmyForestLink_ovb0120 {
    UnkEmmyForestHolder_ovb0120* holder;
    UnkNamedList_7100772cb0* List() const { return holder ? holder->list : nullptr; }
};

struct UnkEmmyForestAI_ovb0120 {
    u8 pad_0x0[0x27720];
    bool flag;  // 0x27720
    u8 pad_0x27721[0x1e37];
    UnkEmmyForestLink_ovb0120 link;  // 0x29558
    u8 pad_0x29560[0x990];
    s32 mode;  // 0x29ef0
    u8 pad_0x29ef4[0x80c];
    bool active;  // 0x2a700
};
static_assert(__builtin_offsetof(UnkEmmyForestAI_ovb0120, active) == 0x2a700, "UnkEmmyForestAI_ovb0120 layout");
