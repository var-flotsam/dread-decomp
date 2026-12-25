#pragma once

// CBehaviorTreeAIComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 447,
// 0x71003690cc-0x710036a4f0). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkStruct_710036974c;
struct UnkComponent;
struct UnkComponent_71004076e4;
struct UnkNode;
struct UnkNode_71006ef540;
struct UnkSclawkAI_b44a2;
struct UnkSclawkMessage_b44a2;
struct UnkWarriorSend_b58;
void fn_7100369380(void*);  // The base AI component's destructor.
u32 fn_710036974c(UnkSclawkAI_b44a2* self, UnkSclawkMessage_b44a2* msg);
void fn_710036932c(UnkComponent_71004076e4* self);
void fn_7100369d80(UnkWarriorSend_b58* self, void* arg);
void fn_71003695fc(UnkNode_71006ef540*);
extern void* g_unk_7101a24230[];
void fn_71003697f0(UnkStruct_710036974c* self);
void fn_71003696d4(void*);
