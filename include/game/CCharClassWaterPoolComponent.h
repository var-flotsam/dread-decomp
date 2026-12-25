#pragma once

// CCharClassWaterPoolComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1396,
// 0x7100906580-0x710090e3f0). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTUProperty.h"
#include "types.h"

struct UnkWaterPool1396;
struct UnkCallbackSetElem_7101a33fa0;
struct UnkCallbackSetVector_7101a33fa0;
struct UnkFreezeList_ovb0106;
void fn_710090b1c8(void* self);
UnkFreezeList_ovb0106* fn_71009088a0();
extern void* g_unk_7101a80ed8[];  // CCharClassWaterPoolComponent's vtable.
void fn_710090d00c(UnkCallbackSetVector_7101a33fa0* v, u32 n);
void fn_710090d1bc(UnkCallbackSetVector_7101a33fa0* v, const UnkCallbackSetElem_7101a33fa0* value);
void fn_710090d2f4(UnkCallbackSetVector_7101a33fa0* v, u32 size);  // Truncate.
extern UnkPropertyEx<> g_unk_7172734660;
f32 fn_7100909ca4(UnkWaterPool1396* self);
void fn_710090a194(UnkWaterPool1396* self);
