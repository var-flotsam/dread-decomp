// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

// CHydrogigaAttack's layout, for the 3 sources that each wrote it out (the unit header game/CHydrogigaAttack.h stays declarations only). Members are placeholders.
#include "base/UnkCloneRecords.h"
#include "game/CAttack.h"
#include "types.h"

struct CHydrogigaAttack : CAttack {
    ~CHydrogigaAttack() override;
    base::UnkStrIdVec field_0x28;
    u64 field_0x50;
    u64 field_0x58;
};
