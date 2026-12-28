#pragma once

// CHeatableShieldComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1322,
// 0x7100869ad8-0x710086df48). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkHeatableValue_0xd0;

extern void* g_unk_7101a7a260[];

struct UnkDoorLifePart_b56;
struct UnkDoorHit_l8ca3f8;
// The owner's shield part (fn_71005012bc) answers a hit first; 0 when it leaves the hit to its caller.
u32 fn_710086bf60(UnkDoorLifePart_b56* part, UnkDoorHit_l8ca3f8* hit);
void fn_710086dbb0(UnkHeatableValue_0xd0* self, const UnkHeatableValue_0xd0* other);  // copy constructor
