#pragma once

// CMeleeComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1421,
// 0x71009285e0-0x71009323c0). One declaration per function: include this instead of declaring one.
// Names and layouts are placeholders.
#include "types.h"

struct UnkTokenList_0x70;
struct UnkWeakTarget;
struct UnkWeakTargetSlot_A5_b63;
struct UnkMeleeComponent;
bool fn_710092b6f8(void* component);
bool fn_710092b604(UnkMeleeComponent* self);
extern char g_unk_7101a838c8[];  // Derived part's vtable.
extern void* g_unk_7101a83750[];
void fn_710092f0b4(UnkWeakTargetSlot_A5_b63* self, UnkWeakTarget* target);
void fn_71009319dc(const char*, const char*, UnkTokenList_0x70*);
void fn_7100931c34(UnkTokenList_0x70*);
