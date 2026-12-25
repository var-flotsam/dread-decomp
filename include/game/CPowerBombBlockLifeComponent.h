#pragma once

// CPowerBombBlockLifeComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1380,
// 0x71008e2d60-0x71008e45cc). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTUProperty.h"
#include "base/global/CStrId.h"
#include "base/global/CRntString.h"
#include "types.h"
extern void* g_unk_7101a7f280[];  // The class's vtable.
extern UnkProperty g_unk_71727325b0;
extern base::global::CStrId g_unk_7172732638 __attribute__((visibility("hidden")));

// A string id's entry (base::global::StringPoolEntry in base/global/StringPool.h) as these functions see it.
struct UnkPowerBombNameEntry_ovb0127 {
    u8 pad_0x0[0x10];
    base::global::CRntString buffer;  // 0x10
    u8 pad_0x40[0x4];
    u32 uses;  // 0x44
};

struct UnkPowerBombCollider_ovb0127 {
    u8 pad_0x0[0x20];
    UnkPowerBombNameEntry_ovb0127* name;  // 0x20
};

struct UnkPowerBombColliders_ovb0127 {
    u8 pad_0x0[0x50];
    u32 count;  // 0x50
};

struct UnkStruct_7100233684;

struct UnkPowerBombBlockLifeParts_ovb0127 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkStruct_7100233684* owner;  // 0x30
};

// Shows the model's "_BREAK" parts and hides the others.
void CPowerBombBlockLifeComponent_SwitchModelToBreakParts(UnkPowerBombBlockLifeParts_ovb0127* self);
