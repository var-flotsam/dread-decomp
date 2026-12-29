#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkProbeShape_ovb0048;

struct UnkProbeOwner_ovb0048 {
    u8 pad_0x0[0x228];
    UnkProbeShape_ovb0048* shape;  // 0x228
    u8 pad_0x230[0x378 - 0x230];
    u32 collision_mask;  // 0x378
};
