#pragma once

// SDeathImpactDisplacement (tools/tu_map.py unit 440): the reflected value type of CCharClassAIComponent's two death
// impact displacements (oDeathImpactDisplacementDefault, oDeathImpactDisplacementStrong). It has no virtual table:
// its reflected size is 0x10 and its four reflected members (src/reflection/SDeathImpactDisplacement.cpp) start at
// 0. The members' names and types are those reflected; the defaults the AI component's member-field function
// (fn_7100408c20) gives build it as an aggregate, in this order.
#include "types.h"

struct SDeathImpactDisplacement {
    f32 fInitialSpeed;    // 0x0
    f32 fMidSpeed;        // 0x4
    f32 fTimeToMidSpeed;  // 0x8
    f32 fEndSpeed;        // 0xc
};
static_assert(sizeof(SDeathImpactDisplacement) == 0x10, "SDeathImpactDisplacement size");
