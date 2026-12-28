#pragma once

// CBigkranXAIComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 600,
// 0x71003f4450-0x71003f5600). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkMagmaRainAI_b49;
void fn_71003f4f0c(UnkMagmaRainAI_b49* ai, bool);
extern void* g_unk_7101a31448[];  // The component's vtable.

struct UnkBigkranXAI_ovb0125;
struct UnkMagmaBall_l3f50d0;
// Spawns a magma ball for the next pattern entry and hands back its movement component in `out` (null when
// it could not be made).
bool fn_71003f50d0(UnkBigkranXAI_ovb0125* self, UnkMagmaBall_l3f50d0** out, f32 speed, f32 angle, f32 delay);
