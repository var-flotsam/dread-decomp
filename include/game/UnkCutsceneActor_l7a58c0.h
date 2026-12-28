#pragma once

// UnkCutsceneActor_l7a58c0: one definition for the 2 sources that each wrote it out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "types.h"

struct UnkCutsceneActor_l7a58c0 {
    u8 pad_0x0[0x30];
    base::global::CStrId name;  // 0x30
    u8 pad_0x38[0x17b];
    u8 field_0x1b3;
};
