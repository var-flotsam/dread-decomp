#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedDeferredSet.h"
#include "game/CAnimationComponent.h"

// A walk over CAnimationComponent's listeners (+0x438); ending the last one applies the changes made
// meanwhile (fn_710117ecb0).
struct UnkCountedDeferredWalk_710117ecb0 : base::UnkCountedDeferredWalk<void> {
    using UnkCountedDeferredWalk::UnkCountedDeferredWalk;
    ~UnkCountedDeferredWalk_710117ecb0() { fn_710117ecb0(this); }
};
