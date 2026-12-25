#pragma once

// The navigation component's state-machine pool (0x40 bytes; it is named "NavComponentStateMachinePool"):
// sixteen entries, each holding the eight handler objects of units 1117 to 1125
// (src/game/UnkTU2594/UnkTU2594_Fill_lf11e48.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

struct UnkPoolEntry_lf11e48;

struct UnkStateMachinePool {
    base::global::CStrId name;                                  // 0x0
    base::global::CRntVector<UnkPoolEntry_lf11e48*> entries;    // 0x8
    u32 field_0x30;                                             // 0x30
    u32 field_0x34;                                             // 0x34
    u32 field_0x38;                                             // 0x38

    UnkStateMachinePool() asm("fn_7100f11ce8");
    // Names the pool and fills it with sixteen fresh entries.
    void SetName(const base::global::CStrId& name) asm("fn_7100f11e48");
};
static_assert(__builtin_offsetof(UnkStateMachinePool, field_0x38) == 0x38, "layout");
static_assert(sizeof(UnkStateMachinePool) == 0x40, "size");
