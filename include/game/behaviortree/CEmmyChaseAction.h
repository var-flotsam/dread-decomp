#pragma once

// CEmmyChaseAction: functions and globals of this translation unit that other files use (tools/tu_map.py unit 801,
// 0x7100511964-0x7100514218). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTUProperty.h"
#include "types.h"

struct UnkEmmyChaseAction_l512b94;
struct UnkEmmyChaseAction3_ovb0001;

extern char g_unk_71726debd0[];
extern UnkPropertyName g_unk_71726debd8;
void fn_7100511f04(UnkEmmyChaseAction_l512b94* self, u32 a, bool b, f32 time);
void fn_710051270c(UnkEmmyChaseAction3_ovb0001* self, f32 value);
bool fn_710051327c(UnkEmmyChaseAction3_ovb0001* self);
extern char g_unk_71726debe0[];
