#pragma once

// UnkTU1452: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1452,
// 0x710098008c-0x71009826c4). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkUnit1452_b56;
struct UnkActor_l981160;

extern void* g_unk_7101a85e98[];
extern void* g_unk_7101a85f98[];
extern void* g_unk_7101a85ff0[];
void fn_7100981048(UnkUnit1452_b56* self);
void fn_7100981160(UnkUnit1452_b56* self, UnkActor_l981160* actor, const f32* point, f32 speed, bool turn, bool flag);
