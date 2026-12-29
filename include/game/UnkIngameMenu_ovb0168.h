#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/WeakHandle.h"
#include "types.h"

// The in-game menu (the members its leave and highlight steps touch).
struct UnkIngameMenu_ovb0168 {
    u8 pad_0x0[0x48];
    void (*field_0x48)();
    u8 pad_0x50[0x100 - 0x50];
    WeakHandle* field_0x100;  // the highlighted object's handle
    u8 field_0x108[0x30];
    u8 pad_0x138[0x98];
    u8 field_0x1d0[8];
};
static_assert(__builtin_offsetof(UnkIngameMenu_ovb0168, field_0x1d0) == 0x1d0, "layout");
