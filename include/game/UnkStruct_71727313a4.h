#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/color/CColor4F.h"
#include "types.h"

struct UnkStruct_71727313a4 {
    base::color::CColor4F colours[3];

    UnkStruct_71727313a4(const base::color::CColor4F& a, const base::color::CColor4F& b, const base::color::CColor4F& c)
        : colours{a, b, c} {}
};
