#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/ErasedValueVector.h"
#include "game/UnkTU341.h"
#include "types.h"

// The base part of a link, built with state 0 (game/UnkLinkBase.h leaves the state unset).
struct UnkLinkBase_7101a20998 {  // vtable g_unk_7101a20998
    void** vtable;
    OwnedErasedValueVector key;  // 0x8
    u32 state;                   // 0x30: 1 not resolved yet, 2 resolved

    UnkLinkBase_7101a20998() : state(0) {}
    ~UnkLinkBase_7101a20998() { vtable = &g_unk_7101a20998[2]; }
};
