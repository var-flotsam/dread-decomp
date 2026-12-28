#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkSurvivalArray_b42a3.h"
#include "types.h"

struct UnkSurvivalConfiguration_b42a3 {
    UnkSurvivalArray_b42a3 a;
    UnkSurvivalArray_b42a3 b;  // built out of line (fn_7100dcf890)
    UnkSurvivalArray_b42a3 c;
    UnkSurvivalArray_b42a3 d;
    u64 field_0xa0;
};
