#pragma once

// The request CBigkranXSpitAttack's functions send to the sub-object at +0x220 of their owner
// (fn_7101176690): a mode, two global descriptors and the mask of all timeline layers, whose statics are guarded.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/global/timeline/TLayers.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/UnkTU1730.h"
#include "types.h"

// Sends a request with mode 0 under the two ids.
inline void UnkSpitSend(void* target, u64 hash, u64 kind) {
    base::reflection::UnkReflTypeIdArg mode;
    mode.id = 0;
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(target, hash, kind, &mode, &g_action_blend_time_default, &g_anim_time_ref_start, &mask);
}
