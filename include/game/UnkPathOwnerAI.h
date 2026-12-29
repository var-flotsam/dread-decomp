#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "types.h"

// The owner of an AI component, read for its transform.
struct UnkPathOwnerActor {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
};

struct UnkPathOwnerPoint {
    f32 x, y, z;
};

// An AI component as unit 2702 reads the path it follows.
struct UnkPathOwnerAI {
    u8 pad_0x0[0x30];
    UnkPathOwnerActor* owner;  // 0x30
    u8 pad_0x38[0x30];
    UnkPathOwnerPoint* points;  // 0x68
    u32 count;                  // 0x70
    u8 pad_0x74[0x20];
    u8 closed;  // 0x94

    // The path's points other than a closing one.
    u32 Open() const {
        bool open = closed == 0;
        return (count != 0) & open;
    }
};
static_assert(__builtin_offsetof(UnkPathOwnerAI, closed) == 0x94, "UnkPathOwnerAI layout");
