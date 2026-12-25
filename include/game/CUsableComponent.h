#pragma once

// CUsableComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1607,
// 0x7100a9bc70-0x7100aa4b74). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

struct UnkUsable_laa0810;
struct UnkUsable_laa1b08;
struct UnkUser_laa1b08;
struct CBlackboard;
struct UnkMapAcquisition_la8593c;
struct UnkUsable_A5_b73;
struct UnkWeakTarget;
struct UnkElectricGeneratorUpd_ovb0120;
struct UnkTeleporterSelf_b0233;
struct UnkSaveStationTunables_ovb0118;
struct UnkLinkGroups;
struct UnkAmmoRecharge_la77790;
struct UnkStateObject;
struct UnkShipRecharge_A5_b73;
struct UnkThermalDevice_b50a5;
struct UnkUsableComponent_A6_b62;
struct UnkUsableDialog_A6_b62;
struct UnkUsableVirt_A6_b62;
struct UnkUsable_b48;
struct UnkUsableComponent_b49a4;
void fn_7100a9e244(void*);  // Derived classes call it as their base's constructor.
void fn_7100a9f7f0(char* self);
bool fn_7100aa0b04(UnkUsableVirt_A6_b62* self, u64 a, u64 b, const u8* c);
bool fn_7100aa2948(UnkUsableComponent_A6_b62*);
void fn_7100a9e6bc(char*);
void fn_7100a9fad8(UnkThermalDevice_b50a5* self, f32 dt);
void fn_7100a9ffcc(UnkUsableComponent_b49a4* self, bool flag);
void fn_7100aa0034(void*);
u64 fn_7100aa1888(UnkShipRecharge_A5_b73* self, u32 state);
u64 fn_7100aa1f50(UnkShipRecharge_A5_b73* self, u32 state);
void fn_7100aa2570(UnkUsableDialog_A6_b62* self, bool show);
void fn_7100aa30bc(UnkUsable_b48* self, u32 arg);
extern u8 g_unk_7172753148[];  // A UnkProperty.
extern void* g_unk_7101a94220[];
extern void* g_unk_7101a94718[];
void fn_7100a9ea64(UnkStateObject* self);
void fn_7100aa2850(UnkAmmoRecharge_la77790* self);
extern UnkSaveStationTunables_ovb0118 g_tunable_usable_component;
void fn_7100a9dbac(UnkLinkGroups* self);
void fn_7100a9dd78(UnkLinkGroups* self);
extern u8 g_unk_7172753170[];
extern u8 g_unk_7172753198[];
extern u8 g_unk_71727531c0[];
void fn_7100a9f300(UnkTeleporterSelf_b0233* self);
extern UnkLinkGroups g_unk_7172753260;
void fn_7100aa3264(UnkElectricGeneratorUpd_ovb0120* self);
struct UnkLifeRecharge_b45a2;
bool fn_7100aa3330(UnkLifeRecharge_b45a2* self);  // The recharge test of a linked station.
extern const u64 g_unk_710164b648[];
extern const u8 g_unk_710164b590[] __attribute__((visibility("hidden")));  // The last argument of fn_7100aa0b04.
bool fn_7100aa1098(UnkUsable_A5_b73* self, UnkWeakTarget* target);
void fn_7100a9eff4(UnkMapAcquisition_la8593c* self, CBlackboard* blackboard);
bool fn_7100aa1b08(UnkUsable_laa1b08* self, UnkUser_laa1b08* user, const char* const* level);
void fn_7100aa0810(UnkUsable_laa0810* self, const base::global::CStrId* prefix, base::global::CStrId* side,
                   base::global::CStrId* animation_id);
