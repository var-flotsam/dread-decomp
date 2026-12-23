#pragma once

// CWaterTriggerChangeComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1579,
// 0x7100a653b8-0x7100a6960c). One declaration per symbol: include this instead of declaring one.
// Names and layouts are placeholders.
#include "game/CBlackboard.h"
#include "types.h"

struct UnkWaterTriggerChange_la68480;

extern void* g_unk_7101a8f860[];
// Reads the u32 under sub-id `name` of a blackboard section into *out (src/game/CGameManager.cpp reads its values so).
bool fn_7100a68fb0(CBlackboard::CSection* section, const void* name, u32* out);
f32 fn_7100a68874(char*);
void fn_7100a68480(UnkWaterTriggerChange_la68480* self, bool flag);
