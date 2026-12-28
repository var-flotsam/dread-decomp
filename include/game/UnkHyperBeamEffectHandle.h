#pragma once

// One object that 3 files viewed in part (fn_7100d7c614 returns it, and all three call or define that function; all views are 16 bytes).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkHyperBeamEffectRef;

struct UnkHyperBeamEffectHandle {
    UnkHyperBeamEffectRef* ref;
    s64 serial;

    void* Get() const;
};
