#pragma once

// ActionInsertRequest (inferred name; no reflection type, RTTI or string names it): the 0x30-byte request to
// insert an action into an animation track. CCharClassTweakActionBaseTrack's request filler (0x7100d2c654)
// fills one from the track: the action's id from sAction, a time of fBlendTime seconds, a start of fToFrame
// and oAditionalActionInsertFlags; CAnimationComponent_SendActionRequestRecordToTrack (0x7101176ea8) sends one
// to a track unless its id is -1. Its default (as 0x710098db28 builds it): no action (-1), the time at
// 0x710164b958, the start at 0x7172769740, no insert flags and the all-flags mask.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/AnimTime.h"
#include "game/TActionInsertFlagset.h"
#include "game/UnkTU1730.h"
#include "types.h"

struct ActionInsertRequest {
    s64 action;                       // 0x0: the action's id, -1 for none
    ActionBlendTime time;             // 0x8
    AnimTimeRef start;                // 0x18
    TActionInsertFlagset insertFlags; // 0x24: 0x7100d2c654 ORs the track's oAditionalActionInsertFlags in
    TActionInsertFlagset mask;        // 0x28: all flags by default; 0x7101177044 takes it beside the flags

    ActionInsertRequest(ActionBlendTime time_, AnimTimeRef start_, u32 mask_)
        : action(-1), time(time_), start(start_), insertFlags(), mask{mask_} {}
    ActionInsertRequest(s64 action_, ActionBlendTime time_, AnimTimeRef start_, u32 insertFlags_, u32 mask_)
        : action(action_), time(time_), start(start_), insertFlags{insertFlags_}, mask{mask_} {}

    // The default time and start (0x710164b958 and 0x7172769740).
    static const ActionBlendTime& DefaultTime() { return g_action_blend_time_default; }
    static const AnimTimeRef& DefaultStart() { return g_anim_time_ref_start; }
};
static_assert(sizeof(ActionInsertRequest) == 0x30, "ActionInsertRequest layout");
