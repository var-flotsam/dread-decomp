#pragma once

// UnkSpitSend (src/game_s2/UnkSpitSend.h) with its second descriptor at 0x717276974c instead of
// 0x7172769740: mode 0, the same kind hash and mask (two door and grapple-point components).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "../game_s2/UnkSpitSend.h"
#include "game/UnkTU1730.h"

inline void UnkSpitSend_974c(void* target, u64 hash, u64 kind) {
    base::reflection::UnkReflTypeIdArg mode;
    mode.id = 0;
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(target, hash, kind, &mode, &g_action_blend_time_default, &g_anim_time_ref_end, &mask);
}
