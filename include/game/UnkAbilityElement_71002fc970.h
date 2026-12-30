#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkGameBlackboard.h"
#include "types.h"

// One of the seven ability definitions fn_71002fc970 searches by the id at +0x0 (0x30 bytes).
struct UnkAbilityElement_71002fc970 {
    base::global::CStrId id;
    const char* name;  // 0x8: the ability's class name
    f32 field_0x10;
    f32 field_0x14;
    f32 field_0x18;
    CGameBBPropID field_0x20;
};
static_assert(sizeof(UnkAbilityElement_71002fc970) == 0x30, "UnkAbilityElement_71002fc970 layout");
