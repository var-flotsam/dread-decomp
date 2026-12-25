#pragma once

// CModel3D: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2753,
// 0x71011f0810-0x71011f5abc). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkModel3DRange_b47a3;

extern char g_unk_7101cb6608[];  // CModel3D's vtable.
void fn_71011f48b0(UnkModel3DRange_b47a3* self, bool clamp, f32 value);
