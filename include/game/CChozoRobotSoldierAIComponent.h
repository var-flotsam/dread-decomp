#pragma once

// CChozoRobotSoldierAIComponent: functions of this translation unit that other files call (tools/tu_map.py unit 694,
// 0x710046ea28-0x71004751f8). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "types.h"

struct UnkRobotSoldierAI_b49;

bool fn_71004745a8(base::reflection::ReflectedObject* component, void* arg);
extern void* g_unk_7101a38c68[];  // CChozoRobotSoldierAIComponent's vtable
bool fn_71004718fc(UnkRobotSoldierAI_b49* self);
bool fn_7100472fa4(UnkRobotSoldierAI_b49* self);
char* fn_710046eee4();
extern const u64 g_unk_71016497f0;  // the key of one of the soldier's timeline entries, reached through the GOT
