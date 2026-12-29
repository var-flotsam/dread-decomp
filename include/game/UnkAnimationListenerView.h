#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/WeakHandle.h"
#include "types.h"

// A listener on the animation component, detached with fn_710117b3f0: its link holds the component's weak handle.
struct UnkAnimationListenerView {  // vtable g_unk_7101a22d48
    void** vtable;
    u8 pad_0x8[0x10];
    WeakHandle* link;  // 0x18
};
static_assert(sizeof(UnkAnimationListenerView) == 0x20, "UnkAnimationListenerView layout");
