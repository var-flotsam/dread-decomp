#pragma once

// CQuetzoaAIComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 973,
// 0x710064962c-0x710064bf78). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkQuetzoaAI_l64b3f4;
struct UnkQuetzoaDodgeAI_A3_b76;
struct UnkQuetzoaPos_A3_b76;
struct UnkQuetzoaVec_A3_b76;

extern void* g_unk_7101a5a240[];

struct UnkQuetzoaAI_l649b44;
// The constructor without the final virtual call; derived components call it as their base's.
void fn_7100649b44(UnkQuetzoaAI_l649b44* self);
UnkQuetzoaVec_A3_b76 fn_710064b0b4(UnkQuetzoaDodgeAI_A3_b76* self, const UnkQuetzoaPos_A3_b76& pos);
bool fn_710064b3f4(UnkQuetzoaAI_l64b3f4* self);
