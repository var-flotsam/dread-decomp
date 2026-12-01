#pragma once

// CChozoCommanderGroundAttack's layout, for the 2 sources that each wrote it out (the unit header game/CChozoCommanderGroundAttack.h stays declarations only). Members are placeholders.
#include "game/CChozoCommanderAttack.h"
#include "types.h"

struct CChozoCommanderGroundAttack : CChozoCommanderAttack {
    ~CChozoCommanderGroundAttack() override;
    // Two words: a single 64-bit member would let the store of this class's vtable be removed.
    u32 field_0x48;
    u32 field_0x4c;
};
