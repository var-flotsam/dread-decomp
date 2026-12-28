#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkHandleTarget;

struct UnkHandle {
    UnkHandleTarget* target;
    u64 serial;
};
