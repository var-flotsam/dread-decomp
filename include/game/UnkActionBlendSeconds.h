#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/AnimTime.h"
#include "types.h"

// A blend time of `seconds` with no bone mask, built member by member.
static inline ActionBlendTime UnkBlendSeconds(f32 seconds) {
    AnimTime time;
    time.value = seconds;
    time.unit = kAnimTimeSeconds;
    ActionBlendTime blend;
    blend.bone_mask_id = kNoBoneMask;
    blend.time = time;
    return blend;
}
