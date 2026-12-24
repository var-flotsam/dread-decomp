#pragma once

// CLifeComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2715,
// 0x710115ddb4-0x7101161bb0). One declaration per function: include this instead of declaring one.
// Names and layouts are placeholders.
#include "types.h"

struct UnkDamageInfo_ovb0000;
struct UnkLifeDamaged_ovb0000;
struct UnkDamageRequest_l7ffa70;
struct UnkDamageTarget_l7ffa70;
struct UnkLifeComponentFull_ovb0000;
struct UnkLifeChange_ovb0000;
struct UnkCharacterLife_b0050;
struct UnkCommanderLife_A5_b63;
struct UnkLifeHolder;
void fn_710115f7bc(void* self);
void fn_710115fc5c(char*);
// The spawn point the holder's cached weak handle (game/UnkLifeHolder.h) refers to, looked up by the id
// fn_7100d7ba84 gives for the owner when there is no handle or its target is gone.
void* fn_710115fe20(UnkLifeHolder* self);
void fn_7101160078(UnkCommanderLife_A5_b63* self, f32 dt);
bool fn_7101160348(void* object, f32 duration);
void fn_710115f91c(void* self);
void fn_710115fe1c(char*);
bool fn_7101160408(UnkCharacterLife_b0050* self);
bool fn_7101161088(void* object);
void fn_710116179c(void* signal, UnkLifeChange_ovb0000* change);

// Takes (0x7101160214) or adds (fn_71011603a4) `fraction` of the maximum life through slot 0x168; false when
// there is nothing to take or add.
struct UnkLifeValues_b49;
bool CLifeComponent_RemoveLifePct(UnkLifeValues_b49* self, f32 fraction);
bool fn_71011603a4(UnkLifeValues_b49* self, f32 fraction);
struct UnkLifeValues;
bool CLifeComponent_SubtractLifeAmount(UnkLifeValues* self, f32 amount);
void fn_710115fd10(UnkLifeComponentFull_ovb0000* self);
extern void* g_unk_7101cb3db0[];

struct UnkLifeBase_A5_b63;
struct UnkHitInfo_A5_b63;
void fn_710116064c(UnkLifeBase_A5_b63* self, u32 kind, UnkHitInfo_A5_b63* info);
void fn_7101160e70(UnkDamageTarget_l7ffa70* self, UnkDamageRequest_l7ffa70* request);
void fn_7101160f9c(UnkLifeDamaged_ovb0000* self, UnkDamageInfo_ovb0000* info, bool silent);
