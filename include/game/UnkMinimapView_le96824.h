#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/UnkRect_le96824.h"
#include "types.h"

struct UnkMinimapView_le96824 {
    base::math::CVector3D position;
    UnkRect_le96824 rect;  // 0xc
    f32 field_0x1c;
    f32 field_0x20;
    u32 field_0x24;
    u32 field_0x28;
    u32 field_0x2c;
    u32 field_0x30;
    bool field_0x34;
};
