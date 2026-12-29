#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTimelineEvent.h"
#include "types.h"

// A displacement event (CCharClassTweakDisplacementTrack): the translation's scale.
struct UnkDisplacementEvent : UnkTimelineEvent {
    f32 scale;
};
