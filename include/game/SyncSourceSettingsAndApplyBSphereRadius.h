#pragma once

// SyncSourceSettingsAndApplyBSphereRadius: functions of this translation unit that other files call (tools/tu_map.py unit 291,
// 0x710020d0dc-0x710020dfbc). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkSphere;
void fn_710020dd0c(void* shape, const UnkSphere* sphere);
