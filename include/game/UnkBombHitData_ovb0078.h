#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "types.h"

struct UnkBombHitSource_ovb0078;

struct UnkBombHitData_ovb0078 {
    UnkBombHitSource_ovb0078* source;
    u8 pad_0x8[0xc];
    base::math::Vector3 point;   // 0x14
    u8 pad_0x20[0xc];
    base::math::Vector3 normal;  // 0x2c
    u8 pad_0x38[4];
    u8 flags;         // 0x3c
};
