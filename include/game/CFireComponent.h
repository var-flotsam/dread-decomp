#pragma once

// CFireComponent: functions of this translation unit that other files call (tools/tu_map.py unit 1300,
// 0x71008317d0-0x7100832030). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkGunReleaseArgs_ovb0091;
struct UnkGunWeapon_ovb0091;
void fn_7100831dcc(void* object, UnkGunWeapon_ovb0091* weapon, bool flag, const UnkGunReleaseArgs_ovb0091* args);
