#pragma once

// CSwarmControllerComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1163,
// 0x71007469b0-0x710074eca4). One declaration per function: include this instead of declaring one.
// Inferred names, layouts and comments are unchecked unless marked.
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkSwarmController_l74b57c;
struct UnkSwarmMember_l74b57c;
struct UnkSwarmController_ovb6;
struct UnkSwarmGroup_ovb6;
struct UnkFlockingSwarm_l73f888;
struct UnkSwarmNodeKey_l73f888;
struct UnkSwarmNode_l73f888;
struct UnkShotWeakRef;
struct UnkMessage_579d08;
struct UnkSelf;
struct UnkSelf_7100579d08;
struct UnkSwarmController_A5_b68;
struct UnkTarget;
void fn_710074bdd4(UnkSwarmController_A5_b68* self, u32 index, f32 delay);

// Derived classes call it as their base's handler.
bool fn_710074ddd8(UnkSelf_7100579d08* self, UnkTarget* target, UnkMessage_579d08* message);

void fn_710074e190(void* self, void* effect, f32 value);
UnkShotWeakRef* fn_7100748064(base::global::CRntVector<UnkShotWeakRef>* self, u32 i);
extern char g_unk_7101a6dee0[];
extern void* g_unk_7101a6dc58[];
UnkSwarmNode_l73f888* fn_7100749e44(UnkFlockingSwarm_l73f888* self, UnkSwarmNodeKey_l73f888* id);
void fn_7100748234(UnkSwarmController_ovb6* self, UnkSwarmGroup_ovb6* group);
void fn_710074b680(UnkSwarmController_l74b57c* self, UnkSwarmMember_l74b57c* member, void* alert, bool forced);
