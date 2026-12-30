#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkFreedVectorPair.h"

// An array of array pairs, destroyed out of line.
struct UnkElement_7100e493f4 {
    UnkSecondPtrArray<UnkFreedVectorPair> array;

    ~UnkElement_7100e493f4() { fn_7100e493f4(&array); }
};
