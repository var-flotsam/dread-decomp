#pragma once

// The render instance of the plankton strip's model (fn_71001be428 of the model's +0x130,
// game/UnkTU252.h): two shader parameters, each mirrored into a material block when there is one.
// CHecathonPlanktonFXComponent writes its intensity (+0x14c) and its owner's position (+0x240).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/math/CVector4D.h"
#include "types.h"

// A material block: the parameter it holds, behind a pointer at +0x30.
struct UnkPlanktonMaterial_b44a2 {
    u8 pad_0x0[0x30];
    base::math::CVector4D* params;
};

struct UnkPlanktonInstance_b44a2 {
    u8 pad_0x0[0x14c];
    base::math::CVector4D param;  // 0x14c: the intensity
    u8 pad_0x15c[0x94];
    UnkPlanktonMaterial_b44a2* material;  // 0x1f0
    u8 pad_0x1f8[0x48];
    base::math::CVector4D position;  // 0x240
    u8 pad_0x250[0x90];
    UnkPlanktonMaterial_b44a2* positionMaterial;  // 0x2e0
};
static_assert(__builtin_offsetof(UnkPlanktonInstance_b44a2, material) == 0x1f0, "UnkPlanktonInstance_b44a2 layout");
static_assert(__builtin_offsetof(UnkPlanktonInstance_b44a2, positionMaterial) == 0x2e0,
              "UnkPlanktonInstance_b44a2 layout");
