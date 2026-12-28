#pragma once

// CAbilityOpticCamouflage: functions and globals of this translation unit that other files use (tools/tu_map.py unit 432,
// 0x710031d888-0x71003255a0). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkTUProperty.h"
#include "types.h"

struct UnkWeakTarget;
struct WeakHandle;

const base::global::CStrId& fn_7100323590();  // The ability's id.

extern void* g_unk_7101a23280[];  // The listener's vtable.
extern UnkTunable g_tunable_ability_optic_camouflage;
void fn_7100325184(UnkWeakTarget* self, WeakHandle** out);
