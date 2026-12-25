#pragma once

// CCharClassLightingComponent: functions of this translation unit that other files call (tools/tu_map.py unit 1384,
// 0x71008e6bcc-0x71008e8984). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkLightingComponent2_8e7d20;
struct UnkLightingComponent2;
struct UnkLightingComponent3;
void fn_71008e756c(UnkLightingComponent3* self, void* arg);
void fn_71008e7e98(UnkLightingComponent2* self, const u64* id, void* arg, f32 value);
void fn_71008e7d20(UnkLightingComponent2_8e7d20* self, const u64* id, bool flag);
