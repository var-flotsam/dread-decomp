#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkTUInit.h"
#include "types.h"

// The data of CBeamBoxComponent's unit (its statics, merged into one block).
struct UnkBeamBoxTU_l8ac5f0 {
    UnkTUHeader header;
    u64 field_0x18;
    base::global::CStrId light;      // 0x20
    base::global::CStrId collision;  // 0x28
    UnkReflType type;                // 0x30, the component's class
};
