#pragma once

// CHUD: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2751,
// 0x71011dce8c-0x71011e8df8). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkAeionIdList_ovb0017;
struct UnkHudOwnedPtr;
struct UnkHud_2950;
struct UnkItemChange_2950;
// The missile-change and bomb-change callbacks (CHUD_AmmoCounters_l1e2950.cpp).
bool fn_71011e7c18(UnkHud_2950* self, const UnkItemChange_2950* change);
bool fn_71011e7cbc(UnkHud_2950* self, const UnkItemChange_2950* change);
// The life-change message: the life there is now and whether it was filled.
struct UnkLifeChange_l1e3b24 {
    f32 life;
    bool filled;
};
// The energy counter (CHUD_EnergyCounter_l1e3b24.cpp): always returns false.
bool fn_71011e3b24(UnkHud_2950* hud, UnkLifeChange_l1e3b24 change);
void fn_71011e7700(base::global::CRntVector<UnkHudOwnedPtr>* self, UnkHudOwnedPtr* value);
extern void* g_unk_7101cb6040[];
UnkAeionIdList_ovb0017& fn_71011df1b0();
extern __attribute__((visibility("hidden"))) UnkAeionIdList_ovb0017 g_unk_7172a10040;
