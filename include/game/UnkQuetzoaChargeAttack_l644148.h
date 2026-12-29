#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkActor.h"
#include "game/UnkChargeVec_l644148.h"
#include "game/UnkChargeVtable_l644148.h"
#include "types.h"

struct UnkQuetzoaChargeAttack_l644148 {
    const UnkChargeVtable_l644148* vtable;
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x20];
    UnkChargeVec_l644148 origin;  // 0x30
};
