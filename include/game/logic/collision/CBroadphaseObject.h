#pragma once

// CBroadphaseObject: functions of this translation unit that other files call (tools/tu_map.py unit 2501,
// 0x7100d35450-0x7100d36130). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkCollisionNode_ovb0107;
struct UnkColliderDtor;
struct UnkColliderNode_A6_b70;
void fn_7100d35944(UnkColliderDtor* self);
void fn_7100d35a74(UnkColliderDtor* self);
void fn_7100d35af4(UnkColliderNode_A6_b70* self);
extern char g_unk_7101aa84e0[];
extern char g_unk_7101aa8590[];
void fn_7100d35b14(UnkCollisionNode_ovb0107* node, u32 mask, void* filter);
