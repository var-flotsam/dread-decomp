// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

#include "types.h"

// Its reach (the first float is the radius).
struct UnkAIReach {
    f32 radius;
    f32 field_0x4;

    UnkAIReach() : radius(0.0f), field_0x4(0.0f) {}
    UnkAIReach(const UnkAIReach& other);
};
