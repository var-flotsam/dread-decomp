#pragma once

// CCharClassShotComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1507,
// 0x71009f87d8-0x71009f8e90). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkShotDef_ovb0066;
struct UnkShotEntry_ovb0066;

extern void* g_unk_7101a8ab40[];
bool CCharClassShotComponent_FindLaunchShotConfig(UnkShotDef_ovb0066* def, const u64* key, UnkShotEntry_ovb0066** out);
