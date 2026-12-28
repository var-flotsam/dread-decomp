#pragma once

// UnkCooldownManager_ldf2b68: one definition for the 2 sources that each wrote it out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CBlackboard.h"
#include "game/UnkTU39.h"
#include "types.h"

typedef base::DeferredSet<base::DeferredCallback<bool>> UnkFlagWatchers_ldf2b68;

struct UnkCooldownManager_ldf2b68 {
    u8 pad_0x0[0x968];
    CBlackboard blackboard;  // 0x968
    u8 pad_0xa58[0x13d0];
    UnkFlagWatchers_ldf2b68 cooldown_watchers;  // 0x1e28
    UnkFlagWatchers_ldf2b68 field_0x1ea8;       // 0x1ea8
    u8 pad_0x1f28[0x519];
    bool cooldown;      // 0x2441
    bool field_0x2442;  // 0x2442
};
