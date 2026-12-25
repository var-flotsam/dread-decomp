#pragma once

// CChozoWarriorAIComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 733,
// 0x7100497b38-0x710049da84). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "types.h"

struct UnkWarriorAI;
struct UnkChozoWarriorKind_b67a2;
struct UnkChecker;
struct UnkChozoWarriorAI733;
struct UnkDescribed;
struct UnkSelf;
struct UnkWarriorTurn_b58;
void fn_7100498db8(UnkSelf* self);
void CChozoWarriorAIComponent_ReleaseHandleAndClearTimer(UnkChozoWarriorAI733* self);
UnkDescribed* fn_710049b3cc(UnkChecker* self);
void fn_710049d094(UnkWarriorTurn_b58* self);
base::global::CStrId fn_710049c2f4(base::reflection::ReflectedObject* ai, f32 facing);
extern base::global::CStrId g_unk_71726d1270 __attribute__((visibility("hidden")));
extern UnkChozoWarriorKind_b67a2* g_unk_71726d1260 __attribute__((visibility("hidden")));
extern void* g_unk_7101a3cbc8[];
bool CChozoWarriorAIComponent_IsTargetHighEnoughToForceGlaiveSpinAttack(UnkWarriorAI* ai);
// The component's update, on the component as its definition lays it out.
struct UnkChozoWarriorAI_l4990ac;
void fn_71004990ac(UnkChozoWarriorAI_l4990ac* self, f32 dt);
// The same component, as the step that aims the animation reads it.
struct UnkChozoWarriorAI_l499838;
void fn_7100499838(UnkChozoWarriorAI_l499838* self);

namespace base::reflection {
struct ReflectedObject;
}
// The same component, as the step that picks the jump's action reads it; returns that action's id.
struct UnkWarriorAI_l49c59c;
base::global::CStrId fn_710049c59c(UnkWarriorAI_l49c59c* self);
extern char g_unk_71016499d8[];
