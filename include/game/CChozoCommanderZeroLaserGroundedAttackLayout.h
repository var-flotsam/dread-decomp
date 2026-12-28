#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "game/CChozoCommanderAttack.h"
#include "reflected/CChozoCommanderGroundAttack.h"

struct CChozoCommanderZeroLaserGroundedAttack : CChozoCommanderGroundAttack {
    CChozoCommanderZeroLaserGroundedAttack(const CChozoCommanderZeroLaserGroundedAttack& other);
    CChozoCommanderZeroLaserGroundedAttack& operator=(const CChozoCommanderZeroLaserGroundedAttack& other);
    ~CChozoCommanderZeroLaserGroundedAttack() override;
    u64 field_0x50;
    u64 field_0x58;
    u32 field_0x60;
    UnkAttackWords<3> field_0x64;
    u32 field_0x70;
    base::global::CRntVector<u64> field_0x78;
    UnkAttackListener field_0xa0;
};
