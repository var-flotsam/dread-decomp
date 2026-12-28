#pragma once

// CAnimationComponent_SendActionToTrack (0x7101176690) with its flags and its layers by value, as the game's
// callers pass them. Both are flag sets with a copy constructor of their own, so an argument travels as the
// address of the caller's copy, and that copy has a stack slot no other local shares: the compiler marks no
// lifetime for a by-value argument made in memory. A caller whose original keeps every send's two slots apart
// calls this; one that lets them share has the send in a helper of its own (game_s2/UnkSpitSend.h).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/global/timeline/TLayers.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/UnkFlags_7101176ea8.h"
#include "game/UnkTU1730.h"
#include "types.h"

// Sends the action `id` to the track `track`, blended in over `blend` and starting at `start`.
inline bool UnkSendAction(void* target, u64 id, u64 track, UnkFlags_7101176ea8 flags, const ActionBlendTime& blend,
                          const AnimTimeRef& start, UnkFlags_7101176ea8 layers) {
    return CAnimationComponent_SendActionToTrack(
        target, id, track, reinterpret_cast<base::reflection::UnkReflTypeIdArg*>(&flags), &blend, &start,
        reinterpret_cast<base::reflection::UnkReflTypeIdArg*>(&layers));
}

// The same with the default blend time, from the action's start.
inline bool UnkSendAction(void* target, u64 id, u64 track, UnkFlags_7101176ea8 flags, UnkFlags_7101176ea8 layers) {
    return CAnimationComponent_SendActionToTrack(
        target, id, track, reinterpret_cast<base::reflection::UnkReflTypeIdArg*>(&flags), &g_action_blend_time_default,
        &g_anim_time_ref_start, reinterpret_cast<base::reflection::UnkReflTypeIdArg*>(&layers));
}
