#pragma once

// What unit 2584 (fn_7100f04434) hands each listener and the CHearingSensor unit (fn_7100f035dc)
// reads: a list of sound sources.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkHearingSource;
struct UnkHearingListener_b49;

struct UnkHearingEvent_b49 {
    UnkHearingSource** data;
    u64 count;
};

void fn_7100f035dc(UnkHearingListener_b49* self, UnkHearingEvent_b49* sources);
