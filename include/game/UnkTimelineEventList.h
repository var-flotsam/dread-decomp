#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/nn/time.h"

struct UnkTimelineEventList {
    UnkTimelineEvent** data;
    u32 count;
};
