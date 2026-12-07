#pragma once

#include "types.h"
#include "game/UnkFootstepMode.h"

struct UnkFootstepMovement {
    u8 pad_0x0[0x2d08];
    UnkFootstepMode* mode;
    u8 pad_0x2d10[0x8];
    u32 count;
    UnkFootstepMode* modes[1];
} __attribute__((packed));
