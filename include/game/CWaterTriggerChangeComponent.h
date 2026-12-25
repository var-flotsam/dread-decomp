#pragma once

// CWaterTriggerChangeComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1579,
// 0x7100a653b8-0x7100a6960c). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CBlackboard.h"
#include "game/UnkTUProperty.h"
#include "types.h"

struct UnkWaterTriggerChange_la68480;

extern void* g_unk_7101a8f860[];
// Reads the u32 under sub-id `name` of a blackboard section into *out (src/game/CGameManager.cpp reads its values so).
bool fn_7100a68fb0(CBlackboard::CSection* section, const void* name, u32* out);
f32 fn_7100a68874(char*);
void fn_7100a68480(UnkWaterTriggerChange_la68480* self, bool flag);
extern UnkProperty g_unk_717274e778;  // "OriginInitH"
extern UnkProperty g_unk_717274e7a0;  // "OriginInitY"
extern UnkProperty g_unk_717274e7c8;  // "TROriginIdx"
extern UnkProperty g_unk_717274e7f0;  // "TLOriginIdx"
extern UnkProperty g_unk_717274e818;  // "TargetInitH"
extern UnkProperty g_unk_717274e840;  // "TargetInitY"
extern UnkProperty g_unk_717274e868;  // "TRTargetIdx"
extern UnkProperty g_unk_717274e890;  // "TLTargetIdx"
