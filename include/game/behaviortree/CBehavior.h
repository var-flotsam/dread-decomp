#pragma once

// CBehavior: functions and globals of this translation unit that other files use (tools/tu_map.py unit 500,
// 0x7100394820-0x7100395f24). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/CBlackboard.h"
#include "types.h"

struct UnkBehaviorNode_A2_b69;
struct UnkInlineString_A2_b72;
struct UnkStringEqualsCondition_A2_b72;
struct UnkSelf;
struct UnkStruct_0x68;
void fn_7100394bd0(UnkStruct_0x68* self);
s32 CBehavior_AdvanceStatus(UnkBehaviorNode_A2_b69* node, f32 value, s32 state);
bool fn_7100394e2c(UnkSelf*, void*, f32*);  // Returns whether the property is set.
struct UnkBehaviorName_ovb0265;
// Reads a bool property, looked up under `section` (the default one while it is empty), in the game manager's
// blackboard when `global` is set. Returns whether the property is set.
bool fn_7100394bdc(UnkSelf* behavior, UnkBehaviorName_ovb0265* name, bool* out, const base::global::CStrId* section,
                   bool global);
void fn_71003954fc(UnkSelf* behavior, void* record, f32 value);
extern base::global::CStrId g_unk_71726b7cb8;
bool CBehavior_ReadStringProperty(UnkStringEqualsCondition_A2_b72* self, base::global::CStrId* id, UnkInlineString_A2_b72* out);
bool CBehavior_LoadVector3DValue(UnkSelf* self, void* arg, base::math::CVector3D* out);
void fn_7100395474(UnkSelf* behavior, void* record, bool value);
bool fn_7100395d3c(CBlackboard::CSection* section, const base::global::CStrId* name, base::math::CVector3D* out);
void fn_7100395600(UnkSelf* behavior, void* record, const base::math::CVector3D* value);
