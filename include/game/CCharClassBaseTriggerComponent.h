#pragma once

// CCharClassBaseTriggerComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1562,
// 0x7100a461c0-0x7100a4983c). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "types.h"

struct UnkBaseTrigger_la46b64;
struct UnkTriggerEntry_la46b64;
struct UnkLiquidPoolSet_ovb0075;
struct UnkMagmaArea_b50;
struct CFreezeRoomComponent;
struct UnkFan_A4_b74;
struct UnkSteamJetArg;
struct UnkSteamJetComponent;
void fn_7100a46a68(char*);
bool fn_7100a46e00(UnkSteamJetComponent*, UnkSteamJetArg*);
void fn_7100a474f8(UnkFan_A4_b74*, f32);
void fn_7100a46e78(CFreezeRoomComponent* self);
bool fn_7100a47e00(UnkMagmaArea_b50*, const base::math::CVector2D*);
void fn_7100a46b64(char*);
extern void* g_unk_7101a8ebc8[];
void fn_7100a48fe0(void* self, f32 angle, f32 a, f32 b, const base::math::CVector2D* dir);
void fn_7100a48de8(UnkLiquidPoolSet_ovb0075* self, const base::math::Vector3* size, const base::math::Vector3* center);
void fn_7100a47170(UnkBaseTrigger_la46b64* self, UnkTriggerEntry_la46b64** entry);
