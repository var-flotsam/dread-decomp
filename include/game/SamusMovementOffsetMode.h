#pragma once

// How a Samus movement state's parameters apply their offset when the state is entered
// (CSamusMovementState::CParams's offset_mode). The names are inferred: no reflection type, RTTI, string or
// mercury-engine-data-structures entry names the type or its values. CSamusMovementState_ApplyOffsetToTarget
// (fn_71009b05c0) passes the offset itself to the target's setter fn_71010d08d4 for 1, the target's vector at
// +0x1d8 plus the offset for 2, and does nothing for any other value; the derived parameters' constructors
// set 3.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

enum SamusMovementOffsetMode : u32 {
    kSamusMovementOffsetSet = 1,   // the target's vector becomes the offset
    kSamusMovementOffsetAdd = 2,   // the offset is added to the target's vector
    kSamusMovementOffsetNone = 3,  // the default: the offset is not applied
};
