#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "game/UnkTU2702OptValue.h"
#include "types.h"

struct UnkTU2702NavOptions {
    base::math::Vector3 field_0x8{0.0f, 0.0f, 0.0f};
    bool has_0x14 = false;
    UnkTU2702OptValue field_0x18;
    u64 field_0x20 = 0;
    u64 field_0x28 = 0;
    bool has_0x30 = false;
    u32 kind = 0;  // 0x34
    u32 field_0x38;

    UnkTU2702NavOptions() {}
};
