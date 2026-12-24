#pragma once

// Starts an action on a track of an animation component (an actor's +0x220) with mode 0, the default blend
// time, the action's first frame and all timeline layers (fn_7101176690).
//
// Names, layouts and comments in this file: (checked #1412)

#include "base/global/timeline/TLayers.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/UnkTU1730.h"
#include "types.h"

// `hash` is the action, `kind` the track.
inline void UnkSpitSend(void* target, u64 hash, u64 kind) {
    base::reflection::UnkReflTypeIdArg mode;
    mode.id = 0;
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(target, hash, kind, &mode, &g_action_blend_time_default, &g_anim_time_ref_start, &mask);
}
