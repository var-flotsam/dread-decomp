#pragma once

// CShakernautDoubleGroundShockAttack: functions and globals of this translation unit that other files use
// (tools/tu_map.py unit 1041, 0x71006a3520-0x71006a632c). One declaration per symbol: include this instead
// of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

struct UnkShakernautShockAttack_ovb0020;

extern base::global::CStrId g_unk_71727057c0[4] __attribute__((visibility("hidden")));  // the attack's four track ids
void fn_71006a4d74(UnkShakernautShockAttack_ovb0020* self, const base::global::CStrId* id, bool flag);
extern base::global::CStrId g_unk_7172705848 __attribute__((visibility("hidden")));  // the attack's usual track id
