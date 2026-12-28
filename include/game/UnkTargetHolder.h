#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "types.h"

struct UnkTarget;

// The weak handle the holder refers to (base::RefCounted's layout); its target is at +0x10.
struct UnkTargetHolder : base::RefCounted {
    UnkTarget* field_0x10;
};
