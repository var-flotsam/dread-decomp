#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedDeferredSet.h"
#include "types.h"

// Three pointer lists and a lock count behind a vtable of their own (g_unk_7101a77dc8), at +0x220 of
// CGunComponent. Another view of its FireListeners (game/GunMembers.h); here the vtable is a plain member.
struct UnkObject_7101a77dc8 {
    void** vtable;
    base::UnkCountedDeferredSet<void> field_0x8;
};
static_assert(sizeof(UnkObject_7101a77dc8) == 0x88, "UnkObject_7101a77dc8 layout");
