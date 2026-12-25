#pragma once

// CMagnetSurfaceHuskComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1417,
// 0x7100924b80-0x7100925fbc). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

struct UnkMagnetSurfaceHusk_b48;
struct UnkProperty;

extern void* g_unk_7101a831e0[];  // CMagnetSurfaceHuskComponent unit.
extern UnkProperty g_unk_7172737e70;  // "Breakable".
extern base::global::CStrId g_unk_7172737ef8 __attribute__((visibility("hidden")));
extern u64 g_unk_710164b258;
extern u64 g_unk_710164b260;
void fn_7100925348(UnkMagnetSurfaceHusk_b48* self, bool breakable);
