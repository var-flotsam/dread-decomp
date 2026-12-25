#pragma once

// CAbility: functions and globals of this translation unit that other files use (tools/tu_map.py unit 427,
// 0x71002f8194-0x71002facc0). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkGhostAuraBase_b0040;
struct UnkActor;
struct UnkSpeedBoosterEnd_ovb0088;
struct CAbility;  // game/CAbilityLayout.h
struct UnkAbilityC_A2_b69;
struct UnkOpticAbility_ovb0059;
struct UnkSelf;
struct UnkSelf_710030c0c0;
struct UnkSmAbility3_A2_b63;
struct UnkSmLockon_A1_b64;
void fn_71002f8848(CAbility* ability);
void fn_71002f9460(UnkSelf_710030c0c0*, bool);
void fn_71002f9694(UnkAbilityC_A2_b69* ability, bool on);
void fn_71002fa070(UnkSmAbility3_A2_b63*);
void fn_71002f9f18(UnkSmLockon_A1_b64*, s32 kind);
void fn_71002fa068(UnkSmLockon_A1_b64* self, s32 reason);  // CAbility's end
void CAbility_Destroy(UnkOpticAbility_ovb0059* self);
extern void* g_unk_7101a223f8[];  // CAbility's vtable.
extern void* g_unk_7101a225f8[];
extern void* g_unk_7101a22650[];
extern void* g_unk_7101a225a0[];
// The ability base step.
void fn_71002f9de8(UnkSpeedBoosterEnd_ovb0088* self, UnkActor* other);
void fn_71002f8414(UnkGhostAuraBase_b0040* object);
