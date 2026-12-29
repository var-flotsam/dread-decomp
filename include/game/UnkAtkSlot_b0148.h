#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAtkListLink_b0148.h"
#include "types.h"

struct UnkAtkSlot_b0148 {
    u8 pad_0x0[0x40];
    UnkAtkListLink_b0148 link;  // 0x40
};

static inline UnkAtkSlot_b0148* AtkSlotOf(UnkAtkListLink_b0148* link) {
    return reinterpret_cast<UnkAtkSlot_b0148*>(reinterpret_cast<u8*>(link) - __builtin_offsetof(UnkAtkSlot_b0148, link));
}
