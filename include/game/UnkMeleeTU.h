#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/UnkTUInit.h"
#include "types.h"

// CMeleeComponent's unit's data (its statics, merged into one block).
struct UnkMeleeTU {
    UnkTUHeader header;
    base::global::CStrId mb2;                   // 0x18
    base::global::CStrId climb2;                // 0x20
    base::global::CFilePathStrId block_fx;      // 0x28
    base::global::CStrId melee_run;             // 0x30
    base::global::CStrId melee_mb_run;          // 0x38
    base::global::CStrId melee_trail;           // 0x40
    base::global::CStrId melee_trail_dash;      // 0x48
    base::global::CStrId melee_trail_end;       // 0x50
    base::global::CStrId melee_trail_end_dash;  // 0x58
    u8 field_0x60[0x290 - 0x60];
    UnkReflType type;  // 0x290
};
