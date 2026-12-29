#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkPlainKeys;

// A curve with a 32-bit count: the key times, then, aligned to 4 bytes, one value per key.
struct UnkLinearCurve {
    u32 field_0x0;
    u32 count;
    u8 data[4];

    const f32* Times() const { return reinterpret_cast<const f32*>(data); }
    const UnkPlainKeys* Keys() const {
        const u32 size = count * sizeof(f32) + 3;
        return reinterpret_cast<const UnkPlainKeys*>(
            (size + reinterpret_cast<u64>(Times())) & ~u64(3));
    }
};
