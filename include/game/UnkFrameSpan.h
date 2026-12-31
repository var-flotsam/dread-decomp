#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// A span of time.
struct UnkFrameSpan {
    f32 start;
    f32 end;

    f32 At(f32 ratio) const { return start + (end - start) * ratio; }
    f32 RatioAt(f32 t) const { return (t - start) / (end - start); }
};
