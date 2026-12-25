#pragma once

// UnkTU143: functions of this translation unit that other files call (tools/tu_map.py unit 143,
// 0x710014a7ac-0x710014aaec). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// The bone filter animtree::CBoneFilterNode hands its bone names to; its layout is in
// src/game/UnkTU143/UnkTU143_Recurse_l14a934.cpp.
struct UnkBoneFilter_ovb0126;
// Each takes a bone by the key (CRC-64) of its name; fn_710014a934 visits the bones under it as well.
void fn_710014a92c(UnkBoneFilter_ovb0126* filter, u64 key);
void fn_710014a934(UnkBoneFilter_ovb0126* filter, u64 key);
