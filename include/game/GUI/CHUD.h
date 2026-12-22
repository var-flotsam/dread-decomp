#pragma once

// CHUD: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2751,
// 0x71011dce8c-0x71011e8df8). One declaration per symbol: include this instead of declaring one.
// Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkAeionIdList_ovb0017;
struct UnkHudOwnedPtr;
struct UnkHud_2950;
struct UnkItemChange_2950;
struct UnkHud_42cc;
struct UnkItemChange_42cc;
// The missile-change and bomb-change callbacks (CHUD_MissileCount_l1e2950.cpp, CHUD_BombCount_l1e42cc.cpp).
bool fn_71011e7c18(UnkHud_2950* self, const UnkItemChange_2950* change);
bool fn_71011e7cbc(UnkHud_42cc* self, const UnkItemChange_42cc* change);
void fn_71011e7700(base::global::CRntVector<UnkHudOwnedPtr>* self, UnkHudOwnedPtr* value);
extern void* g_unk_7101cb6040[];
UnkAeionIdList_ovb0017& fn_71011df1b0();
extern __attribute__((visibility("hidden"))) UnkAeionIdList_ovb0017 g_unk_7172a10040;
