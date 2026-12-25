#pragma once

// CActorComponentDef: functions and globals of this translation unit that other files use (tools/tu_map.py unit 343,
// 0x7100252568-0x71002548bc). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
f32 fn_7100253ad4(void* source);
struct UnkRegClass_b0129;
struct UnkKeyId_b0129;
// The definition class registered for a class, by its type id (src/game/CActorComponentDef/fn_7100253834.cpp).
UnkRegClass_b0129* fn_7100253834(const UnkKeyId_b0129* id);
extern char g_unk_7101a20ba8[];
