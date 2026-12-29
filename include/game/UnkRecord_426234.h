#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "game/UnkAnimationListener.h"
#include "reflected/CChozoCommanderAirAttack.h"
#include "types.h"

struct UnkRecord_426234 : CChozoCommanderAirAttack {
    ~UnkRecord_426234() override;
    UnkRecord_426234& operator=(const UnkRecord_426234& other) asm("_Z13fn_7100426234P16UnkRecord_426234PKS_");
    u64 field_0x50;
    s32 field_0x58;
    base::math::Vector3 field_0x5c;
    UnkAnimationListener field_0x68;
};
