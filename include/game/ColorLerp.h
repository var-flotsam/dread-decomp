#pragma once

// A colour on its way to another (the name is inferred: no RTTI, reflected type or string names it).
// fn_71008c6b0c steps it: it adds the time to `elapsed`, sets `current` to the point between `start` and
// `target` that elapsed / duration gives, or to `target` once the time is up, and returns `current`.
// CDemolitionBlockLifeComponent (+0x368) and CItemLifeComponent (+0x350) hold one for the colour of a block that
// is hit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector4D.h"
#include "types.h"

struct ColorLerp {
    base::math::CVector4D current;
    base::math::CVector4D start;
    base::math::CVector4D target;
    f32 duration;
    f32 elapsed;
};
static_assert(sizeof(ColorLerp) == 0x38, "ColorLerp layout");
