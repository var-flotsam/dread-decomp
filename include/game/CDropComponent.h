#pragma once

// CDropComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1223,
// 0x71007c0710-0x71007c5e88). One declaration per function: include this instead of declaring one.
// Names and layouts are placeholders.
#include "game/UnkTUProperty.h"
#include "reflected/CDropComponent/CTunableDropComponent.h"
#include "types.h"

struct UnkDropSpawnComp_ovb0096;
struct UnkHitInfo_A5_b63;

void fn_71007c21e8(char* self, char* part, void* extra);
// Its whole type: fn_71007c1d50 matches only when the compiler knows how large the object is.
extern CDropComponent::CTunableDropComponent g_tunable_drop_component;
void fn_71007c1ce0(char* p, UnkHitInfo_A5_b63* info);
void fn_71007c3a38(char* actor, void* a, void* b, void* c, u32 d, bool e);
bool fn_71007c1d50(UnkDropSpawnComp_ovb0096* self);
