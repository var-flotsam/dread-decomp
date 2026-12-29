#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/ErasedValueVector.h"
#include "game/UnkTU341.h"
#include "types.h"

// The base part of a link: its path and whether it has been resolved.
struct UnkLinkBase {  // vtable g_unk_7101a20998
    void** vtable;
    OwnedErasedValueVector path;  // 0x8
    u32 state;                    // 0x30: 1 not resolved yet, 2 resolved

    UnkLinkBase() {}
    ~UnkLinkBase() { vtable = &g_unk_7101a20998[2]; }
};
static_assert(__builtin_offsetof(UnkLinkBase, state) == 0x30, "UnkLinkBase layout");
