#pragma once

// CHydrogigaAttack's layout, for the 3 sources that each wrote it out (the unit header game/CHydrogigaAttack.h stays declarations only).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneRecords.h"
#include "game/CAttack.h"
#include "types.h"

struct CHydrogigaAttack : CAttack {
    ~CHydrogigaAttack() override;
    base::UnkStrIdVec field_0x28;
    u64 field_0x50;
    u64 field_0x58;
};
