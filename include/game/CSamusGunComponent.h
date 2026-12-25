#pragma once

// CSamusGunComponent: functions of this translation unit that other files call (tools/tu_map.py unit 1315,
// 0x7100857560-0x710085c568). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkGunShot_ovb0070;
struct UnkSamusGun_b58;
void fn_7100859938(UnkSamusGun_b58* self);
void fn_710085b76c(base::reflection::ReflectedObject* gun, bool value);
extern u64 g_unk_710164ad48;
extern u64 g_unk_710164ad50;
extern u64 g_unk_710164ad58;
extern u64 g_unk_710164ad60;
extern u64 g_unk_710164ad68;

struct UnkEnergyGun_ovb0070;
struct UnkEnergyGun_A4_b76;
u64 CSamusGunComponent_GetPrimaryWeaponKey(UnkEnergyGun_ovb0070* self);
u64 fn_710085a1e8(UnkEnergyGun_A4_b76* self);
void fn_710085c338(base::global::CRntVector<UnkGunShot_ovb0070>* shots, u32 n);
