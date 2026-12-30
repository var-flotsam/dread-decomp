#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "types.h"

// Two bools and eleven vectors. fn_7100431de4 and fn_710043f9cc are given one and write the bool at +0x0 and the
// vectors from +0x4 to +0x58.
struct UnkBlock_7100431de4 {
    bool field_0x0 = false;
    bool field_0x1 = false;
    base::math::Vector3 field_0x4 = base::math::Vector3(0.0f, 0.0f, 0.0f);
    base::math::Vector3 field_0x10 = base::math::Vector3(0.0f, 0.0f, 0.0f);
    base::math::Vector3 field_0x1c = base::math::Vector3(0.0f, 0.0f, 0.0f);
    base::math::Vector3 field_0x28 = base::math::Vector3(0.0f, 0.0f, 0.0f);
    base::math::Vector3 field_0x34 = base::math::Vector3(0.0f, 0.0f, 0.0f);
    base::math::Vector3 field_0x40 = base::math::Vector3(0.0f, 0.0f, 0.0f);
    base::math::Vector3 field_0x4c = base::math::Vector3(0.0f, 0.0f, 0.0f);
    base::math::Vector3 field_0x58 = base::math::Vector3(0.0f, 0.0f, 0.0f);
    base::math::Vector3 field_0x64 = base::math::Vector3(0.0f, 1.0f, 0.0f);
    base::math::Vector3 field_0x70 = base::math::Vector3(0.0f, 0.0f, 0.0f);
    base::math::Vector3 field_0x7c = base::math::Vector3(0.0f, 0.0f, 0.0f);
};
static_assert(sizeof(UnkBlock_7100431de4) == 0x88, "UnkBlock_7100431de4 layout");
