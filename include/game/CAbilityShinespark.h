#pragma once

// CAbilityShinespark: functions and globals of this translation unit that other files use (tools/tu_map.py unit 433,
// 0x71003255a0-0x7100333544). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CBlackboard.h"
#include "types.h"

struct UnkShinesparkInput;
struct UnkShinesparkMotion;
struct UnkPropertyName;
struct UnkTypedValue;
struct UnkTunable;
struct UnkDirOut_b56;
struct UnkShinespark_b56;
struct UnkAbility_2f8da8;
const base::global::CStrId& fn_7100327d14();  // The ability's id.
bool fn_710032d650(const UnkAbility_2f8da8* self);  // Whether the ability is in state 6.
void fn_7100331c7c(void* self, const void* other);
u32 fn_710032f678(UnkShinespark_b56* self, const UnkDirOut_b56* dir);  // The state for the direction.
extern UnkTunable g_tunable_ability_shinespark;
extern void* g_unk_7101a23478[];
extern char g_unk_7101a234f8[];
void fn_7100332c80(CBlackboard::CSection* section, UnkPropertyName* name, const UnkTypedValue* value);
extern const u64 g_unk_7101648f30;
extern void* g_unk_7101a23590[];
void fn_710032e678(void* owner, UnkShinesparkMotion* motion, UnkShinesparkInput* input, const void* table, f32 target, f32 height, f32 rate);
extern char g_unk_7101a232a0[];
extern char g_unk_7101a23550[];
