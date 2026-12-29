#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTimelineEvent.h"
#include "types.h"

// A compute-delta event (CCharClassTweakComputeDeltaTrack): a scale per axis.
struct UnkComputeDeltaEvent : UnkTimelineEvent {
    f32 x;
    f32 y;
    f32 z;
};
